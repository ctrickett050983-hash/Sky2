#include "MissionMapTable.h"
#include "Net/UnrealNetwork.h"
#include "Core/BTGameStateBase.h"
#include "Core/BTPlayerState.h"
#include "Data/BTMissionDataAsset.h"
#include "Kismet/GameplayStatics.h"

AMissionMapTable::AMissionMapTable()
{
	bSingleUser = false; // Multiple players gather around the same table simultaneously.
	StationTag = FGameplayTag::RequestGameplayTag(TEXT("Workshop.Station.MissionTable"));
}

void AMissionMapTable::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMissionMapTable, SelectedMission);
	DOREPLIFETIME(AMissionMapTable, SelectedOptionalObjectives);
}

void AMissionMapTable::Server_SelectMission_Implementation(UBTMissionDataAsset* Mission)
{
	SelectedMission = Mission;
	SelectedOptionalObjectives.Reset();
	OnRep_SelectedMission();

	// Changing the mission invalidates everyone's ready state - re-confirming per-mission intent matters more than convenience here.
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ABTPlayerState* PS = It->Get() ? It->Get()->GetPlayerState<ABTPlayerState>() : nullptr)
		{
			PS->Server_SetReady(false);
		}
	}
}

void AMissionMapTable::Server_ToggleOptionalObjective_Implementation(FGameplayTag ObjectiveTag)
{
	if (SelectedOptionalObjectives.Contains(ObjectiveTag))
	{
		SelectedOptionalObjectives.Remove(ObjectiveTag);
	}
	else
	{
		SelectedOptionalObjectives.Add(ObjectiveTag);
	}
}

void AMissionMapTable::CheckPartyReady()
{
	if (!HasAuthority() || !SelectedMission)
	{
		return;
	}

	ABTGameStateBase* GS = GetWorld()->GetGameState<ABTGameStateBase>();
	if (!GS)
	{
		return;
	}

	int32 HumanCount = 0;
	for (APlayerState* PS : GS->PlayerArray)
	{
		ABTPlayerState* BTPS = Cast<ABTPlayerState>(PS);
		if (!BTPS)
		{
			continue;
		}
		++HumanCount;
		if (!BTPS->bReadyForMission)
		{
			return; // Someone hasn't readied up yet - nothing else to do.
		}
	}

	if (HumanCount < MinimumHumanPlayers)
	{
		return;
	}

	// Everyone ready: hand off to the Workshop game mode, which plays the time-machine departure
	// sequence and server-travels the whole party to SelectedMission's level. Kept out of this
	// actor so the travel/AI-companion-spawn logic lives in one place (BTWorkshopGameMode).
	PlayDepartureSequence();
}

void AMissionMapTable::OnRep_SelectedMission()
{
	OnMissionSelectionChanged.Broadcast();
}

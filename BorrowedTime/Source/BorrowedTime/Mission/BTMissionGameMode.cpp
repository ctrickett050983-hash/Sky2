#include "BTMissionGameMode.h"
#include "BTMissionGameState.h"
#include "ClockLoopTimerComponent.h"
#include "ObjectiveComponent.h"
#include "Core/BTGameInstance.h"
#include "Core/BTPlayerState.h"
#include "Core/BTPlayerController.h"
#include "Core/BTCharacterBase.h"
#include "AI/BTAICompanionController.h"
#include "Data/BTMissionDataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "BorrowedTime.h"

ABTMissionGameMode::ABTMissionGameMode()
{
	GameStateClass = ABTMissionGameState::StaticClass();
	PlayerStateClass = ABTPlayerState::StaticClass();
	PlayerControllerClass = ABTPlayerController::StaticClass();
	DefaultPawnClass = ABTCharacterBase::StaticClass();

	bUseSeamlessTravel = true;
}

void ABTMissionGameMode::StartPlay()
{
	Super::StartPlay();

	if (UBTGameInstance* BTGI = GetGameInstance<UBTGameInstance>())
	{
		ActiveMission = BTGI->PendingMission.LoadSynchronous();
	}

	ABTMissionGameState* MissionState = GetGameState<ABTMissionGameState>();
	if (!ActiveMission || !MissionState)
	{
		UE_LOG(LogBorrowedTime, Warning, TEXT("Mission level started with no PendingMission set on the GameInstance."));
		return;
	}

	if (UBTGameInstance* BTGI = GetGameInstance<UBTGameInstance>())
	{
		MissionState->ObjectiveTracker->InitialiseFromMission(ActiveMission, BTGI->PendingOptionalObjectives);
	}
	MissionState->ClockLoopTimer->StartLoop(ActiveMission->TimeLoopDurationSeconds);
	MissionState->ClockLoopTimer->OnLoopExpired.AddDynamic(this, &ABTMissionGameMode::HandleLoopExpired);

	FillEmptyRolesWithCompanions();
}

void ABTMissionGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	// Re-evaluate on every join/reconnect - a player who dropped and is being replaced by a
	// companion, or a reconnecting player who should reclaim their role from a companion, both
	// resolve here rather than needing a separate reconnect code path.
	FillEmptyRolesWithCompanions();
}

void ABTMissionGameMode::FillEmptyRolesWithCompanions()
{
	if (!HasAuthority())
	{
		return;
	}

	ABTMissionGameState* MissionState = GetGameState<ABTMissionGameState>();
	if (!MissionState)
	{
		return;
	}

	for (uint8 RoleIndex = 0; RoleIndex < static_cast<uint8>(EBTTimekeeperRole::MAX); ++RoleIndex)
	{
		const EBTTimekeeperRole Role = static_cast<EBTTimekeeperRole>(RoleIndex);
		if (!MissionState->IsRoleTaken(Role))
		{
			TSubclassOf<ABTCharacterBase>* PawnClass = CompanionPawnClassByRole.Find(Role);
			if (!PawnClass || !*PawnClass || !CompanionControllerClass)
			{
				continue;
			}

			AActor* Start = FindPlayerStart(nullptr);
			const FVector Location = Start ? Start->GetActorLocation() : FVector::ZeroVector;
			const FRotator Rotation = Start ? Start->GetActorRotation() : FRotator::ZeroRotator;

			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossible;
			ABTCharacterBase* CompanionPawn = GetWorld()->SpawnActor<ABTCharacterBase>(*PawnClass, Location, Rotation, SpawnParams);

			ABTAICompanionController* CompanionController = GetWorld()->SpawnActor<ABTAICompanionController>(CompanionControllerClass, Location, Rotation);
			if (CompanionController && CompanionPawn)
			{
				CompanionController->Possess(CompanionPawn);
				if (ABTPlayerState* CompanionPS = CompanionController->GetPlayerState<ABTPlayerState>())
				{
					CompanionPS->Server_SetRole(Role);
				}
			}
		}
	}
}

void ABTMissionGameMode::HandleLoopExpired()
{
	// "The tower explodes and the district resets": Blueprint-authored reset (VFX, re-triggering
	// hazard states, respawning contested pickups) hooks in here via a dedicated mission Blueprint
	// event, keeping the district-reset choreography out of C++. The loop itself does not fail the
	// mission - it is the core tension mechanic, not a game-over condition.
	UE_LOG(LogBorrowedTime, Log, TEXT("Time-loop expired: district reset."));
}

void ABTMissionGameMode::HandleMissionComplete(bool bSuccess)
{
	if (!HasAuthority() || !ActiveMission)
	{
		return;
	}

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ABTPlayerState* PS = It->Get() ? It->Get()->GetPlayerState<ABTPlayerState>() : nullptr)
		{
			if (bSuccess)
			{
				PS->TimeFragments += ActiveMission->BaseTimeFragmentReward;
			}
		}
	}

	// Actual return-to-Workshop travel is issued from the mission results screen (UI/BTHUDWidget)
	// once players acknowledge the results, so the summary stays on screen instead of yanking
	// players out mid-read - matches "no forced countdown" applying here too.
}

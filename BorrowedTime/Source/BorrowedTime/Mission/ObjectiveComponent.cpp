#include "ObjectiveComponent.h"
#include "Net/UnrealNetwork.h"
#include "Data/BTMissionDataAsset.h"

UObjectiveComponent::UObjectiveComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UObjectiveComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UObjectiveComponent, Objectives);
	DOREPLIFETIME(UObjectiveComponent, ActiveObjectiveLocation);
}

void UObjectiveComponent::InitialiseFromMission(UBTMissionDataAsset* Mission, const TArray<FGameplayTag>& OptionalObjectivesChosen)
{
	if (!Mission || !GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	Objectives.Reset();
	RequiredObjectiveTags.Reset();

	for (const FBTMissionObjective& Def : Mission->Objectives)
	{
		if (Def.bOptional && !OptionalObjectivesChosen.Contains(Def.ObjectiveTag))
		{
			continue;
		}

		FBTObjectiveRuntimeState Runtime;
		Runtime.ObjectiveTag = Def.ObjectiveTag;
		Objectives.Add(Runtime);

		if (!Def.bOptional)
		{
			RequiredObjectiveTags.Add(Def.ObjectiveTag);
		}
	}

	OnRep_Objectives();
}

void UObjectiveComponent::CompleteObjective(FGameplayTag ObjectiveTag)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	for (FBTObjectiveRuntimeState& Objective : Objectives)
	{
		if (Objective.ObjectiveTag == ObjectiveTag && !Objective.bComplete)
		{
			Objective.bComplete = true;
			OnRep_Objectives();
			OnObjectiveCompleted.Broadcast(ObjectiveTag);
			return;
		}
	}
}

void UObjectiveComponent::SetActiveMarker(FGameplayTag ObjectiveTag, FVector WorldLocation)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	ActiveObjectiveLocation = WorldLocation;
	for (FBTObjectiveRuntimeState& Objective : Objectives)
	{
		if (Objective.ObjectiveTag == ObjectiveTag)
		{
			Objective.WorldMarkerLocation = WorldLocation;
		}
	}
	OnRep_Objectives();
}

bool UObjectiveComponent::AreAllRequiredObjectivesComplete() const
{
	for (const FBTObjectiveRuntimeState& Objective : Objectives)
	{
		if (RequiredObjectiveTags.Contains(Objective.ObjectiveTag) && !Objective.bComplete)
		{
			return false;
		}
	}
	return true;
}

void UObjectiveComponent::OnRep_Objectives()
{
	OnObjectivesChanged.Broadcast();
}

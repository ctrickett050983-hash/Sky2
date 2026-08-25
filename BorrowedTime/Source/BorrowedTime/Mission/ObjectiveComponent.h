#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "ObjectiveComponent.generated.h"

class UBTMissionDataAsset;

USTRUCT(BlueprintType)
struct FBTObjectiveRuntimeState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	FGameplayTag ObjectiveTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	bool bComplete = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	FVector WorldMarkerLocation = FVector::ZeroVector;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnObjectivesChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBTOnObjectiveCompleted, FGameplayTag, ObjectiveTag);

/**
 * Server-authoritative objective tracker for a mission, placed on the mission GameState so every
 * client (and AI companions, via their Behavior Tree reading ObjectiveLocation) sees the same
 * state. Drives the HUD's current-objective readout and gives AI companions something concrete to
 * "follow the human players' objective" against, per the AI companion requirements.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UObjectiveComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UObjectiveComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void InitialiseFromMission(UBTMissionDataAsset* Mission, const TArray<FGameplayTag>& OptionalObjectivesChosen);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void CompleteObjective(FGameplayTag ObjectiveTag);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void SetActiveMarker(FGameplayTag ObjectiveTag, FVector WorldLocation);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Mission")
	bool AreAllRequiredObjectivesComplete() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Mission")
	FVector GetActiveObjectiveLocation() const { return ActiveObjectiveLocation; }

	UPROPERTY(ReplicatedUsing = OnRep_Objectives, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	TArray<FBTObjectiveRuntimeState> Objectives;

	UPROPERTY(ReplicatedUsing = OnRep_Objectives, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	FVector ActiveObjectiveLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Mission")
	FBTOnObjectivesChanged OnObjectivesChanged;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Mission")
	FBTOnObjectiveCompleted OnObjectiveCompleted;

	/** Tags required for both this required-objective set AND at least one of the selected optional ones. */
	UPROPERTY(Transient)
	TSet<FGameplayTag> RequiredObjectiveTags;

protected:
	UFUNCTION()
	void OnRep_Objectives();
};

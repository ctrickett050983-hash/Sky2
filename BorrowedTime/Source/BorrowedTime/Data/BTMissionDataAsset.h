#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "BTMissionDataAsset.generated.h"

/** One optional or required objective offered on the mission map table / tracked in-mission. */
USTRUCT(BlueprintType)
struct FBTMissionObjective
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	FGameplayTag ObjectiveTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	bool bOptional = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	int32 TimeFragmentReward = 25;
};

/**
 * Defines one playable mission for the mission map table. "The Shattered Clock Tower" vertical
 * slice is one instance of this data asset (DA_Mission_ShatteredClockTower), keeping the mission's
 * tuning (duration, rewards, objective list) out of level Blueprints so a second mission can be
 * added later by creating a new data asset + level, no code changes required.
 */
UCLASS(BlueprintType)
class BORROWEDTIME_API UBTMissionDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mission")
	FText MissionName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mission")
	FText MissionDescription;

	/** Long package name of the level to seamless-travel to, e.g. "/Game/Maps/M_ShatteredClockTower". */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mission")
	FName MissionLevel;

	/** Time-loop duration in seconds. The vertical slice mission uses 1200 (20 minutes). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mission")
	float TimeLoopDurationSeconds = 1200.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mission")
	TArray<FBTMissionObjective> Objectives;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mission")
	int32 BaseTimeFragmentReward = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mission")
	UTexture2D* MapPreviewThumbnail;
};

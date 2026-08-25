#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameplayTagContainer.h"
#include "BTTypes.h"
#include "BTPlayerState.h"
#include "BTGameStateBase.generated.h"

/** One rescued NPC service unlocked in the Workshop (inventor's gadget shop, musician, robot assistant, ...). */
USTRUCT(BlueprintType)
struct FBTUnlockedWorkshopService
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ServiceTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText DisplayName;
};

/**
 * Base GameState shared by both the Workshop and Mission game modes so that persistent,
 * always-relevant, replicated-to-everyone data (party roles, rescued NPCs) doesn't have to be
 * re-derived on every level transition.
 */
UCLASS()
class BORROWEDTIME_API ABTGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** True while a mission is active (as opposed to free-roam in the Workshop). Drives HUD visibility. */
	UPROPERTY(ReplicatedUsing = OnRep_MissionActive, BlueprintReadOnly, Category = "BorrowedTime")
	bool bMissionActive = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Workshop")
	TArray<FBTUnlockedWorkshopService> UnlockedServices;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Role")
	bool IsRoleTaken(EBTTimekeeperRole Role, class ABTPlayerState* Ignoring = nullptr) const;

	UFUNCTION()
	void OnRep_MissionActive();

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime")
	FBTOnRoleChanged OnMissionActiveChanged;
};

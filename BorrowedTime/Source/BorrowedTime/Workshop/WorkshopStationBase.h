#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Core/BTInteractable.h"
#include "WorkshopStationBase.generated.h"

/**
 * Base for every interactable Workshop fixture: the four personal workbenches, shared crafting
 * station, equipment upgrade station, mission planning table, evidence board, training range,
 * character customisation station, equipment test area, display cabinets, jukebox, darts, card
 * table, robot-building activity. One C++ base keeps the "who's using this, open the right menu"
 * plumbing in one place; each station's actual UI/content is a Blueprint child (WBP_* opened via
 * OpenStationUI) driven by StationTag + StationDataTableRow.
 *
 * Stations are never a substitute for gameplay pacing - the Workshop itself has no timers, so a
 * player can walk away from any station mid-use with no penalty.
 */
UCLASS(Abstract, Blueprintable)
class BORROWEDTIME_API AWorkshopStationBase : public AActor, public IBTInteractable
{
	GENERATED_BODY()

public:
	AWorkshopStationBase();

	// IBTInteractable
	virtual FText GetInteractionPrompt_Implementation(AActor* Interactor) const override;
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual void OnInteract_Implementation(AActor* Interactor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Workshop")
	FGameplayTag StationTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Workshop")
	FText StationDisplayName;

	/** True once this station is unlocked (e.g. a rescued NPC's shop before they're rescued). Reflects GameState::UnlockedServices. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Workshop")
	bool bUnlocked = true;

	/** If set, only one player may use this station at a time (e.g. the mission map table's ready-check flow). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Workshop")
	bool bSingleUser = false;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentUser, BlueprintReadOnly, Category = "BorrowedTime|Workshop")
	TObjectPtr<AActor> CurrentUser;

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Workshop")
	void OpenStationUI(AActor* Interactor);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Workshop")
	void OnUserChanged(AActor* NewUser);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_CurrentUser();
};

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Core/BTTypes.h"
#include "BTMissionGameMode.generated.h"

class UBTMissionDataAsset;

/**
 * Game mode for an active mission level (The Shattered Clock Tower and, later, any additional
 * missions). Resolves the pending mission set by the Workshop, starts the time-loop clock and
 * objective tracker, fills empty Timekeeper roles with AI companions, and reacts to the loop
 * expiring by resetting the district rather than ending the game outright.
 */
UCLASS()
class BORROWEDTIME_API ABTMissionGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABTMissionGameMode();

	virtual void StartPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

	/** Spawns/possesses an AI companion for any EBTTimekeeperRole not claimed by a connected human. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void FillEmptyRolesWithCompanions();

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void HandleLoopExpired();

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void HandleMissionComplete(bool bSuccess);

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|AI")
	TSubclassOf<class ABTAICompanionController> CompanionControllerClass;

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|AI")
	TMap<EBTTimekeeperRole, TSubclassOf<class ABTCharacterBase>> CompanionPawnClassByRole;

protected:
	UPROPERTY(Transient)
	TObjectPtr<UBTMissionDataAsset> ActiveMission;
};

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "BTSaveGameSubsystem.generated.h"

class UBTSaveGame;
class ABTPlayerState;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnSaveGameLoaded);

/**
 * Server-side owner of the single shared UBTSaveGame slot. Only the listen-server host actually
 * writes to disk; clients receive their view of progression via replicated ABTPlayerState /
 * ABTGameStateBase fields, keeping the save file itself a purely local (host-machine) concern - no
 * cloud-save conflict resolution needed for this prototype.
 *
 * Autosave points: on returning to the Workshop, after any Workshop purchase/upgrade, and after a
 * mission's results screen is acknowledged.
 */
UCLASS()
class BORROWEDTIME_API UBTSaveGameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Save")
	void LoadOrCreateSharedSave();

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Save")
	void SaveShared();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Save")
	UBTSaveGame* GetSaveGame() const { return CurrentSave; }

	/** Applies whatever is in CurrentSave onto a freshly-joined/possessed player's replicated state. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Save")
	void ApplySaveToPlayerState(ABTPlayerState* PlayerState, const FString& PlayerUniqueId);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Save")
	void AwardTimeFragments(int32 Amount);

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Save")
	FBTOnSaveGameLoaded OnSaveGameLoaded;

protected:
	UPROPERTY(Transient)
	TObjectPtr<UBTSaveGame> CurrentSave;

	UPROPERTY(Config)
	FString SharedSaveSlotName = TEXT("BorrowedTime_SharedProgress");

	static constexpr int32 SaveUserIndex = 0;
};

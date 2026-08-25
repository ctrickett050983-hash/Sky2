#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameplayTagContainer.h"
#include "BTWorkshopGameMode.generated.h"

class UBTMissionDataAsset;

/**
 * Game mode for the persistent, physically-explorable Workshop hub. Players spawn here after
 * hosting/joining (or returning from a mission, win or fail) and may stay indefinitely - there is
 * no timer and no forced transition. The only way to leave is via AMissionMapTable::CheckPartyReady
 * calling BeginMissionTravel below once the whole party has readied up.
 */
UCLASS()
class BORROWEDTIME_API ABTWorkshopGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABTWorkshopGameMode();

	virtual void PostLogin(APlayerController* NewPlayer) override;

	/**
	 * Seamlessly travels every connected player (and the host, since this is a listen server) to the
	 * chosen mission's level. Uses seamless travel so ABTPlayerState (role, ready state, progression
	 * view) persists across the trip without a manual save/reload round-trip, and so a client that
	 * briefly drops during the transition is handled by the same reconnect path as any other loss of
	 * connection (see README "Reconnecting" section).
	 */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void BeginMissionTravel(UBTMissionDataAsset* Mission, const TArray<FGameplayTag>& OptionalObjectives);

protected:
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
};

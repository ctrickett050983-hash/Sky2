#pragma once

#include "CoreMinimal.h"
#include "Workshop/WorkshopStationBase.h"
#include "MissionMapTable.generated.h"

class UBTMissionDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnMissionSelectionChanged);

/**
 * The large mechanical map table players gather around to start a mission. Lets each player
 * inspect available missions, toggle optional objectives, choose equipment (delegated to the
 * equipment/upgrade stations - this table only stores *which* loadout is equipped, via
 * ABTPlayerState) and pick a timeline role. Everyone marks themselves ready; once every
 * *participating* player (1-4, AI companions auto-ready for empty roles) is ready, the whole
 * party is sent through the central time machine.
 *
 * Never counts down or forces a start - the mission only begins once the required humans have
 * explicitly readied up, matching the "no forced countdown" requirement for the hub itself.
 */
UCLASS(Blueprintable)
class BORROWEDTIME_API AMissionMapTable : public AWorkshopStationBase
{
	GENERATED_BODY()

public:
	AMissionMapTable();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission", Server, Reliable)
	void Server_SelectMission(UBTMissionDataAsset* Mission);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission", Server, Reliable)
	void Server_ToggleOptionalObjective(FGameplayTag ObjectiveTag);

	/** Re-uses ABTPlayerState::Server_SetRole / Server_SetReady; this just re-checks the party afterwards. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void CheckPartyReady();

	UPROPERTY(ReplicatedUsing = OnRep_SelectedMission, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	TObjectPtr<UBTMissionDataAsset> SelectedMission;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	TArray<FGameplayTag> SelectedOptionalObjectives;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	TArray<TObjectPtr<UBTMissionDataAsset>> AvailableMissions;

	/** Minimum humans required before the map table will let the party depart (usually 1). */
	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Mission")
	int32 MinimumHumanPlayers = 1;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Mission")
	FBTOnMissionSelectionChanged OnMissionSelectionChanged;

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Mission")
	void PlayDepartureSequence();

protected:
	UFUNCTION()
	void OnRep_SelectedMission();
};

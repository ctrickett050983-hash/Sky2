#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Core/BTTypes.h"
#include "BTSaveGame.generated.h"

/** Per-player progression, tracked by a stable player ID string (derived from unique net ID) so it works for both local co-op and online. */
USTRUCT(BlueprintType)
struct FBTPlayerProgressionRecord
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	FString PlayerUniqueId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	EBTTimekeeperRole LastPlayedRole = EBTTimekeeperRole::Historian;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> UnlockedUpgradeIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> UnlockedEquipmentIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	FName EquippedWeaponID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	FName EquippedToolID;
};

/**
 * The single shared save for the whole party - Borrowed Time's progression (Time Fragments,
 * materials, artefacts, workshop unlocks, rescued NPCs) is a co-op resource everyone contributes to
 * and benefits from, matching "shared progression". Per-player records exist only for cosmetic/role
 * preference and individually-equipped loadout, not separate currency pools.
 */
UCLASS()
class BORROWEDTIME_API UBTSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	int32 SharedTimeFragments = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TMap<FName, int32> CraftingMaterialCounts;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> RecoveredArtefactIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> CollectedEvidenceIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> UnlockedWorkshopUpgradeIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> RescuedNPCIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> UnlockedJukeboxTrackIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FName> CompletedMissionIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	TArray<FBTPlayerProgressionRecord> PlayerRecords;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	int32 SaveVersion = 1;
};

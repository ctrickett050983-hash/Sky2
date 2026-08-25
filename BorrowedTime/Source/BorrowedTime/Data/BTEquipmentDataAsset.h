#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Core/BTTypes.h"
#include "BTEquipmentDataAsset.generated.h"

UENUM(BlueprintType)
enum class EBTEquipmentSlot : uint8
{
	Weapon,
	Tool,
	Trinket
};

/**
 * One piece of equipment (weapon/tool/trinket) selectable at the equipment upgrade station and on
 * the mission map table. Kept data-driven so the "prototype upgrade trees" for weapons/tools can be
 * expressed as chains of these assets (NextUpgrade) rather than hand-authored Blueprint logic.
 */
UCLASS(BlueprintType)
class BORROWEDTIME_API UBTEquipmentDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	EBTEquipmentSlot Slot = EBTEquipmentSlot::Weapon;

	/** Which role(s) can equip this. Empty = usable by any role. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	TArray<EBTTimekeeperRole> AllowedRoles;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	float BonusDamage = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	float BonusMaxHealth = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	float AbilityCooldownReduction = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment|Upgrade Tree")
	int32 TimeFragmentCost = 50;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment|Upgrade Tree")
	TArray<FGameplayTag> RequiredCraftingMaterials;

	/** Next tier in this item's upgrade chain, or null if this is the final tier. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment|Upgrade Tree")
	TObjectPtr<UBTEquipmentDataAsset> NextUpgrade;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	TSubclassOf<AActor> EquippedActorClass;
};

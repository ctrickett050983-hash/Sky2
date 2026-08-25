#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "BTUpgradeDataAsset.generated.h"

UENUM(BlueprintType)
enum class EBTUpgradeCategory : uint8
{
	HealthAndSurvival,
	RoleAbilities,
	WeaponsAndTools,
	PortalCapacity,
	WorkshopFacilities,
	CraftingQuality
};

/**
 * One node in a prototype upgrade tree. Six categories cover every progression axis called for:
 * health/survival, role abilities, weapons/tools, time-portal capacity, workshop facilities and
 * crafting quality. Trees are expressed by chaining Prerequisites, so the equipment-upgrade and
 * crafting-station UIs can just walk UBTUpgradeDataAsset graphs rather than hardcoding tiers.
 */
UCLASS(BlueprintType)
class BORROWEDTIME_API UBTUpgradeDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	EBTUpgradeCategory Category = EBTUpgradeCategory::HealthAndSurvival;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	int32 TimeFragmentCost = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	TArray<TObjectPtr<UBTUpgradeDataAsset>> Prerequisites;

	/** Generic magnitude applied by whatever system reads this upgrade (extra max HP, extra portal charge, ...). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	float EffectMagnitude = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	FGameplayTag EffectTag;
};

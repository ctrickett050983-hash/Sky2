#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Core/BTTypes.h"
#include "BTEnemyDataAsset.generated.h"

/**
 * Tuning for one enemy type, referenced by encounter spawners in the mission level so designers can
 * balance CityGuard/ClockworkCrawler/TemporalAnomaly/Chronophage without touching C++ defaults.
 */
UCLASS(BlueprintType)
class BORROWEDTIME_API UBTEnemyDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	TSubclassOf<class ABTEnemyCharacter> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	float MaxHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	float LightAttackDamage = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	float HeavyAttackDamage = 25.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	float MoveSpeed = 400.f;

	/** Which timelines this enemy type is allowed to spawn in (time-corruption is worse in later eras). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	TArray<EBTTimelinePeriod> ValidTimelines;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	int32 TimeFragmentDrop = 5;
};

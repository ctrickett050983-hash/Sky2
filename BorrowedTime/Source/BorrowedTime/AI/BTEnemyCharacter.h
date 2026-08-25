#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Core/BTTypes.h"
#include "BTEnemyCharacter.generated.h"

class UBTHealthComponent;
class UBTCombatComponent;
class UBehaviorTree;

/**
 * Base for all time-corrupted enemies. Behaviour is driven by a Behavior Tree run from an
 * AAIController (standard AIModule pattern, no custom C++ controller needed for basic enemies -
 * see AI/BTAICompanionController for the more involved companion case). Concrete types
 * (ABTEnemyCityGuard, ABTEnemyClockworkCrawler, ABTEnemyTemporalAnomaly) mostly just supply
 * different default stats/BehaviorTreeAsset/movement so a single C++ base keeps replication and
 * damage-handling code from being duplicated three times.
 */
UCLASS(Abstract, Blueprintable)
class BORROWEDTIME_API ABTEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ABTEnemyCharacter();

	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Components")
	TObjectPtr<UBTHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Components")
	TObjectPtr<UBTCombatComponent> CombatComponent;

	/** Which timeline this enemy instance was placed in - some enemy behaviour (e.g. Chronophage) reads this. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Timeline")
	EBTTimelinePeriod OwningTimeline = EBTTimelinePeriod::Present;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BorrowedTime|AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

	UFUNCTION()
	void HandleDowned();
};

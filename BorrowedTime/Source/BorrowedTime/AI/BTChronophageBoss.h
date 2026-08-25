#pragma once

#include "CoreMinimal.h"
#include "AI/BTEnemyCharacter.h"
#include "BTChronophageBoss.generated.h"

class ABTChronophageBossManager;

/**
 * One timeline's simultaneous body of The Chronophage. There are exactly four of these placed in
 * the mission level - one per timeline sub-level, sharing OwningTimeline with the era they're in -
 * all registered to a single ABTChronophageBossManager which owns the real (shared) health pool.
 *
 * Only the instance whose OwningTimeline matches the manager's current VulnerableTimeline can take
 * damage; the rest should play a shield/deflect reaction (PlayDeflectedEffect) instead. Combat code
 * that hits a boss actor must call HandleIncomingAttack rather than going through
 * UBTHealthComponent::ApplyDamage directly, since normal damage would bypass the shared-pool logic.
 */
UCLASS(Blueprintable)
class BORROWEDTIME_API ABTChronophageBoss : public ABTEnemyCharacter
{
	GENERATED_BODY()

public:
	ABTChronophageBoss();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Boss")
	void HandleIncomingAttack(float Damage, AActor* Instigator);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Boss")
	bool IsCurrentlyVulnerable() const;

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Boss")
	void PlayDeflectedEffect();

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Boss")
	void PlayPhaseOpenedEffect();

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Boss")
	void PlayPhaseClosedEffect();

protected:
	UFUNCTION()
	void HandleLocalWindowDepleted();

	UFUNCTION()
	void HandleBossStateChanged();

	UPROPERTY(Transient)
	TObjectPtr<ABTChronophageBossManager> BossManager;

	bool bWasVulnerableLastTick = false;
};

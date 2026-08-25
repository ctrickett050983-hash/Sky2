#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Info.h"
#include "Core/BTTypes.h"
#include "BTChronophageBossManager.generated.h"

class ABTChronophageBoss;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnBossStateChanged);

/**
 * Coordinates the four simultaneous timeline instances of The Chronophage into one fight. Only one
 * timeline is "open" (vulnerable) at a time; damaging that timeline's instance drains the *shared*
 * health pool and rotates which timeline opens next. Everyone else's job during a given phase is
 * timeline-appropriate support (Historian disarming a temporal ward in Past, Engineer holding off
 * adds in NearFuture, Scout exposing the weak point in Present, Echo closing a rift in FarFuture) -
 * see ABTChronophageBoss::HandleIncomingAttack for the per-instance half of this.
 *
 * This is the concrete mechanism behind "no single player can complete the full boss mechanic
 * alone": whoever is in the currently-vulnerable timeline can't finish the fight without the other
 * three eventually taking their own turn as the open timeline.
 */
UCLASS()
class BORROWEDTIME_API ABTChronophageBossManager : public AInfo
{
	GENERATED_BODY()

public:
	ABTChronophageBossManager();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Boss", meta = (WorldContext = "WorldContextObject"))
	static ABTChronophageBossManager* Get(const UObject* WorldContextObject);

	void RegisterInstance(ABTChronophageBoss* Instance);

	/** Called by whichever ABTChronophageBoss instance's local vulnerability-window health hits zero. */
	void NotifyTimelineDepleted(EBTTimelinePeriod DepletedTimeline);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Boss")
	bool IsTimelineVulnerable(EBTTimelinePeriod Timeline) const { return Timeline == VulnerableTimeline; }

	UPROPERTY(ReplicatedUsing = OnRep_BossState, BlueprintReadOnly, Category = "BorrowedTime|Boss")
	float SharedHealth = 1000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BorrowedTime|Boss")
	float MaxSharedHealth = 1000.f;

	UPROPERTY(ReplicatedUsing = OnRep_BossState, BlueprintReadOnly, Category = "BorrowedTime|Boss")
	EBTTimelinePeriod VulnerableTimeline = EBTTimelinePeriod::Past;

	/** Damage dealt to SharedHealth each time a timeline's local vulnerability window is fully depleted. */
	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Boss")
	float DamagePerPhase = 125.f;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Boss")
	FBTOnBossStateChanged OnBossStateChanged;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Boss")
	bool IsDefeated() const { return SharedHealth <= 0.f; }

protected:
	UFUNCTION()
	void OnRep_BossState();

	UPROPERTY(Transient)
	TArray<TObjectPtr<ABTChronophageBoss>> Instances;

	void AdvanceToNextTimeline();
};

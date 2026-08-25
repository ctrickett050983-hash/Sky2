#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Core/BTTypes.h"
#include "TimeEchoComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBTOnLifeStateChanged, EBTLifeState, NewState);

/**
 * Handles what happens when a Timekeeper's health reaches zero. Rather than dropping straight to
 * spectator, the player becomes a "Time Echo": a limited ghost that can still move within a capped
 * radius of where they fell, mark enemies, highlight clues and warn teammates - useful, not idle,
 * while waiting to be revived. Bound to UBTHealthComponent::OnDowned on BeginPlay.
 *
 * Two ways back to Alive:
 *  1. A living teammate revives them (see UBTReviveComponent on the reviver's side).
 *  2. The team changes an earlier timeline event that caused the defeat, and the TimelineStateManager
 *     change resolves the echo automatically (ForceRevive, called from mission Blueprint logic that
 *     watches for the relevant ATimelineStateManager::OnStateChanged).
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UBTTimeEchoComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBTTimeEchoComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|TimeEcho")
	void EnterTimeEcho();

	/** Fully heals and restores control. Called by a reviver or by an undone timeline event. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|TimeEcho")
	void ReviveToAlive();

	/** After EchoDuration with no revive, the player drops to full spectator (still no fail state for the team). */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|TimeEcho")
	void ForceSpectate();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|TimeEcho")
	bool CanMoveTo(const FVector& TargetLocation) const;

	UPROPERTY(ReplicatedUsing = OnRep_LifeState, BlueprintReadOnly, Category = "BorrowedTime|TimeEcho")
	EBTLifeState LifeState = EBTLifeState::Alive;

	/** Radius (cm) an echo may roam from the spot they were downed. */
	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|TimeEcho")
	float EchoRoamRadius = 1500.f;

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|TimeEcho")
	float EchoDuration = 90.f;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|TimeEcho")
	FBTOnLifeStateChanged OnLifeStateChanged;

protected:
	UFUNCTION()
	void OnRep_LifeState();

	UPROPERTY(Replicated)
	FVector DownedLocation;

	FTimerHandle EchoTimeoutHandle;
};

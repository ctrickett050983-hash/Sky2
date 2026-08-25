#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ClockLoopTimerComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBTOnLoopTimeChanged, float, RemainingSeconds);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnLoopExpired);

/**
 * The visible time-loop clock for a mission. Counts down from a mission-defined duration (~20
 * minutes / 1200s for The Shattered Clock Tower); at zero, the tower explodes and the district
 * resets (see ABTMissionGameMode::HandleLoopExpired). Server-authoritative countdown replicated to
 * all clients each second (not every tick - a 20-minute timer doesn't need sub-second replication
 * traffic) so every player's HUD stays in sync, including a client that just reconnected.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UClockLoopTimerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UClockLoopTimerComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void StartLoop(float DurationSeconds);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void PauseLoop(bool bPause);

	/** Extends or shortens the remaining time - e.g. a checkpoint bonus or a hazard penalty. Clamped to [0, duration]. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void AdjustRemainingTime(float DeltaSeconds);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Mission")
	float GetRemainingSeconds() const { return RemainingSeconds; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Mission")
	float GetRemainingFraction() const { return LoopDuration > 0.f ? RemainingSeconds / LoopDuration : 0.f; }

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Mission")
	FBTOnLoopTimeChanged OnLoopTimeChanged;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Mission")
	FBTOnLoopExpired OnLoopExpired;

protected:
	UPROPERTY(ReplicatedUsing = OnRep_RemainingSeconds, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	float RemainingSeconds = 0.f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	float LoopDuration = 1200.f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	bool bPaused = false;

	UFUNCTION()
	void OnRep_RemainingSeconds();

	void TickServer();

	FTimerHandle TickHandle;
};

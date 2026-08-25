#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MissionCheckpointComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnCheckpointReached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnPartyRecovered);

/**
 * Multiplayer-safe checkpointing for a mission. Reaching a checkpoint trigger records its
 * transform for the whole party (not per-player - four players in four different timelines still
 * share one time-loop, so recovery is a team concept). If every human player ends up simultaneously
 * downed (Time Echo or Spectating - see UBTTimeEchoComponent), the mission does not hard-fail:
 * the party recovers at the last checkpoint instead. The time-loop clock (UClockLoopTimerComponent)
 * is deliberately NOT reset or paused by this - the 20-minute pressure stays real even though a wipe
 * doesn't send the team all the way back to the Workshop.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UMissionCheckpointComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMissionCheckpointComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** Call from a checkpoint trigger volume once any player reaches it. Ignored if Index isn't newer. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void ActivateCheckpoint(int32 CheckpointIndex, const FTransform& NewTransform);

	/** Server calls this once it detects every human Timekeeper is simultaneously Downed/TimeEcho/Spectating. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission")
	void RecoverPartyAtCheckpoint();

	UPROPERTY(ReplicatedUsing = OnRep_Checkpoint, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	int32 CurrentCheckpointIndex = -1;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	FTransform CurrentCheckpointTransform;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Mission")
	FBTOnCheckpointReached OnCheckpointReached;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Mission")
	FBTOnPartyRecovered OnPartyRecovered;

protected:
	UFUNCTION()
	void OnRep_Checkpoint();
};

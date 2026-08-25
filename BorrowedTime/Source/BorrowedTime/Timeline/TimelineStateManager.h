#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Info.h"
#include "TimelineStateTypes.h"
#include "TimelineStateManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBTOnTimelineStateChanged, FName, LinkID);

/**
 * Single authoritative record of every cross-timeline change made during a mission. One instance
 * lives in the Mission level (AInfo actors are always relevant, so every client - and late joiners -
 * always has a copy). ATimelineLinkedActor instances across all four timeline sub-levels register
 * with this manager and re-evaluate their own visual/behavioural state whenever a change affecting
 * their LinkID is recorded, regardless of which player/timeline caused it.
 *
 * This is the backbone of "changes made by one player must visibly affect the other timelines":
 * the Historian repairing a water channel (Past) calls RecordStateChange(); the Present-timeline
 * turbine, the NearFuture facility and the FarFuture chamber all listen for that same LinkID and
 * react independently, each in a way appropriate to its own era.
 */
UCLASS()
class BORROWEDTIME_API ATimelineStateManager : public AInfo
{
	GENERATED_BODY()

public:
	ATimelineStateManager();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** Convenience accessor - finds (or, in PIE with no manager placed yet, spawns) the manager for World. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Timeline", meta = (WorldContext = "WorldContextObject"))
	static ATimelineStateManager* Get(const UObject* WorldContextObject);

	/** Server-only. Records or updates a state change and notifies every client. Idempotent per (LinkID, StateTag). */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Timeline")
	void RecordStateChange(FName LinkID, EBTTimelinePeriod SourceTimeline, FGameplayTag StateTag, float FloatValue = 0.f, bool bActive = true);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Timeline", BlueprintPure)
	bool HasStateChange(FName LinkID, FGameplayTag StateTag) const;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Timeline", BlueprintPure)
	TArray<FBTTimelineStateChange> GetChangesForLink(FName LinkID) const;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Timeline")
	FBTOnTimelineStateChanged OnStateChanged;

protected:
	UFUNCTION()
	void OnRep_StateChanges();

	UPROPERTY(ReplicatedUsing = OnRep_StateChanges)
	TArray<FBTTimelineStateChange> StateChanges;

	/** LinkIDs touched by the most recent replication batch, used to fire per-link OnStateChanged after OnRep. */
	TArray<FName> PendingNotifyLinkIDs;
};

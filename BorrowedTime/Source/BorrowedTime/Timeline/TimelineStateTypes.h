#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Core/BTTypes.h"
#include "TimelineStateTypes.generated.h"

/**
 * One durable fact recorded by the TimelineStateManager: "Object X reached state Y, caused by an
 * action that happened in timeline Z". This is the single source of truth cross-timeline effects
 * read from - e.g. the water-channel puzzle: the Historian repairing the channel (Past) writes one
 * of these, and the turbine actor (Present) reacts to it in its OnStateChanged handler.
 *
 * State changes are low-frequency (puzzle beats, not per-tick data) so a plain replicated array is
 * used rather than a FFastArraySerializer: late joiners receive the whole current array on initial
 * replication (covering reconnect), and OnRep broadcasts once per batch for listeners to re-scan.
 */
USTRUCT(BlueprintType)
struct FBTTimelineStateChange
{
	GENERATED_BODY()

	/** Stable identifier shared by every timeline's version of the affected object (see TimelineLinkedActor::LinkID). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timeline")
	FName LinkID = NAME_None;

	/** Which timeline the *causing* action happened in. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timeline")
	EBTTimelinePeriod SourceTimeline = EBTTimelinePeriod::Past;

	/** Free-form state tag, e.g. "State.Repaired", "State.Planted", "State.Grown", "State.Destroyed". */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timeline")
	FGameplayTag StateTag;

	/** Optional numeric payload (e.g. water flow rate, growth stage). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timeline")
	float FloatValue = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timeline")
	bool bActive = true;

	bool operator==(const FBTTimelineStateChange& Other) const
	{
		return LinkID == Other.LinkID && StateTag == Other.StateTag;
	}
};

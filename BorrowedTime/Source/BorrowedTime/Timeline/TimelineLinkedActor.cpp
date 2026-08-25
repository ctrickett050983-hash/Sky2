#include "TimelineLinkedActor.h"
#include "TimelineStateManager.h"

ATimelineLinkedActor::ATimelineLinkedActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
}

void ATimelineLinkedActor::BeginPlay()
{
	Super::BeginPlay();

	CachedManager = ATimelineStateManager::Get(this);
	if (CachedManager)
	{
		CachedManager->OnStateChanged.AddDynamic(this, &ATimelineLinkedActor::HandleManagerStateChanged);

		// Catch up on anything already recorded before this actor streamed in (relevant for late joiners).
		if (!CachedManager->GetChangesForLink(LinkID).IsEmpty())
		{
			OnLinkedStateChanged(CachedManager->GetChangesForLink(LinkID));
		}
	}
}

void ATimelineLinkedActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (CachedManager)
	{
		CachedManager->OnStateChanged.RemoveDynamic(this, &ATimelineLinkedActor::HandleManagerStateChanged);
	}
	Super::EndPlay(EndPlayReason);
}

void ATimelineLinkedActor::RecordStateChange(FGameplayTag StateTag, float FloatValue, bool bActive)
{
	if (CachedManager)
	{
		CachedManager->RecordStateChange(LinkID, OwningTimeline, StateTag, FloatValue, bActive);
	}
}

bool ATimelineLinkedActor::HasStateChange(FGameplayTag StateTag) const
{
	return CachedManager && CachedManager->HasStateChange(LinkID, StateTag);
}

void ATimelineLinkedActor::HandleManagerStateChanged(FName ChangedLinkID)
{
	// ChangedLinkID is NAME_None after client OnRep batches (see TimelineStateManager::OnRep_StateChanges),
	// so always re-pull this actor's own changes rather than early-out on an exact-match compare.
	if (CachedManager)
	{
		OnLinkedStateChanged(CachedManager->GetChangesForLink(LinkID));
	}
}

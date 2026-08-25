#include "TimelineStateManager.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"

ATimelineStateManager::ATimelineStateManager()
{
	bReplicates = true;
	bAlwaysRelevant = true;
	bNetLoadOnClient = true;
}

void ATimelineStateManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATimelineStateManager, StateChanges);
}

ATimelineStateManager* ATimelineStateManager::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull) : nullptr;
	if (!World)
	{
		return nullptr;
	}

	for (TActorIterator<ATimelineStateManager> It(World); It; ++It)
	{
		return *It;
	}

	// Fallback for levels that forgot to place one in the editor - server-only, replicates once spawned.
	if (World->GetNetMode() != NM_Client)
	{
		return World->SpawnActor<ATimelineStateManager>();
	}
	return nullptr;
}

void ATimelineStateManager::RecordStateChange(FName LinkID, EBTTimelinePeriod SourceTimeline, FGameplayTag StateTag, float FloatValue, bool bActive)
{
	if (!HasAuthority())
	{
		return;
	}

	for (FBTTimelineStateChange& Existing : StateChanges)
	{
		if (Existing.LinkID == LinkID && Existing.StateTag == StateTag)
		{
			Existing.SourceTimeline = SourceTimeline;
			Existing.FloatValue = FloatValue;
			Existing.bActive = bActive;
			OnRep_StateChanges();		// Server doesn't get its own OnRep; broadcast locally too.
			return;
		}
	}

	FBTTimelineStateChange NewChange;
	NewChange.LinkID = LinkID;
	NewChange.SourceTimeline = SourceTimeline;
	NewChange.StateTag = StateTag;
	NewChange.FloatValue = FloatValue;
	NewChange.bActive = bActive;
	StateChanges.Add(NewChange);

	OnStateChanged.Broadcast(LinkID);
}

bool ATimelineStateManager::HasStateChange(FName LinkID, FGameplayTag StateTag) const
{
	for (const FBTTimelineStateChange& Change : StateChanges)
	{
		if (Change.LinkID == LinkID && Change.StateTag == StateTag)
		{
			return Change.bActive;
		}
	}
	return false;
}

TArray<FBTTimelineStateChange> ATimelineStateManager::GetChangesForLink(FName LinkID) const
{
	TArray<FBTTimelineStateChange> Result;
	for (const FBTTimelineStateChange& Change : StateChanges)
	{
		if (Change.LinkID == LinkID)
		{
			Result.Add(Change);
		}
	}
	return Result;
}

void ATimelineStateManager::OnRep_StateChanges()
{
	// Simple approach for a vertical slice: notify with NAME_None so listeners bound to "any change"
	// (like TimelineLinkedActor) re-evaluate. Listeners filtering a specific LinkID re-check GetChangesForLink themselves.
	OnStateChanged.Broadcast(NAME_None);
}

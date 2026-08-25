#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimelineStateTypes.h"
#include "TimelineLinkedActor.generated.h"

class ATimelineStateManager;

/**
 * Base class for any actor whose look or behaviour must react to changes made in *other* timelines.
 * Each of the four timeline sub-levels places its own instance of a given world object (e.g. "the
 * old oak tree by the fountain") sharing the same LinkID. Concrete Blueprint subclasses implement
 * OnLinkedStateChanged to decide how *this era's* version reacts.
 *
 * Example (the water-channel puzzle): four actors share LinkID "WaterChannel_Fountain" - a
 * repairable channel (Past), a dry fountain (Present), a sealed facility valve (NearFuture) and a
 * flooded ruin (FarFuture). When the Historian's repair calls RecordStateChange(..., "State.Repaired"),
 * all four re-evaluate and only the Present-timeline fountain starts flowing.
 */
UCLASS(Abstract, Blueprintable)
class BORROWEDTIME_API ATimelineLinkedActor : public AActor
{
	GENERATED_BODY()

public:
	ATimelineLinkedActor();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Shared across every timeline's copy of this world object. Must be unique per object, not per timeline. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Timeline")
	FName LinkID;

	/** Which era this particular instance represents. Set per placed instance in each timeline sub-level. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Timeline")
	EBTTimelinePeriod OwningTimeline = EBTTimelinePeriod::Past;

	/** Convenience for Historian/Scout/Engineer/Echo actions: records a change caused by this timeline. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Timeline")
	void RecordStateChange(FGameplayTag StateTag, float FloatValue = 0.f, bool bActive = true);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Timeline")
	bool HasStateChange(FGameplayTag StateTag) const;

	/** Blueprint hook: react to any change recorded against this LinkID (repaint mesh, toggle VFX, open a passage, ...). */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Timeline")
	void OnLinkedStateChanged(const TArray<FBTTimelineStateChange>& AllChangesForLink);

protected:
	UFUNCTION()
	void HandleManagerStateChanged(FName ChangedLinkID);

	UPROPERTY(Transient)
	TObjectPtr<ATimelineStateManager> CachedManager;
};

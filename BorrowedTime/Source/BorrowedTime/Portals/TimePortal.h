#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Core/BTTypes.h"
#include "Core/BTInteractable.h"
#include "TimePortal.generated.h"

class UBTPortalTransferableComponent;

/** One object waiting to be collected on the receiving side of a portal transfer. */
USTRUCT(BlueprintType)
struct FBTPendingPortalTransfer
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portal")
	EBTPortalPayloadType PayloadType = EBTPortalPayloadType::Gear;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portal")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portal")
	TSubclassOf<AActor> SpawnClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portal")
	int32 TransferID = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnPortalStateChanged);

/**
 * A limited-use Time Portal connecting exactly two timelines (e.g. Present <-> NearFuture in the
 * turbine/facility puzzle beat). Sending an object costs shared PortalEnergy; once sent, the item
 * disappears from the sender's timeline and a preview appears at the destination portal showing
 * what's incoming and from where. The receiving player must walk up and collect it - it does not
 * auto-teleport into their inventory, so the team has to coordinate who is standing where.
 */
UCLASS(Blueprintable)
class BORROWEDTIME_API ATimePortal : public AActor, public IBTInteractable
{
	GENERATED_BODY()

public:
	ATimePortal();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// IBTInteractable
	virtual FText GetInteractionPrompt_Implementation(AActor* Interactor) const override;
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual void OnInteract_Implementation(AActor* Interactor) override;

	/** The portal on the other end. Must be set to a portal placed in a *different* timeline sub-level. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	TObjectPtr<ATimePortal> LinkedPortal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	EBTTimelinePeriod OwningTimeline = EBTTimelinePeriod::Present;

	/** Attempts to send whatever the interactor is carrying (found via UBTPortalTransferableComponent) through. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Portal", Server, Reliable)
	void Server_SendThroughPortal(AActor* ItemActor, AActor* Sender);

	/** Called on the receiving portal once a player interacts with a pending transfer preview to claim it. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Portal", Server, Reliable)
	void Server_CollectTransfer(int32 TransferID, AActor* Collector);

	UPROPERTY(ReplicatedUsing = OnRep_PortalEnergy, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	float PortalEnergy = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	float MaxPortalEnergy = 5.f;

	UPROPERTY(ReplicatedUsing = OnRep_PendingTransfers, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	TArray<FBTPendingPortalTransfer> PendingTransfers;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Portal")
	FBTOnPortalStateChanged OnPortalStateChanged;

	/** Blueprint hook for the destination-timeline preview VFX/UI (see UI/BTHUDWidget for the on-screen half). */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Portal")
	void PlayIncomingPreviewEffect(const FBTPendingPortalTransfer& Transfer);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Portal")
	void PlaySendEffect();

protected:
	UFUNCTION()
	void OnRep_PortalEnergy();

	UFUNCTION()
	void OnRep_PendingTransfers();

	int32 NextTransferID = 1;

	UPROPERTY(VisibleAnywhere, Category = "BorrowedTime|Portal")
	TObjectPtr<USceneComponent> Root;
};

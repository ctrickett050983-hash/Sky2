#include "TimePortal.h"
#include "PortalTransferableComponent.h"
#include "Net/UnrealNetwork.h"
#include "BorrowedTime.h"

ATimePortal::ATimePortal()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void ATimePortal::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATimePortal, PortalEnergy);
	DOREPLIFETIME(ATimePortal, PendingTransfers);
}

FText ATimePortal::GetInteractionPrompt_Implementation(AActor* Interactor) const
{
	if (PendingTransfers.Num() > 0)
	{
		return FText::Format(NSLOCTEXT("BorrowedTime", "CollectTransfer", "Collect {0}"), PendingTransfers[0].DisplayName);
	}
	return NSLOCTEXT("BorrowedTime", "SendThroughPortal", "Send item through portal");
}

bool ATimePortal::CanInteract_Implementation(AActor* Interactor) const
{
	return LinkedPortal != nullptr;
}

void ATimePortal::OnInteract_Implementation(AActor* Interactor)
{
	if (PendingTransfers.Num() > 0)
	{
		Server_CollectTransfer(PendingTransfers[0].TransferID, Interactor);
		return;
	}

	if (Interactor)
	{
		if (UBTPortalTransferableComponent* Transferable = Interactor->FindComponentByClass<UBTPortalTransferableComponent>())
		{
			Server_SendThroughPortal(Interactor, Interactor);
		}
	}
}

void ATimePortal::Server_SendThroughPortal_Implementation(AActor* ItemActor, AActor* Sender)
{
	if (!LinkedPortal || !ItemActor)
	{
		return;
	}

	UBTPortalTransferableComponent* Transferable = ItemActor->FindComponentByClass<UBTPortalTransferableComponent>();
	if (!Transferable || PortalEnergy < Transferable->PortalEnergyCost)
	{
		UE_LOG(LogBorrowedTime, Warning, TEXT("Portal transfer refused: insufficient energy or item not transferable."));
		return;
	}

	PortalEnergy -= Transferable->PortalEnergyCost;
	OnRep_PortalEnergy();

	FBTPendingPortalTransfer Transfer;
	Transfer.PayloadType = Transferable->PayloadType;
	Transfer.DisplayName = Transferable->DisplayName;
	Transfer.SpawnClass = ItemActor->GetClass();
	Transfer.TransferID = NextTransferID++;

	LinkedPortal->PendingTransfers.Add(Transfer);
	LinkedPortal->OnRep_PendingTransfers();
	LinkedPortal->PlayIncomingPreviewEffect(Transfer);

	PlaySendEffect();

	// Removes the physical item from the sending timeline; it only exists again once collected at the other end.
	ItemActor->Destroy();
}

void ATimePortal::Server_CollectTransfer_Implementation(int32 TransferID, AActor* Collector)
{
	const int32 Index = PendingTransfers.IndexOfByPredicate([TransferID](const FBTPendingPortalTransfer& T) { return T.TransferID == TransferID; });
	if (Index == INDEX_NONE)
	{
		return;
	}

	const FBTPendingPortalTransfer Transfer = PendingTransfers[Index];
	PendingTransfers.RemoveAt(Index);
	OnRep_PendingTransfers();

	if (Transfer.SpawnClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossible;
		GetWorld()->SpawnActor<AActor>(Transfer.SpawnClass, GetActorLocation() + GetActorForwardVector() * 100.f, GetActorRotation(), SpawnParams);
	}
}

void ATimePortal::OnRep_PortalEnergy()
{
	OnPortalStateChanged.Broadcast();
}

void ATimePortal::OnRep_PendingTransfers()
{
	OnPortalStateChanged.Broadcast();
}

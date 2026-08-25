#include "WorkshopStationBase.h"
#include "Net/UnrealNetwork.h"

AWorkshopStationBase::AWorkshopStationBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
}

void AWorkshopStationBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AWorkshopStationBase, CurrentUser);
}

FText AWorkshopStationBase::GetInteractionPrompt_Implementation(AActor* Interactor) const
{
	return StationDisplayName;
}

bool AWorkshopStationBase::CanInteract_Implementation(AActor* Interactor) const
{
	return bUnlocked && (!bSingleUser || CurrentUser == nullptr || CurrentUser == Interactor);
}

void AWorkshopStationBase::OnInteract_Implementation(AActor* Interactor)
{
	if (bSingleUser)
	{
		CurrentUser = Interactor;
		OnRep_CurrentUser();
	}

	OpenStationUI(Interactor);
}

void AWorkshopStationBase::OnRep_CurrentUser()
{
	OnUserChanged(CurrentUser);
}

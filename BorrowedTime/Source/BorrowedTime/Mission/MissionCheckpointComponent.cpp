#include "MissionCheckpointComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Combat/TimeEchoComponent.h"
#include "Core/BTTypes.h"

UMissionCheckpointComponent::UMissionCheckpointComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UMissionCheckpointComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UMissionCheckpointComponent, CurrentCheckpointIndex);
	DOREPLIFETIME(UMissionCheckpointComponent, CurrentCheckpointTransform);
}

void UMissionCheckpointComponent::ActivateCheckpoint(int32 CheckpointIndex, const FTransform& NewTransform)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || CheckpointIndex <= CurrentCheckpointIndex)
	{
		return;
	}

	CurrentCheckpointIndex = CheckpointIndex;
	CurrentCheckpointTransform = NewTransform;
	OnRep_Checkpoint();
	OnCheckpointReached.Broadcast();
}

void UMissionCheckpointComponent::RecoverPartyAtCheckpoint()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (!PC)
		{
			continue;
		}

		if (ACharacter* Character = Cast<ACharacter>(PC->GetPawn()))
		{
			Character->SetActorTransform(CurrentCheckpointTransform);
			if (UBTTimeEchoComponent* Echo = Character->FindComponentByClass<UBTTimeEchoComponent>())
			{
				Echo->ReviveToAlive();
			}
		}
	}

	OnPartyRecovered.Broadcast();
}

void UMissionCheckpointComponent::OnRep_Checkpoint()
{
}

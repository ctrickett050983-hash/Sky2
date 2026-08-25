#include "TimeEchoComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "Combat/HealthComponent.h"
#include "TimerManager.h"

UBTTimeEchoComponent::UBTTimeEchoComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UBTTimeEchoComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UBTTimeEchoComponent, LifeState);
	DOREPLIFETIME(UBTTimeEchoComponent, DownedLocation);
}

void UBTTimeEchoComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner() && GetOwner()->HasAuthority())
	{
		if (UBTHealthComponent* Health = GetOwner()->FindComponentByClass<UBTHealthComponent>())
		{
			Health->OnDowned.AddDynamic(this, &UBTTimeEchoComponent::EnterTimeEcho);
		}
	}
}

void UBTTimeEchoComponent::EnterTimeEcho()
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || LifeState != EBTLifeState::Alive)
	{
		return;
	}

	LifeState = EBTLifeState::TimeEcho;
	DownedLocation = GetOwner()->GetActorLocation();
	OnRep_LifeState();

	GetWorld()->GetTimerManager().SetTimer(EchoTimeoutHandle, this, &UBTTimeEchoComponent::ForceSpectate, EchoDuration, false);
}

void UBTTimeEchoComponent::ReviveToAlive()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	GetWorld()->GetTimerManager().ClearTimer(EchoTimeoutHandle);

	if (UBTHealthComponent* Health = GetOwner()->FindComponentByClass<UBTHealthComponent>())
	{
		Health->Heal(Health->MaxHealth);
	}

	LifeState = EBTLifeState::Alive;
	OnRep_LifeState();
}

void UBTTimeEchoComponent::ForceSpectate()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	LifeState = EBTLifeState::Spectating;
	OnRep_LifeState();
}

bool UBTTimeEchoComponent::CanMoveTo(const FVector& TargetLocation) const
{
	if (LifeState != EBTLifeState::TimeEcho)
	{
		return true;
	}
	return FVector::DistSquared(TargetLocation, DownedLocation) <= FMath::Square(EchoRoamRadius);
}

void UBTTimeEchoComponent::OnRep_LifeState()
{
	OnLifeStateChanged.Broadcast(LifeState);
}

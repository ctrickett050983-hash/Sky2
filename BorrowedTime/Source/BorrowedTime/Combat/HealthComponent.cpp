#include "HealthComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"

UBTHealthComponent::UBTHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UBTHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UBTHealthComponent, CurrentHealth);
}

void UBTHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void UBTHealthComponent::ApplyDamage(float DamageAmount, AActor* Instigator)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || DamageAmount <= 0.f || IsDead())
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.f, MaxHealth);
	LastDamageInstigator = Instigator;
	OnRep_CurrentHealth();

	if (IsDead())
	{
		Multicast_BroadcastDowned(Instigator);
	}
}

void UBTHealthComponent::Heal(float HealAmount)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || HealAmount <= 0.f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.f, MaxHealth);
	OnRep_CurrentHealth();
}

void UBTHealthComponent::OnRep_CurrentHealth()
{
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, LastDamageInstigator);
}

void UBTHealthComponent::Multicast_BroadcastDowned_Implementation(AActor* Instigator)
{
	LastDamageInstigator = Instigator;
	OnDowned.Broadcast();
}

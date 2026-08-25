#include "CombatComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

UBTCombatComponent::UBTCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UBTCombatComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UBTCombatComponent, bIsBlocking);
	DOREPLIFETIME(UBTCombatComponent, bInvulnerable);
}

void UBTCombatComponent::TryLightAttack()
{
	if (IsBusy() || bIsBlocking)
	{
		return;
	}
	bIsAttacking = true;
	Server_RequestAttack(false);
	GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, this, &UBTCombatComponent::EndAttack, LightAttackDuration, false);
}

void UBTCombatComponent::TryHeavyAttack()
{
	if (IsBusy() || bIsBlocking)
	{
		return;
	}
	bIsAttacking = true;
	Server_RequestAttack(true);
	GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, this, &UBTCombatComponent::EndAttack, HeavyAttackDuration, false);
}

void UBTCombatComponent::TryDodge()
{
	if (IsBusy())
	{
		return;
	}
	bIsDodging = true;
	Server_RequestDodge();
	GetWorld()->GetTimerManager().SetTimer(DodgeTimerHandle, this, &UBTCombatComponent::EndDodge, DodgeDuration, false);
}

void UBTCombatComponent::SetBlocking(bool bWantsBlock)
{
	if (IsBusy())
	{
		return;
	}
	Server_SetBlocking(bWantsBlock);
}

void UBTCombatComponent::Server_RequestAttack_Implementation(bool bHeavy)
{
	// Actual hit-detection sweep + UBTHealthComponent::ApplyDamage call happens via an AnimNotifyState
	// on the attack montage (Server_ExecuteAttackTrace, added in Blueprint) so the hit window matches
	// the animation exactly; this RPC only replicates the *attempt* for anim playback on every client.
	Multicast_PlayAttack(bHeavy);
}

void UBTCombatComponent::Server_RequestDodge_Implementation()
{
	if (ACharacter* OwningCharacter = Cast<ACharacter>(GetOwner()))
	{
		const FVector DodgeDirection = OwningCharacter->GetLastMovementInputVector().IsNearlyZero()
			? -OwningCharacter->GetActorForwardVector()
			: OwningCharacter->GetLastMovementInputVector().GetSafeNormal();
		OwningCharacter->LaunchCharacter(DodgeDirection * DodgeImpulse, true, false);
	}

	bInvulnerable = true;
	OnRep_Invulnerable();
	GetWorld()->GetTimerManager().SetTimer(InvulnerabilityTimerHandle, this, &UBTCombatComponent::Server_EndInvulnerability, DodgeDuration, false);

	Multicast_PlayDodge();
}

void UBTCombatComponent::Server_SetBlocking_Implementation(bool bWantsBlock)
{
	bIsBlocking = bWantsBlock;
	OnRep_IsBlocking();
}

void UBTCombatComponent::Multicast_PlayAttack_Implementation(bool bHeavy)
{
	(bHeavy ? OnHeavyAttack : OnLightAttack).Broadcast();
}

void UBTCombatComponent::Multicast_PlayDodge_Implementation()
{
	OnDodgeStarted.Broadcast();
}

void UBTCombatComponent::OnRep_IsBlocking()
{
}

void UBTCombatComponent::OnRep_Invulnerable()
{
}

void UBTCombatComponent::EndAttack()
{
	bIsAttacking = false;
}

void UBTCombatComponent::EndDodge()
{
	bIsDodging = false;
}

void UBTCombatComponent::Server_EndInvulnerability()
{
	bInvulnerable = false;
	OnRep_Invulnerable();
}

#include "RoleAbilityComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

URoleAbilityComponent::URoleAbilityComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void URoleAbilityComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(URoleAbilityComponent, bOnCooldown);
	DOREPLIFETIME(URoleAbilityComponent, CurrentRole);
}

void URoleAbilityComponent::InitialiseForRole(EBTTimekeeperRole InRole)
{
	CurrentRole = InRole;
	OnRep_Role();

	// Each role gets a distinct cooldown so the abilities feel differentiated even before per-role tuning data lands.
	switch (CurrentRole)
	{
		case EBTTimekeeperRole::Historian: CooldownDuration = 25.f; break;
		case EBTTimekeeperRole::Scout:     CooldownDuration = 15.f; break;
		case EBTTimekeeperRole::Engineer:  CooldownDuration = 30.f; break;
		case EBTTimekeeperRole::Echo:      CooldownDuration = 20.f; break;
		default: break;
	}
}

void URoleAbilityComponent::TryActivateAbility()
{
	if (bOnCooldown)
	{
		return;
	}
	Server_ActivateAbility();
}

void URoleAbilityComponent::Server_ActivateAbility_Implementation()
{
	if (bOnCooldown)
	{
		return;
	}

	bOnCooldown = true;
	OnRep_OnCooldown();
	CooldownStartTime = GetWorld()->GetTimeSeconds();
	GetWorld()->GetTimerManager().SetTimer(CooldownTimerHandle, this, &URoleAbilityComponent::EndCooldown, CooldownDuration, false);

	Multicast_PlayAbilityEffect();
}

void URoleAbilityComponent::Multicast_PlayAbilityEffect_Implementation()
{
	ExecuteAbilityEffect(CurrentRole);
}

void URoleAbilityComponent::EndCooldown()
{
	bOnCooldown = false;
	OnRep_OnCooldown();
}

float URoleAbilityComponent::GetCooldownRemainingFraction() const
{
	if (!bOnCooldown || CooldownDuration <= 0.f)
	{
		return 0.f;
	}
	const float Elapsed = GetWorld()->GetTimeSeconds() - CooldownStartTime;
	return FMath::Clamp(1.f - (Elapsed / CooldownDuration), 0.f, 1.f);
}

void URoleAbilityComponent::OnRep_OnCooldown()
{
	OnAbilityStateChanged.Broadcast();
}

void URoleAbilityComponent::OnRep_Role()
{
	OnAbilityStateChanged.Broadcast();
}

#include "BTChronophageBoss.h"
#include "BTChronophageBossManager.h"
#include "Combat/HealthComponent.h"

ABTChronophageBoss::ABTChronophageBoss()
{
	HealthComponent->MaxHealth = 200.f;	// Local "vulnerability window" health, not the real shared boss HP.
}

void ABTChronophageBoss::BeginPlay()
{
	Super::BeginPlay();

	BossManager = ABTChronophageBossManager::Get(this);
	if (BossManager)
	{
		if (HasAuthority())
		{
			BossManager->RegisterInstance(this);
			HealthComponent->OnDowned.AddDynamic(this, &ABTChronophageBoss::HandleLocalWindowDepleted);
		}
		BossManager->OnBossStateChanged.AddDynamic(this, &ABTChronophageBoss::HandleBossStateChanged);
	}
}

bool ABTChronophageBoss::IsCurrentlyVulnerable() const
{
	return BossManager && BossManager->IsTimelineVulnerable(OwningTimeline);
}

void ABTChronophageBoss::HandleIncomingAttack(float Damage, AActor* Instigator)
{
	if (!HasAuthority())
	{
		return;
	}

	if (!IsCurrentlyVulnerable())
	{
		PlayDeflectedEffect();
		return;
	}

	HealthComponent->ApplyDamage(Damage, Instigator);
}

void ABTChronophageBoss::HandleLocalWindowDepleted()
{
	if (BossManager)
	{
		BossManager->NotifyTimelineDepleted(OwningTimeline);
	}

	// Reset the local window so this timeline is ready again next time the rotation comes back around.
	HealthComponent->CurrentHealth = HealthComponent->MaxHealth;
}

void ABTChronophageBoss::HandleBossStateChanged()
{
	const bool bNowVulnerable = IsCurrentlyVulnerable();
	if (bNowVulnerable && !bWasVulnerableLastTick)
	{
		PlayPhaseOpenedEffect();
	}
	else if (!bNowVulnerable && bWasVulnerableLastTick)
	{
		PlayPhaseClosedEffect();
	}
	bWasVulnerableLastTick = bNowVulnerable;
}

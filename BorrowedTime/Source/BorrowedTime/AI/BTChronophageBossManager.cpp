#include "BTChronophageBossManager.h"
#include "BTChronophageBoss.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"

ABTChronophageBossManager::ABTChronophageBossManager()
{
	bReplicates = true;
	bAlwaysRelevant = true;
	bNetLoadOnClient = true;
}

void ABTChronophageBossManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABTChronophageBossManager, SharedHealth);
	DOREPLIFETIME(ABTChronophageBossManager, VulnerableTimeline);
}

ABTChronophageBossManager* ABTChronophageBossManager::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull) : nullptr;
	if (!World)
	{
		return nullptr;
	}

	for (TActorIterator<ABTChronophageBossManager> It(World); It; ++It)
	{
		return *It;
	}
	return nullptr;
}

void ABTChronophageBossManager::RegisterInstance(ABTChronophageBoss* Instance)
{
	if (Instance)
	{
		Instances.AddUnique(Instance);
	}
}

void ABTChronophageBossManager::NotifyTimelineDepleted(EBTTimelinePeriod DepletedTimeline)
{
	if (!HasAuthority() || DepletedTimeline != VulnerableTimeline || IsDefeated())
	{
		return;
	}

	SharedHealth = FMath::Clamp(SharedHealth - DamagePerPhase, 0.f, MaxSharedHealth);
	AdvanceToNextTimeline();
	OnRep_BossState();
}

void ABTChronophageBossManager::AdvanceToNextTimeline()
{
	// Fixed Past -> Present -> NearFuture -> FarFuture -> Past rotation for the vertical slice;
	// a data-driven phase table (weighted / scripted order) is a natural follow-up once more
	// boss encounters exist.
	const uint8 Next = (static_cast<uint8>(VulnerableTimeline) + 1) % static_cast<uint8>(EBTTimelinePeriod::MAX);
	VulnerableTimeline = static_cast<EBTTimelinePeriod>(Next);
}

void ABTChronophageBossManager::OnRep_BossState()
{
	OnBossStateChanged.Broadcast();
}

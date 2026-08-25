#include "ClockLoopTimerComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

UClockLoopTimerComponent::UClockLoopTimerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UClockLoopTimerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UClockLoopTimerComponent, RemainingSeconds);
	DOREPLIFETIME(UClockLoopTimerComponent, LoopDuration);
	DOREPLIFETIME(UClockLoopTimerComponent, bPaused);
}

void UClockLoopTimerComponent::StartLoop(float DurationSeconds)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	LoopDuration = DurationSeconds;
	RemainingSeconds = DurationSeconds;
	bPaused = false;
	OnRep_RemainingSeconds();

	GetWorld()->GetTimerManager().SetTimer(TickHandle, this, &UClockLoopTimerComponent::TickServer, 1.f, true);
}

void UClockLoopTimerComponent::PauseLoop(bool bPause)
{
	if (GetOwner() && GetOwner()->HasAuthority())
	{
		bPaused = bPause;
	}
}

void UClockLoopTimerComponent::AdjustRemainingTime(float DeltaSeconds)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	RemainingSeconds = FMath::Clamp(RemainingSeconds + DeltaSeconds, 0.f, LoopDuration);
	OnRep_RemainingSeconds();
}

void UClockLoopTimerComponent::TickServer()
{
	if (bPaused || RemainingSeconds <= 0.f)
	{
		return;
	}

	RemainingSeconds = FMath::Max(0.f, RemainingSeconds - 1.f);
	OnRep_RemainingSeconds();

	if (RemainingSeconds <= 0.f)
	{
		GetWorld()->GetTimerManager().ClearTimer(TickHandle);
		OnLoopExpired.Broadcast();
	}
}

void UClockLoopTimerComponent::OnRep_RemainingSeconds()
{
	OnLoopTimeChanged.Broadcast(RemainingSeconds);
}

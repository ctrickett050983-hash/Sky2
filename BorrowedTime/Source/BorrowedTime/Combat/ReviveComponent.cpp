#include "ReviveComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "Combat/TimeEchoComponent.h"
#include "Core/BTTypes.h"
#include "TimerManager.h"

UBTReviveComponent::UBTReviveComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UBTReviveComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UBTReviveComponent, ReviveProgress);
}

void UBTReviveComponent::Server_BeginRevive_Implementation(AActor* Target)
{
	if (!Target)
	{
		return;
	}

	UBTTimeEchoComponent* TargetEcho = Target->FindComponentByClass<UBTTimeEchoComponent>();
	if (!TargetEcho || TargetEcho->LifeState != EBTLifeState::TimeEcho)
	{
		return;
	}

	ReviveTarget = Target;
	ReviveProgress = 0.f;
	OnRep_ReviveProgress();

	GetWorld()->GetTimerManager().SetTimer(ReviveTickHandle, this, &UBTReviveComponent::TickRevive, 0.1f, true);
}

void UBTReviveComponent::TickRevive()
{
	if (!ReviveTarget.IsValid())
	{
		Server_CancelRevive_Implementation();
		return;
	}

	UBTTimeEchoComponent* TargetEcho = ReviveTarget->FindComponentByClass<UBTTimeEchoComponent>();
	if (!TargetEcho || TargetEcho->LifeState != EBTLifeState::TimeEcho)
	{
		// Target already came back (revived elsewhere, or a timeline change auto-resolved it) - stop cleanly.
		Server_CancelRevive_Implementation();
		return;
	}

	ReviveProgress = FMath::Clamp(ReviveProgress + (0.1f / ReviveDuration), 0.f, 1.f);
	OnRep_ReviveProgress();

	if (ReviveProgress >= 1.f)
	{
		TargetEcho->ReviveToAlive();
		Server_CancelRevive_Implementation();
	}
}

void UBTReviveComponent::Server_CancelRevive_Implementation()
{
	GetWorld()->GetTimerManager().ClearTimer(ReviveTickHandle);
	ReviveTarget = nullptr;
	ReviveProgress = 0.f;
	OnRep_ReviveProgress();
}

void UBTReviveComponent::OnRep_ReviveProgress()
{
	OnReviveProgress.Broadcast(ReviveProgress);
}

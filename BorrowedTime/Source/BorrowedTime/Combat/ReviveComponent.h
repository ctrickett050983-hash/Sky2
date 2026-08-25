#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ReviveComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBTOnReviveProgress, float, Fraction);

/**
 * Attached to every playable Timekeeper (and AI companion). Lets a living player hold Interact near
 * a Time Echo teammate to bring them back via UBTTimeEchoComponent::ReviveToAlive. Progress is
 * server-timed and replicated so all four players see the same revive bar.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UBTReviveComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBTReviveComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Revive", Server, Reliable)
	void Server_BeginRevive(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Revive", Server, Reliable)
	void Server_CancelRevive();

	UPROPERTY(ReplicatedUsing = OnRep_ReviveProgress, BlueprintReadOnly, Category = "BorrowedTime|Revive")
	float ReviveProgress = 0.f;

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Revive")
	float ReviveDuration = 4.f;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Revive")
	FBTOnReviveProgress OnReviveProgress;

protected:
	UFUNCTION()
	void OnRep_ReviveProgress();

	void TickRevive();

	UPROPERTY()
	TObjectPtr<AActor> ReviveTarget;

	FTimerHandle ReviveTickHandle;
};

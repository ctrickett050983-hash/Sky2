#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FBTOnHealthChanged, float, NewHealth, float, MaxHealth, AActor*, DamageInstigator);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnDowned);

/**
 * Replicated health/damage for any damageable actor (Timekeepers, AI companions, enemies, the
 * Chronophage, destructible mission objects). Server-authoritative: only the server applies damage
 * and decides death; clients only ever read the replicated values.
 *
 * On reaching zero, player-owned actors are expected to enter the Time Echo state (see
 * UBTTimeEchoComponent) rather than dying outright - OnDowned is broadcast instead of destroying
 * the actor, and it's up to the owning pawn/AI controller to react appropriately.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UBTHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBTHealthComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Health")
	void ApplyDamage(float DamageAmount, AActor* Instigator);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Health")
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Health")
	bool IsDead() const { return CurrentHealth <= 0.f; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Health")
	float GetHealthFraction() const { return MaxHealth > 0.f ? CurrentHealth / MaxHealth : 0.f; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "BorrowedTime|Health")
	float MaxHealth = 100.f;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentHealth, BlueprintReadOnly, Category = "BorrowedTime|Health")
	float CurrentHealth = 100.f;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Health")
	FBTOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Health")
	FBTOnDowned OnDowned;

protected:
	UFUNCTION()
	void OnRep_CurrentHealth();

	/** Cached instigator for the killing blow, valid on server + briefly on clients via the multicast below. */
	UPROPERTY(Transient)
	TObjectPtr<AActor> LastDamageInstigator;

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_BroadcastDowned(AActor* Instigator);
};

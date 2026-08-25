#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnCombatAction);

/**
 * Responsive third-person melee/ranged combat: light attack, heavy attack, dodge (i-frames) and
 * block. Server-authoritative hit detection (a capsule/box sweep from the weapon socket, done in
 * Blueprint via AnimNotify -> Server_ExecuteAttackTrace, kept out of C++ here since exact timing is
 * anim-driven) with client-predicted animation for responsiveness. Multicasts drive local anim
 * playback on every machine so combat reads instantly even though damage itself is server-decided.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UBTCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBTCombatComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Combat")
	void TryLightAttack();

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Combat")
	void TryHeavyAttack();

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Combat")
	void TryDodge();

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Combat")
	void SetBlocking(bool bWantsBlock);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Combat")
	bool IsBusy() const { return bIsAttacking || bIsDodging; }

	UPROPERTY(ReplicatedUsing = OnRep_IsBlocking, BlueprintReadOnly, Category = "BorrowedTime|Combat")
	bool bIsBlocking = false;

	UPROPERTY(BlueprintReadOnly, Category = "BorrowedTime|Combat")
	bool bIsAttacking = false;

	UPROPERTY(BlueprintReadOnly, Category = "BorrowedTime|Combat")
	bool bIsDodging = false;

	/** True for the duration of a dodge - Blueprint/anim layer grants damage immunity while this is set. */
	UPROPERTY(ReplicatedUsing = OnRep_Invulnerable, BlueprintReadOnly, Category = "BorrowedTime|Combat")
	bool bInvulnerable = false;

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Combat")
	float LightAttackDuration = 0.5f;

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Combat")
	float HeavyAttackDuration = 0.9f;

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Combat")
	float DodgeDuration = 0.4f;

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Combat")
	float DodgeImpulse = 800.f;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Combat")
	FBTOnCombatAction OnLightAttack;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Combat")
	FBTOnCombatAction OnHeavyAttack;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Combat")
	FBTOnCombatAction OnDodgeStarted;

protected:
	UFUNCTION(Server, Reliable)
	void Server_RequestAttack(bool bHeavy);

	UFUNCTION(Server, Reliable)
	void Server_RequestDodge();

	UFUNCTION(Server, Reliable)
	void Server_SetBlocking(bool bWantsBlock);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayAttack(bool bHeavy);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayDodge();

	UFUNCTION()
	void OnRep_IsBlocking();

	UFUNCTION()
	void OnRep_Invulnerable();

	void EndAttack();
	void EndDodge();

	/** Server-only: clears the replicated bInvulnerable flag. Run on its own timer since EndDodge
	 * (which clears the local-only bIsDodging prediction flag) fires on whichever machine called
	 * TryDodge, not necessarily the server. */
	void Server_EndInvulnerability();

	FTimerHandle AttackTimerHandle;
	FTimerHandle DodgeTimerHandle;
	FTimerHandle InvulnerabilityTimerHandle;
};

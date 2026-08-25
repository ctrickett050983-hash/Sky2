#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Core/BTTypes.h"
#include "RoleAbilityComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnAbilityStateChanged);

/**
 * Drives the single starting ability each Timekeeper role has. One component type handles all four
 * roles rather than four subclasses, since the roles share identical cooldown/activation plumbing
 * and only differ in what happens on activation - keeps the replication and input code in one place
 * while still letting each role's effect be authored/tuned independently (see the switch in
 * Server_ActivateAbility_Implementation, or override ExecuteAbility in a Blueprint child for VFX-heavy roles).
 *
 * - Historian (Ability.Historian.Restore): temporarily restores a targeted broken object to working order.
 * - Scout (Ability.Scout.Scan): pulses a scan that highlights clues/routes/enemy weak points for the team.
 * - Engineer (Ability.Engineer.Deploy): spawns a repair drone / automated defensive turret.
 * - Echo (Ability.Echo.Phase): phases the caster through unstable barriers and briefly reveals future threats.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API URoleAbilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URoleAbilityComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** Called from ABTCharacterBase::OnRep_Role / PossessedBy once the owner's role is known. */
	void InitialiseForRole(EBTTimekeeperRole InRole);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Ability")
	void TryActivateAbility();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "BorrowedTime|Ability")
	float GetCooldownRemainingFraction() const;

	UPROPERTY(ReplicatedUsing = OnRep_OnCooldown, BlueprintReadOnly, Category = "BorrowedTime|Ability")
	bool bOnCooldown = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BorrowedTime|Ability")
	float CooldownDuration = 20.f;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Ability")
	FBTOnAbilityStateChanged OnAbilityStateChanged;

	/** Blueprint hook for role-specific effect: spawn the drone, run the scan pulse, restore the target, phase the caster. */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|Ability")
	void ExecuteAbilityEffect(EBTTimekeeperRole ForRole);

protected:
	UFUNCTION(Server, Reliable)
	void Server_ActivateAbility();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayAbilityEffect();

	UFUNCTION()
	void OnRep_OnCooldown();

	UPROPERTY(ReplicatedUsing = OnRep_Role)
	EBTTimekeeperRole CurrentRole = EBTTimekeeperRole::Historian;

	UFUNCTION()
	void OnRep_Role();

	FTimerHandle CooldownTimerHandle;
	float CooldownStartTime = 0.f;

	UFUNCTION()
	void EndCooldown();
};

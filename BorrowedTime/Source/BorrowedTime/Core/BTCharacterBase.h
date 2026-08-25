#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BTTypes.h"
#include "BTInteractable.h"
#include "BTCharacterBase.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UBTHealthComponent;
class UBTCombatComponent;
class UBTTimeEchoComponent;
class UBTReviveComponent;
class URoleAbilityComponent;
class UInputAction;
struct FInputActionValue;

/**
 * Shared base for every playable Timekeeper (Historian/Scout/Engineer/Echo) and their AI-companion
 * counterparts. Owns third-person camera, movement, interaction trace and the component set that
 * implements health/combat/role-ability/time-echo behaviour, all replicated for up to 4 players.
 */
UCLASS()
class BORROWEDTIME_API ABTCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	ABTCharacterBase();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Components")
	TObjectPtr<UBTHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Components")
	TObjectPtr<UBTCombatComponent> CombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Components")
	TObjectPtr<UBTTimeEchoComponent> TimeEchoComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Components")
	TObjectPtr<UBTReviveComponent> ReviveComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Components")
	TObjectPtr<URoleAbilityComponent> RoleAbilityComponent;

	/** Which role this pawn is currently playing. Set from ABTPlayerState on possession; drives ability/visuals. */
	UPROPERTY(ReplicatedUsing = OnRep_Role, BlueprintReadOnly, Category = "BorrowedTime|Role")
	EBTTimekeeperRole Role = EBTTimekeeperRole::Historian;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Interaction")
	void TryInteract();

	UFUNCTION(Server, Reliable, Category = "BorrowedTime|Interaction")
	void Server_Interact(AActor* Target);

	/** Currently focused interactable, updated every tick from a forward trace. Drives the HUD interaction prompt. */
	UPROPERTY(BlueprintReadOnly, Category = "BorrowedTime|Interaction")
	TScriptInterface<class IBTInteractable> FocusedInteractable;

protected:
	virtual void Tick(float DeltaSeconds) override;

	void Input_Move(const FInputActionValue& Value);
	void Input_Look(const FInputActionValue& Value);
	void Input_Jump(const FInputActionValue& Value);
	void Input_Interact(const FInputActionValue& Value);
	void Input_LightAttack(const FInputActionValue& Value);
	void Input_HeavyAttack(const FInputActionValue& Value);
	void Input_Dodge(const FInputActionValue& Value);
	void Input_Block(const FInputActionValue& Value);
	void Input_Ability(const FInputActionValue& Value);
	void Input_Ping(const FInputActionValue& Value);
	void Input_RadialMenu(const FInputActionValue& Value);

	UFUNCTION()
	void OnRep_Role();

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<class UBTInputConfig> InputConfig;

	/** Interaction trace distance in cm. */
	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|Interaction")
	float InteractTraceDistance = 250.f;
};

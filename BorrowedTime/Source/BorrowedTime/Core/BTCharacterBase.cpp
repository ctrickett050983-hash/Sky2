#include "BTCharacterBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "Net/UnrealNetwork.h"
#include "BTInputConfig.h"
#include "BTPlayerState.h"
#include "Combat/HealthComponent.h"
#include "Combat/CombatComponent.h"
#include "Combat/TimeEchoComponent.h"
#include "Combat/ReviveComponent.h"
#include "Roles/RoleAbilityComponent.h"

ABTCharacterBase::ABTCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement(true);

	// Third-person: rotate the character towards movement, camera stays behind on a spring arm.
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = 600.f;
	GetCharacterMovement()->AirControl = 0.35f;
	bUseControllerRotationYaw = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0.f, 60.f, 60.f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	HealthComponent = CreateDefaultSubobject<UBTHealthComponent>(TEXT("HealthComponent"));
	CombatComponent = CreateDefaultSubobject<UBTCombatComponent>(TEXT("CombatComponent"));
	TimeEchoComponent = CreateDefaultSubobject<UBTTimeEchoComponent>(TEXT("TimeEchoComponent"));
	ReviveComponent = CreateDefaultSubobject<UBTReviveComponent>(TEXT("ReviveComponent"));
	RoleAbilityComponent = CreateDefaultSubobject<URoleAbilityComponent>(TEXT("RoleAbilityComponent"));
}

void ABTCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABTCharacterBase, Role);
}

void ABTCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (const ABTPlayerState* BTPS = GetPlayerState<ABTPlayerState>())
	{
		Role = BTPS->SelectedRole;
		OnRep_Role();
	}
}

void ABTCharacterBase::OnRep_Role()
{
	if (RoleAbilityComponent)
	{
		RoleAbilityComponent->InitialiseForRole(Role);
	}
}

void ABTCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (InputConfig)
		{
			EIC->BindAction(InputConfig->MoveAction, ETriggerEvent::Triggered, this, &ABTCharacterBase::Input_Move);
			EIC->BindAction(InputConfig->LookAction, ETriggerEvent::Triggered, this, &ABTCharacterBase::Input_Look);
			EIC->BindAction(InputConfig->JumpAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_Jump);
			EIC->BindAction(InputConfig->InteractAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_Interact);
			EIC->BindAction(InputConfig->LightAttackAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_LightAttack);
			EIC->BindAction(InputConfig->HeavyAttackAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_HeavyAttack);
			EIC->BindAction(InputConfig->DodgeAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_Dodge);
			EIC->BindAction(InputConfig->BlockAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_Block);
			EIC->BindAction(InputConfig->BlockAction, ETriggerEvent::Completed, this, &ABTCharacterBase::Input_Block);
			EIC->BindAction(InputConfig->AbilityAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_Ability);
			EIC->BindAction(InputConfig->PingAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_Ping);
			EIC->BindAction(InputConfig->RadialMenuAction, ETriggerEvent::Started, this, &ABTCharacterBase::Input_RadialMenu);
		}
	}
}

void ABTCharacterBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!IsLocallyControlled())
	{
		return;
	}

	FVector Start, Forward;
	if (FollowCamera)
	{
		Start = FollowCamera->GetComponentLocation();
		Forward = FollowCamera->GetForwardVector();
	}
	else
	{
		Start = GetActorLocation();
		Forward = GetActorForwardVector();
	}

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, Start + Forward * InteractTraceDistance, ECC_Visibility, Params);

	FocusedInteractable = (bHit && Hit.GetActor() && Hit.GetActor()->Implements<UBTInteractable>())
		? TScriptInterface<IBTInteractable>(Hit.GetActor())
		: nullptr;
}

void ABTCharacterBase::Input_Move(const FInputActionValue& Value)
{
	const FVector2D MoveVector = Value.Get<FVector2D>();
	if (Controller)
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), MoveVector.Y);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), MoveVector.X);
	}
}

void ABTCharacterBase::Input_Look(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookVector.X);
	AddControllerPitchInput(LookVector.Y);
}

void ABTCharacterBase::Input_Jump(const FInputActionValue& Value)
{
	Jump();
}

void ABTCharacterBase::Input_Interact(const FInputActionValue& Value)
{
	TryInteract();
}

void ABTCharacterBase::TryInteract()
{
	if (FocusedInteractable.GetObject() && IBTInteractable::Execute_CanInteract(FocusedInteractable.GetObject(), this))
	{
		Server_Interact(FocusedInteractable.GetObject() ? Cast<AActor>(FocusedInteractable.GetObject()) : nullptr);
	}
}

void ABTCharacterBase::Server_Interact_Implementation(AActor* Target)
{
	if (Target && Target->Implements<UBTInteractable>() && IBTInteractable::Execute_CanInteract(Target, this))
	{
		IBTInteractable::Execute_OnInteract(Target, this);
	}
}

void ABTCharacterBase::Input_LightAttack(const FInputActionValue& Value)
{
	if (CombatComponent) CombatComponent->TryLightAttack();
}

void ABTCharacterBase::Input_HeavyAttack(const FInputActionValue& Value)
{
	if (CombatComponent) CombatComponent->TryHeavyAttack();
}

void ABTCharacterBase::Input_Dodge(const FInputActionValue& Value)
{
	if (CombatComponent) CombatComponent->TryDodge();
}

void ABTCharacterBase::Input_Block(const FInputActionValue& Value)
{
	if (CombatComponent) CombatComponent->SetBlocking(Value.Get<bool>());
}

void ABTCharacterBase::Input_Ability(const FInputActionValue& Value)
{
	if (RoleAbilityComponent) RoleAbilityComponent->TryActivateAbility();
}

void ABTCharacterBase::Input_Ping(const FInputActionValue& Value)
{
	// Resolved to a world hit location and forwarded to ABTPlayerController::Server_SendPing;
	// left as a BlueprintImplementableEvent hook point for crosshair-trace + radial ping-type UI.
}

void ABTCharacterBase::Input_RadialMenu(const FInputActionValue& Value)
{
	// Opens the AI-companion radial command menu widget (BTHUDWidget); actual command dispatch
	// happens via ABTPlayerController::Server_IssueCompanionCommand once the player picks one.
}

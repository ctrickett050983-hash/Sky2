#include "BTPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "BTInputConfig.h"
#include "AI/BTAICompanionController.h"
#include "EngineUtils.h"
#include "BorrowedTime.h"

void ABTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				// Priority 0: gameplay actions. Menus push their own higher-priority contexts on top.
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void ABTPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	// Actual action bindings (Move/Look/Interact/LightAttack/HeavyAttack/Dodge/Block/Ability/Ping/RadialMenu)
	// are bound in the possessed BTCharacterBase via InputConfig, keeping controller-vs-pawn input concerns
	// separated. See Core/BTCharacterBase.cpp::SetupPlayerInputComponent.
}

void ABTPlayerController::Server_IssueCompanionCommand_Implementation(EBTCompanionCommand Command, ABTAICompanionController* Target, FVector_NetQuantize Location)
{
	if (Target)
	{
		Target->ReceivePlayerCommand(Command, Location, PlayerState);
		return;
	}

	// Broadcast to every AI companion controller in the world when no specific target was clicked.
	for (TActorIterator<ABTAICompanionController> It(GetWorld()); It; ++It)
	{
		It->ReceivePlayerCommand(Command, Location, PlayerState);
	}
}

void ABTPlayerController::Server_SendPing_Implementation(FVector_NetQuantize WorldLocation, FGameplayTag PingTag)
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ABTPlayerController* BTPC = Cast<ABTPlayerController>(It->Get()))
		{
			BTPC->Client_ReceivePing(PlayerState, WorldLocation, PingTag);
		}
	}
}

void ABTPlayerController::Client_ReceivePing_Implementation(APlayerState* FromPlayer, FVector_NetQuantize WorldLocation, FGameplayTag PingTag)
{
	// HUD widget listens for this via a BlueprintImplementableEvent on BTHUDWidget to spawn a world-space marker.
	UE_LOG(LogBorrowedTime, Verbose, TEXT("Ping received from %s"), FromPlayer ? *FromPlayer->GetPlayerName() : TEXT("Unknown"));
}

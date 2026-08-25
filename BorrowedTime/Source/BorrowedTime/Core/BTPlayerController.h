#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "BTTypes.h"
#include "BTPlayerController.generated.h"

class UInputMappingContext;
class UBTInputConfig;

/** Simple commands issuable to AI companions via the radial menu (see UI/BTHUDWidget for the widget side). */
UENUM(BlueprintType)
enum class EBTCompanionCommand : uint8
{
	FollowMe,
	HoldPosition,
	FocusMyTarget,
	UseAbilityHere,
	Regroup
};

/**
 * Player controller for both gamepad and keyboard/mouse. Wires up Enhanced Input, exposes the
 * radial command menu for AI companions, and relays world-space pings to teammates.
 */
UCLASS()
class BORROWEDTIME_API ABTPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/** Sent to a specific AI companion (or all, if Target is nullptr) via the radial menu. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Companions", Server, Reliable)
	void Server_IssueCompanionCommand(EBTCompanionCommand Command, class ABTAICompanionController* Target, FVector_NetQuantize Location);

	/** World-space ping (ally, enemy, item, hazard). Cheap and frequent - unreliable is fine. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Ping", Server, Unreliable)
	void Server_SendPing(FVector_NetQuantize WorldLocation, FGameplayTag PingTag);

	UFUNCTION(Client, Reliable)
	void Client_ReceivePing(APlayerState* FromPlayer, FVector_NetQuantize WorldLocation, FGameplayTag PingTag);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UBTInputConfig> InputConfig;
};

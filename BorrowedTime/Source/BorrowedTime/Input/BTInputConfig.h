#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BTInputConfig.generated.h"

class UInputAction;
class UInputMappingContext;

/**
 * Data asset holding every Enhanced Input action Borrowed Time binds. One instance is assigned per
 * Blueprint character/controller in the editor; designers can retarget actions or add gamepad/KBM
 * alternates purely through Input Mapping Contexts without touching C++.
 */
UCLASS(BlueprintType)
class BORROWEDTIME_API UBTInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UInputAction> LightAttackAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UInputAction> HeavyAttackAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UInputAction> DodgeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UInputAction> BlockAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UInputAction> AbilityAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Social")
	TObjectPtr<UInputAction> PingAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Social")
	TObjectPtr<UInputAction> RadialMenuAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UInputAction> PauseAction;
};

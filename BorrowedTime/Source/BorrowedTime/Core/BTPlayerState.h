#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "BTTypes.h"
#include "BTPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnRoleChanged);

/**
 * Per-player replicated state that must survive Workshop<->Mission travel and reconnects
 * (PlayerState persists across seamless/level travel for the same NetConnection).
 * Progression itself lives in USaveGame (BTSaveGameSubsystem); this class holds the
 * *live* session view of it plus in-mission role/ready-check state.
 */
UCLASS()
class BORROWEDTIME_API ABTPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	ABTPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Role", Server, Reliable)
	void Server_SetRole(EBTTimekeeperRole NewRole);

	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Mission", Server, Reliable)
	void Server_SetReady(bool bInReady);

	UPROPERTY(ReplicatedUsing = OnRep_Role, BlueprintReadOnly, Category = "BorrowedTime|Role")
	EBTTimekeeperRole SelectedRole = EBTTimekeeperRole::Historian;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	bool bReadyForMission = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Progression")
	int32 TimeFragments = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "BorrowedTime|Combat")
	EBTLifeState LifeState = EBTLifeState::Alive;

	UFUNCTION()
	void OnRep_Role();

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Role")
	FBTOnRoleChanged OnRoleChanged;
};

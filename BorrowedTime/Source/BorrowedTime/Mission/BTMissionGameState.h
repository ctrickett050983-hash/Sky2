#pragma once

#include "CoreMinimal.h"
#include "Core/BTGameStateBase.h"
#include "BTMissionGameState.generated.h"

class UClockLoopTimerComponent;
class UObjectiveComponent;
class UMissionCheckpointComponent;

/** GameState used while a mission is active; bundles the loop timer, objectives and checkpoint tracking that every client needs. */
UCLASS()
class BORROWEDTIME_API ABTMissionGameState : public ABTGameStateBase
{
	GENERATED_BODY()

public:
	ABTMissionGameState();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	TObjectPtr<UClockLoopTimerComponent> ClockLoopTimer;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	TObjectPtr<UObjectiveComponent> ObjectiveTracker;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Mission")
	TObjectPtr<UMissionCheckpointComponent> CheckpointTracker;
};

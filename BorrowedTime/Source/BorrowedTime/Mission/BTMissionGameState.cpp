#include "BTMissionGameState.h"
#include "ClockLoopTimerComponent.h"
#include "ObjectiveComponent.h"
#include "MissionCheckpointComponent.h"

ABTMissionGameState::ABTMissionGameState()
{
	ClockLoopTimer = CreateDefaultSubobject<UClockLoopTimerComponent>(TEXT("ClockLoopTimer"));
	ObjectiveTracker = CreateDefaultSubobject<UObjectiveComponent>(TEXT("ObjectiveTracker"));
	CheckpointTracker = CreateDefaultSubobject<UMissionCheckpointComponent>(TEXT("CheckpointTracker"));
}

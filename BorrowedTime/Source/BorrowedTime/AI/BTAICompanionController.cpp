#include "BTAICompanionController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "Core/BTCharacterBase.h"
#include "Core/BTPlayerController.h"

const FName ABTAICompanionController::BBKey_Role(TEXT("Role"));
const FName ABTAICompanionController::BBKey_CommandType(TEXT("CommandType"));
const FName ABTAICompanionController::BBKey_CommandLocation(TEXT("CommandLocation"));
const FName ABTAICompanionController::BBKey_HoldPosition(TEXT("HoldPosition"));
const FName ABTAICompanionController::BBKey_FollowTarget(TEXT("FollowTarget"));
const FName ABTAICompanionController::BBKey_ObjectiveLocation(TEXT("ObjectiveLocation"));
const FName ABTAICompanionController::BBKey_RevivalTarget(TEXT("RevivalTarget"));

ABTAICompanionController::ABTAICompanionController()
{
	bWantsPlayerState = true; // Companions still need an ABTPlayerState for role/progression bookkeeping.
}

void ABTAICompanionController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!HasAuthority())
	{
		return;
	}

	if (CompanionBehaviorTree)
	{
		RunBehaviorTree(CompanionBehaviorTree);
	}

	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		if (const ABTCharacterBase* Character = Cast<ABTCharacterBase>(InPawn))
		{
			BB->SetValueAsEnum(BBKey_Role, static_cast<uint8>(Character->Role));
		}
		BB->SetValueAsBool(BBKey_HoldPosition, false);
	}
}

void ABTAICompanionController::ReceivePlayerCommand(EBTCompanionCommand Command, FVector_NetQuantize Location, APlayerState* Commander)
{
	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB)
	{
		return;
	}

	BB->SetValueAsEnum(BBKey_CommandType, static_cast<uint8>(Command));
	BB->SetValueAsVector(BBKey_CommandLocation, Location);

	// HoldPosition is the one command the BT root selector checks before anything else (see the
	// companion BT asset's root decorator), so commanded waits pre-empt combat/objective behaviour
	// immediately rather than waiting for the current BT branch to finish.
	if (Command == EBTCompanionCommand::HoldPosition)
	{
		BB->SetValueAsBool(BBKey_HoldPosition, true);
	}
	else if (Command == EBTCompanionCommand::FollowMe)
	{
		BB->SetValueAsBool(BBKey_HoldPosition, false);
	}
}

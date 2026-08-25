#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Core/BTTypes.h"
#include "BTAICompanionController.generated.h"

class UBehaviorTree;
class UBlackboardComponent;
enum class EBTCompanionCommand : uint8;

/**
 * Controls an AI companion filling an empty Timekeeper role (1-3 human players). Runs a
 * per-role Behavior Tree that:
 *   - Follows the human players' current objective (reads the active ObjectiveComponent target).
 *   - Performs its role's own interactions (Historian repairs, Scout scans, Engineer builds/repairs,
 *     Echo phases/retrieves) on objects flagged for that role.
 *   - Fights enemies, uses its role ability on cooldown, revives downed teammates it can reach.
 *   - Carries and sends objects through Time Portals when a puzzle step calls for its role.
 *   - Responds to player pings (investigate/defend) and radial-menu commands (see ReceivePlayerCommand).
 *
 * Deliberately does NOT decide to start missions, mark itself ready, or advance the time-loop -
 * those are player-only actions; companions only ever *follow* objective state, never set it.
 */
UCLASS()
class BORROWEDTIME_API ABTAICompanionController : public AAIController
{
	GENERATED_BODY()

public:
	ABTAICompanionController();

	virtual void OnPossess(APawn* InPawn) override;

	/** Entry point for ABTPlayerController::Server_IssueCompanionCommand - writes intent to the Blackboard. */
	void ReceivePlayerCommand(EBTCompanionCommand Command, FVector_NetQuantize Location, APlayerState* Commander);

	UPROPERTY(EditDefaultsOnly, Category = "BorrowedTime|AI")
	TObjectPtr<UBehaviorTree> CompanionBehaviorTree;

	// Blackboard key names shared with the Behavior Tree asset (bound in the editor by name).
	static const FName BBKey_Role;
	static const FName BBKey_CommandType;
	static const FName BBKey_CommandLocation;
	static const FName BBKey_HoldPosition;
	static const FName BBKey_FollowTarget;
	static const FName BBKey_ObjectiveLocation;
	static const FName BBKey_RevivalTarget;
};

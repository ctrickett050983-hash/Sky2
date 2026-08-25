#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "Core/BTTypes.h"
#include "BTHUDWidget.generated.h"

/**
 * C++ base for the main clockwork-themed gameplay HUD. Every actual visual (icons, brass-and-glass
 * frame art, animation) lives in the Blueprint child (WBP_MainHUD) so artists can iterate freely;
 * this class only owns *binding* - pulling replicated gameplay state (health, ability cooldown,
 * timeline, objective, loop countdown, portal energy, carried items) into typed
 * BlueprintImplementableEvents so designers never have to reach into gameplay components directly
 * from UMG graphs.
 *
 * Timeline colour-coding always pairs UBTTypesLibrary::GetTimelineColor with
 * GetTimelineSymbolName (see Core/BTTypes.h) so no HUD element relies on colour alone.
 */
UCLASS(Abstract, Blueprintable)
class BORROWEDTIME_API UBTHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Called once per replicated health change on the possessed pawn. */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateHealth(float CurrentHealth, float MaxHealth);

	/** Fraction 0-1 remaining on the role ability's cooldown (0 = ready). */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateAbilityCooldown(float CooldownFraction);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateCurrentTimeline(EBTTimelinePeriod Timeline, FLinearColor AccentColor, FName SymbolName);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateObjective(const FText& ObjectiveDescription, bool bOptional);

	/** Seconds remaining on the time-loop clock; Blueprint formats mm:ss and drives the intensifying countdown music/VFX threshold. */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateLoopCountdown(float RemainingSeconds, float RemainingFraction);

	/** One row per party member: role, timeline, life state, health fraction. */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateTeamStatusRow(int32 PlayerIndex, EBTTimekeeperRole Role, EBTLifeState LifeState, float HealthFraction, bool bIsAICompanion);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateVoiceIndicator(int32 PlayerIndex, bool bIsSpeaking, bool bIsMuted);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void ShowWorldPing(FVector WorldLocation, FGameplayTag PingTag, const FText& FromPlayerName);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdateCarriedQuestItems(const TArray<FText>& ItemNames);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void UpdatePortalEnergy(float CurrentEnergy, float MaxEnergy);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void ShowInteractionPrompt(const FText& PromptText, bool bVisible);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void ShowReviveProgress(float Fraction, bool bVisible);

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void OpenPauseMenu();

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void OpenSettingsMenu();

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void OpenCompanionRadialMenu();

	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void OpenWorkshopCraftingMenu(class AWorkshopStationBase* Station);

	/**
	 * Mission results screen. Shown after HandleMissionComplete; stays up until the player
	 * dismisses it (no auto-continue), matching "no forced countdown" even at mission end.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void ShowMissionResults(bool bSuccess, int32 TimeFragmentsAwarded, const TArray<FText>& CompletedObjectiveNames);

	/** Subtitle line for the most recent voiced/barked line, per the basic subtitle support requirement. */
	UFUNCTION(BlueprintImplementableEvent, Category = "BorrowedTime|HUD")
	void ShowSubtitle(const FText& SpeakerName, const FText& Line);
};

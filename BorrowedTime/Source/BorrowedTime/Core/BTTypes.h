#pragma once

#include "CoreMinimal.h"
#include "BTTypes.generated.h"

/**
 * The four eras Timekeepers operate in. Every timeline-aware actor, UI element and
 * TimelineSubsystem record is keyed by this enum. Ordered chronologically so that
 * (uint8)Period comparisons are meaningful (e.g. "has this already happened").
 */
UENUM(BlueprintType)
enum class EBTTimelinePeriod : uint8
{
	Past		UMETA(DisplayName = "Past"),
	Present		UMETA(DisplayName = "Present"),
	NearFuture	UMETA(DisplayName = "Near Future"),
	FarFuture	UMETA(DisplayName = "Far Future"),

	MAX			UMETA(Hidden)
};

/** The four playable Timekeeper roles. One role is always mapped 1:1 to one EBTTimelinePeriod. */
UENUM(BlueprintType)
enum class EBTTimekeeperRole : uint8
{
	Historian	UMETA(DisplayName = "Historian"),	// Past
	Scout		UMETA(DisplayName = "Scout"),		// Present
	Engineer	UMETA(DisplayName = "Engineer"),	// Near Future
	Echo		UMETA(DisplayName = "Echo"),		// Far Future

	MAX			UMETA(Hidden)
};

/** Life-cycle state of a Timekeeper during a mission. Drives HUD, revive rules and AI companion behaviour. */
UENUM(BlueprintType)
enum class EBTLifeState : uint8
{
	Alive		UMETA(DisplayName = "Alive"),
	Downed		UMETA(DisplayName = "Downed - awaiting revive window"),
	TimeEcho	UMETA(DisplayName = "Time Echo - limited ghost state"),
	Spectating	UMETA(DisplayName = "Spectating")
};

/** Categories of objects that may be sent through a limited-use Time Portal. */
UENUM(BlueprintType)
enum class EBTPortalPayloadType : uint8
{
	Key				UMETA(DisplayName = "Key"),
	Gear			UMETA(DisplayName = "Gear"),
	Weapon			UMETA(DisplayName = "Weapon"),
	PowerCell		UMETA(DisplayName = "Power Cell"),
	Evidence		UMETA(DisplayName = "Evidence"),
	CraftingMaterial UMETA(DisplayName = "Crafting Material"),
	QuestDevice		UMETA(DisplayName = "Quest Device")
};

/** Utility helpers shared across the whole project. */
UCLASS()
class BORROWEDTIME_API UBTTypesLibrary : public UObject
{
	GENERATED_BODY()

public:
	/** The role that natively operates in a given timeline (Historian<->Past, etc). */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Timeline")
	static EBTTimekeeperRole GetRoleForTimeline(EBTTimelinePeriod Period)
	{
		return static_cast<EBTTimekeeperRole>(static_cast<uint8>(Period));
	}

	/** The timeline a given role natively operates in (Past<->Historian, etc). */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Timeline")
	static EBTTimelinePeriod GetTimelineForRole(EBTTimekeeperRole Role)
	{
		return static_cast<EBTTimelinePeriod>(static_cast<uint8>(Role));
	}

	/** Colour-blind-safe accent colour for a timeline. Do not rely on colour alone in UI - pair with GetTimelineSymbolName. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|UI")
	static FLinearColor GetTimelineColor(EBTTimelinePeriod Period)
	{
		switch (Period)
		{
			case EBTTimelinePeriod::Past:		return FLinearColor(0.83f, 0.68f, 0.21f); // Gold
			case EBTTimelinePeriod::Present:	return FLinearColor(0.16f, 0.45f, 0.85f); // Blue
			case EBTTimelinePeriod::NearFuture:return FLinearColor(0.88f, 0.45f, 0.10f); // Orange
			case EBTTimelinePeriod::FarFuture:	return FLinearColor(0.55f, 0.20f, 0.75f); // Purple
			default: return FLinearColor::White;
		}
	}

	/** Non-colour glyph identifier for accessibility. Bound to a font icon / texture in the HUD widget blueprint. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|UI")
	static FName GetTimelineSymbolName(EBTTimelinePeriod Period)
	{
		switch (Period)
		{
			case EBTTimelinePeriod::Past:		return TEXT("Symbol.Hourglass");
			case EBTTimelinePeriod::Present:	return TEXT("Symbol.Gear");
			case EBTTimelinePeriod::NearFuture:return TEXT("Symbol.Cog Warning");
			case EBTTimelinePeriod::FarFuture:	return TEXT("Symbol.Fractured Spiral");
			default: return NAME_None;
		}
	}
};

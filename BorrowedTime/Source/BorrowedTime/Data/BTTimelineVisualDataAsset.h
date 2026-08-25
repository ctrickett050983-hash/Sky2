#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/Texture2D.h"
#include "Sound/SoundBase.h"
#include "NiagaraSystem.h"
#include "Core/BTTypes.h"
#include "BTTimelineVisualDataAsset.generated.h"

/** Per-timeline UI/VFX presentation, keyed to keep colour + non-colour symbol + name together for accessibility. */
USTRUCT(BlueprintType)
struct FBTTimelineVisualEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Timeline")
	FLinearColor AccentColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Timeline")
	UTexture2D* SymbolIcon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Timeline")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Timeline")
	UNiagaraSystem* TransitionVFX = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Timeline")
	USoundBase* AmbientSoundscape = nullptr;
};

/**
 * Single source of truth for how each of the four timelines presents in UI and ambience. Defaults
 * mirror the brief exactly (Past=gold, Present=blue, NearFuture=orange, FarFuture=purple) but are
 * editable per-project rather than hardcoded, and UBTTypesLibrary::GetTimelineColor/GetTimelineSymbolName
 * fall back to the same values so C++-only code paths stay in sync without needing this asset loaded.
 */
UCLASS(BlueprintType)
class BORROWEDTIME_API UBTTimelineVisualDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UBTTimelineVisualDataAsset()
	{
		Entries.Add(EBTTimelinePeriod::Past, FBTTimelineVisualEntry{ FLinearColor(0.83f, 0.68f, 0.21f) });
		Entries.Add(EBTTimelinePeriod::Present, FBTTimelineVisualEntry{ FLinearColor(0.16f, 0.45f, 0.85f) });
		Entries.Add(EBTTimelinePeriod::NearFuture, FBTTimelineVisualEntry{ FLinearColor(0.88f, 0.45f, 0.10f) });
		Entries.Add(EBTTimelinePeriod::FarFuture, FBTTimelineVisualEntry{ FLinearColor(0.55f, 0.20f, 0.75f) });
	}

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Timeline")
	TMap<EBTTimelinePeriod, FBTTimelineVisualEntry> Entries;
};

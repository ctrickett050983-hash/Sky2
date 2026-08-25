#include "BTSaveGameSubsystem.h"
#include "BTSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "Core/BTPlayerState.h"
#include "BorrowedTime.h"

void UBTSaveGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadOrCreateSharedSave();
}

void UBTSaveGameSubsystem::LoadOrCreateSharedSave()
{
	if (UGameplayStatics::DoesSaveGameExist(SharedSaveSlotName, SaveUserIndex))
	{
		CurrentSave = Cast<UBTSaveGame>(UGameplayStatics::LoadGameFromSlot(SharedSaveSlotName, SaveUserIndex));
	}

	if (!CurrentSave)
	{
		CurrentSave = Cast<UBTSaveGame>(UGameplayStatics::CreateSaveGameObject(UBTSaveGame::StaticClass()));
	}

	OnSaveGameLoaded.Broadcast();
}

void UBTSaveGameSubsystem::SaveShared()
{
	if (!CurrentSave)
	{
		return;
	}

	if (!UGameplayStatics::SaveGameToSlot(CurrentSave, SharedSaveSlotName, SaveUserIndex))
	{
		UE_LOG(LogBorrowedTime, Warning, TEXT("Failed to write shared save slot '%s'."), *SharedSaveSlotName);
	}
}

void UBTSaveGameSubsystem::ApplySaveToPlayerState(ABTPlayerState* PlayerState, const FString& PlayerUniqueId)
{
	if (!CurrentSave || !PlayerState)
	{
		return;
	}

	PlayerState->TimeFragments = CurrentSave->SharedTimeFragments;

	for (const FBTPlayerProgressionRecord& Record : CurrentSave->PlayerRecords)
	{
		if (Record.PlayerUniqueId == PlayerUniqueId)
		{
			PlayerState->Server_SetRole(Record.LastPlayedRole);
			break;
		}
	}
}

void UBTSaveGameSubsystem::AwardTimeFragments(int32 Amount)
{
	if (CurrentSave)
	{
		CurrentSave->SharedTimeFragments += Amount;
	}
}

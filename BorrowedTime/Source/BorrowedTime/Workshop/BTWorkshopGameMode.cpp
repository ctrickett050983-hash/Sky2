#include "BTWorkshopGameMode.h"
#include "Core/BTGameStateBase.h"
#include "Core/BTPlayerState.h"
#include "Core/BTPlayerController.h"
#include "Core/BTCharacterBase.h"
#include "Data/BTMissionDataAsset.h"
#include "Engine/GameInstance.h"
#include "Core/BTGameInstance.h"
#include "BorrowedTime.h"

ABTWorkshopGameMode::ABTWorkshopGameMode()
{
	GameStateClass = ABTGameStateBase::StaticClass();
	PlayerStateClass = ABTPlayerState::StaticClass();
	PlayerControllerClass = ABTPlayerController::StaticClass();
	DefaultPawnClass = ABTCharacterBase::StaticClass();

	bUseSeamlessTravel = true; // Preserves ABTPlayerState (role, ready flag, progression view) into the mission level.
}

void ABTWorkshopGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
}

void ABTWorkshopGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	UE_LOG(LogBorrowedTime, Log, TEXT("Player joined Workshop: %s"), NewPlayer ? *NewPlayer->GetName() : TEXT("Unknown"));

	// Pawn placement (which of the four personal-bedroom entry points a returning player spawns at)
	// is left to per-PlayerState PlayerStart selection in Blueprint (ChoosePlayerStart override),
	// so a rescued-NPC-driven room layout can be authored without touching C++.
}

void ABTWorkshopGameMode::BeginMissionTravel(UBTMissionDataAsset* Mission, const TArray<FGameplayTag>& OptionalObjectives)
{
	if (!Mission || !HasAuthority())
	{
		return;
	}

	if (ABTGameStateBase* GS = GetGameState<ABTGameStateBase>())
	{
		GS->bMissionActive = true;
	}

	if (UBTGameInstance* BTGI = GetGameInstance<UBTGameInstance>())
	{
		BTGI->PendingMission = Mission;
		BTGI->PendingOptionalObjectives = OptionalObjectives;
	}

	const FString TravelURL = Mission->MissionLevel.ToString() + TEXT("?listen");
	GetWorld()->ServerTravel(TravelURL, /*bAbsolute=*/false);
}

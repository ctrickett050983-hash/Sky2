#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameplayTagContainer.h"
#include "BTTypes.h"
#include "BTGameInstance.generated.h"

class FOnlineSessionSearch;
class UBTMissionDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBTOnSessionsUpdated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBTOnSessionResult, bool, bSuccess);

/**
 * Game-wide instance. Owns the online session lifecycle (host/join/lobby) so that both the
 * front-end lobby widget and in-editor PIE testing (with "-numplayers=4") go through one path.
 * Persists across level travel from Workshop -> Mission -> Workshop.
 */
UCLASS(Blueprintable)
class BORROWEDTIME_API UBTGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UBTGameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;

	/** Starts a listen-server session and opens the Workshop level as a travel target for other players. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Session")
	void HostSession(int32 MaxPlayers = 4, bool bLanOnly = false);

	/** Refreshes the list of joinable sessions for the lobby UI. Result broadcast via OnSessionsUpdated. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Session")
	void FindSessions(bool bLanOnly = false);

	/** Joins a session found by FindSessions by its index in LastSearchResults. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Session")
	void JoinSessionByIndex(int32 ResultIndex);

	/** Leaves the current session and returns to the offline main menu. */
	UFUNCTION(BlueprintCallable, Category = "BorrowedTime|Session")
	void LeaveSession();

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Session")
	FBTOnSessionsUpdated OnSessionsUpdated;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Session")
	FBTOnSessionResult OnHostComplete;

	UPROPERTY(BlueprintAssignable, Category = "BorrowedTime|Session")
	FBTOnSessionResult OnJoinComplete;

	/** Human-readable session entries for the lobby widget, refreshed by FindSessions. */
	UPROPERTY(BlueprintReadOnly, Category = "BorrowedTime|Session")
	TArray<FString> LastSearchResultNames;

	/**
	 * Set by AMissionMapTable / ABTWorkshopGameMode right before travelling to a mission level, since
	 * a raw UBTMissionDataAsset* pointer doesn't survive ServerTravel. ABTMissionGameMode reads and
	 * resolves this (LoadSynchronous) once the mission level has finished loading.
	 */
	UPROPERTY(BlueprintReadWrite, Category = "BorrowedTime|Mission")
	TSoftObjectPtr<UBTMissionDataAsset> PendingMission;

	UPROPERTY(BlueprintReadWrite, Category = "BorrowedTime|Mission")
	TArray<FGameplayTag> PendingOptionalObjectives;

protected:
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void OnFindSessionsComplete(bool bWasSuccessful);
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

	TSharedPtr<FOnlineSessionSearch> SessionSearch;

	UPROPERTY(Config)
	FString SharedSaveSlotName = TEXT("BorrowedTime_SharedProgress");

	UPROPERTY(Config)
	int32 MaxLocalOrRemotePlayers = 4;
};

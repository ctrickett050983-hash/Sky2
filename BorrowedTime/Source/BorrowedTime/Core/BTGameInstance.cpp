#include "BTGameInstance.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "BorrowedTime.h"

namespace BTSessionSettings
{
	static const FName SessionNameKey(TEXT("BorrowedTimeSession"));
}

UBTGameInstance::UBTGameInstance()
{
}

void UBTGameInstance::Init()
{
	Super::Init();
	UE_LOG(LogBorrowedTime, Log, TEXT("BTGameInstance initialised. Max players = %d"), MaxLocalOrRemotePlayers);
}

void UBTGameInstance::Shutdown()
{
	Super::Shutdown();
}

void UBTGameInstance::HostSession(int32 MaxPlayers, bool bLanOnly)
{
	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
	if (!OnlineSub)
	{
		OnHostComplete.Broadcast(false);
		return;
	}

	IOnlineSessionPtr Sessions = OnlineSub->GetSessionInterface();
	if (!Sessions.IsValid())
	{
		OnHostComplete.Broadcast(false);
		return;
	}

	FOnlineSessionSettings Settings;
	Settings.bIsLANMatch = bLanOnly;
	Settings.NumPublicConnections = FMath::Clamp(MaxPlayers, 1, MaxLocalOrRemotePlayers);
	Settings.bShouldAdvertise = true;
	Settings.bUsesPresence = true;
	Settings.bAllowJoinInProgress = true;		// Player reconnect support.
	Settings.bAllowJoinViaPresence = true;
	Settings.bIsDedicated = false;				// Listen-server hosting: host plays too.
	Settings.Set(FName(TEXT("MISSION")), FString(TEXT("Workshop")), EOnlineDataAdvertisementType::ViaOnlineService);

	Sessions->OnCreateSessionCompleteDelegates.AddUObject(this, &UBTGameInstance::OnCreateSessionComplete);
	const ULocalPlayer* LocalPlayer = GetFirstGamePlayer();
	Sessions->CreateSession(LocalPlayer ? *LocalPlayer->GetPreferredUniqueNetId() : FUniqueNetIdRepl(), BTSessionSettings::SessionNameKey, Settings);
}

void UBTGameInstance::OnCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		// Listen-server travel: ?listen keeps this instance as the host while opening the map for clients.
		GetWorld()->ServerTravel(TEXT("/Game/Maps/M_Workshop?listen"));
	}
	OnHostComplete.Broadcast(bWasSuccessful);
}

void UBTGameInstance::FindSessions(bool bLanOnly)
{
	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
	IOnlineSessionPtr Sessions = OnlineSub ? OnlineSub->GetSessionInterface() : nullptr;
	if (!Sessions.IsValid())
	{
		OnSessionsUpdated.Broadcast();
		return;
	}

	SessionSearch = MakeShared<FOnlineSessionSearch>();
	SessionSearch->bIsLanQuery = bLanOnly;
	SessionSearch->MaxSearchResults = 20;
	SessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);

	Sessions->OnFindSessionsCompleteDelegates.AddUObject(this, &UBTGameInstance::OnFindSessionsComplete);
	const ULocalPlayer* LocalPlayer = GetFirstGamePlayer();
	Sessions->FindSessions(LocalPlayer ? *LocalPlayer->GetPreferredUniqueNetId() : FUniqueNetIdRepl(), SessionSearch.ToSharedRef());
}

void UBTGameInstance::OnFindSessionsComplete(bool bWasSuccessful)
{
	LastSearchResultNames.Reset();
	if (bWasSuccessful && SessionSearch.IsValid())
	{
		for (const FOnlineSessionSearchResult& Result : SessionSearch->SearchResults)
		{
			LastSearchResultNames.Add(Result.Session.OwningUserName);
		}
	}
	OnSessionsUpdated.Broadcast();
}

void UBTGameInstance::JoinSessionByIndex(int32 ResultIndex)
{
	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
	IOnlineSessionPtr Sessions = OnlineSub ? OnlineSub->GetSessionInterface() : nullptr;
	if (!Sessions.IsValid() || !SessionSearch.IsValid() || !SessionSearch->SearchResults.IsValidIndex(ResultIndex))
	{
		OnJoinComplete.Broadcast(false);
		return;
	}

	Sessions->OnJoinSessionCompleteDelegates.AddUObject(this, &UBTGameInstance::OnJoinSessionComplete);
	const ULocalPlayer* LocalPlayer = GetFirstGamePlayer();
	Sessions->JoinSession(LocalPlayer ? *LocalPlayer->GetPreferredUniqueNetId() : FUniqueNetIdRepl(), BTSessionSettings::SessionNameKey, SessionSearch->SearchResults[ResultIndex]);
}

void UBTGameInstance::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	const bool bSuccess = Result == EOnJoinSessionCompleteResult::Success;
	if (bSuccess)
	{
		IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
		IOnlineSessionPtr Sessions = OnlineSub ? OnlineSub->GetSessionInterface() : nullptr;
		FString TravelURL;
		if (Sessions.IsValid() && Sessions->GetResolvedConnectString(SessionName, TravelURL))
		{
			APlayerController* PC = GetFirstLocalPlayerController();
			if (PC)
			{
				PC->ClientTravel(TravelURL, ETravelType::TRAVEL_Absolute);
			}
		}
	}
	OnJoinComplete.Broadcast(bSuccess);
}

void UBTGameInstance::LeaveSession()
{
	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
	IOnlineSessionPtr Sessions = OnlineSub ? OnlineSub->GetSessionInterface() : nullptr;
	if (Sessions.IsValid())
	{
		Sessions->OnDestroySessionCompleteDelegates.AddUObject(this, &UBTGameInstance::OnDestroySessionComplete);
		Sessions->DestroySession(BTSessionSettings::SessionNameKey);
	}
}

void UBTGameInstance::OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
	UE_LOG(LogBorrowedTime, Log, TEXT("Session destroyed: %d"), bWasSuccessful);
}

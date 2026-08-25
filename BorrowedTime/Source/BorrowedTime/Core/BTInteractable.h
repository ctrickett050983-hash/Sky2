#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "BTInteractable.generated.h"

UINTERFACE(BlueprintType)
class BORROWEDTIME_API UBTInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Implemented by anything a Timekeeper can focus and interact with: Workshop stations, the mission
 * map table, Time Portals, levers/repairable machinery, pickups, downed teammates, trapped citizens.
 * Interaction itself is server-authoritative; the client-side call is only used to show the prompt.
 */
class BORROWEDTIME_API IBTInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, Category = "BorrowedTime|Interaction")
	FText GetInteractionPrompt(AActor* Interactor) const;

	UFUNCTION(BlueprintNativeEvent, Category = "BorrowedTime|Interaction")
	bool CanInteract(AActor* Interactor) const;

	/** Called on the server (via the interactor's Server_Interact RPC) once CanInteract passes. */
	UFUNCTION(BlueprintNativeEvent, Category = "BorrowedTime|Interaction")
	void OnInteract(AActor* Interactor);
};

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Core/BTTypes.h"
#include "PortalTransferableComponent.generated.h"

/**
 * Marks an actor (key, gear, weapon, power cell, evidence, crafting material, quest device) as
 * eligible to be sent through an ATimePortal. Also used by portals to spawn the destination-side
 * copy once a receiving player collects it - see ATimePortal::Server_SendThroughPortal.
 */
UCLASS(ClassGroup = (BorrowedTime), meta = (BlueprintSpawnableComponent))
class BORROWEDTIME_API UBTPortalTransferableComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBTPortalTransferableComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	EBTPortalPayloadType PayloadType = EBTPortalPayloadType::Gear;

	/** Display name shown in the destination-timeline preview before the receiving player collects it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	FText DisplayName;

	/** How much of the portal's limited energy sending this object costs. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BorrowedTime|Portal")
	float PortalEnergyCost = 1.f;
};

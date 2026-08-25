#include "PortalTransferableComponent.h"

UBTPortalTransferableComponent::UBTPortalTransferableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(false);
}

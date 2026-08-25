#include "BTPlayerState.h"
#include "Net/UnrealNetwork.h"

ABTPlayerState::ABTPlayerState()
{
}

void ABTPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABTPlayerState, SelectedRole);
	DOREPLIFETIME(ABTPlayerState, bReadyForMission);
	DOREPLIFETIME(ABTPlayerState, TimeFragments);
	DOREPLIFETIME(ABTPlayerState, LifeState);
}

void ABTPlayerState::Server_SetRole_Implementation(EBTTimekeeperRole NewRole)
{
	// Mission map table (Workshop/MissionMapTable) is responsible for rejecting duplicate role
	// picks before ready-check; this setter just applies whatever role was authorised.
	SelectedRole = NewRole;
	OnRep_Role();
}

void ABTPlayerState::Server_SetReady_Implementation(bool bInReady)
{
	bReadyForMission = bInReady;
}

void ABTPlayerState::OnRep_Role()
{
	OnRoleChanged.Broadcast();
}

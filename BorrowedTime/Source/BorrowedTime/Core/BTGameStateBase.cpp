#include "BTGameStateBase.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/PlayerState.h"

void ABTGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABTGameStateBase, bMissionActive);
	DOREPLIFETIME(ABTGameStateBase, UnlockedServices);
}

bool ABTGameStateBase::IsRoleTaken(EBTTimekeeperRole Role, ABTPlayerState* Ignoring) const
{
	for (APlayerState* PS : PlayerArray)
	{
		ABTPlayerState* BTPS = Cast<ABTPlayerState>(PS);
		if (BTPS && BTPS != Ignoring && BTPS->SelectedRole == Role)
		{
			return true;
		}
	}
	return false;
}

void ABTGameStateBase::OnRep_MissionActive()
{
	OnMissionActiveChanged.Broadcast();
}

#pragma once

#include "CoreMinimal.h"
#include "BTEnemyCharacter.h"
#include "BTEnemyTemporalAnomaly.generated.h"

/**
 * Floating temporal anomaly: flies, keeps range, attacks with unstable time-energy projectiles.
 * Ignores most ground obstacles, forcing players to interrupt it at range or with abilities.
 */
UCLASS(Blueprintable)
class BORROWEDTIME_API ABTEnemyTemporalAnomaly : public ABTEnemyCharacter
{
	GENERATED_BODY()

public:
	ABTEnemyTemporalAnomaly();

protected:
	virtual void BeginPlay() override;
};

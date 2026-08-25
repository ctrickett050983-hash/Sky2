#pragma once

#include "CoreMinimal.h"
#include "BTEnemyCharacter.h"
#include "BTEnemyClockworkCrawler.generated.h"

/**
 * Fast clockwork crawler: low health, high speed, swarms and flanks. Rewards dodges and area
 * attacks; punishes players who stand still.
 */
UCLASS(Blueprintable)
class BORROWEDTIME_API ABTEnemyClockworkCrawler : public ABTEnemyCharacter
{
	GENERATED_BODY()

public:
	ABTEnemyClockworkCrawler();
};

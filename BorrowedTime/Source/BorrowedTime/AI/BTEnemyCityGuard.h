#pragma once

#include "CoreMinimal.h"
#include "BTEnemyCharacter.h"
#include "BTEnemyCityGuard.generated.h"

/**
 * Time-corrupted city guard: melee-focused, moderate health/damage, patrols and blocks. The
 * "standard" enemy other types are balanced against.
 */
UCLASS(Blueprintable)
class BORROWEDTIME_API ABTEnemyCityGuard : public ABTEnemyCharacter
{
	GENERATED_BODY()

public:
	ABTEnemyCityGuard();
};

#include "BTEnemyCityGuard.h"
#include "Combat/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ABTEnemyCityGuard::ABTEnemyCityGuard()
{
	HealthComponent->MaxHealth = 150.f;
	GetCharacterMovement()->MaxWalkSpeed = 350.f;
}

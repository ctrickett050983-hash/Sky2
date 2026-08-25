#include "BTEnemyClockworkCrawler.h"
#include "Combat/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ABTEnemyClockworkCrawler::ABTEnemyClockworkCrawler()
{
	HealthComponent->MaxHealth = 60.f;
	GetCharacterMovement()->MaxWalkSpeed = 650.f;
	GetCharacterMovement()->MaxAcceleration = 3000.f;
}

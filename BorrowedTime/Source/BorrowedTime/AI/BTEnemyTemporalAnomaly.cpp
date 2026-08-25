#include "BTEnemyTemporalAnomaly.h"
#include "Combat/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ABTEnemyTemporalAnomaly::ABTEnemyTemporalAnomaly()
{
	HealthComponent->MaxHealth = 80.f;
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->NavAgentProps.bCanFly = true;
	GetCharacterMovement()->NavAgentProps.bCanCrouch = false;
}

void ABTEnemyTemporalAnomaly::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	}
}

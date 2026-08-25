#include "BTEnemyCharacter.h"
#include "Combat/HealthComponent.h"
#include "Combat/CombatComponent.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"

ABTEnemyCharacter::ABTEnemyCharacter()
{
	bReplicates = true;
	SetReplicateMovement(true);

	HealthComponent = CreateDefaultSubobject<UBTHealthComponent>(TEXT("HealthComponent"));
	CombatComponent = CreateDefaultSubobject<UBTCombatComponent>(TEXT("CombatComponent"));
}

void ABTEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (HasAuthority())
	{
		HealthComponent->OnDowned.AddDynamic(this, &ABTEnemyCharacter::HandleDowned);

		if (AAIController* AIController = Cast<AAIController>(NewController))
		{
			if (BehaviorTreeAsset)
			{
				AIController->RunBehaviorTree(BehaviorTreeAsset);
			}
		}
	}
}

void ABTEnemyCharacter::HandleDowned()
{
	// Enemies don't get a Time Echo state - defeat is final. A short death anim delay before
	// despawn/loot-drop is handled in the Blueprint child so designers can tune it per enemy type.
	if (HasAuthority())
	{
		SetLifeSpan(3.f);
	}
}

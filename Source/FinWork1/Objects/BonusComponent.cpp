#include "BonusComponent.h"
#include "FinWork1/Objects/Bonus/BonusActor.h"

UBonusComponent::UBonusComponent()
{
	int8 res = FMath::RandRange(0, 100);

	if (res < chance)
		bonusIsAbialable = true;
}

bool UBonusComponent::GetBonusIsAvailable()
{
	return bonusIsAbialable;
}

void UBonusComponent::SpawnBonus()
{
	FVector spawnLocation = GetOwner()->GetActorLocation();
	FRotator spawnRotation = FRotator::ZeroRotator;

	FActorSpawnParameters spawnParams;
	spawnParams.Owner = GetOwner();

	int8 bonusIndex = FMath::RandRange(0, bonuses.Num() - 1);

	if (GetWorld())
		GetWorld()->SpawnActor<ABonusActor>(bonuses[bonusIndex], spawnLocation, spawnRotation, spawnParams);
}

void UBonusComponent::SetBonuses(TArray<TSubclassOf<ABonusActor>> newBonuses)
{
	bonuses = newBonuses;
}

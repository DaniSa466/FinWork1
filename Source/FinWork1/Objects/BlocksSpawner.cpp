// Fill out your copyright notice in the Description page of Project Settings.


#include "BlocksSpawner.h"
#include "DestructionBlock.h"
#include "FinWork1/Objects/Bonus/BonusActor.h"

// Sets default values
ABlocksSpawner::ABlocksSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ABlocksSpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABlocksSpawner::SetActorToSpawn(TSubclassOf<AActor> newSpawnActorClass)
{
	actorClassToSpawn = TSubclassOf<ADestructionBlock>(newSpawnActorClass);

	if (actorClassToSpawn)
		castIsOk = true;
	else
		castIsOk = false;
}

void ABlocksSpawner::SetCountOfBlocks(int32 newX, int32 newY)
{
	x = newX;  y = newY;
}

void ABlocksSpawner::SetDistanceBetweenBlocks(int32 newDistance)
{
	if (newDistance >= 0 && newDistance < 256)
		distance = static_cast<uint8>(newDistance);
	else
		UE_LOG(LogTemp, Warning, TEXT("ABlocksSpawner::SetDistanceBetweenBlocks -- unable to convert types"));
}

void ABlocksSpawner::SetMaterials(TArray<UMaterial*> newMaterials)
{
	materialsForBlock = newMaterials;
}

void ABlocksSpawner::SetBonuses(TArray<TSubclassOf<ABonusActor>> bonuses)
{
	bonusesForBlock = bonuses;
}

void ABlocksSpawner::SpawnBlocks(int32 lifes)
{
	if (!castIsOk)
		return;

	FVector shiftAxisX = FVector::ZeroVector;

	if (x % 2 == 0)
		shiftAxisX = FVector(distance / 2, 0.f, 0.f);


	ADestructionBlock* blockToSpawn;
	for (int8 i = 0; i < x; i++)
	{
		for (int8 j = 0; j < y; j++)
		{
			blockToSpawn = nullptr;

			int8 moveRight;
			if (i % 2 == 0)
				moveRight = i / 2;
			else
				moveRight = (i + 1) / 2 * (-1);

			FVector spawnLocation = GetActorLocation() + FVector(moveRight * distance, j * distance, 0.0f) + shiftAxisX;
			FRotator spawnRotation = FRotator::ZeroRotator;

			FActorSpawnParameters spawnParams;
			spawnParams.Owner = this;

			if (GetWorld())
			{
				blockToSpawn = GetWorld()->SpawnActor<ADestructionBlock>(actorClassToSpawn, 
					spawnLocation, spawnRotation, spawnParams);	
				if (blockToSpawn)
				{
					blockToSpawn->SetMaterials(materialsForBlock);
					blockToSpawn->SetBonuses(bonusesForBlock);
					blockToSpawn->SetLifes(lifes);
					blockToSpawn->SetMaterialByHits();
				}
			}
		}
	}
}


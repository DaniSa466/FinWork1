// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BlocksSpawner.generated.h"

class ADestructionBlock;
class ABonusActor;

UCLASS()
class FINWORK1_API ABlocksSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABlocksSpawner();

private:
	TSubclassOf<ADestructionBlock> actorClassToSpawn = nullptr;
	TArray<UMaterial*> materialsForBlock;
	TArray<TSubclassOf<ABonusActor>> bonusesForBlock;

	uint8 distance = 96;
	int8 x = 0, y = 0;
	bool castIsOk = false;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetActorToSpawn(TSubclassOf<AActor> newSpawnActorClass);
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetCountOfBlocks(int32 newX, int32 newY);
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetDistanceBetweenBlocks(int32 newDistance);
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetMaterials(TArray<UMaterial*> newMaterials);
	UFUNCTION(BlueprintCallable, Category = "Settings")
	void SetBonuses(TArray<TSubclassOf<ABonusActor>> bonuses);

	UFUNCTION(BlueprintCallable)
	void SpawnBlocks(int32 lifes = 2);

};

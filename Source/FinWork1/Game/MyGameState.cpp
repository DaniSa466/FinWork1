// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameState.h"
#include "FinWork1/Objects/DestructionBlock.h"
#include "Kismet/GameplayStatics.h"

void AMyGameState::FillTheBlocksArray()
{
	allBlocks.Empty();

	TArray<AActor*> foundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADestructionBlock::StaticClass(), foundActors);

	for (AActor* actorToCheck : foundActors)
	{
		ADestructionBlock* blockToAdd = Cast<ADestructionBlock>(actorToCheck);
		if (blockToAdd)
			allBlocks.Add(blockToAdd);
	}
}

bool AMyGameState::NoBlocksLeft(ADestructionBlock* blockToRemove)
{
	allBlocks.Remove(blockToRemove);

	return allBlocks.Num() == 0;
}

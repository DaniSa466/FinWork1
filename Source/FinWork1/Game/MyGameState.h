// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameState.generated.h"

class ADestructionBlock;

UCLASS()
class FINWORK1_API AMyGameState : public AGameStateBase
{
	GENERATED_BODY()
	
private:
	TArray<ADestructionBlock*> allBlocks;

public:
	void FillTheBlocksArray();

	bool NoBlocksLeft(ADestructionBlock* blockToRemove);
};

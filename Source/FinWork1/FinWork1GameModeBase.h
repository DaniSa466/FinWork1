// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FinWork1GameModeBase.generated.h"

class ADestructionBlock;
class AMyGameState;
class UMyGameInstance;
class AMyPlayerController;

UCLASS()
class FINWORK1_API AFinWork1GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

private:
	uint8 currentLevel = 1;

protected:
	AMyGameState* gameState = nullptr;
	UMyGameInstance* gameInstance = nullptr;
	AMyPlayerController* controller = nullptr;

	UFUNCTION(BlueprintCallable)
	void SetCurrentLevel(int32 openedLevel);

public:
	virtual void BeginPlay() override;

	void CheckIfNoBlocks(ADestructionBlock* blockToRemove);
};

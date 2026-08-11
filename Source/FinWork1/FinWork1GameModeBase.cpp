// Copyright Epic Games, Inc. All Rights Reserved.


#include "FinWork1GameModeBase.h"
#include "FinWork1/Objects/DestructionBlock.h"
#include "FinWork1/Game/MyGameInstance.h"
#include "FinWork1/Game/MyGameState.h"
#include "FinWork1/player/MyPlayerController.h"
#include "Kismet/GameplayStatics.h"


void AFinWork1GameModeBase::SetCurrentLevel(int32 openedLevel)
{
	if (openedLevel >= 0 && openedLevel < 256)
		currentLevel = static_cast<uint8>(openedLevel);
	else
		UE_LOG(LogTemp, Warning, TEXT("AFinWork1GameModeBase::SetCurrentLevel -- unable to cast opened level to current level"));
}

void AFinWork1GameModeBase::BeginPlay()
{
	Super::BeginPlay();
	gameState = GetGameState<AMyGameState>();
	gameInstance = GetGameInstance<UMyGameInstance>();
	if (GetWorld())
		controller = Cast<AMyPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));

	if (!gameState || !gameInstance || !controller)
		UE_LOG(LogTemp, Error, TEXT("AFinWork1GameModeBase::BeginPlay -- Problem with game state or game instance"));

	if (gameState)
		gameState->FillTheBlocksArray();
}

void AFinWork1GameModeBase::CheckIfNoBlocks(ADestructionBlock* blockToRemove)
{
	if (!gameState)
		return;

	if (gameState->NoBlocksLeft(blockToRemove))
	{
		if (!gameInstance)
			return;

		bool newLevelIsAvialable = gameInstance->NextLevel(currentLevel);
		if (newLevelIsAvialable)
		{
			if (!controller)
				return;

			controller->LevelCompleted(true);
		}
	}

}

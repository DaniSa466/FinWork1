// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameInstance.h"

bool UMyGameInstance::NextLevel(int32 completedLevel)
{
	if (completedLevel == currentLevel)
	{
		currentLevel++;
		return true;
	}

	return false;
}

int32 UMyGameInstance::GetCurrentLevel()
{
	return currentLevel;
}

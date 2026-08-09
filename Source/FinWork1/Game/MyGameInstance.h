// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class FINWORK1_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
private:
	uint8 currentLevel = 1;

public:
	UFUNCTION(BlueprintCallable)
	bool NextLevel(int32 completedLevel);
	UFUNCTION(Blueprintcallable)
	int32 GetCurrentLevel();
};

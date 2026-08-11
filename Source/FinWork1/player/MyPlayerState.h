// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLifesChange, int32, lifesToSet);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChange, int32, scoreToSet);

UCLASS()
class FINWORK1_API AMyPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable, EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FOnLifesChange OnLifesChange;
	UPROPERTY(BlueprintAssignable, EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FOnScoreChange OnScoreChange;

private:


protected:
	int8 lifes = 3;
	int8 ballsCount = 0;
	int8 score = 0;

public:
	void DecrementBallsCount();
	void IncrementBallsCount();
	void IncrementScore();
	void IncrementLifes();

	UFUNCTION(BlueprintCallable)
	int32 GetLifes() { return lifes; }
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BonusActor.h"
#include "BonusIncreaseCarriageScale.generated.h"

class ACarriage;

UCLASS()
class FINWORK1_API ABonusIncreaseCarriageScale : public ABonusActor
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float increaseTime = 15.f;

	void ApplyBonus(ACarriage* playerCarriage) override;
};

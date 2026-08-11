// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BonusActor.h"
#include "SpeedBonus.generated.h"

/**
 * 
 */
UCLASS()
class FINWORK1_API ASpeedBonus : public ABonusActor
{
	GENERATED_BODY()
	
protected:
	void ApplyBonus(ACarriage* playerCarriage) override;
};

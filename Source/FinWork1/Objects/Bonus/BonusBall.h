// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BonusActor.h"
#include "BonusBall.generated.h"

class ACarriage;

UCLASS()
class FINWORK1_API ABonusBall : public ABonusActor
{
	GENERATED_BODY()
	
protected:
	void ApplyBonus(ACarriage* playerCarriage) override;
};

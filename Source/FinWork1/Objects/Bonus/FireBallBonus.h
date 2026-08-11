// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BonusActor.h"
#include "FireBallBonus.generated.h"

class ACarriage;

UCLASS()
class FINWORK1_API AFireBallBonus : public ABonusActor
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, Category = "Settings")
	UMaterialInterface* bonusMaterial = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings")
	float time = 6.f;

	void ApplyBonus(ACarriage* playerCarriage) override;
};

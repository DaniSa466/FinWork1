// Fill out your copyright notice in the Description page of Project Settings.

#include "BonusIncreaseCarriageScale.h"
#include "FinWork1/player/Carriage.h"

void ABonusIncreaseCarriageScale::ApplyBonus(ACarriage* playerCarriage)
{
	bonusName = "Increase Scale Bonus";
	if (playerCarriage)
	{
		playerCarriage->IncreaseCarriageScale(increaseTime);
		Super::ApplyBonus(playerCarriage);
	}
}

// Fill out your copyright notice in the Description page of Project Settings.

#include "SpeedBonus.h"
#include "FinWork1/player/Carriage.h"

void ASpeedBonus::ApplyBonus(ACarriage* playerCarriage)
{
	bonusName = "Speed Down Bonus";
	if (playerCarriage)
	{
		playerCarriage->ApplySpeedDownBonus();
		Super::ApplyBonus(playerCarriage);
	}
}

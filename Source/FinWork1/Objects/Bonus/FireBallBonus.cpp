// Fill out your copyright notice in the Description page of Project Settings.

#include "FireBallBonus.h"
#include "FinWork1/player/Carriage.h"

void AFireBallBonus::ApplyBonus(ACarriage* playerCarriage)
{
	bonusName = "Fireball Bonus";
	if (playerCarriage)
	{
		if (bonusMaterial)
			playerCarriage->ApplyFireBallBonus(bonusMaterial, time);

		Super::ApplyBonus(playerCarriage);
	}
}

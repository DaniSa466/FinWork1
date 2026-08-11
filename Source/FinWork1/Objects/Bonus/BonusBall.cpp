#include "BonusBall.h"
#include "FinWork1/player/Carriage.h"

void ABonusBall::ApplyBonus(ACarriage* playerCarriage)
{
	bonusName = "Bonus Ball";
	if (playerCarriage)
	{
		playerCarriage->SpawnBall();
		Super::ApplyBonus(playerCarriage);
	}
}
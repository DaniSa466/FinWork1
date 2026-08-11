#include "BonusLife.h"
#include "FinWork1/player/Carriage.h"
#include "FinWork1/player/MyPlayerState.h"

void ABonusLife::ApplyBonus(ACarriage* playerCarriage)
{
	bonusName = "Bonus Life";
	if (playerCarriage)
	{
		AMyPlayerState* playerState = Cast<AMyPlayerState>(playerCarriage->GetPlayerState());
		if (playerState)
			playerState->IncrementLifes();

		Super::ApplyBonus(playerCarriage);
	}
}

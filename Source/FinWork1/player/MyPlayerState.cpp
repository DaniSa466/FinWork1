#include "MyPlayerState.h"
#include "Carriage.h"

void AMyPlayerState::DecrementBallsCount()
{
	ballsCount--;
	APlayerController* controller = GetOwner<APlayerController>();
	if (controller)
	{
		ACarriage* playerCarriage = Cast<ACarriage>(controller->GetPawn());
		if (playerCarriage)
			if (lifes > 0 && ballsCount == 0)
			{
				playerCarriage->SpawnBall();
			}
			else
			{
				//game over
			}
	}
		
}

void AMyPlayerState::IncrementBallsCount()
{
	if (ballsCount == 0)
	{
		lifes--;
		OnLifesChange.Broadcast(lifes);
	}
	ballsCount++;
}

void AMyPlayerState::IncrementScore()
{
	score++;
	OnScoreChange.Broadcast(score);
}

void AMyPlayerState::IncrementLifes()
{
	lifes++;
	OnLifesChange.Broadcast(lifes);
}

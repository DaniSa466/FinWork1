#include "MyPlayerState.h"
#include "Carriage.h"
#include "MyPlayerController.h"

void AMyPlayerState::DecrementBallsCount()
{
	ballsCount--;
	AMyPlayerController* controller = GetOwner<AMyPlayerController>();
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
				if (lifes == 0 && ballsCount == 0)
					controller->LevelCompleted(false);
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

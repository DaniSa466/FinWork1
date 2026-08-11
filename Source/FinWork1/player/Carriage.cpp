// Fill out your copyright notice in the Description page of Project Settings.

#include "Carriage.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "FinWork1/Objects/Ball.h"
#include "MyPlayerState.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "MyPlayerController.h"

ACarriage::ACarriage()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	collisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	collisionComponent->InitBoxExtent(FVector(50.0f, 30.0f, 20.0f));
	collisionComponent->SetCollisionObjectType(ECC_Pawn);
	collisionComponent->SetCollisionProfileName(TEXT("Pawn"));

	collisionComponent->SetGenerateOverlapEvents(true);
	collisionComponent->SetNotifyRigidBodyCollision(true);

	RootComponent = collisionComponent;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	mesh->SetupAttachment(RootComponent);
	mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	baseScale = GetActorScale();
}

void ACarriage::BeginPlay()
{
	Super::BeginPlay();

	UpdateRestrictions();
	SpawnBall();
}

void ACarriage::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MovementTick();
}

void ACarriage::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("Moving"), this, &ACarriage::ChangeAxis);
}

void ACarriage::MovementTick()
{
	if (axis != 0)
	{
		float newX = GetActorLocation().X + axis * speed;

		if (newX >= leftLimit && newX <= rightLimit)
			SetActorLocation(FVector(newX, GetActorLocation().Y, GetActorLocation().Z));
	}
}

float ACarriage::GetHalfWidth()
{
	if (collisionComponent)
	{
		FVector BoxExtent = collisionComponent->GetScaledBoxExtent();
		return BoxExtent.X;
	}
	return 0.0f;
}

void ACarriage::UpdateRestrictions()
{
	if (!(wallLeft && wallRight))
		return;

	halfWidth = GetHalfWidth();
	leftLimit = wallLeft->GetActorLocation().X + halfWidth + 20.f;
	rightLimit = wallRight->GetActorLocation().X - halfWidth - 20.f;
}

void ACarriage::SpawnBall()
{
	if (!ballClass) return;

	FVector spawnLocation = GetActorLocation() + FVector(0.0f, -30.0f, 0.0f);
	FRotator spawnRotation = FRotator::ZeroRotator;

	FActorSpawnParameters spawnParams;
	spawnParams.Owner = this;

	ABall* ballToSpawn = GetWorld()->SpawnActor<ABall>(ballClass, spawnLocation, spawnRotation, spawnParams);
	
	if (ballToSpawn)
	{
		ballToSpawn->SetPlayerPawn(this);
		allBalls.Add(ballToSpawn);
	}

	if (AMyPlayerState* playerState = Cast<AMyPlayerState>(GetPlayerState()))
		playerState->IncrementBallsCount();
}

void ACarriage::RemoveBall(ABall* ballToRemove)
{
	if (ballToRemove && allBalls.Contains(ballToRemove))
	{
		allBalls.Remove(ballToRemove);
	}
}

void ACarriage::IncreaseCarriageScale(float time)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(scaleIncreaseTimer, this, &ACarriage::DecreaseCarriageScale, time, false);
		SetActorScale3D(FVector(baseScale.X * 1.5f, baseScale.Y, baseScale.Z));
		UpdateRestrictions();
	}
}

void ACarriage::DecreaseCarriageScale()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(scaleIncreaseTimer);
		SetActorScale3D(baseScale);
		UpdateRestrictions();
	}
}

void ACarriage::ApplySpeedDownBonus()
{
	for (int8 i = 0; i < allBalls.Num(); i++)
	{
		allBalls[i]->DecreaseSpeed();
	}
}

void ACarriage::ApplyFireBallBonus(UMaterialInterface* newMaterial, float time)
{
	for (int8 i = 0; i < 2; i++)
	{
		if (allBalls.IsValidIndex(i))
			allBalls[i]->FireballBonus(newMaterial, time);
	}
}

void ACarriage::CaughtBonus(FName bonus)
{
	AMyPlayerController* controller = GetController<AMyPlayerController>();
	if (controller)
		controller->CaughtBonus(bonus);
}

void ACarriage::ChangeAxis(float value)
{
	axis = value;
}
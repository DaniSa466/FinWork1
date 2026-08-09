// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuCarriage.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Ball.h"

AMenuCarriage::AMenuCarriage()
{
	PrimaryActorTick.bCanEverTick = true;

	movementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
	movementComponent->MaxSpeed = 500.0f;
	movementComponent->Acceleration = 1000.0f;
	movementComponent->Deceleration = 1000.0f;
}

void AMenuCarriage::BeginPlay()
{
	Super::BeginPlay();
	SpawnBall();
}

void AMenuCarriage::SpawnBall()
{
	if (!ballClass)
		return;

	FVector spawnLocation = GetActorLocation() + FVector(0.0f, -30.0f, 0.0f);
	FRotator spawnRotation = FRotator::ZeroRotator;

	FActorSpawnParameters spawnParams;
	spawnParams.Owner = this;

	if (GetWorld())
		ballToFollow = GetWorld()->SpawnActor<ABall>(ballClass, spawnLocation, spawnRotation, spawnParams);
}

void AMenuCarriage::MoveToTarget(float deltaTime)
{
	if (!ballToFollow)
		return;

	FVector currentLocation = GetActorLocation();
	FVector ballLocation = ballToFollow->GetActorLocation();

	float deltaX = ballLocation.X - currentLocation.X;
	float normalDelta = 10.f;

	if (FMath::Abs(deltaX) > normalDelta)
	{
		FVector direction;
		if (deltaX > 0)
			direction = FVector(1.f, 0.f, 0.f);
		else
			direction = FVector(-1.f, 0.f, 0.f);

		movementComponent->AddInputVector(direction);
	}
	else
		movementComponent->StopMovementImmediately();
}

void AMenuCarriage::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MoveToTarget(DeltaTime);
}

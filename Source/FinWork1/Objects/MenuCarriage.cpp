// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuCarriage.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Ball.h"

AMenuCarriage::AMenuCarriage()
{
	PrimaryActorTick.bCanEverTick = true;

	collisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	collisionComponent->InitBoxExtent(FVector(50.0f, 30.0f, 20.0f));
	collisionComponent->SetCollisionProfileName(TEXT("Pawn"));
	collisionComponent->SetGenerateOverlapEvents(true);
	collisionComponent->SetNotifyRigidBodyCollision(true);
	RootComponent = collisionComponent;

	meshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	meshComponent->SetupAttachment(RootComponent);
	meshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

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

		bool move = true;
		float halfWidth = GetHalfWidht();
		if (wallLeft && wallRight)
		{
			float newX = GetActorLocation().X + direction.X * movementComponent->MaxSpeed * deltaTime;
			float leftLimit = wallLeft->GetActorLocation().X + halfWidth;
			float rightLimit = wallRight->GetActorLocation().X - halfWidth;

			if (newX >= leftLimit && newX <= rightLimit)
				move = true;
			else
				move = false;
		}

		if (move)
			movementComponent->AddInputVector(direction);
	}
	else
		movementComponent->StopMovementImmediately();
}

float AMenuCarriage::GetHalfWidht() const
{
	if (collisionComponent)
	{
		FVector BoxExtent = collisionComponent->GetScaledBoxExtent();
		return BoxExtent.X;
	}
	return 0.0f;
}

void AMenuCarriage::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MoveToTarget(DeltaTime);
}

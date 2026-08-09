// Fill out your copyright notice in the Description page of Project Settings.

#include "Ball.h"
#include "Components/SphereComponent.h"
#include "GameFramework/KillZVolume.h"
#include "FinWork1/player/MyPlayerState.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "FinWork1/Objects/Bonus/BonusActor.h"

// Sets default values
ABall::ABall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallMesh"));
    RootComponent = BallMesh;

    BallMesh->SetCollisionProfileName(TEXT("BlockAll"));
    BallMesh->SetNotifyRigidBodyCollision(true);

    BallMesh->SetGenerateOverlapEvents(true);
    BallMesh->OnComponentBeginOverlap.AddDynamic(this, &ABall::OnOverlapBegin);

    direction = FVector(FMath::FRandRange(-100.f, 100.f), FMath::FRandRange(0.f, 100.f), 0.f).GetSafeNormal();
}

void ABall::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, 
    AActor* OtherActor, UPrimitiveComponent* OtherComp, 
    int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor)
        return;

    AKillZVolume* killVolume = Cast<AKillZVolume>(OtherActor);
    if (killVolume)
    {
        Destroy();
        if (playerPawn)
            if (AMyPlayerState* carriageState = Cast<AMyPlayerState>(playerPawn->GetPlayerState()))
                carriageState->DecrementBallsCount();
    }
}

void ABall::Tick(float deltaSeconds)
{
    Super::Tick(deltaSeconds);

    deltaLocation = direction * speed * deltaSeconds;
    AddActorWorldOffset(deltaLocation, true, &hitResult);

    if (hitResult.bBlockingHit)
        direction = FMath::GetReflectionVector(direction, hitResult.Normal);
}

APawn* ABall::GetPlayerPawn()
{
    return playerPawn;
}

void ABall::SetPlayerPawn(APawn* pawn)
{
    playerPawn = pawn;
}

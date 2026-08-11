// Fill out your copyright notice in the Description page of Project Settings.

#include "Ball.h"
#include "Components/SphereComponent.h"
#include "GameFramework/KillZVolume.h"
#include "FinWork1/player/MyPlayerState.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "FinWork1/player/Carriage.h"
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
    speed = initSpeed;  
    if (!baseMaterial)
        baseMaterial = BallMesh->GetMaterial(0);
}

void ABall::DisableFireball()
{
    BallMesh->SetMaterial(0, baseMaterial);
    isFireball = false;

    if (GetWorld())
        GetWorld()->GetTimerManager().ClearTimer(fireballTimer);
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
        {
            if (playerIsCarriage)
            {
                ACarriage* playerCarriage = Cast<ACarriage>(playerPawn);
                if (playerCarriage)
                    playerCarriage->RemoveBall(this);
            }

            if (AMyPlayerState* carriageState = Cast<AMyPlayerState>(playerPawn->GetPlayerState()))
                carriageState->DecrementBallsCount();
        }
    }
}

void ABall::Tick(float deltaSeconds)
{
    Super::Tick(deltaSeconds);

    direction.Z = 0;
    deltaLocation = direction * speed * deltaSeconds;
    AddActorWorldOffset(deltaLocation, true, &hitResult);

    if (hitResult.bBlockingHit)
    {
        direction = FMath::GetReflectionVector(direction, hitResult.Normal);

        if (playerIsCarriage)
        {
            hits++;

            if (hits % 10 == 0)
            {
                hits = 0;
                speed *= 1.1f;
                if (speed >= 1500)
                    speed = 1500;
            }
        }
    }
}

APawn* ABall::GetPlayerPawn()
{
    return playerPawn;
}

void ABall::SetPlayerPawn(APawn* pawn)
{
    playerPawn = pawn;

    ACarriage* carriagePawn = Cast<ACarriage>(pawn);
    if (carriagePawn)
        playerIsCarriage = true;
}

void ABall::DecreaseSpeed()
{
    speed = initSpeed;
}

void ABall::FireballBonus(UMaterialInterface* newMaterial, float time)
{
    BallMesh->SetMaterial(0, newMaterial);
    isFireball = true;

    if (GetWorld())
        GetWorld()->GetTimerManager().SetTimer(fireballTimer, this, &ABall::DisableFireball, time, false);
}

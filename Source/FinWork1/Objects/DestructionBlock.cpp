// Fill out your copyright notice in the Description page of Project Settings.


#include "DestructionBlock.h"
#include "Ball.h"
#include "FinWork1/player/Carriage.h"
#include "FinWork1/player/MyPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "BonusComponent.h"
#include "FinWork1/FinWork1GameModeBase.h"
#include "FinWork1/Objects/Bonus/BonusActor.h"

// Sets default values
ADestructionBlock::ADestructionBlock()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = mesh;

	mesh->SetCollisionProfileName(TEXT("BlockAll"));
	mesh->SetNotifyRigidBodyCollision(true);
	mesh->SetGenerateOverlapEvents(false);

	bonus = CreateDefaultSubobject<UBonusComponent>(TEXT("BonusComponent"));

	mesh->OnComponentHit.AddDynamic(this, &ADestructionBlock::OnHit);
}

// Called when the game starts or when spawned
void ADestructionBlock::BeginPlay()
{
	Super::BeginPlay();
}

void ADestructionBlock::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	ABall* ball = Cast<ABall>(OtherActor);
	if (!ball)
		return;

	hitsCount++;

	if (ball->GetIsFireball())
		lifes = 0;
	else
		lifes--;

	SetMaterialByHits();

	if (lifes == 0)
	{
		AFinWork1GameModeBase* gameMode = nullptr;
		if (GetWorld())
			gameMode = Cast<AFinWork1GameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));

		if (gameMode)
			gameMode->CheckIfNoBlocks(this);

		ACarriage* carriage = Cast<ACarriage>(ball->GetPlayerPawn());
		if (carriage)
		{
			AMyPlayerState* playerState = Cast<AMyPlayerState>(carriage->GetPlayerState());
			if (playerState)
				playerState->IncrementScore();
		}

		if (bonus && bonus->GetBonusIsAvailable())
			bonus->SpawnBonus();

		Destroy();
	}
}

void ADestructionBlock::SetLifes(int32 lifesToSet)
{
	lifes = lifesToSet;
}

void ADestructionBlock::SetMaterials(TArray<UMaterial*> newMaterials)
{
	materials = newMaterials;
}

void ADestructionBlock::SetBonuses(TArray<TSubclassOf<ABonusActor>> bonuses)
{
	if (bonus)
		bonus->SetBonuses(bonuses);
}

void ADestructionBlock::SetMaterialByHits()
{
	if (materials.IsValidIndex(hitsCount))
		mesh->SetMaterial(0, materials[hitsCount]);
}
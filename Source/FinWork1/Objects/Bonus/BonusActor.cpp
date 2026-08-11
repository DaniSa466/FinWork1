// Fill out your copyright notice in the Description page of Project Settings.


#include "BonusActor.h"
#include "FinWork1/player/Carriage.h"
#include "Components/SphereComponent.h"
#include "GameFramework/KillZVolume.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABonusActor::ABonusActor()
{
	PrimaryActorTick.bCanEverTick = true;

	sphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	sphereCollision->InitSphereRadius(30.f);
	RootComponent = sphereCollision;

	//collision settings
	sphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	sphereCollision->SetCollisionObjectType(ECC_WorldDynamic);
	sphereCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	sphereCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	sphereCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Overlap);

	sphereCollision->SetGenerateOverlapEvents(true);
	sphereCollision->SetNotifyRigidBodyCollision(true);

	sphereCollision->OnComponentBeginOverlap.AddDynamic(this, &ABonusActor::OnOverlapBegin);

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	mesh->SetupAttachment(RootComponent);
	mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ABonusActor::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld())
		GetWorld()->GetTimerManager().SetTimer(destroyTimerHandle, this, &ABonusActor::DestroyBonus, lifeTime, false);
}

void ABonusActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y + fallSpeed, GetActorLocation().Z));
}

void ABonusActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (isActivated)
		return;

	ACarriage* player = Cast<ACarriage>(OtherActor);
	if (player)
	{
		isActivated = true;

		ApplyBonus(player);
		DestroyBonus();

		return;
	}

	AKillZVolume* killZone = Cast<AKillZVolume>(OtherActor);
	if (killZone)
		DestroyBonus();
}

void ABonusActor::OnOverlapWithKillZone(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}

void ABonusActor::ApplyBonus(ACarriage* playerCarriage)
{
	playerCarriage->CaughtBonus(bonusName);
	ApplyBonus_BP(playerCarriage);
}


void ABonusActor::ApplyBonus_BP_Implementation(ACarriage* playerCarriage)
{
	// In Blueprints
}

void ABonusActor::DestroyBonus()
{
	if (sphereCollision)
	{
		sphereCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		sphereCollision->SetGenerateOverlapEvents(false);
	}

	GetWorldTimerManager().ClearTimer(destroyTimerHandle);

	Destroy();
}
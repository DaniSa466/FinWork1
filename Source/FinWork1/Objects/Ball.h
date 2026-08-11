// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Ball.generated.h"

UCLASS()
class FINWORK1_API ABall : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABall();

private:
	APawn* playerPawn = nullptr;

	FVector deltaLocation = FVector::ZeroVector;
	int8 hits = 0;
	float speed;
	bool playerIsCarriage = false;
	bool isFireball = false;

	FTimerHandle fireballTimer;

	FHitResult hitResult;

	void DisableFireball();
protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* BallMesh = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UMaterialInterface* baseMaterial = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float initSpeed = 500.f;
	UPROPERTY(BlueprintReadWrite)
	FVector direction;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

public:	
	virtual void Tick(float deltaSeconds) override;

	bool GetIsFireball() { return isFireball; }

	APawn* GetPlayerPawn();
	void SetPlayerPawn(APawn* pawn);

	void DecreaseSpeed();
	void FireballBonus(UMaterialInterface* newMaterial, float time);
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MenuCarriage.generated.h"

class ABall;
class UFloatingPawnMovement;
class UBoxComponent;

UCLASS()
class FINWORK1_API AMenuCarriage : public APawn
{
	GENERATED_BODY()

public:
	AMenuCarriage();

private:
	ABall* ballToFollow = nullptr;

	void SpawnBall();
	void MoveToTarget(float deltaTime);
	float GetHalfWidht() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* collisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* meshComponent;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Ball")
	TSubclassOf<ABall> ballClass = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UFloatingPawnMovement* movementComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	AActor* wallLeft = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	AActor* wallRight = nullptr;

	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

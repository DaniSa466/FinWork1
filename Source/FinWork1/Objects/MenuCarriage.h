// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MenuCarriage.generated.h"

class ABall;
class UFloatingPawnMovement;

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

protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Ball")
	TSubclassOf<ABall> ballClass = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UFloatingPawnMovement* movementComponent;

	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

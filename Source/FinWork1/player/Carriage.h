#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Carriage.generated.h"

class ABall;
class UBoxComponent;

UCLASS()
class FINWORK1_API ACarriage : public APawn
{
	GENERATED_BODY()

public:
	ACarriage();

private:
	FTimerHandle scaleIncreaseTimer;
	FVector baseScale;

	float halfWidth;
	float leftLimit, rightLimit;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UBoxComponent* collisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* mesh;

	//input flag
	UPROPERTY(BlueprintReadOnly);
	float axis = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	int32 speed = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	AActor* wallLeft = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	AActor* wallRight = nullptr;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Ball")
	TSubclassOf<ABall> ballClass = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ball")
	TArray<ABall*> allBalls;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Components")
	UBoxComponent* GetCollisionComponent() const { return collisionComponent; }

	UFUNCTION(BlueprintCallable)
	void SpawnBall();
	void RemoveBall(ABall* ballToRemove);

	void IncreaseCarriageScale(float time);
	void DecreaseCarriageScale();

	void ApplySpeedDownBonus();
	void ApplyFireBallBonus(UMaterialInterface* newMaterial, float time);

	void CaughtBonus(FName bonus);

private:
	void MovementTick();
	float GetHalfWidth();
	void UpdateRestrictions();

protected:
	void ChangeAxis(float value);
};

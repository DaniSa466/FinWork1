// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BonusActor.generated.h"

class USphereComponent;
class ACarriage;

UCLASS()
class FINWORK1_API ABonusActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ABonusActor();

private:
	bool isActivated = false;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* sphereCollision = nullptr;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* mesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float fallSpeed = 5.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonus")
	float lifeTime = 5.0f;

	FName bonusName;

	FTimerHandle destroyTimerHandle;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapWithKillZone(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	virtual void ApplyBonus(ACarriage* playerCarriage);

	UFUNCTION(BlueprintNativeEvent)
	void ApplyBonus_BP(ACarriage* playerCarriage);

	void DestroyBonus();
};

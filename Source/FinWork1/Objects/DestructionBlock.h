// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "DestructionBlock.generated.h"

class UBonusComponent;
class ABonusActor;

UCLASS()
class FINWORK1_API ADestructionBlock : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADestructionBlock();

private:
	int8 lifes = 2;
	int8 hitsCount = 0;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* mesh = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<UMaterial*> materials;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UBonusComponent* bonus;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse,
		const FHitResult& Hit);

public:	
	UFUNCTION(BlueprintCallable)
	void SetLifes(int32 lifesToSet);
	UFUNCTION(BlueprintCallable)
	void SetMaterials(TArray<UMaterial*> newMaterials);
	UFUNCTION(BlueprintCallable)
	void SetBonuses(TArray<TSubclassOf<ABonusActor>> bonuses);

	void SetMaterialByHits();
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BonusComponent.generated.h"

class ABonusActor;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FINWORK1_API UBonusComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBonusComponent();

private:
	bool bonusIsAbialable = false;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	int32 chance = 15;
	UPROPERTY(EditAnywhere, Category = "Settings")
	TArray<TSubclassOf<ABonusActor>> bonuses;

public :
	bool GetBonusIsAvailable();
	void SpawnBonus();
	void SetBonuses(TArray<TSubclassOf<ABonusActor>> newBonuses);
};

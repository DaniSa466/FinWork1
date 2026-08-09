// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPlayerController.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	ACameraActor* cameraToSet = nullptr;

	if (GetWorld())
		cameraToSet = Cast<ACameraActor>(UGameplayStatics::GetActorOfClass(GetWorld(), 
			ACameraActor::StaticClass()));

	if (cameraToSet)
		SetViewTargetWithBlend(cameraToSet);
}

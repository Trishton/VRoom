// Fill out your copyright notice in the Description page of Project Settings.

#include "HeadMountedDisplay.h"
#include "MotionControllerComponent.h"
#include "Camera/CameraComponent.h"

#include "VRCharacter.h"

// Sets default values
AVRCharacter::AVRCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	VROriginComponent = CreateDefaultSubobject<USceneComponent>(TEXT("VRCameraOrigin"));
	VROriginComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
 
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
 
	LeftHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("LeftHand"));
	LeftHandComponent->SetTrackingSource(EControllerHand::Left);
	LeftHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
 
	RightHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("RightHand"));
	RightHandComponent->SetTrackingSource(EControllerHand::Right);
	RightHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

// Called when the game starts or when spawned
void AVRCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AVRCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AVRCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


// Fill out your copyright notice in the Description page of Project Settings.

#include "VRCharacter.h"

#include "HeadMountedDisplay.h"
#include "MotionControllerComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
AVRCharacter::AVRCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bIsHoldingObjectLeft = false;
	bIsHoldingObjectRight = false;

	// Set up origin for HUD
	VROriginComponent = CreateDefaultSubobject<USceneComponent>(TEXT("VRCameraOrigin"));
	VROriginComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	// Set up Camera
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);

	// TODO: Checkout visualization on motion controllers
	// Set up Left Hand Motion Controller
	LeftHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("LeftHand"));
	LeftHandComponent->SetTrackingSource(EControllerHand::Left);
	LeftHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
	LeftHandComponent->bDisplayDeviceModel = true;

	LeftHandMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftHandStaticMesh"));
	LeftHandMeshComponent->AttachToComponent(LeftHandComponent, FAttachmentTransformRules::KeepRelativeTransform);

	LeftHeldObjectLocationComponent = CreateDefaultSubobject<USceneComponent>(TEXT("LeftHeldObjectLocation"));
	LeftHeldObjectLocationComponent->AttachToComponent(LeftHandComponent, FAttachmentTransformRules::KeepRelativeTransform);
	
	// Set up Right Hand Motion Controller
	RightHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("RightHand"));
	RightHandComponent->SetTrackingSource(EControllerHand::Right);
	RightHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
	RightHandComponent->bDisplayDeviceModel = true;

	RightHandMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightHandStaticMesh"));
	RightHandMeshComponent->AttachToComponent(RightHandComponent, FAttachmentTransformRules::KeepRelativeTransform);

	RightHeldObjectLocationComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RightHeldObjectLocation"));
	RightHeldObjectLocationComponent->AttachToComponent(RightHandComponent, FAttachmentTransformRules::KeepRelativeTransform);
	
}

void AVRCharacter::PickUpObject(const EControllerHand Hand)
{
	if (Hand == EControllerHand::Left)
	{
		FVector Start = LeftHandComponent->GetComponentLocation();
		FVector End = Start + LeftHandComponent->GetForwardVector() * 1000;
		
		FHitResult HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		
		FCollisionObjectQueryParams ObjectParams;
		ObjectParams.AddObjectTypesToQuery(ECollisionChannel::ECC_PhysicsBody);
		
		bool ObjectHit = GetWorld()->LineTraceSingleByObjectType(HitResult, Start, End, ObjectParams, Params);

		if (ObjectHit)
		{
			HitComponentLeft = HitResult.GetComponent();
			if (HitComponentLeft->IsSimulatingPhysics())
			{
				PickedUpActorLeft = HitResult.GetActor();
				HitComponentLeft->SetSimulatePhysics(false);
				PickedUpActorLeft->AttachToComponent(LeftHeldObjectLocationComponent, FAttachmentTransformRules::SnapToTargetIncludingScale);
				bIsHoldingObjectLeft = true;
			}
		}
	}
	else if (Hand == EControllerHand::Right)
	{
		FVector Start = RightHandComponent->GetComponentLocation();
		FVector End = Start + RightHandComponent->GetForwardVector() * 1000;
		
		FHitResult HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		
		FCollisionObjectQueryParams ObjectParams;
		ObjectParams.AddObjectTypesToQuery(ECollisionChannel::ECC_PhysicsBody);
		
		bool ObjectHit = GetWorld()->LineTraceSingleByObjectType(HitResult, Start, End, ObjectParams, Params);

		if (ObjectHit)
		{
			HitComponentRight = HitResult.GetComponent();
			if (HitComponentRight->IsSimulatingPhysics())
			{
				PickedUpActorRight = HitResult.GetActor();
				HitComponentRight->SetSimulatePhysics(false);
				PickedUpActorRight->AttachToComponent(RightHeldObjectLocationComponent, FAttachmentTransformRules::SnapToTargetIncludingScale);
				bIsHoldingObjectRight = true;
			}
		}
	}
}

void AVRCharacter::DropObject(const EControllerHand Hand)
{
	if (Hand == EControllerHand::Left && IsValid(PickedUpActorLeft))
	{
		const FDetachmentTransformRules TransformRules = FDetachmentTransformRules(EDetachmentRule::KeepWorld, false);
		PickedUpActorLeft->DetachFromActor(TransformRules);
		if (IsValid(HitComponentLeft))
		{
			HitComponentLeft->SetSimulatePhysics(true);
		}
		bIsHoldingObjectLeft = false;
		PickedUpActorLeft = nullptr;
		HitComponentLeft = nullptr;
	}
	else if (Hand == EControllerHand::Right && IsValid(PickedUpActorRight))
	{
		const FDetachmentTransformRules TransformRules = FDetachmentTransformRules(EDetachmentRule::KeepWorld, false);
		PickedUpActorRight->DetachFromActor(TransformRules);
		if (IsValid(HitComponentRight))
		{
			HitComponentRight->SetSimulatePhysics(true);
		}
		bIsHoldingObjectRight = false;
		PickedUpActorRight = nullptr;
		HitComponentRight = nullptr;
	}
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


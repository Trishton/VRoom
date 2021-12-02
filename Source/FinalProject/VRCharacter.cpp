// Fill out your copyright notice in the Description page of Project Settings.

#include "VRCharacter.h"

#include "HeadMountedDisplay.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "MotionControllerComponent.h"
#include "SteamVRChaperoneComponent.h"
#include "PhysicsEngine/PhysicsConstraintComponent.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
AVRCharacter::AVRCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bIsHoldingObjectLeft = false;
	bIsHoldingObjectRight = false;
	TraceLength = 15;
	TraceRadius = 10.f;

	// Set up origin for HUD
	VROriginComponent = CreateDefaultSubobject<USceneComponent>(TEXT("VRCameraOrigin"));
	VROriginComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	// Set up Chaperone
	SteamVRChaperoneComponent = CreateDefaultSubobject<USteamVRChaperoneComponent>(TEXT("SteamVRChaperoneComponent"));
	
	// Set up Camera
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);

	// Set up Head
	HeadSkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HeadMeshComponent"));
	HeadSkeletalMeshComponent->AttachToComponent(CameraComponent, FAttachmentTransformRules::KeepRelativeTransform);
	
	// Set up Left Hand Motion Controller
	LeftHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("LeftHand"));
	LeftHandComponent->SetTrackingSource(EControllerHand::Left);
	LeftHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);

	LeftHandMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("LeftHandStaticMesh"));
	LeftHandMeshComponent->AttachToComponent(LeftHandComponent, FAttachmentTransformRules::KeepRelativeTransform);

	LeftControllerMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftControllerMeshComponent"));
	LeftControllerMeshComponent->AttachToComponent(LeftHandComponent, FAttachmentTransformRules::KeepRelativeTransform);

	LeftPhysicsConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("LeftPhysicsConstraintComponent"));
	LeftPhysicsConstraintComponent->AttachToComponent(LeftControllerMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);

	LeftGrabbingConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("LeftGrabbingConstraintComponent"));
	LeftGrabbingConstraintComponent->AttachToComponent(LeftControllerMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	
	// Set up Right Hand Motion Controller
	RightHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("RightHand"));
	RightHandComponent->SetTrackingSource(EControllerHand::Right);
	RightHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);

	RightHandMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("RightHandStaticMesh"));
	RightHandMeshComponent->AttachToComponent(RightHandComponent, FAttachmentTransformRules::KeepRelativeTransform);

	RightControllerMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightHandMeshComponent"));
	RightControllerMeshComponent->AttachToComponent(RightHandComponent, FAttachmentTransformRules::KeepRelativeTransform);

	RightPhysicsConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("RightPhysicsConstraintComponent"));
	RightPhysicsConstraintComponent->AttachToComponent(RightControllerMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);

	RightGrabbingConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("RightGrabbingConstraintComponent"));
	RightGrabbingConstraintComponent->AttachToComponent(RightControllerMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	
}

void AVRCharacter::PickUpObject(const EControllerHand Hand)
{
	if (Hand == EControllerHand::Left)
	{
		FVector Start = LeftControllerMeshComponent->GetComponentLocation();
		FVector End = Start + LeftControllerMeshComponent->GetForwardVector() * TraceLength;
		
		FHitResult HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		bool bTraceComplex = false;
		const TArray<AActor*> ActorsToIgnore{Cast<AActor>(this)};
		bool bIgnoreSelf = true;
		FCollisionObjectQueryParams ObjectParams;
		ObjectParams.AddObjectTypesToQuery(ECollisionChannel::ECC_PhysicsBody);
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes{};
		ObjectTypes.Add(TEnumAsByte<EObjectTypeQuery>(ECC_PhysicsBody));

		// TODO: Figure out why Sphere trace is not working
		// bool ObjectHit = UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(), Start, End, TraceRadius, ObjectTypes, bTraceComplex, ActorsToIgnore, EDrawDebugTrace::Persistent, HitResult, bIgnoreSelf);
		bool ObjectHit = UKismetSystemLibrary::SphereTraceSingle(GetWorld(), Start, End, TraceRadius, UEngineTypes::ConvertToTraceType(ECC_PhysicsBody), bTraceComplex, ActorsToIgnore, EDrawDebugTrace::ForDuration, HitResult, bIgnoreSelf);
		// bool ObjectHit = GetWorld()->LineTraceSingleByObjectType(HitResult, Start, End, ObjectParams, Params);

		if (ObjectHit)
		{
			HitComponentLeft = HitResult.GetComponent();
			if (HitComponentLeft->IsSimulatingPhysics())
			{
				// HitComponentLeft->SetSimulatePhysics(false);
				LeftGrabbingConstraintComponent->SetConstrainedComponents(LeftHandMeshComponent, TEXT("None"), HitComponentLeft, TEXT("None"));
				bIsHoldingObjectLeft = true;
			}
		}
	}
	else if (Hand == EControllerHand::Right)
	{
		FVector Start = RightControllerMeshComponent->GetComponentLocation();
		FVector End = Start + RightControllerMeshComponent->GetForwardVector() * TraceLength;
		
		FHitResult HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		bool bTraceComplex = false;
		const TArray<AActor*> ActorsToIgnore{Cast<AActor>(this)};
		bool bIgnoreSelf = true;
		FCollisionObjectQueryParams ObjectParams;
		ObjectParams.AddObjectTypesToQuery(ECollisionChannel::ECC_PhysicsBody);
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes{};
		ObjectTypes.Add(TEnumAsByte<EObjectTypeQuery>(ECC_PhysicsBody));
		
		// bool ObjectHit = UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(), Start, End, TraceRadius, ObjectTypes, bTraceComplex, ActorsToIgnore, EDrawDebugTrace::Type::None, HitResult, bIgnoreSelf);
		bool ObjectHit = UKismetSystemLibrary::SphereTraceSingle(GetWorld(), Start, End, TraceRadius, UEngineTypes::ConvertToTraceType(ECC_PhysicsBody), bTraceComplex, ActorsToIgnore, EDrawDebugTrace::ForDuration, HitResult, bIgnoreSelf);
		// bool ObjectHit = GetWorld()->LineTraceSingleByObjectType(HitResult, Start, End, ObjectParams, Params);
		
		if (ObjectHit)
		{
			HitComponentRight = HitResult.GetComponent();
			if (HitComponentRight->IsSimulatingPhysics())
			{
				// HitComponentRight->SetSimulatePhysics(false);
				RightGrabbingConstraintComponent->SetConstrainedComponents(RightHandMeshComponent, TEXT("None"), HitComponentRight, TEXT("None"));
				bIsHoldingObjectRight = true;
			}
		}
	}
}

void AVRCharacter::DropObject(const EControllerHand Hand)
{
	if (Hand == EControllerHand::Left)
	{
		LeftGrabbingConstraintComponent->BreakConstraint();
		// if (IsValid(HitComponentLeft))
		// {
		// 	HitComponentLeft->SetSimulatePhysics(true);
		// }
		bIsHoldingObjectLeft = false;
		PickedUpActorLeft = nullptr;
		HitComponentLeft = nullptr;
	}
	else if (Hand == EControllerHand::Right)
	{
		RightGrabbingConstraintComponent->BreakConstraint();
		// if (IsValid(HitComponentRight))
		// {
		// 	HitComponentRight->SetSimulatePhysics(true);
		// }
		bIsHoldingObjectRight = false;
		PickedUpActorRight = nullptr;
		HitComponentRight = nullptr;
	}
}

// Called when the game starts or when spawned
void AVRCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Set up Physics constraints
	LeftPhysicsConstraintComponent->SetConstrainedComponents(LeftControllerMeshComponent, TEXT("None"), LeftHandMeshComponent, TEXT("None"));
	RightPhysicsConstraintComponent->SetConstrainedComponents(RightControllerMeshComponent, TEXT("None"), RightHandMeshComponent, TEXT("None"));

	// Turn on physics for hands
	LeftHandMeshComponent->SetSimulatePhysics(true);
	RightHandMeshComponent->SetSimulatePhysics(true);
	
	// Set tracking for Standing
	UHeadMountedDisplayFunctionLibrary::SetTrackingOrigin(EHMDTrackingOrigin::Floor);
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


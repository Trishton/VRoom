// Fill out your copyright notice in the Description page of Project Settings.

#include "VRCharacter.h"

#include "HeadMountedDisplay.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "MotionControllerComponent.h"
#include "SteamVRChaperoneComponent.h"
#include "PhysicsEngine/PhysicsConstraintComponent.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AVRCharacter::AVRCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bIsHoldingObjectLeft = false;
	bIsHoldingObjectRight = false;
	TraceLength = 3;
	TraceRadius = 8.f;
	GrabAxis_Left = 0.f;
	GrabAxis_Right = 0.f;
	bReplicates = true;
	bAlwaysRelevant = true;

	// Set up origin for HUD
	VROriginComponent = CreateDefaultSubobject<USceneComponent>(TEXT("VRCameraOrigin"));
	VROriginComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	VROriginComponent->SetIsReplicated(true);

	// Set up Chaperone
	SteamVRChaperoneComponent = CreateDefaultSubobject<USteamVRChaperoneComponent>(TEXT("SteamVRChaperoneComponent"));
	SteamVRChaperoneComponent->SetIsReplicated(true);

	// Set up Camera
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
	CameraComponent->SetIsReplicated(true);

	// Set up Head
	HeadSkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HeadMeshComponent"));
	HeadSkeletalMeshComponent->AttachToComponent(CameraComponent, FAttachmentTransformRules::KeepRelativeTransform);
	HeadSkeletalMeshComponent->SetIsReplicated(true);
	HeadSkeletalMeshComponent->bOwnerNoSee = true; // Hide head from owner

	// Set up Left Hand Motion Controller
	LeftHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("LeftHand"));
	LeftHandComponent->SetTrackingSource(EControllerHand::Left);
	LeftHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
	LeftHandComponent->SetIsReplicated(true);

	// Left Hand Mesh
	LeftHandMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("LeftHandStaticMesh"));
	LeftHandMeshComponent->AttachToComponent(LeftHandComponent, FAttachmentTransformRules::KeepRelativeTransform);
	LeftHandMeshComponent->SetIsReplicated(true);

	// Left Hand Controller Mesh
	LeftControllerMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftControllerMeshComponent"));
	LeftControllerMeshComponent->AttachToComponent(LeftHandComponent, FAttachmentTransformRules::KeepRelativeTransform);
	LeftControllerMeshComponent->SetIsReplicated(true);

	// Left Hand (Wrist) Physics Constraint
	LeftPhysicsConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(
		TEXT("LeftPhysicsConstraintComponent"));
	LeftPhysicsConstraintComponent->AttachToComponent(LeftControllerMeshComponent,
	                                                  FAttachmentTransformRules::KeepRelativeTransform);
	LeftPhysicsConstraintComponent->SetIsReplicated(true);

	// Left Hand Grabbing Physics Constraint
	LeftGrabbingConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(
		TEXT("LeftGrabbingConstraintComponent"));
	LeftGrabbingConstraintComponent->AttachToComponent(LeftControllerMeshComponent,
	                                                   FAttachmentTransformRules::KeepRelativeTransform);
	LeftGrabbingConstraintComponent->SetIsReplicated(true);

	// Set up Right Hand Motion Controller
	RightHandComponent = CreateDefaultSubobject<UMotionControllerComponent>(TEXT("RightHand"));
	RightHandComponent->SetTrackingSource(EControllerHand::Right);
	RightHandComponent->AttachToComponent(VROriginComponent, FAttachmentTransformRules::KeepRelativeTransform);
	RightHandComponent->SetIsReplicated(true);

	// Right Hand Mesh Component
	RightHandMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("RightHandStaticMesh"));
	RightHandMeshComponent->AttachToComponent(RightHandComponent, FAttachmentTransformRules::KeepRelativeTransform);
	RightHandMeshComponent->SetIsReplicated(true);

	// Right Hand Controller Mesh
	RightControllerMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightHandMeshComponent"));
	RightControllerMeshComponent->AttachToComponent(RightHandComponent,
	                                                FAttachmentTransformRules::KeepRelativeTransform);
	RightControllerMeshComponent->SetIsReplicated(true);

	// Right Hand (Wrist) Physics Constraint
	RightPhysicsConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(
		TEXT("RightPhysicsConstraintComponent"));
	RightPhysicsConstraintComponent->AttachToComponent(RightControllerMeshComponent,
	                                                   FAttachmentTransformRules::KeepRelativeTransform);
	RightPhysicsConstraintComponent->SetIsReplicated(true);

	// Right Hand Grabbing Constraint
	RightGrabbingConstraintComponent = CreateDefaultSubobject<UPhysicsConstraintComponent>(
		TEXT("RightGrabbingConstraintComponent"));
	RightGrabbingConstraintComponent->AttachToComponent(RightControllerMeshComponent,
	                                                    FAttachmentTransformRules::KeepRelativeTransform);
	RightGrabbingConstraintComponent->SetIsReplicated(true);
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

		bool ObjectHit = UKismetSystemLibrary::SphereTraceSingle(GetWorld(), Start, End, TraceRadius,
		                                                         UEngineTypes::ConvertToTraceType(ECC_PhysicsBody),
		                                                         bTraceComplex, ActorsToIgnore, EDrawDebugTrace::None,
		                                                         HitResult, bIgnoreSelf);
		if (ObjectHit)
		{
			HitComponentLeft = HitResult.GetComponent();
			if (HitComponentLeft->IsSimulatingPhysics())
			{
				LeftGrabbingConstraintComponent->SetConstrainedComponents(
					LeftHandMeshComponent, TEXT("None"), HitComponentLeft, TEXT("None"));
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

		bool ObjectHit = UKismetSystemLibrary::SphereTraceSingle(GetWorld(), Start, End, TraceRadius,
		                                                         UEngineTypes::ConvertToTraceType(ECC_PhysicsBody),
		                                                         bTraceComplex, ActorsToIgnore, EDrawDebugTrace::None,
		                                                         HitResult, bIgnoreSelf);

		if (ObjectHit)
		{
			HitComponentRight = HitResult.GetComponent();
			if (HitComponentRight->IsSimulatingPhysics())
			{
				RightGrabbingConstraintComponent->SetConstrainedComponents(
					RightHandMeshComponent, TEXT("None"), HitComponentRight, TEXT("None"));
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
		bIsHoldingObjectLeft = false;
		PickedUpActorLeft = nullptr;
		HitComponentLeft = nullptr;
	}
	else if (Hand == EControllerHand::Right)
	{
		RightGrabbingConstraintComponent->BreakConstraint();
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
	LeftPhysicsConstraintComponent->SetConstrainedComponents(LeftControllerMeshComponent, TEXT("None"),
	                                                         LeftHandMeshComponent, TEXT("None"));
	RightPhysicsConstraintComponent->SetConstrainedComponents(RightControllerMeshComponent, TEXT("None"),
	                                                          RightHandMeshComponent, TEXT("None"));

	// Turn on physics for hands
	LeftHandMeshComponent->SetSimulatePhysics(true);
	RightHandMeshComponent->SetSimulatePhysics(true);

	// Set tracking for Standing
	UHeadMountedDisplayFunctionLibrary::SetTrackingOrigin(EHMDTrackingOrigin::Floor);
}

void AVRCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	// DOREPLIFETIME(AVRCharacter, CameraComponent);
	// DOREPLIFETIME(AVRCharacter, VROriginComponent);
	// DOREPLIFETIME(AVRCharacter, SteamVRChaperoneComponent);
	// DOREPLIFETIME(AVRCharacter, LeftHandComponent);
	// DOREPLIFETIME(AVRCharacter, RightHandComponent);
	// DOREPLIFETIME(AVRCharacter, HeadSkeletalMeshComponent);
	// DOREPLIFETIME(AVRCharacter, LeftHandMeshComponent);
	// DOREPLIFETIME(AVRCharacter, RightHandMeshComponent);
	// DOREPLIFETIME(AVRCharacter, LeftControllerMeshComponent);
	// DOREPLIFETIME(AVRCharacter, RightControllerMeshComponent);
	// DOREPLIFETIME(AVRCharacter, LeftPhysicsConstraintComponent);
	// DOREPLIFETIME(AVRCharacter, RightPhysicsConstraintComponent);
	// DOREPLIFETIME(AVRCharacter, LeftGrabbingConstraintComponent);
	// DOREPLIFETIME(AVRCharacter, RightGrabbingConstraintComponent);
	DOREPLIFETIME(AVRCharacter, PickedUpActorLeft);
	DOREPLIFETIME(AVRCharacter, PickedUpActorRight);
	DOREPLIFETIME(AVRCharacter, HitComponentLeft);
	DOREPLIFETIME(AVRCharacter, HitComponentRight);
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

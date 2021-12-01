// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "ButtonActor.h"
//#include "PickupKey.h"
//#include "Lever.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Enable double jumping
	JumpMaxCount = 2;

	// set our turn rates for input
	BaseTurnRate = 45.f;
	BaseLookUpRate = 45.f;
	bSprintEnabled = true;
	RunningSpeed = 600.f;
	WalkingSpeed = 200.f;

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f); // ...at this rotation rate
	GetCharacterMovement()->JumpZVelocity = 600.f;
	GetCharacterMovement()->AirControl = 0.2f;
	GetCharacterMovement()->MaxWalkSpeed = RunningSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = WalkingSpeed;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	// Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Create Holding Component
	HoldingComponent = CreateDefaultSubobject<USceneComponent>(TEXT("HoldingComponent"));
	HoldingComponent->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	HoldingComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	//CurrentItem = NULL;
	bHoldingItem = false;
}

void APlayerCharacter::Move(float value)
{
	if (CanPerformAction(ECharacterActionStateEnum::MOVE))
	{
		ApplyMovement(value);
		UpdateAction(ECharacterActionStateEnum::MOVE);
	}
}

void APlayerCharacter::ApplyMovement(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void APlayerCharacter::Strafe(float value)
{
	if (CanPerformAction(ECharacterActionStateEnum::MOVE))
	{
		ApplyStrafe(value);
		UpdateAction(ECharacterActionStateEnum::MOVE);
	}
}

void APlayerCharacter::ApplyStrafe(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		// find out which way is right
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get right vector 
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		// add movement in that direction
		AddMovementInput(Direction, Value);
	}
}

void APlayerCharacter::Turn(float value)
{
	AddControllerYawInput(value);
}

void APlayerCharacter::TurnForward()
{
	ApplyMovement(0.1f);
}

void APlayerCharacter::LookUp(float value)
{
	AddControllerPitchInput(value);
}

void APlayerCharacter::JumpBegin()
{
	if (CanPerformAction(ECharacterActionStateEnum::JUMP))
	{
		Jump();
		UpdateAction(ECharacterActionStateEnum::JUMP);
	}
}

void APlayerCharacter::SprintToggle()
{
	bSprintEnabled = !bSprintEnabled;
	if (bSprintEnabled)
	{
		GetCharacterMovement()->MaxWalkSpeed = RunningSpeed;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkingSpeed;
	}
}

void APlayerCharacter::CrouchBegin()
{
	if (CanPerformAction(ECharacterActionStateEnum::CROUCH))
	{
		Crouch();
		UpdateAction(ECharacterActionStateEnum::CROUCH);
	}
}


void APlayerCharacter::OnPickup()
{
	/*
	TArray<AActor*> OverlappingActors;
	GetCapsuleComponent()->GetOverlappingActors(OverlappingActors);
	for (AActor* actor : OverlappingActors) {
		if (actor->IsA(APickupKey::StaticClass())) {
			CurrentItem = Cast<APickupKey>(actor);
		}
	}
	if (CurrentItem)
	{
		if (CanPerformAction(ECharacterActionStateEnum::PICKUP))
		{
			UpdateAction(ECharacterActionStateEnum::PICKUP);
			bHoldingItem = !bHoldingItem;
			CurrentItem->Pickup();

			if (!bHoldingItem)
			{
				CurrentItem = nullptr;
			}
		}
	}
	*/
}

void APlayerCharacter::ButtonPush()
{
	/*TArray<AActor*> OverlappingActors;
	GetCapsuleComponent()->GetOverlappingActors(OverlappingActors);
	for (AActor* actor : OverlappingActors) {
		if (actor->IsA(AButtonActor::StaticClass())) {
			actor->
		}
	}*/
}

void APlayerCharacter::CrouchEnd()
{
	if (CanPerformAction(ECharacterActionStateEnum::IDLE))
	{
		UnCrouch();
		UpdateAction(ECharacterActionStateEnum::IDLE);
	}
}

void APlayerCharacter::Interact(float InteractTimeout)
{
	//OnPickup();
	//PullLever(InteractTimeout);
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

// If a lever is around character, update state
void APlayerCharacter::PullLever(float InteractTimeout)
{
	/*
	TArray<AActor*> OverlappingActors;
	ALever * Lever = nullptr;
	GetCapsuleComponent()->GetOverlappingActors(OverlappingActors);
	for (AActor* actor : OverlappingActors)
	{
		if (actor->IsA(ALever::StaticClass()))
		{
			Lever = Cast<ALever>(actor);
			break;
		}
	}

	if (Lever)
	{
		if (!Lever->activated && CanPerformAction(ECharacterActionStateEnum::PULLING))
		{
			UpdateAction(ECharacterActionStateEnum::PULLING);
			FTimerHandle InteractTimerHandle;
			GetWorldTimerManager().SetTimer(InteractTimerHandle, Lever, &ALever::PlayerEnter, InteractTimeout, false);
		}
	}
	*/
}

void APlayerCharacter::InteractionEnded()
{
	UpdateAction(ECharacterActionStateEnum::IDLE);
}

bool APlayerCharacter::CanPerformAction(ECharacterActionStateEnum UpdatedAction)
{
	switch (CurrentActionState)
	{
		// Always transition if idle
	case ECharacterActionStateEnum::IDLE:
		return true;
	case ECharacterActionStateEnum::JUMP:
		// If jumping, only transition to idle check
		if (UpdatedAction == ECharacterActionStateEnum::IDLE || UpdatedAction == ECharacterActionStateEnum::JUMP || UpdatedAction == ECharacterActionStateEnum::MOVE)
			return true;
		return false;
	case ECharacterActionStateEnum::MOVE:
		// If moving, transition to any state except Pickup or Pulling
		if (UpdatedAction == ECharacterActionStateEnum::PICKUP || UpdatedAction == ECharacterActionStateEnum::PULLING)
			return false;
		return true;
	case ECharacterActionStateEnum::CROUCH:
		// If crouching, transition to any state except jumping
		if (UpdatedAction == ECharacterActionStateEnum::JUMP)
			return false;
		return true;
	case ECharacterActionStateEnum::PICKUP:
		// If interacting, only transition to idle or crouch if pickup is available
		if (UpdatedAction == ECharacterActionStateEnum::IDLE || UpdatedAction == ECharacterActionStateEnum::CROUCH)
			return true;
		return false;
	case ECharacterActionStateEnum::PULLING:
		// If pulling, only transition to idle if lever is available
		if (UpdatedAction == ECharacterActionStateEnum::IDLE)
			return true;
		return false;
	default:
		return false; // Block by default
	}
}

void APlayerCharacter::UpdateAction(ECharacterActionStateEnum NewAction)
{
	switch (NewAction)
	{
	case ECharacterActionStateEnum::IDLE:
	case ECharacterActionStateEnum::MOVE:
		// Special Case: Idle and Move should check if idle or moving
		if (GetVelocity().IsNearlyZero())
		{
			CurrentActionState = ECharacterActionStateEnum::IDLE;
		}
		else
		{
			CurrentActionState = ECharacterActionStateEnum::MOVE;
		}
		break;
	default:
		// Everything else should update state normally
		CurrentActionState = NewAction;
	}
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

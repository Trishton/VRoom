// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "ButtonActor.h"
#include "PowerUpSpeedActor.h"
#include "PowerUpHighJumpActor.h"
#include "PowerUpMaxJumpActor.h"
#include "StunGrenadeActor.h"

float one_second = 1.f;

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Boolean to tell us if we are currently stunned
	bStunned = false;

	// Enable double jumping
	JumpMaxCount = 2;

	// set our turn rates for input
	BaseTurnRate = 45.f;
	BaseLookUpRate = 45.f;
	RunningSpeed = 600.f;
	WalkingSpeed = 200.f;
	JumpZVelocity = 600.f;

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f); // ...at this rotation rate
	GetCharacterMovement()->JumpZVelocity = JumpZVelocity;
	GetCharacterMovement()->AirControl = 0.5f;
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
	if (CanPerformAction(ECharacterActionStateEnum::MOVE) && !bStunned)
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
	if (CanPerformAction(ECharacterActionStateEnum::MOVE) && !bStunned)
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

void APlayerCharacter::CrouchBegin()
{
	if (CanPerformAction(ECharacterActionStateEnum::CROUCH))
	{
		Crouch();
		UpdateAction(ECharacterActionStateEnum::CROUCH);
	}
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

void APlayerCharacter::ConsumePowerUp()
{
	TArray<AActor*> OverlappingActors;
	GetCapsuleComponent()->GetOverlappingActors(OverlappingActors);
	for (AActor* actor : OverlappingActors) {
		if (actor->IsA(APowerUpSpeedActor::StaticClass())) {
			if (RunningSpeed == 600.f) {
				actor->Destroy();
				RunningSpeed = RunningSpeed + 400.f;
				GetCharacterMovement()->MaxWalkSpeed = RunningSpeed;
				GetWorldTimerManager().SetTimer(PowerUpSpeedTimerHandle, this, &APlayerCharacter::PowerUpEnded, 5.f, false);
			}
		}
		else if (actor->IsA(APowerUpHighJumpActor::StaticClass())) {
			if (JumpZVelocity == 600.f) {
				actor->Destroy();
				JumpZVelocity = JumpZVelocity + 300.f;
				GetCharacterMovement()->JumpZVelocity = JumpZVelocity;
				GetWorldTimerManager().SetTimer(PowerUpHighJumpTimerHandle, this, &APlayerCharacter::PowerUpEnded, 5.f, false);
			}
		}
		else if (actor->IsA(APowerUpMaxJumpActor::StaticClass())) {
			if (JumpMaxCount == 2) {
				actor->Destroy();
				JumpMaxCount = 3;
				GetWorldTimerManager().SetTimer(PowerUpMaxJumpTimerHandle, this, &APlayerCharacter::PowerUpEnded, 5.f, false);
			}
		}
		// is actually a debuff, but similar code so does the trick
		else if (actor->IsA(AStunGrenadeActor::StaticClass())) {
			if (!bStunned) {
				bStunned = true;
				actor->Destroy();
				GetWorldTimerManager().SetTimer(StunTimerHandle, this, &APlayerCharacter::StunEnded, 3.f, false);
			}
		}
	}
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	FString pie_name = "UEDPIE_0_Level1VR";
	FString actual_name = "Level1VR"; 

	if (GetWorld()->GetMapName() == "UEDPIE_0_Level2VR" || GetWorld()->GetMapName() == "Level2VR") {
		Minutes = 2.f;
		Seconds = 5.f;
	}
	else if (GetWorld()->GetMapName() == "UEDPIE_0_Level1VR" || GetWorld()->GetMapName() == "Level1VR") {
		Minutes = 1.f;
		Seconds = 35.f;
	}

	bStunned = true;
	GetWorldTimerManager().SetTimer(StunTimerHandle, this, &APlayerCharacter::StunEnded, 5.f, false);
}

void APlayerCharacter::InteractionEnded()
{
	UpdateAction(ECharacterActionStateEnum::IDLE);
}

void APlayerCharacter::PowerUpEnded()
{
	if (RunningSpeed != 600.f) {
		RunningSpeed = 600.f;
		GetCharacterMovement()->MaxWalkSpeed = RunningSpeed;
	}
	else if (JumpZVelocity != 600.f) {
		JumpZVelocity = 600.f;
		GetCharacterMovement()->JumpZVelocity = JumpZVelocity;
	}
	else if (JumpMaxCount != 2) {
		JumpMaxCount = 2;
	}
	
}

void APlayerCharacter::StunEnded()
{
	bStunned = false;
}

void APlayerCharacter::UpdateTimer()
{
	//// Name of level where Timer shows up
	/*FString pie_name = "UEDPIE_0_RaceMap";
	FString actual_name = "Cave";*/
	
	/*if (GetWorld()->GetMapName() == pie_name || GetWorld()->GetMapName() == actual_name) {
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Red, *GetWorld()->GetMapName());
		Seconds = Seconds - 1.0;
		if (Seconds == -1.f) {
			Minutes--;
			Seconds = 59;
		}
	}*/

	// GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Red, *GetWorld()->GetMapName());
	Seconds = Seconds - 1.0;
	if (Seconds == -1.f) {
		Minutes--;
		Seconds = 59;
	}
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

	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &APlayerCharacter::UpdateTimer, one_second, true);
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ConsumePowerUp();
}

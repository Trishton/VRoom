// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerController.h"
#include "PlayerCharacter.h"

// Sets default values
ACustomPlayerController::ACustomPlayerController()
{

}

void ACustomPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	check(InputComponent);
	InteractTimeout = 0.1;

	// bind axis mappings to Input functions
	InputComponent->BindAxis("MoveForward", this, &ACustomPlayerController::MoveForward);
	InputComponent->BindAxis("MoveRight", this, &ACustomPlayerController::MoveRight);
	InputComponent->BindAxis("LookUp", this, &ACustomPlayerController::LookUp);
	InputComponent->BindAxis("Turn", this, &ACustomPlayerController::Turn);

	// bind action mappings to Input functions
	InputComponent->BindAction("TurnForward", IE_Pressed, this, &ACustomPlayerController::TurnForward);
	InputComponent->BindAction("Jump", IE_Pressed, this, &ACustomPlayerController::Jump);
	InputComponent->BindAction("Jump", IE_Released, this, &ACustomPlayerController::JumpRelease);
	InputComponent->BindAction("Interact", IE_Pressed, this, &ACustomPlayerController::Interact);
	InputComponent->BindAction("Crouch", IE_Pressed, this, &ACustomPlayerController::Crouch);
	InputComponent->BindAction("Crouch", IE_Released, this, &ACustomPlayerController::EndCrouch);
	InputComponent->BindAction("RunToggle", IE_Pressed, this, &ACustomPlayerController::RunToggle);
	InputComponent->BindAction("Pickup", IE_Pressed, this, &ACustomPlayerController::Pickup);
}

void ACustomPlayerController::MoveForward(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Move(value);
	}
}

void ACustomPlayerController::MoveRight(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Strafe(value);
	}
}

void ACustomPlayerController::LookUp(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->LookUp(value);
	}
}

void ACustomPlayerController::Turn(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Turn(value);
	}
}

void ACustomPlayerController::TurnForward()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->TurnForward();
	}
}

void ACustomPlayerController::Jump()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->JumpBegin();
	}
}

void ACustomPlayerController::JumpRelease()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		//character->JumpRelease();
	}
}

void ACustomPlayerController::Crouch()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->CrouchBegin();
	}
}

void ACustomPlayerController::EndCrouch()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->CrouchEnd();
	}
}

void ACustomPlayerController::Interact()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Interact(InteractTimeout);
		GetWorldTimerManager().SetTimer(InteractTimerHandle, character, &APlayerCharacter::InteractionEnded, InteractTimeout, false);
	}
}

void ACustomPlayerController::RunToggle()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->SprintToggle();
	}
}

void ACustomPlayerController::Pickup()
{
	/*
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		GEngine->AddOnScreenDebugMessage(0, 3.f, FColor::Red, TEXT("Performing Pickup"));
		character->OnPickup();
	}
	*/
}
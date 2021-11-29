// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CustomPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class FINALPROJECT_API ACustomPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ACustomPlayerController();

protected:

	// Set up input bindings for this player controller
	virtual void SetupInputComponent() override;

	UPROPERTY()
	FTimerHandle InteractTimerHandle;

	UPROPERTY(BlueprintReadWrite)
	float InteractTimeout;
	
	UFUNCTION()
		void MoveForward(float value);
	UFUNCTION()
		void MoveRight(float value);
	UFUNCTION()
		void LookUp(float value);
	UFUNCTION()
		void Turn(float value);
	UFUNCTION()
		void TurnForward();

	UFUNCTION()
		void Jump();
	UFUNCTION()
		void JumpRelease();
	UFUNCTION()
		void Crouch();
	UFUNCTION()
		void EndCrouch();
	UFUNCTION()
		void Interact();
	UFUNCTION()
		void RunToggle();
	UFUNCTION()
		void Pickup();

	UFUNCTION()
		void PickUpRight();
	UFUNCTION()
		void PickUpLeft();
	UFUNCTION()
		void DropRight();
	UFUNCTION()
		void DropLeft();
};

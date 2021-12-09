// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

UENUM(BlueprintType)
enum class ECharacterActionStateEnum : uint8
{
	IDLE UMETA(DisplayName = "Idling"),
	MOVE UMETA(DisplayName = "Moving"),
	CROUCH UMETA(DisplayName = "Crouching"),
	JUMP UMETA(DisplayName = "Jumping"),
	PICKUP UMETA(DisplayName = "Picking Up"),
	PULLING UMETA(DiplayName = "Pulling")
};

UCLASS()
class FINALPROJECT_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()
	/** Camera boom positioning the camera behind the character */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;
	
	/** Holding Component */
	UPROPERTY(EditAnywhere)
	class USceneComponent* HoldingComponent;


public:
	// Sets default values for this character's properties
	// NOTE: Input bindings are all handled by the script CustomPlayerController.

	APlayerCharacter();

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	/* Pickupable item */
	/*
	UPROPERTY(EditAnywhere)
		class APickupKey* CurrentItem;
	*/

	/** Base turn rate, in deg/sec. Other scaling may affect final turn rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	float BaseTurnRate;

	/** Base look up/down rate, in deg/sec. Other scaling may affect final rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	float BaseLookUpRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	float RunningSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	float WalkingSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
		float JumpZVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
		APlayerController* PC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
		bool bStunned;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Timer")
		float Minutes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Timer")
		float Seconds;

	UFUNCTION(BlueprintCallable)
	void Move(float value);

	UFUNCTION(BlueprintCallable)
	void Strafe(float value);

	UFUNCTION(BlueprintCallable)
	void Turn(float value);

	UFUNCTION(BlueprintCallable)
	void LookUp(float value);

	UFUNCTION(BlueprintCallable)
	void JumpBegin();

	UFUNCTION(BlueprintCallable)
	void CrouchBegin();

	UFUNCTION(BlueprintCallable)
		void ButtonPush();

	UFUNCTION(BlueprintCallable)
	void CrouchEnd();

	UFUNCTION(BlueprintCallable)
	void Interact(float InteractTimeout);

	UFUNCTION(BlueprintCallable)
		void ConsumePowerUp();

	UFUNCTION()
	void InteractionEnded();

	UFUNCTION()
	void PowerUpEnded();

	UFUNCTION()
		void StunEnded();

	UFUNCTION(BlueprintCallable)
		void UpdateTimer();

	FTimerHandle PowerUpSpeedTimerHandle;
	FTimerHandle PowerUpMaxJumpTimerHandle;
	FTimerHandle PowerUpHighJumpTimerHandle;
	FTimerHandle StunTimerHandle;
	FTimerHandle TimerHandle;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ECharacterActionStateEnum CurrentActionState;

	UFUNCTION(BlueprintCallable)
	void ApplyMovement(float Value);

	UFUNCTION(BlueprintCallable)
	void ApplyStrafe(float Value);

	UFUNCTION(BlueprintCallable)
	bool CanPerformAction(ECharacterActionStateEnum UpdatedAction);

	UFUNCTION(BlueprintCallable)
	void UpdateAction(ECharacterActionStateEnum NewAction);

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	bool bHoldingItem;
	FHitResult Hit;
	FVector HoldingComp;
};

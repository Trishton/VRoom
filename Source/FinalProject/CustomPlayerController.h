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

	FORCEINLINE UClass* GetPlayerPawnClass() const { return MyPawnClass; }
protected:

	// Set up input bindings for this player controller
	virtual void SetupInputComponent() override;

	virtual void BeginPlay() override;

	UPROPERTY()
	FTimerHandle InteractTimerHandle;

	UPROPERTY(BlueprintReadWrite)
	float InteractTimeout;

	UPROPERTY(Replicated)
	TSubclassOf<APawn> MyPawnClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Custom Player Controller")
	TSubclassOf<APawn> PawnToUseA;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Custom Player Controller")
	TSubclassOf<APawn> PawnToUseB;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Replicated)
	bool bSpawnAsHMD;

	UFUNCTION(Reliable, Client)
	void DeterminePawnClass();
	virtual void DeterminePawnClass_Implementation();

	UFUNCTION(Reliable, Server, WithValidation)
	virtual void ServerSetPawn(TSubclassOf<APawn> InPawnClass);
	virtual void ServerSetPawn_Implementation(TSubclassOf<APawn> InPawnClass);
	virtual bool ServerSetPawn_Validate(TSubclassOf<APawn> InPawnClass);

	UFUNCTION(Reliable, NetMulticast, WithValidation)
	virtual void MulticastSetPawn(TSubclassOf<APawn> InPawnClass);
	virtual void MulticastSetPawn_Implementation(TSubclassOf<APawn> InPawnClass);
	virtual bool MulticastSetPawn_Validate(TSubclassOf<APawn> InPawnClass);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION()
		void MoveForward(float value);
	UFUNCTION()
		void MoveRight(float value);
	UFUNCTION()
		void LookUp(float value);
	UFUNCTION()
		void Turn(float value);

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
		void Pickup();

	UFUNCTION()
		void PickUpRight();
	UFUNCTION()
		void PickUpLeft();
	UFUNCTION()
		void DropRight();
	UFUNCTION()
		void DropLeft();
	UFUNCTION()
		void GrabAxisLeft(float Value);
	UFUNCTION()
		void GrabAxisRight(float Value);
};

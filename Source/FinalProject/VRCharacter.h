// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SteamVRChaperoneComponent.h"
#include "VRCharacter.generated.h"

UCLASS()
class FINALPROJECT_API AVRCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UCameraComponent* CameraComponent;
 
	// Component to specify origin for the HMD
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* VROriginComponent;
 
	UPROPERTY(EditDefaultsOnly, Category = "VR")
	bool bPositionalHeadTracking;

	UPROPERTY(VisibleAnywhere, Category = "VR")
	bool bIsHoldingObjectLeft;

	UPROPERTY(VisibleAnywhere, Category = "VR")
	bool bIsHoldingObjectRight;

	// VR Chaperone
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class USteamVRChaperoneComponent* SteamVRChaperone;
 
	// Motion Controllers
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UMotionControllerComponent* LeftHandComponent;
 
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UMotionControllerComponent* RightHandComponent;

	// Static Mesh for hands
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	UStaticMeshComponent* LeftHandMeshComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	UStaticMeshComponent* RightHandMeshComponent;
	
	// Held Object Location Storage
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	USceneComponent* LeftHeldObjectLocationComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	USceneComponent* RightHeldObjectLocationComponent;

	UPROPERTY(EditDefaultsOnly, Category = "VR")
	AActor* PickedUpActorLeft;

	UPROPERTY(EditDefaultsOnly, Category = "VR")
	AActor* PickedUpActorRight;

	UPROPERTY(EditDefaultsOnly, Category = "VR")
	UPrimitiveComponent* HitComponentLeft;

	UPROPERTY(EditDefaultsOnly, Category = "VR")
	UPrimitiveComponent* HitComponentRight;
	
public:
	// Sets default values for this character's properties
	AVRCharacter();

	// Pick up object with specified hand
	UFUNCTION(BlueprintCallable)
	void PickUpObject(const EControllerHand Hand);

	// Drop Object held by specified hand
	UFUNCTION(BlueprintCallable)
	void DropObject(const EControllerHand Hand);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};

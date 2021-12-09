// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VRCharacter.generated.h"

UCLASS()
class FINALPROJECT_API AVRCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, Replicated, Category = "Components")
	class UCameraComponent* CameraComponent;

	// Component to specify origin for the HMD
	UPROPERTY(VisibleAnywhere, Replicated, Category = "Components")
	USceneComponent* VROriginComponent;

	UPROPERTY(EditDefaultsOnly, Category = "VR")
	bool bPositionalHeadTracking;

	UPROPERTY(VisibleAnywhere, Category = "VR")
	bool bIsHoldingObjectLeft;

	UPROPERTY(VisibleAnywhere, Category = "VR")
	bool bIsHoldingObjectRight;

	UPROPERTY(EditDefaultsOnly, Category = "VR")
	int TraceLength;

	UPROPERTY(EditDefaultsOnly, Category = "VR")
	float TraceRadius;

	// VR Chaperone - Might not need
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class USteamVRChaperoneComponent* SteamVRChaperoneComponent;

	// Motion Controllers
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UMotionControllerComponent* LeftHandComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UMotionControllerComponent* RightHandComponent;

	// Skeletal Mesh for head
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	USkeletalMeshComponent* HeadSkeletalMeshComponent;

	// Skeletal Mesh for hands
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	USkeletalMeshComponent* LeftHandMeshComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	USkeletalMeshComponent* RightHandMeshComponent;

	// Mesh for Wrists
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	UStaticMeshComponent* LeftControllerMeshComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	UStaticMeshComponent* RightControllerMeshComponent;

	// Wrist-Hand Constraint
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UPhysicsConstraintComponent* LeftPhysicsConstraintComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UPhysicsConstraintComponent* RightPhysicsConstraintComponent;

	// Hand-Item Constraint
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UPhysicsConstraintComponent* LeftGrabbingConstraintComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class UPhysicsConstraintComponent* RightGrabbingConstraintComponent;

	// Held Object Location Storage
	UPROPERTY(VisibleAnywhere, Replicated, Category = "VR")
	AActor* PickedUpActorLeft;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "VR")
	AActor* PickedUpActorRight;

	UPROPERTY(VisibleAnywhere, Replicated, Category = "VR")
	UPrimitiveComponent* HitComponentLeft;

	UPROPERTY(EditDefaultsOnly, Replicated, Category = "VR")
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

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "VR")
	float GrabAxis_Left;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "VR")
	float GrabAxis_Right;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};

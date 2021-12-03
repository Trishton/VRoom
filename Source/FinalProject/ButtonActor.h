// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "ButtonActor.generated.h"

class UCurveFloat;

UCLASS()
class FINALPROJECT_API AButtonActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AButtonActor();

	FORCEINLINE class UStaticMeshComponent* GetMeshComponent() const { return MeshComponent; }
	FORCEINLINE class USphereComponent* GetTriggerComponent() const { return TriggerComponent; }

	UFUNCTION()
		void TimelineProgress(float Value);


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		class UStaticMeshComponent* MeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		class USphereComponent* TriggerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FTransform StartTransform;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FTransform EndTransform;

	UFUNCTION(BlueprintCallable) void PushButton();

	FTimeline ButtonPush;
	UPROPERTY(EditAnywhere, Category = "Timeline")
		UCurveFloat* CurveFloat;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

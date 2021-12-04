// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FFLevelTransition.generated.h"

class UBoxComponent;

UCLASS()
class FINALPROJECT_API AFFLevelTransition : public AActor
{
	GENERATED_BODY()
	
public:
	// Sets default values for this actor's properties
	AFFLevelTransition();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		USceneComponent* RootSceneComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		UBoxComponent* TriggerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FName MapToLoad;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
		FString MapURL;

	UFUNCTION()
		void PlayerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(Server, Reliable)
		void Server_ChangeLevel();
	void Server_ChangeLevel_Implementation();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

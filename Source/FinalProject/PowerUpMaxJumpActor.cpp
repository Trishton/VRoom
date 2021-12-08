// Fill out your copyright notice in the Description page of Project Settings.


#include "PowerUpMaxJumpActor.h"
#include "Components/SphereComponent.h"

// Sets default values
APowerUpMaxJumpActor::APowerUpMaxJumpActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	TriggerComponent = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerComponent"));
	TriggerComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

// Called when the game starts or when spawned
void APowerUpMaxJumpActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APowerUpMaxJumpActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


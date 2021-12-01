// Fill out your copyright notice in the Description page of Project Settings.


#include "ButtonActor.h"
#include "Components/SphereComponent.h"

// Sets default values
AButtonActor::AButtonActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	TriggerComponent = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerComponent"));
	TriggerComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);


}

void AButtonActor::TimelineProgress(float Value)
{
	// FTransform NewTransform = FMath::Lerp(StartTransform, EndTransform, Value);
	// SetActorTransform(EndTransform);
}

// Called when the game starts or when spawned
void AButtonActor::BeginPlay()
{
	Super::BeginPlay();
	
	StartTransform = RootComponent->GetRelativeTransform();
	FVector newLoc = StartTransform.GetLocation() - FVector(0, 0, 10);
	EndTransform = FTransform(StartTransform.GetRotation(), newLoc, StartTransform.GetScale3D());

	if (CurveFloat) {
		FOnTimelineFloat TimelineProgress;
		TimelineProgress.BindUFunction(this, FName("TimelineProgress"));
		ButtonPush.AddInterpFloat(CurveFloat, TimelineProgress);
		ButtonPush.SetLooping(false);

		ButtonPush.PlayFromStart();
	}
}

void AButtonActor::PushButton()
{
	
}

// Called every frame
void AButtonActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ButtonPush.TickTimeline(DeltaTime);
}


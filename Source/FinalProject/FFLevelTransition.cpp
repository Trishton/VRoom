// Fill out your copyright notice in the Description page of Project Settings.


#include "FFLevelTransition.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "FinalProjectGameModeBase.h"

// DONT FORGET to change the "include x_GameModeBase.h" to the current project's.

// Sets default values
AFFLevelTransition::AFFLevelTransition()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	RootComponent = RootSceneComponent;

	TriggerComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerComponent"));
	TriggerComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	TriggerComponent->SetRelativeScale3D(FVector(3.0f, 3.0f, 3.0f));
}

// Called when the game starts or when spawned
void AFFLevelTransition::BeginPlay()
{
	Super::BeginPlay();

	TriggerComponent->OnComponentBeginOverlap.AddDynamic(this, &AFFLevelTransition::PlayerEnter);
}

void AFFLevelTransition::Server_ChangeLevel_Implementation()
{
	GetWorld()->ServerTravel(MapURL);
}

// Called every frame
void AFFLevelTransition::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFFLevelTransition::PlayerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	if (HasAuthority())
	{
		GetWorld()->ServerTravel(MapURL);
	}
	else
	{
		Server_ChangeLevel();
	}
}


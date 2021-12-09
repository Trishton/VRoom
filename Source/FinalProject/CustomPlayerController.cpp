// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerController.h"

#include "DesktopPlayerStart.h"
#include "FinalProjectGameMode.h"
#include "PlayerCharacter.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "VRCharacter.h"
#include "VRPlayerStart.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

// Sets default values
ACustomPlayerController::ACustomPlayerController()
{
	// Set pawnA to VR Character
	static ConstructorHelpers::FObjectFinder<UClass> VRPawnBPClass(
		TEXT("Class'/Game/Blueprints/VRCharacterBP.VRCharacterBP_C'"));
	
	if (VRPawnBPClass.Object)
	{
		// VR Character BP
		PawnToUseA = VRPawnBPClass.Object;
	}
	else
	{
		PawnToUseA = AVRCharacter::StaticClass();
	}
	
	
	// Set Pawn B to Desktop Player
	static ConstructorHelpers::FObjectFinder<UClass> DesktopPawnBPClass(TEXT("Class'/Game/Blueprints/PlayerCharacterBPTemp.PlayerCharacterBPTemp_C'"));
	
	if (DesktopPawnBPClass.Object)
	{
		// Desktop Character BP
		PawnToUseB = DesktopPawnBPClass.Object;
	}
	else
	{
		PawnToUseB = APlayerCharacter::StaticClass();
	}
	// PawnToUseA = nullptr;
	// PawnToUseB = nullptr;
	
	bReplicates = true;
	bSpawnAsHMD = false;
}

void ACustomPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	check(InputComponent);
	InteractTimeout = 0.1;

	// bind axis mappings to Input functions
	InputComponent->BindAxis("MoveForward", this, &ACustomPlayerController::MoveForward);
	InputComponent->BindAxis("MoveRight", this, &ACustomPlayerController::MoveRight);
	InputComponent->BindAxis("LookUp", this, &ACustomPlayerController::LookUp);
	InputComponent->BindAxis("Turn", this, &ACustomPlayerController::Turn);
	InputComponent->BindAxis("GrabAxisLeft", this, &ACustomPlayerController::GrabAxisLeft);
	InputComponent->BindAxis("GrabAxisLeft", this, &ACustomPlayerController::GrabAxisLeft);

	// bind action mappings to Input functions
	InputComponent->BindAction("Jump", IE_Pressed, this, &ACustomPlayerController::Jump);
	InputComponent->BindAction("Jump", IE_Released, this, &ACustomPlayerController::JumpRelease);
	InputComponent->BindAction("Interact", IE_Pressed, this, &ACustomPlayerController::Interact);
	InputComponent->BindAction("Crouch", IE_Pressed, this, &ACustomPlayerController::Crouch);
	InputComponent->BindAction("Crouch", IE_Released, this, &ACustomPlayerController::EndCrouch);
	InputComponent->BindAction("Pickup", IE_Pressed, this, &ACustomPlayerController::Pickup);

	InputComponent->BindAction("GrabRight", IE_Pressed, this, &ACustomPlayerController::PickUpRight);
	InputComponent->BindAction("GrabRight", IE_Released, this, &ACustomPlayerController::DropRight);
	InputComponent->BindAction("GrabLeft", IE_Pressed, this, &ACustomPlayerController::PickUpLeft);
	InputComponent->BindAction("GrabLeft", IE_Released, this, &ACustomPlayerController::DropLeft);
}

// Choose proper pawn
void ACustomPlayerController::BeginPlay()
{
	Super::BeginPlay();

	DeterminePawnClass();
}

void ACustomPlayerController::DeterminePawnClass_Implementation()
{
	if (IsLocalController())
	{
		bool HMDConnected = UHeadMountedDisplayFunctionLibrary::IsHeadMountedDisplayConnected();
		
		// if (HMDConnected && bSpawnAsHMD)
		if (HMDConnected)
		{
			// GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Set to VR"));
			ServerSetPawn(PawnToUseA); // Set to VR
		}
		else
		{
			// GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Set to Desktop"));
			ServerSetPawn(PawnToUseB); // Set to Desktop
		}
	}
}

void ACustomPlayerController::ServerSetPawn_Implementation(TSubclassOf<APawn> InPawnClass)
{
	// MulticastSetPawn(InPawnClass);
	// GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Setting to new class"));
	
	MyPawnClass = InPawnClass;
	
	// Set Pawn Class on Server
	APawn* PawnToDestroy = GetPawn();
	UnPossess();
	PawnToDestroy->Destroy();
	TArray<AActor*> OutActors;
	if (Cast<AVRCharacter>(InPawnClass))
	{
		// Get VR Player Starts
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AVRPlayerStart::StaticClass(), OutActors);
	}
	else
	{
		// Get Desktop Player Starts
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADesktopPlayerStart::StaticClass(), OutActors);
	}
	
	if (OutActors.Num() == 0)
	{
		// Couldn't find any other player starts, so get all player starts
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), OutActors);
	}

	const int index = FMath::RandRange(0, OutActors.Num() - 1);
	const FVector Location = OutActors[index]->GetActorLocation();
	const FRotator Forward = OutActors[index]->GetActorRotation();
	
	APawn* PawnToPossess = GetWorld()->SpawnActor<APawn>(InPawnClass, Location, Forward);
	Possess(PawnToPossess);
	// ServerRestartPlayer();
	// GetWorld()->GetAuthGameMode()->RestartPlayer(this);
}

bool ACustomPlayerController::ServerSetPawn_Validate(TSubclassOf<APawn> InPawnClass)
{
	return true;
}

void ACustomPlayerController::MulticastSetPawn_Implementation(TSubclassOf<APawn> InPawnClass)
{

}

bool ACustomPlayerController::MulticastSetPawn_Validate(TSubclassOf<APawn> InPawnClass)
{
	return true;
}

void ACustomPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ACustomPlayerController, MyPawnClass);
	DOREPLIFETIME(ACustomPlayerController, bSpawnAsHMD);
}

void ACustomPlayerController::MoveForward(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Move(value);
	}
}

void ACustomPlayerController::MoveRight(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Strafe(value);
	}
}

void ACustomPlayerController::LookUp(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->LookUp(value);
	}
}

void ACustomPlayerController::Turn(float value)
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Turn(value);
	}
}

void ACustomPlayerController::Jump()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->JumpBegin();
	}
}

void ACustomPlayerController::JumpRelease()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		//character->JumpRelease();
	}
}

void ACustomPlayerController::Crouch()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->CrouchBegin();
	}
}

void ACustomPlayerController::EndCrouch()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->CrouchEnd();
	}
}

void ACustomPlayerController::Interact()
{
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		character->Interact(InteractTimeout);
		GetWorldTimerManager().SetTimer(InteractTimerHandle, character, &APlayerCharacter::InteractionEnded,
		                                InteractTimeout, false);
	}
}

void ACustomPlayerController::Pickup()
{
	/*
	APlayerCharacter* character = Cast<APlayerCharacter>(this->GetCharacter());
	if (character)
	{
		GEngine->AddOnScreenDebugMessage(0, 3.f, FColor::Red, TEXT("Performing Pickup"));
		character->OnPickup();
	}
	*/
}

void ACustomPlayerController::PickUpRight()
{
	AVRCharacter* character = Cast<AVRCharacter>(this->GetCharacter());
	if (character)
	{
		character->PickUpObject(EControllerHand::Right);
	}
}

void ACustomPlayerController::PickUpLeft()
{
	AVRCharacter* character = Cast<AVRCharacter>(this->GetCharacter());
	if (character)
	{
		character->PickUpObject(EControllerHand::Left);
	}
}

void ACustomPlayerController::DropRight()
{
	AVRCharacter* character = Cast<AVRCharacter>(this->GetCharacter());
	if (character)
	{
		character->DropObject(EControllerHand::Right);
	}
}

void ACustomPlayerController::DropLeft()
{
	AVRCharacter* character = Cast<AVRCharacter>(this->GetCharacter());
	if (character)
	{
		character->DropObject(EControllerHand::Left);
	}
}

void ACustomPlayerController::GrabAxisLeft(float Value)
{
	AVRCharacter* character = Cast<AVRCharacter>(this->GetCharacter());
	if (character)
	{
		character->GrabAxis_Left = Value;
	}
}

void ACustomPlayerController::GrabAxisRight(float Value)
{
	AVRCharacter* character = Cast<AVRCharacter>(this->GetCharacter());
	if (character)
	{
		character->GrabAxis_Right = Value;
	}
}

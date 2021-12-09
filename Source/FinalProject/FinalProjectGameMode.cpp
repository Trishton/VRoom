// Fill out your copyright notice in the Description page of Project Settings.


#include "FinalProjectGameMode.h"

#include "CustomPlayerController.h"
#include "PlayerCharacter.h"

AFinalProjectGameMode::AFinalProjectGameMode()
{
	PlayerControllerClass = ACustomPlayerController::StaticClass();
	bUseSeamlessTravel = true;

	//uncomment to set default pawn to Desktop Player
	static ConstructorHelpers::FObjectFinder<UClass> PawnBPClass(TEXT("Class'/Game/Blueprints/PlayerCharacterBPTemp.PlayerCharacterBPTemp_C'"));
	//uncomment to set default pawn to VRCharacter
	// static ConstructorHelpers::FObjectFinder<UClass> DesktopPawnBPClass(TEXT("Class'/Game/Blueprints/VRCharacterBP.VRCharacterBP_C'"));

	// static ConstructorHelpers::FObjectFinder<UClass> DesktopPawnBPClass(TEXT("Class'/Game/Blueprints/PlayerCharacterBP.PlayerCharacterBP_C'"));

	if (PawnBPClass.Object)
	{
		// Desktop Character
		UClass* pawnBP = (UClass*)PawnBPClass.Object;

		DefaultPawnClass = pawnBP;
	}
	else
	{
		// A2 Character
		DefaultPawnClass = APlayerCharacter::StaticClass();
	}
}

UClass* AFinalProjectGameMode::GetDefaultPawnClassForController(AController* InController)
{
	// GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Getting default class"));
	ACustomPlayerController* MyController = Cast<ACustomPlayerController>(InController);
	if (MyController)
	{
		// GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Returning Pawn class"));
		return MyController->GetPlayerPawnClass();
	}
	// GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Did not find Pawn class"));
	return DefaultPawnClass;
}


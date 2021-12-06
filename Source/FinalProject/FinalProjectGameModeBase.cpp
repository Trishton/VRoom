// Copyright Epic Games, Inc. All Rights Reserved.


#include "FinalProjectGameModeBase.h"

#include "CustomPlayerController.h"
#include "PlayerCharacter.h"

AFinalProjectGameModeBase::AFinalProjectGameModeBase()
{
	// A2 Character
	PlayerControllerClass = ACustomPlayerController::StaticClass();

	//uncomment to set default pawn to Desktop Player
	static ConstructorHelpers::FObjectFinder<UClass> DesktopPawnBPClass(TEXT("Class'/Game/Blueprints/PlayerCharacterBPTemp.PlayerCharacterBPTemp_C'"));
	//uncomment to set default pawn to VRCharacter
	// static ConstructorHelpers::FObjectFinder<UClass> DesktopPawnBPClass(TEXT("Class'/Game/Blueprints/VRCharacterBP.VRCharacterBP_C'"));

	// static ConstructorHelpers::FObjectFinder<UClass> DesktopPawnBPClass(TEXT("Class'/Game/Blueprints/PlayerCharacterBP.PlayerCharacterBP_C'"));

	if (DesktopPawnBPClass.Object)
	{
		// Desktop Character
		UClass* pawnBP = (UClass*)DesktopPawnBPClass.Object;

		DefaultPawnClass = pawnBP;
	}
	else
	{
		// A2 Character
		DefaultPawnClass = APlayerCharacter::StaticClass();
	}
	
	bUseSeamlessTravel = true;
}

void AFinalProjectGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
}

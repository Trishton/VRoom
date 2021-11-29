// Copyright Epic Games, Inc. All Rights Reserved.


#include "FinalProjectGameModeBase.h"

#include "CustomPlayerController.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "PlayerCharacter.h"

AFinalProjectGameModeBase::AFinalProjectGameModeBase()
{
	// A2 Character
	PlayerControllerClass = ACustomPlayerController::StaticClass();

	bool HMDConnected = UHeadMountedDisplayFunctionLibrary::IsHeadMountedDisplayConnected();
	
	if (HMDConnected)
	{
		static ConstructorHelpers::FObjectFinder<UClass> pawnBPClass(
			TEXT("Class'/Game/Blueprints/VRCharacterBP.VRCharacterBP_C'"));
		
		if (pawnBPClass.Object)
		{
			// VR Character
			UClass* pawnBP = (UClass*)pawnBPClass.Object;

			DefaultPawnClass = pawnBP;
		}
		else
		{
			// A2 Character
			DefaultPawnClass = APlayerCharacter::StaticClass();
		}
	}
	else
	{
		// TODO: Connect to PlayerCharacter BP
		DefaultPawnClass = APlayerCharacter::StaticClass();
	}

	bUseSeamlessTravel = true;
}

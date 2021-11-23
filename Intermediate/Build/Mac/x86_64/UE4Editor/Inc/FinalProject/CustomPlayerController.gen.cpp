// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "FinalProject/CustomPlayerController.h"
#ifdef _MSC_VER
#pragma warning (push)
#pragma warning (disable : 4883)
#endif
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeCustomPlayerController() {}
// Cross Module References
	FINALPROJECT_API UClass* Z_Construct_UClass_ACustomPlayerController_NoRegister();
	FINALPROJECT_API UClass* Z_Construct_UClass_ACustomPlayerController();
	ENGINE_API UClass* Z_Construct_UClass_APlayerController();
	UPackage* Z_Construct_UPackage__Script_FinalProject();
	ENGINE_API UScriptStruct* Z_Construct_UScriptStruct_FTimerHandle();
// End Cross Module References
	DEFINE_FUNCTION(ACustomPlayerController::execPickup)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->Pickup();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execRunToggle)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->RunToggle();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execInteract)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->Interact();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execEndCrouch)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->EndCrouch();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execCrouch)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->Crouch();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execJumpRelease)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->JumpRelease();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execJump)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->Jump();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execTurnForward)
	{
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->TurnForward();
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execTurn)
	{
		P_GET_PROPERTY(FFloatProperty,Z_Param_value);
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->Turn(Z_Param_value);
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execLookUp)
	{
		P_GET_PROPERTY(FFloatProperty,Z_Param_value);
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->LookUp(Z_Param_value);
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execMoveRight)
	{
		P_GET_PROPERTY(FFloatProperty,Z_Param_value);
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->MoveRight(Z_Param_value);
		P_NATIVE_END;
	}
	DEFINE_FUNCTION(ACustomPlayerController::execMoveForward)
	{
		P_GET_PROPERTY(FFloatProperty,Z_Param_value);
		P_FINISH;
		P_NATIVE_BEGIN;
		P_THIS->MoveForward(Z_Param_value);
		P_NATIVE_END;
	}
	void ACustomPlayerController::StaticRegisterNativesACustomPlayerController()
	{
		UClass* Class = ACustomPlayerController::StaticClass();
		static const FNameNativePtrPair Funcs[] = {
			{ "Crouch", &ACustomPlayerController::execCrouch },
			{ "EndCrouch", &ACustomPlayerController::execEndCrouch },
			{ "Interact", &ACustomPlayerController::execInteract },
			{ "Jump", &ACustomPlayerController::execJump },
			{ "JumpRelease", &ACustomPlayerController::execJumpRelease },
			{ "LookUp", &ACustomPlayerController::execLookUp },
			{ "MoveForward", &ACustomPlayerController::execMoveForward },
			{ "MoveRight", &ACustomPlayerController::execMoveRight },
			{ "Pickup", &ACustomPlayerController::execPickup },
			{ "RunToggle", &ACustomPlayerController::execRunToggle },
			{ "Turn", &ACustomPlayerController::execTurn },
			{ "TurnForward", &ACustomPlayerController::execTurnForward },
		};
		FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
	}
	struct Z_Construct_UFunction_ACustomPlayerController_Crouch_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_Crouch_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_Crouch_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "Crouch", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_Crouch_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_Crouch_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_Crouch()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_Crouch_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_EndCrouch_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_EndCrouch_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_EndCrouch_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "EndCrouch", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_EndCrouch_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_EndCrouch_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_EndCrouch()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_EndCrouch_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_Interact_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_Interact_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_Interact_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "Interact", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_Interact_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_Interact_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_Interact()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_Interact_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_Jump_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_Jump_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_Jump_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "Jump", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_Jump_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_Jump_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_Jump()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_Jump_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_JumpRelease_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_JumpRelease_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_JumpRelease_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "JumpRelease", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_JumpRelease_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_JumpRelease_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_JumpRelease()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_JumpRelease_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics
	{
		struct CustomPlayerController_eventLookUp_Parms
		{
			float value;
		};
		static const UE4CodeGen_Private::FFloatPropertyParams NewProp_value;
		static const UE4CodeGen_Private::FPropertyParamsBase* const PropPointers[];
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
	const UE4CodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::NewProp_value = { "value", nullptr, (EPropertyFlags)0x0010000000000080, UE4CodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, 1, STRUCT_OFFSET(CustomPlayerController_eventLookUp_Parms, value), METADATA_PARAMS(nullptr, 0) };
	const UE4CodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::PropPointers[] = {
		(const UE4CodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::NewProp_value,
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "LookUp", nullptr, nullptr, sizeof(CustomPlayerController_eventLookUp_Parms), Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::PropPointers), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_LookUp()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_LookUp_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics
	{
		struct CustomPlayerController_eventMoveForward_Parms
		{
			float value;
		};
		static const UE4CodeGen_Private::FFloatPropertyParams NewProp_value;
		static const UE4CodeGen_Private::FPropertyParamsBase* const PropPointers[];
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
	const UE4CodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::NewProp_value = { "value", nullptr, (EPropertyFlags)0x0010000000000080, UE4CodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, 1, STRUCT_OFFSET(CustomPlayerController_eventMoveForward_Parms, value), METADATA_PARAMS(nullptr, 0) };
	const UE4CodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::PropPointers[] = {
		(const UE4CodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::NewProp_value,
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "MoveForward", nullptr, nullptr, sizeof(CustomPlayerController_eventMoveForward_Parms), Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::PropPointers), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_MoveForward()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_MoveForward_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics
	{
		struct CustomPlayerController_eventMoveRight_Parms
		{
			float value;
		};
		static const UE4CodeGen_Private::FFloatPropertyParams NewProp_value;
		static const UE4CodeGen_Private::FPropertyParamsBase* const PropPointers[];
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
	const UE4CodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::NewProp_value = { "value", nullptr, (EPropertyFlags)0x0010000000000080, UE4CodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, 1, STRUCT_OFFSET(CustomPlayerController_eventMoveRight_Parms, value), METADATA_PARAMS(nullptr, 0) };
	const UE4CodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::PropPointers[] = {
		(const UE4CodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::NewProp_value,
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "MoveRight", nullptr, nullptr, sizeof(CustomPlayerController_eventMoveRight_Parms), Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::PropPointers), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_MoveRight()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_MoveRight_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_Pickup_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_Pickup_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_Pickup_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "Pickup", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_Pickup_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_Pickup_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_Pickup()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_Pickup_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_RunToggle_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_RunToggle_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_RunToggle_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "RunToggle", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_RunToggle_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_RunToggle_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_RunToggle()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_RunToggle_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_Turn_Statics
	{
		struct CustomPlayerController_eventTurn_Parms
		{
			float value;
		};
		static const UE4CodeGen_Private::FFloatPropertyParams NewProp_value;
		static const UE4CodeGen_Private::FPropertyParamsBase* const PropPointers[];
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
	const UE4CodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::NewProp_value = { "value", nullptr, (EPropertyFlags)0x0010000000000080, UE4CodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, 1, STRUCT_OFFSET(CustomPlayerController_eventTurn_Parms, value), METADATA_PARAMS(nullptr, 0) };
	const UE4CodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::PropPointers[] = {
		(const UE4CodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::NewProp_value,
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "Turn", nullptr, nullptr, sizeof(CustomPlayerController_eventTurn_Parms), Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::PropPointers), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_Turn()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_Turn_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	struct Z_Construct_UFunction_ACustomPlayerController_TurnForward_Statics
	{
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Function_MetaDataParams[];
#endif
		static const UE4CodeGen_Private::FFunctionParams FuncParams;
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UFunction_ACustomPlayerController_TurnForward_Statics::Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFunctionParams Z_Construct_UFunction_ACustomPlayerController_TurnForward_Statics::FuncParams = { (UObject*(*)())Z_Construct_UClass_ACustomPlayerController, nullptr, "TurnForward", nullptr, nullptr, 0, nullptr, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(Z_Construct_UFunction_ACustomPlayerController_TurnForward_Statics::Function_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UFunction_ACustomPlayerController_TurnForward_Statics::Function_MetaDataParams)) };
	UFunction* Z_Construct_UFunction_ACustomPlayerController_TurnForward()
	{
		static UFunction* ReturnFunction = nullptr;
		if (!ReturnFunction)
		{
			UE4CodeGen_Private::ConstructUFunction(ReturnFunction, Z_Construct_UFunction_ACustomPlayerController_TurnForward_Statics::FuncParams);
		}
		return ReturnFunction;
	}
	UClass* Z_Construct_UClass_ACustomPlayerController_NoRegister()
	{
		return ACustomPlayerController::StaticClass();
	}
	struct Z_Construct_UClass_ACustomPlayerController_Statics
	{
		static UObject* (*const DependentSingletons[])();
		static const FClassFunctionLinkInfo FuncInfo[];
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Class_MetaDataParams[];
#endif
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam NewProp_InteractTimerHandle_MetaData[];
#endif
		static const UE4CodeGen_Private::FStructPropertyParams NewProp_InteractTimerHandle;
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam NewProp_InteractTimeout_MetaData[];
#endif
		static const UE4CodeGen_Private::FFloatPropertyParams NewProp_InteractTimeout;
		static const UE4CodeGen_Private::FPropertyParamsBase* const PropPointers[];
		static const FCppClassTypeInfoStatic StaticCppClassTypeInfo;
		static const UE4CodeGen_Private::FClassParams ClassParams;
	};
	UObject* (*const Z_Construct_UClass_ACustomPlayerController_Statics::DependentSingletons[])() = {
		(UObject* (*)())Z_Construct_UClass_APlayerController,
		(UObject* (*)())Z_Construct_UPackage__Script_FinalProject,
	};
	const FClassFunctionLinkInfo Z_Construct_UClass_ACustomPlayerController_Statics::FuncInfo[] = {
		{ &Z_Construct_UFunction_ACustomPlayerController_Crouch, "Crouch" }, // 590019896
		{ &Z_Construct_UFunction_ACustomPlayerController_EndCrouch, "EndCrouch" }, // 1162151223
		{ &Z_Construct_UFunction_ACustomPlayerController_Interact, "Interact" }, // 1601130675
		{ &Z_Construct_UFunction_ACustomPlayerController_Jump, "Jump" }, // 3011054721
		{ &Z_Construct_UFunction_ACustomPlayerController_JumpRelease, "JumpRelease" }, // 4062070131
		{ &Z_Construct_UFunction_ACustomPlayerController_LookUp, "LookUp" }, // 2475260288
		{ &Z_Construct_UFunction_ACustomPlayerController_MoveForward, "MoveForward" }, // 3000343765
		{ &Z_Construct_UFunction_ACustomPlayerController_MoveRight, "MoveRight" }, // 3589442956
		{ &Z_Construct_UFunction_ACustomPlayerController_Pickup, "Pickup" }, // 3817660575
		{ &Z_Construct_UFunction_ACustomPlayerController_RunToggle, "RunToggle" }, // 2043191436
		{ &Z_Construct_UFunction_ACustomPlayerController_Turn, "Turn" }, // 1487098398
		{ &Z_Construct_UFunction_ACustomPlayerController_TurnForward, "TurnForward" }, // 277262726
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UClass_ACustomPlayerController_Statics::Class_MetaDataParams[] = {
		{ "Comment", "/**\n * \n */" },
		{ "HideCategories", "Collision Rendering Utilities|Transformation" },
		{ "IncludePath", "CustomPlayerController.h" },
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimerHandle_MetaData[] = {
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FStructPropertyParams Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimerHandle = { "InteractTimerHandle", nullptr, (EPropertyFlags)0x0020080000000000, UE4CodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, 1, STRUCT_OFFSET(ACustomPlayerController, InteractTimerHandle), Z_Construct_UScriptStruct_FTimerHandle, METADATA_PARAMS(Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimerHandle_MetaData, UE_ARRAY_COUNT(Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimerHandle_MetaData)) };
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimeout_MetaData[] = {
		{ "Category", "CustomPlayerController" },
		{ "ModuleRelativePath", "CustomPlayerController.h" },
	};
#endif
	const UE4CodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimeout = { "InteractTimeout", nullptr, (EPropertyFlags)0x0020080000000004, UE4CodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, 1, STRUCT_OFFSET(ACustomPlayerController, InteractTimeout), METADATA_PARAMS(Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimeout_MetaData, UE_ARRAY_COUNT(Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimeout_MetaData)) };
	const UE4CodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_ACustomPlayerController_Statics::PropPointers[] = {
		(const UE4CodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimerHandle,
		(const UE4CodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ACustomPlayerController_Statics::NewProp_InteractTimeout,
	};
	const FCppClassTypeInfoStatic Z_Construct_UClass_ACustomPlayerController_Statics::StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ACustomPlayerController>::IsAbstract,
	};
	const UE4CodeGen_Private::FClassParams Z_Construct_UClass_ACustomPlayerController_Statics::ClassParams = {
		&ACustomPlayerController::StaticClass,
		"Game",
		&StaticCppClassTypeInfo,
		DependentSingletons,
		FuncInfo,
		Z_Construct_UClass_ACustomPlayerController_Statics::PropPointers,
		nullptr,
		UE_ARRAY_COUNT(DependentSingletons),
		UE_ARRAY_COUNT(FuncInfo),
		UE_ARRAY_COUNT(Z_Construct_UClass_ACustomPlayerController_Statics::PropPointers),
		0,
		0x009002A4u,
		METADATA_PARAMS(Z_Construct_UClass_ACustomPlayerController_Statics::Class_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UClass_ACustomPlayerController_Statics::Class_MetaDataParams))
	};
	UClass* Z_Construct_UClass_ACustomPlayerController()
	{
		static UClass* OuterClass = nullptr;
		if (!OuterClass)
		{
			UE4CodeGen_Private::ConstructUClass(OuterClass, Z_Construct_UClass_ACustomPlayerController_Statics::ClassParams);
		}
		return OuterClass;
	}
	IMPLEMENT_CLASS(ACustomPlayerController, 3280010551);
	template<> FINALPROJECT_API UClass* StaticClass<ACustomPlayerController>()
	{
		return ACustomPlayerController::StaticClass();
	}
	static FCompiledInDefer Z_CompiledInDefer_UClass_ACustomPlayerController(Z_Construct_UClass_ACustomPlayerController, &ACustomPlayerController::StaticClass, TEXT("/Script/FinalProject"), TEXT("ACustomPlayerController"), false, nullptr, nullptr, nullptr);
	DEFINE_VTABLE_PTR_HELPER_CTOR(ACustomPlayerController);
PRAGMA_ENABLE_DEPRECATION_WARNINGS
#ifdef _MSC_VER
#pragma warning (pop)
#endif

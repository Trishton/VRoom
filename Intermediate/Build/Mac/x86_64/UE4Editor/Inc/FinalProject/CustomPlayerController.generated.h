// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
#ifdef FINALPROJECT_CustomPlayerController_generated_h
#error "CustomPlayerController.generated.h already included, missing '#pragma once' in CustomPlayerController.h"
#endif
#define FINALPROJECT_CustomPlayerController_generated_h

#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_SPARSE_DATA
#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_RPC_WRAPPERS \
 \
	DECLARE_FUNCTION(execPickup); \
	DECLARE_FUNCTION(execRunToggle); \
	DECLARE_FUNCTION(execInteract); \
	DECLARE_FUNCTION(execEndCrouch); \
	DECLARE_FUNCTION(execCrouch); \
	DECLARE_FUNCTION(execJumpRelease); \
	DECLARE_FUNCTION(execJump); \
	DECLARE_FUNCTION(execTurnForward); \
	DECLARE_FUNCTION(execTurn); \
	DECLARE_FUNCTION(execLookUp); \
	DECLARE_FUNCTION(execMoveRight); \
	DECLARE_FUNCTION(execMoveForward);


#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_RPC_WRAPPERS_NO_PURE_DECLS \
 \
	DECLARE_FUNCTION(execPickup); \
	DECLARE_FUNCTION(execRunToggle); \
	DECLARE_FUNCTION(execInteract); \
	DECLARE_FUNCTION(execEndCrouch); \
	DECLARE_FUNCTION(execCrouch); \
	DECLARE_FUNCTION(execJumpRelease); \
	DECLARE_FUNCTION(execJump); \
	DECLARE_FUNCTION(execTurnForward); \
	DECLARE_FUNCTION(execTurn); \
	DECLARE_FUNCTION(execLookUp); \
	DECLARE_FUNCTION(execMoveRight); \
	DECLARE_FUNCTION(execMoveForward);


#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesACustomPlayerController(); \
	friend struct Z_Construct_UClass_ACustomPlayerController_Statics; \
public: \
	DECLARE_CLASS(ACustomPlayerController, APlayerController, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/FinalProject"), NO_API) \
	DECLARE_SERIALIZER(ACustomPlayerController)


#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_INCLASS \
private: \
	static void StaticRegisterNativesACustomPlayerController(); \
	friend struct Z_Construct_UClass_ACustomPlayerController_Statics; \
public: \
	DECLARE_CLASS(ACustomPlayerController, APlayerController, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/FinalProject"), NO_API) \
	DECLARE_SERIALIZER(ACustomPlayerController)


#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_STANDARD_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API ACustomPlayerController(const FObjectInitializer& ObjectInitializer); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ACustomPlayerController) \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ACustomPlayerController); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ACustomPlayerController); \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	NO_API ACustomPlayerController(ACustomPlayerController&&); \
	NO_API ACustomPlayerController(const ACustomPlayerController&); \
public:


#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_ENHANCED_CONSTRUCTORS \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	NO_API ACustomPlayerController(ACustomPlayerController&&); \
	NO_API ACustomPlayerController(const ACustomPlayerController&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ACustomPlayerController); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ACustomPlayerController); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ACustomPlayerController)


#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_PRIVATE_PROPERTY_OFFSET \
	FORCEINLINE static uint32 __PPO__InteractTimerHandle() { return STRUCT_OFFSET(ACustomPlayerController, InteractTimerHandle); } \
	FORCEINLINE static uint32 __PPO__InteractTimeout() { return STRUCT_OFFSET(ACustomPlayerController, InteractTimeout); }


#define FinalProject_Source_FinalProject_CustomPlayerController_h_12_PROLOG
#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_GENERATED_BODY_LEGACY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_PRIVATE_PROPERTY_OFFSET \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_SPARSE_DATA \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_RPC_WRAPPERS \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_INCLASS \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_STANDARD_CONSTRUCTORS \
public: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


#define FinalProject_Source_FinalProject_CustomPlayerController_h_15_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_PRIVATE_PROPERTY_OFFSET \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_SPARSE_DATA \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_RPC_WRAPPERS_NO_PURE_DECLS \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_INCLASS_NO_PURE_DECLS \
	FinalProject_Source_FinalProject_CustomPlayerController_h_15_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> FINALPROJECT_API UClass* StaticClass<class ACustomPlayerController>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FinalProject_Source_FinalProject_CustomPlayerController_h


PRAGMA_ENABLE_DEPRECATION_WARNINGS

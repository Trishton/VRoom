// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
enum class ECharacterActionStateEnum : uint8;
#ifdef FINALPROJECT_PlayerCharacter_generated_h
#error "PlayerCharacter.generated.h already included, missing '#pragma once' in PlayerCharacter.h"
#endif
#define FINALPROJECT_PlayerCharacter_generated_h

#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_SPARSE_DATA
#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_RPC_WRAPPERS \
 \
	DECLARE_FUNCTION(execUpdateAction); \
	DECLARE_FUNCTION(execCanPerformAction); \
	DECLARE_FUNCTION(execPullLever); \
	DECLARE_FUNCTION(execApplyStrafe); \
	DECLARE_FUNCTION(execApplyMovement); \
	DECLARE_FUNCTION(execInteractionEnded); \
	DECLARE_FUNCTION(execInteract); \
	DECLARE_FUNCTION(execCrouchEnd); \
	DECLARE_FUNCTION(execOnPickup); \
	DECLARE_FUNCTION(execCrouchBegin); \
	DECLARE_FUNCTION(execJumpBegin); \
	DECLARE_FUNCTION(execLookUp); \
	DECLARE_FUNCTION(execTurnForward); \
	DECLARE_FUNCTION(execTurn); \
	DECLARE_FUNCTION(execSprintToggle); \
	DECLARE_FUNCTION(execStrafe); \
	DECLARE_FUNCTION(execMove);


#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_RPC_WRAPPERS_NO_PURE_DECLS \
 \
	DECLARE_FUNCTION(execUpdateAction); \
	DECLARE_FUNCTION(execCanPerformAction); \
	DECLARE_FUNCTION(execPullLever); \
	DECLARE_FUNCTION(execApplyStrafe); \
	DECLARE_FUNCTION(execApplyMovement); \
	DECLARE_FUNCTION(execInteractionEnded); \
	DECLARE_FUNCTION(execInteract); \
	DECLARE_FUNCTION(execCrouchEnd); \
	DECLARE_FUNCTION(execOnPickup); \
	DECLARE_FUNCTION(execCrouchBegin); \
	DECLARE_FUNCTION(execJumpBegin); \
	DECLARE_FUNCTION(execLookUp); \
	DECLARE_FUNCTION(execTurnForward); \
	DECLARE_FUNCTION(execTurn); \
	DECLARE_FUNCTION(execSprintToggle); \
	DECLARE_FUNCTION(execStrafe); \
	DECLARE_FUNCTION(execMove);


#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesAPlayerCharacter(); \
	friend struct Z_Construct_UClass_APlayerCharacter_Statics; \
public: \
	DECLARE_CLASS(APlayerCharacter, ACharacter, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/FinalProject"), NO_API) \
	DECLARE_SERIALIZER(APlayerCharacter)


#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_INCLASS \
private: \
	static void StaticRegisterNativesAPlayerCharacter(); \
	friend struct Z_Construct_UClass_APlayerCharacter_Statics; \
public: \
	DECLARE_CLASS(APlayerCharacter, ACharacter, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/FinalProject"), NO_API) \
	DECLARE_SERIALIZER(APlayerCharacter)


#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_STANDARD_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API APlayerCharacter(const FObjectInitializer& ObjectInitializer); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(APlayerCharacter) \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, APlayerCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(APlayerCharacter); \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	NO_API APlayerCharacter(APlayerCharacter&&); \
	NO_API APlayerCharacter(const APlayerCharacter&); \
public:


#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_ENHANCED_CONSTRUCTORS \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	NO_API APlayerCharacter(APlayerCharacter&&); \
	NO_API APlayerCharacter(const APlayerCharacter&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, APlayerCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(APlayerCharacter); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(APlayerCharacter)


#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_PRIVATE_PROPERTY_OFFSET \
	FORCEINLINE static uint32 __PPO__CameraBoom() { return STRUCT_OFFSET(APlayerCharacter, CameraBoom); } \
	FORCEINLINE static uint32 __PPO__FollowCamera() { return STRUCT_OFFSET(APlayerCharacter, FollowCamera); } \
	FORCEINLINE static uint32 __PPO__HoldingComponent() { return STRUCT_OFFSET(APlayerCharacter, HoldingComponent); } \
	FORCEINLINE static uint32 __PPO__CurrentActionState() { return STRUCT_OFFSET(APlayerCharacter, CurrentActionState); }


#define FinalProject_Source_FinalProject_PlayerCharacter_h_20_PROLOG
#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_GENERATED_BODY_LEGACY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_PRIVATE_PROPERTY_OFFSET \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_SPARSE_DATA \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_RPC_WRAPPERS \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_INCLASS \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_STANDARD_CONSTRUCTORS \
public: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


#define FinalProject_Source_FinalProject_PlayerCharacter_h_23_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_PRIVATE_PROPERTY_OFFSET \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_SPARSE_DATA \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_RPC_WRAPPERS_NO_PURE_DECLS \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_INCLASS_NO_PURE_DECLS \
	FinalProject_Source_FinalProject_PlayerCharacter_h_23_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> FINALPROJECT_API UClass* StaticClass<class APlayerCharacter>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FinalProject_Source_FinalProject_PlayerCharacter_h


#define FOREACH_ENUM_ECHARACTERACTIONSTATEENUM(op) \
	op(ECharacterActionStateEnum::IDLE) \
	op(ECharacterActionStateEnum::MOVE) \
	op(ECharacterActionStateEnum::CROUCH) \
	op(ECharacterActionStateEnum::JUMP) \
	op(ECharacterActionStateEnum::PICKUP) \
	op(ECharacterActionStateEnum::PULLING) 

enum class ECharacterActionStateEnum : uint8;
template<> FINALPROJECT_API UEnum* StaticEnum<ECharacterActionStateEnum>();

PRAGMA_ENABLE_DEPRECATION_WARNINGS

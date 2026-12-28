// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "PulseTuneCore.h"

#ifdef PULSETUNECORE_PulseTuneCore_generated_h
#error "PulseTuneCore.generated.h already included, missing '#pragma once' in PulseTuneCore.h"
#endif
#define PULSETUNECORE_PulseTuneCore_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "Templates/IsUEnumClass.h"
#include "Templates/NoDestroy.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_PulseTune_PulseTuneDemo_Plugins_PulseTune_Source_PulseTuneCore_Public_PulseTuneCore_h

// ********** Begin Enum EPulseTuneLayer ***********************************************************
#define FOREACH_ENUM_EPULSETUNELAYER(op) \
	op(EPulseTuneLayer::Settings) \
	op(EPulseTuneLayer::Asset) \
	op(EPulseTuneLayer::Logic) 

enum class EPulseTuneLayer : uint8;
template<> struct TIsUEnumClass<EPulseTuneLayer> { enum { Value = true }; };
template<> UE_NODEBUG PULSETUNECORE_NON_ATTRIBUTED_API UEnum* StaticEnum<EPulseTuneLayer>();
// ********** End Enum EPulseTuneLayer *************************************************************

// ********** Begin Enum EPulseTuneSeverity ********************************************************
#define FOREACH_ENUM_EPULSETUNESEVERITY(op) \
	op(EPulseTuneSeverity::Low) \
	op(EPulseTuneSeverity::Medium) \
	op(EPulseTuneSeverity::High) \
	op(EPulseTuneSeverity::Critical) 

enum class EPulseTuneSeverity : uint8;
template<> struct TIsUEnumClass<EPulseTuneSeverity> { enum { Value = true }; };
template<> UE_NODEBUG PULSETUNECORE_NON_ATTRIBUTED_API UEnum* StaticEnum<EPulseTuneSeverity>();
// ********** End Enum EPulseTuneSeverity **********************************************************

// ********** Begin Enum EPulseTuneRisk ************************************************************
#define FOREACH_ENUM_EPULSETUNERISK(op) \
	op(EPulseTuneRisk::Safe) \
	op(EPulseTuneRisk::Visual) \
	op(EPulseTuneRisk::LogicImpact) 

enum class EPulseTuneRisk : uint8;
template<> struct TIsUEnumClass<EPulseTuneRisk> { enum { Value = true }; };
template<> UE_NODEBUG PULSETUNECORE_NON_ATTRIBUTED_API UEnum* StaticEnum<EPulseTuneRisk>();
// ********** End Enum EPulseTuneRisk **************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS

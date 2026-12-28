// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "PulseTuneCore.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodePulseTuneCore() {}

// ********** Begin Cross Module References ********************************************************
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_PulseTuneCore(ETypeConstructPhase);
PULSETUNECORE_API UEnum* Z_Construct_UEnum_PulseTuneCore_EPulseTuneLayer(ETypeConstructPhase);
PULSETUNECORE_API UEnum* Z_Construct_UEnum_PulseTuneCore_EPulseTuneRisk(ETypeConstructPhase);
PULSETUNECORE_API UEnum* Z_Construct_UEnum_PulseTuneCore_EPulseTuneSeverity(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Enum EPulseTuneLayer ***********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_PulseTuneCore_EPulseTuneLayer_Statics
template<> PULSETUNECORE_NON_ATTRIBUTED_API UEnum* StaticEnum<EPulseTuneLayer>()
{
	return Z_Construct_UEnum_PulseTuneCore_EPulseTuneLayer(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Asset.DisplayName", "Asset" },
		{ "Asset.Name", "EPulseTuneLayer::Asset" },
		{ "BlueprintType", "true" },
		{ "Logic.DisplayName", "Logic" },
		{ "Logic.Name", "EPulseTuneLayer::Logic" },
		{ "ModuleRelativePath", "Public/PulseTuneCore.h" },
		{ "Settings.DisplayName", "Settings" },
		{ "Settings.Name", "EPulseTuneLayer::Settings" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EPulseTuneLayer::Settings", (int64)EPulseTuneLayer::Settings },
		{ "EPulseTuneLayer::Asset", (int64)EPulseTuneLayer::Asset },
		{ "EPulseTuneLayer::Logic", (int64)EPulseTuneLayer::Logic },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_PulseTuneCore,
	nullptr,
	"EPulseTuneLayer",
	"EPulseTuneLayer",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_EPulseTuneLayer;
UEnum* Z_Construct_UEnum_PulseTuneCore_EPulseTuneLayer(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_EPulseTuneLayer.OuterSingleton)
		{
			ZRIE_EPulseTuneLayer.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_PulseTuneCore_EPulseTuneLayer, (UObject*)Z_Construct_UPackage__Script_PulseTuneCore(ETypeConstructPhase::Outer), TEXT("EPulseTuneLayer"));
		}
		return ZRIE_EPulseTuneLayer.OuterSingleton;
	}
	if (!ZRIE_EPulseTuneLayer.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_EPulseTuneLayer.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_EPulseTuneLayer.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum EPulseTuneLayer *************************************************************

// ********** Begin Enum EPulseTuneSeverity ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_PulseTuneCore_EPulseTuneSeverity_Statics
template<> PULSETUNECORE_NON_ATTRIBUTED_API UEnum* StaticEnum<EPulseTuneSeverity>()
{
	return Z_Construct_UEnum_PulseTuneCore_EPulseTuneSeverity(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
		{ "Critical.DisplayName", "Critical" },
		{ "Critical.Name", "EPulseTuneSeverity::Critical" },
		{ "High.DisplayName", "High" },
		{ "High.Name", "EPulseTuneSeverity::High" },
		{ "Low.DisplayName", "Low" },
		{ "Low.Name", "EPulseTuneSeverity::Low" },
		{ "Medium.DisplayName", "Medium" },
		{ "Medium.Name", "EPulseTuneSeverity::Medium" },
		{ "ModuleRelativePath", "Public/PulseTuneCore.h" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EPulseTuneSeverity::Low", (int64)EPulseTuneSeverity::Low },
		{ "EPulseTuneSeverity::Medium", (int64)EPulseTuneSeverity::Medium },
		{ "EPulseTuneSeverity::High", (int64)EPulseTuneSeverity::High },
		{ "EPulseTuneSeverity::Critical", (int64)EPulseTuneSeverity::Critical },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_PulseTuneCore,
	nullptr,
	"EPulseTuneSeverity",
	"EPulseTuneSeverity",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_EPulseTuneSeverity;
UEnum* Z_Construct_UEnum_PulseTuneCore_EPulseTuneSeverity(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_EPulseTuneSeverity.OuterSingleton)
		{
			ZRIE_EPulseTuneSeverity.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_PulseTuneCore_EPulseTuneSeverity, (UObject*)Z_Construct_UPackage__Script_PulseTuneCore(ETypeConstructPhase::Outer), TEXT("EPulseTuneSeverity"));
		}
		return ZRIE_EPulseTuneSeverity.OuterSingleton;
	}
	if (!ZRIE_EPulseTuneSeverity.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_EPulseTuneSeverity.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_EPulseTuneSeverity.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum EPulseTuneSeverity **********************************************************

// ********** Begin Enum EPulseTuneRisk ************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_PulseTuneCore_EPulseTuneRisk_Statics
template<> PULSETUNECORE_NON_ATTRIBUTED_API UEnum* StaticEnum<EPulseTuneRisk>()
{
	return Z_Construct_UEnum_PulseTuneCore_EPulseTuneRisk(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
		{ "LogicImpact.DisplayName", "LogicImpact" },
		{ "LogicImpact.Name", "EPulseTuneRisk::LogicImpact" },
		{ "ModuleRelativePath", "Public/PulseTuneCore.h" },
		{ "Safe.DisplayName", "Safe" },
		{ "Safe.Name", "EPulseTuneRisk::Safe" },
		{ "Visual.DisplayName", "Visual" },
		{ "Visual.Name", "EPulseTuneRisk::Visual" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EPulseTuneRisk::Safe", (int64)EPulseTuneRisk::Safe },
		{ "EPulseTuneRisk::Visual", (int64)EPulseTuneRisk::Visual },
		{ "EPulseTuneRisk::LogicImpact", (int64)EPulseTuneRisk::LogicImpact },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_PulseTuneCore,
	nullptr,
	"EPulseTuneRisk",
	"EPulseTuneRisk",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_EPulseTuneRisk;
UEnum* Z_Construct_UEnum_PulseTuneCore_EPulseTuneRisk(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_EPulseTuneRisk.OuterSingleton)
		{
			ZRIE_EPulseTuneRisk.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_PulseTuneCore_EPulseTuneRisk, (UObject*)Z_Construct_UPackage__Script_PulseTuneCore(ETypeConstructPhase::Outer), TEXT("EPulseTuneRisk"));
		}
		return ZRIE_EPulseTuneRisk.OuterSingleton;
	}
	if (!ZRIE_EPulseTuneRisk.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_EPulseTuneRisk.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_EPulseTuneRisk.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum EPulseTuneRisk **************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_PulseTune_PulseTuneDemo_Plugins_PulseTune_Source_PulseTuneCore_Public_PulseTuneCore_h__Script_PulseTuneCore_Statics
struct UHT_STATICS
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ Z_Construct_UEnum_PulseTuneCore_EPulseTuneLayer, TEXT("EPulseTuneLayer"), &ZRIE_EPulseTuneLayer, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 3778550164U) },
		{ Z_Construct_UEnum_PulseTuneCore_EPulseTuneSeverity, TEXT("EPulseTuneSeverity"), &ZRIE_EPulseTuneSeverity, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 161761044U) },
		{ Z_Construct_UEnum_PulseTuneCore_EPulseTuneRisk, TEXT("EPulseTuneRisk"), &ZRIE_EPulseTuneRisk, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 521366104U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_PulseTune_PulseTuneDemo_Plugins_PulseTune_Source_PulseTuneCore_Public_PulseTuneCore_h__Script_PulseTuneCore_1ae58f7a759ba9400d7cc7b63b51b4937956e554{
	TEXT("/Script/PulseTuneCore"),
	nullptr, 0,
	nullptr, 0,
	UHT_STATICS::EnumInfo, UE_ARRAY_COUNT(UHT_STATICS::EnumInfo),
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS

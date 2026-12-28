#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

/**
 * PulseTuneEditor module: scanners, appliers, undo and the Slate panel.
 * Editor-only - never compiled into game or shipping targets.
 */
class IPulseTuneEditor : public IModuleInterface
{
public:
	virtual ~IPulseTuneEditor() = default;
};

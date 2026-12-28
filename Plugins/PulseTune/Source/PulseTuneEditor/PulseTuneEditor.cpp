#include "PulseTuneEditor.h"
#include "Modules/ModuleManager.h"
#include "PulseTuneCore.h"

DEFINE_LOG_CATEGORY(LogPulseTune);

class FPulseTuneEditorModule : public IPulseTuneEditor
{
public:
	virtual void StartupModule() override
	{
		UE_LOG(LogPulseTune, Display, TEXT("PulseTune editor module started"));
	}
};

IMPLEMENT_MODULE(FPulseTuneEditorModule, PulseTuneEditor);

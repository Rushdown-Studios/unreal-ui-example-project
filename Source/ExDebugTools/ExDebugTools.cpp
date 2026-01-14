#include "Modules/ModuleManager.h"

class FExDebugToolsModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

};

void FExDebugToolsModule::StartupModule()
{
}

void FExDebugToolsModule::ShutdownModule()
{
}

IMPLEMENT_MODULE(FExDebugToolsModule, ExDebugTools);

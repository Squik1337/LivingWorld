#include "Livingworld.h"

DEFINE_LOG_CATEGORY(LogLivingworld);

#define LOCTEXT_NAMESPACE "FLivingworldModule"

void FLivingworldModule::StartupModule()
{
    // This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
    UE_LOG(LogLivingworld, Warning, TEXT("Livingworld Module loaded successfully!"));
}

void FLivingworldModule::ShutdownModule()
{
    // This function may be called during shutdown to clean up your module. For modules that support dynamic reloading,
    // we call this function before unloading the module to ensure it can be cleanly reloaded
    UE_LOG(LogLivingworld, Warning, TEXT("Livingworld Module shutdown!"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FLivingworldModule, Livingworld)

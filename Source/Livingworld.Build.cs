using UnrealBuildTool;

public class Livingworld : ModuleRules
{
    public Livingworld(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "Pal",
            "PalCommon",
            "PalNetworking"
        });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "UnrealEd"
        });

        PublicIncludePaths.AddRange(new string[] {
            "$(PluginDir)/Source/Public"
        });

        PrivateIncludePaths.AddRange(new string[] {
            "$(PluginDir)/Source/Private"
        });
    }
}

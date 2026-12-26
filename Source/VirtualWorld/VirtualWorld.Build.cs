using UnrealBuildTool;

public class VirtualWorld : ModuleRules
{
    public VirtualWorld(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine",
                "AIModule",
                "Slate",
                "SlateCore"
            }
        );

        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}

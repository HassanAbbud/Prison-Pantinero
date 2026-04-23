using UnrealBuildTool;

public class Prison_Pantinero : ModuleRules
{
    public Prison_Pantinero(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "UMG",
            "NavigationSystem",
            "AIModule",
            "GameplayTasks",
            "Niagara"
        });

        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
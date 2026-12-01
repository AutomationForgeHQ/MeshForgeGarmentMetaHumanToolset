using UnrealBuildTool;

public class MeshForgeGarmentMetaHumanToolset : ModuleRules
{
	public MeshForgeGarmentMetaHumanToolset(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "ToolsetRegistry", "MeshForgeGarmentMetaHuman" });
		PrivateDependencyModuleNames.AddRange(new string[] { "UnrealEd", "Projects" });
	}
}

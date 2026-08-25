using UnrealBuildTool;

public class BorrowedTime : ModuleRules
{
	public BorrowedTime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTags",
			"GameplayTasks",
			"GameplayAbilities",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"NavigationSystem",
			"UMG",
			"Niagara",
			"OnlineSubsystem",
			"OnlineSubsystemUtils"
			// NOTE: ReplicationGraph is a plugin-provided module (Engine/Plugins/Runtime/ReplicationGraph).
			// Nothing in this module uses it yet; enable the plugin in BorrowedTime.uproject and add
			// "ReplicationGraph" back here if/when per-connection replication graph tuning is needed
			// for larger enemy counts than the 4-player vertical slice requires.
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore",
			"NetCore"
		});

		PublicIncludePaths.AddRange(new string[]
		{
			"BorrowedTime",
			"BorrowedTime/Core",
			"BorrowedTime/Timeline",
			"BorrowedTime/Roles",
			"BorrowedTime/Portals",
			"BorrowedTime/Combat",
			"BorrowedTime/AI",
			"BorrowedTime/Workshop",
			"BorrowedTime/Mission",
			"BorrowedTime/SaveSystem",
			"BorrowedTime/Data",
			"BorrowedTime/UI",
			"BorrowedTime/Input"
		});
	}
}

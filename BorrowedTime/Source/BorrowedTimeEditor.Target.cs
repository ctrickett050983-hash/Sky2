using UnrealBuildTool;
using System.Collections.Generic;

public class BorrowedTimeEditorTarget : TargetRules
{
	public BorrowedTimeEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("BorrowedTime");
	}
}

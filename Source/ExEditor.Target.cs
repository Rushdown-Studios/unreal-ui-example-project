using UnrealBuildTool;
using System.Collections.Generic;

public class ExEditorTarget : TargetRules
{
	public ExEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;

		ExtraModuleNames.AddRange([
			"Ex",
		]);
	}
}

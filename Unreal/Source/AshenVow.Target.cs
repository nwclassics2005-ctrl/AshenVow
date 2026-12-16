using UnrealBuildTool;
using System.Collections.Generic;
public class AshenVowTarget : TargetRules
{
    public AshenVowTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("AshenVow");
    }
}

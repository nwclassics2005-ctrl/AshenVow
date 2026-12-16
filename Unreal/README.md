# Ashen Vow — Unreal foundation (0.0.1)

This source-only C++ project begins the Unreal Engine 5.9 migration. The old Godot project is intentionally untouched. This is NOT a playable build, and no Unreal editor or packaged application has been tested yet. The shipped source contains no level, character mesh, animation, UI, sound, save system or combat AI.

## Open on Windows
1. Install UE 5.9 via Epic Games Launcher and an Unreal-supported Visual Studio C++ toolchain, including the Game development with C++ workload and Windows SDK. See https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-your-development-environment-for-cplusplus-in-unreal-engine.
2. Check out the Unreal development branch, open `Unreal/AshenVow.uproject`, and build the project modules when prompted. If necessary generate IDE project files and compile the Development Editor target.
3. First integration task: create a temporary test map and third-person pawn; add the `AshenVitalComponent` and bind vitals/death delegates to a debugging display. Use animation notifies for Heal completion; world interaction must gate resting, exposure, and suppressants. Last Breath is an explicit separate action, not accidental ordinary healing.
4. Renderer settings are initial desktop targets, not tested on the RTX 3060 yet.

## What exists
- Engine-independent vitality, healing, exposure, mutation stages, suppressants, Last Breath and death rules.
- An Unreal Blueprint-facing actor component for vitality rules.
- Engine-independent carried Remnants, faction-bound vault balances, death markers and Echo recovery tokens; world interaction guards, serialization and the actual Echo actor/gear snapshot still need implementation.
- Displayable initial balance values (not final): 100 HP, 100 tolerance, 22 base exposure per heal, 90-second Last Breath, +40% temporary maximum HP, 1.25x outgoing damage.
- Passive mutation is zero whenever mask coverage meets ambient intensity; active inhalation has its own contamination multiplier.
- Last Breath healing/suppressing is disabled; resting successfully at a geyser clears it, any death during it produces the empowered Echo flag.
- Four hub vaults stay independent. Death overwrites the previous recovery claim, and a new mutation death replaces the previous Echo.

## Verification
`bash Unreal/Tests/run.sh` (from repo root) compiles and runs the portable domain tests with a C++20 compiler. All assertions passed in the development environment. This does not substitute for Unreal Build Tool, Unreal Header Tool or a playable PIE test.

## Next work
Set up UE editor verification and project-specific input/controller, third-person character, camera/lock-on, stamina, weapon commitment, dodge and parry. Then connect the vital rules to actual animations, geysers and death flow. Add stylized characters and real environments only in an art-reviewed vertical slice.

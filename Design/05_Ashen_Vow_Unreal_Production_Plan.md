# Ashen Vow — Unreal Production Plan
**Private • revised 16 December 2026**

## Engine decision
Noah approved switching from Godot 4 to Unreal Engine 5, prioritizing PC visual and gameplay quality rather than direct Safari use. Retain the old Godot prototype on the original repository branch. Unreal work targets UE 5.9 (stable release announced Dec 10, 2026) with C++ core and data/Blueprint presentation integration. Unreal's experimental web target uses its mobile renderer, C++ source build and WebGPU, so browser delivery is a separate exploratory milestone, not a promise; PC streaming to a phone is the practical initial path.

Target system: Noah's RTX 3060, 1080p/60 FPS goal with scalable settings and actual measured frame times. Exact GPU VRAM, CPU/RAM and CPU bottlenecks need checking. No assurance of performance before profiling. Do not use cinematic-only rendering features that break the gameplay budget. PC single-player first; optional multiplayer later. Archive the existing Godot material without silently deleting or replacing deployments.

## Systems architecture
- C++ deterministic vitality/mutation/Last Breath, Remnants/vault/echo ledger, inventory/combat state, outcome/faction flags and save migration. The first domain tests compile with ordinary C++20 outside Unreal; Unreal module must be built and tested separately.
- Blueprint/animation implementation for character presentation, encounter actors, menu, camera, montages, Control Rig and input actions. Gameplay-side rules own damage, commitment, stamina, parry window checks and death/recovery; visuals consume state rather than drive arbitrary outcomes. Bind exact gameplay events to suitable animation notifies with cancellation tests.
- Data assets for equipment, weapons/movesets, stats/curves, masks, regulators, items, enemies and faction service definitions. Balance tunables checked into source; versioned save IDs stable across renaming.
- Input mapping: controller and keyboard/mouse, lock-on target switching, independent camera, remap; contextual interact, aim/reload, attack, dodge, parry/guard, inhale, deliberate Last Breath confirmation, loadout.
- Persist character identity/appearance, permanent upgrades, gear and carried/individual faction vault balances, faction flags, dead unique encounters, checkpoint, location and vital states. Single Echo snapshot/recovery token; no duplicate recoveries. Save atomically with backups, handle content migrations and interrupted writes. Quitting in boss arena resets safely outside; timer does not move offline.
- Regional maps and persistent streaming; modular environment kits, appropriate LODs/instancing, occlusion and memory budgets; Navigation Mesh/territory perception with deterministic enemy move selection, no input reading or skill adaptation. World partition only where useful, not mandatory for every level.
- Future co-op authority: host world/story state; investigate replicated combat and checkpoint edge cases, resurrection/echo/currency behavior and invite conditions separately. Current domain modules are not replicated and there is no multiplayer build.

## Art-production enforcement
The Art & Presentation Bible is a release requirement. Maintain an asset registry containing owner/source, license or generation provenance, family, region/faction, style approval, technical approval, LOD/collision status, gameplay-camera approval, placement/repetition approval and known defects. Unapproved assets may appear only in clearly marked development maps and cannot be treated as final content.

Each production sprint includes a consistency pass across new and neighboring content. Track repeated asset sightings along critical routes, material/master-material exceptions, animation defects, scale deviations and unresolved AI artifacts. Do not close a region merely because its asset list is complete; it closes only when the world reads as intentionally composed and the repetition review passes. Reserve production time for authored variants and cleanup instead of treating them as optional polish.

## Milestones and quality gates
0. **Foundation**: approved design records, separate Unreal branch, project skeleton, no destructive change to Godot; domain unit tests for ash and Remnants.
1. **Mechanics laboratory**: import/open project, compile UE module, create test level and placeholder diagnostic pawn (not marketed as playable art). Lock-on, movement, universal weight-aware rolls, weapon-dependent strafe, stamina, attack commitment, timed parry/crit, ranged and reload; rolling always available. Test 3 weapons incl. firearm and mask exposure. Connect core vitality rules, regulator data, geyser menu and actual echo spawn/recovery. Controller test.
2. **Art benchmark**: model/rig approved protagonist; actual original art referenced, custom mask and mutations; proof of animation quality, logo-derived UI, fog/lighting, performance in a real play space. Establish the asset-family specification, variant targets, AI-artifact checklist, asset registry and approved/rejected visual-consistency board. Quality review with Noah before expanding.
3. **Vertical slice**: Concord Hold, initiation, meaningful opening expedition, branching paths and shortcut dungeon, mandatory failed-rescue boss and difficult optional boss. Representative level-up, remnant banking, death/echo, gear and firearm loop, audio, menus, save/load and controller. Measured target PC framerate with graphics options. A slice is a promise of production direction, not completion of 30–40h.
4. **Expand**: region/faction packages using approved art kits and AI templates; prioritize distinctive encounters, narrative consistency and meaningful progression over counts. Test first-run end-to-end campaign before optional extra content, then co-op feasibility.
5. **Polish and release**: broad crash/bug testing, save migrations, performance profiling on actual hardware, accessibility, controller/keyboard and optional streaming. Packaging and distribution with production license/asset provenance verification. Browser experiment only when desktop art and gameplay are stable.
   
## Status of initial code as of this version
The Unreal source foundation defines a C++ vital component bridge and portable tested domain rules. Initial tunings are deliberately provisional: 100 HP, 100 tolerance, 22 mutation per healing; Last Breath 90 sec, +40% temporary health and 1.25x outgoing damage. Ordinary heal that would reach tolerance refuses and requires deliberate Last Breath instead; ambient exposure hitting tolerance is fatal. Player decision and UI warning are crucial. Ledger tracks four vaults and one active Echo / recovery token. Actual render assets, controller, actual geyser actor, save system, combat, NPCs, inventory, full echo AI, death actor and level do not yet exist in this UE project. There is no Unreal editor installed in the current coding workspace; native Unreal compile, editor launch, visual review and packaged playtest remain unverified. Do not describe this source scaffold as a game demo.

## Testing checklist
- Mask meets/exceeds contamination ⇒ zero passive mutation; inhalation still costs. Interrupted healing never applies gain. Regular healing cannot accidentally trigger Last Breath; active exposure can still cause mutation death.
- Thresholds behave at boundaries; regulator slots 1–3 and selection locked to rest. Suppression removes intensity and benefits, not Last Breath. Boss kill and menu/quit behavior obey timer; geyser is only rescue.
- Bank arbitrary amount; insufficient balance fails safely; vaults independent; outside spending carried only; faction switch never makes player hubless. Death claim expires on later death, old echo replaced by new mutation death; echo rewards cannot duplicate. No banking/withdrawal from unauthorized world interaction.
- Dodge usable regardless of weapon weight; timing and movement penalties differentiated. Parry success and failed attempts punished; ranged builds remain viable with geyser ammo resets. Weapon stat deficiencies obvious. No boss input reading.
- Actual playtest at 1080p with CPU/GPU frame timings, 1% lows and memory; adjust shadow, GI, VFX density and streaming before declaring targets met.
- Confirm assets carry original or licensed provenance; references do not grant rights to other games' assets.
- Review every critical route for visible repeats, mirrored layouts, uniform scattering, tiling, duplicated signature damage and inconsistent prop scale. Add authored variants or redress until repetition is unobtrusive and world logic remains clear.
- Inspect every AI-assisted asset for geometry, UV, material, typography, anatomy, animation, audio and temporal artifacts; record the responsible cleanup and approval. No direct generated output receives final status.

## External tooling references
- UE 5.9 announcement: https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available
- C++ setup: https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-your-development-environment-for-cplusplus-in-unreal-engine
- Lumen performance: https://dev.epicgames.com/documentation/en-us/unreal-engine/lumen-performance-guide-for-unreal-engine

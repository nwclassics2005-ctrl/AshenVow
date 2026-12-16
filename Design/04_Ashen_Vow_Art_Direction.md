# Ashen Vow — Art & Presentation Bible
**Private • revised 16 December 2026**

## Mandatory production standard
This document is a binding production specification, not a mood board. Every generated, purchased, scanned, kitbashed or handmade asset must satisfy it before being accepted. Production speed, convenience and asset availability never override visual cohesion. An asset that is technically functional but visibly inconsistent remains unfinished.

Ashen Vow must feel like one deliberately authored world in which every object belongs to its location, history, faction and use. Repetition may establish culture or infrastructure, but obvious duplication, random assortment and procedural-looking placement are defects. Every area needs authored focal points, local wear, storytelling and composition. The approved player concept and emblem remain the visual anchors; the Godot prototype is not an art reference.

## Authoritative references
The user's approved original images are the primary visual reference, not any existing commercial game. In the conversation:
- Ashen Vow: Masked Wasteland Knight.png — approved stylized masked protagonist.
- Ashen Vow Gothic Emblem.png — primary logo/UI language.
- Ashen Vow: A Dark Fantasy RPG Pitch Board.png — mood and design summary.
- Ember-Scarred Knight Among Ruins.png and Ashen Vow at the Ruined Altar.png — supporting visual studies.

This brief preserves the user's art intent; the actual reference pixels must be inspected during modeling/material review before claiming a match.

## Look
High-quality stylized 3D gothic-industrial post-apocalypse. Painterly texture, purposeful materials, silhouette-first proportions. Mature, grounded and atmospheric; not photorealistic, low-effort primitive placeholders, generic fantasy, or cartoon slapstick. Architecture draws on period stone, iron, glass, cloth, wood and early machinery with ash-related improvised science. Biological contamination is physically visible but no intense gore. No glowing spells or magic effects. Strong framing and contrast; sparse warm refuge lights against cold ash. Region palettes distinct, not randomly saturated.
Make characters achievable through modular assets and clear meshes; never sacrifice cohesive design for detail. Model, rig, materials, clothing layering, mask, weapons, equipment, facial customization and mutation variants require deliberate approval. Gas mask should be recognizable at gameplay camera distance and show upgrades physically.

## Asset-family and variation rules
Create families, not isolated one-off props or endlessly repeated clones. A family shares construction logic, material language and purpose while its members differ in silhouette, proportions, damage, age, assembly and local history. Variation must be art-directed and meaningful—not random hue shifts, arbitrary scale changes or AI noise.

Before a reusable asset family is approved, define its silhouette sheet, material set, construction rules, region/faction ownership, aging rules and allowed variation axes. Build enough authored variants that repetition is not conspicuous at gameplay distance. Exact counts are set per asset density during level planning, but the default expectations are:

- Hero or landmark objects: individually authored; no visible duplicates within the same view or memorable route unless repetition has an explicit narrative reason.
- Common medium props such as doors, lamps, carts, worktables, cabinets and machinery: at least 6 meaningful base variants, plus authored state variants where relevant.
- High-frequency small props such as bottles, books, tools, dishes, debris and containers: at least 12 silhouette/material variants per major family, with curated arrangements rather than uniform scattering.
- Architectural modules: corner, end, transition, damaged, repaired and faction-adapted variants in addition to clean repeats; repeated facades must receive unique dressing and wear.
- Ground, wall and roof surfaces: layered macro variation, decals and edge treatments; eliminate visible tiling and identical stain placement.
- Repeated enemies: multiple heads/masks, body proportions, clothing layers, equipment sets, damage states and mutation expressions, constrained by enemy identity and readable combat role.
- Foliage or contamination clusters: multiple meshes, growth stages and authored cluster compositions; avoid uniform procedural carpets.

Counts are minimum planning targets, not permission to mechanically place every variant once. Camera-visible repetition reviews determine whether more variants are required. Variants must preserve collision, interaction readability, LOD behavior and performance budgets.

## AI-assisted asset rules
AI output is reference or raw material until it is inspected and deliberately finished. No image-to-mesh, generated texture, generated model, generated animation, generated audio or generated UI may enter a shipping build without human-guided cleanup and an in-engine review.

Reject or correct: asymmetry without intent; fused, floating or impossible parts; inconsistent scale; broken perspective; unreadable mechanisms; invented pseudo-lettering; texture seams; warped hands/faces; topology and UV defects; incorrect material response; inconsistent light baked into albedo; temporal flicker; animation foot sliding, popping or limb intersections; duplicated signature details; style drift; and any uncertain rights/provenance. Generated concepts do not override established world logic. Keep source/provenance records for every external or generated asset.

No single prompt or generation batch may silently establish canon. New motifs, materials, costume features, symbols and biological forms require art-direction approval before repetition. AI may accelerate iteration; it does not make final aesthetic decisions.

## Uniqueness and placement
Every room, street and traversal segment must have a reason for its layout and contents. Dress spaces according to former function, current occupants, contamination, weather exposure, faction intervention and events. Repeated kits should be transformed through structure, composition and storytelling—not concealed with fog or clutter.

Do not use undirected procedural scattering in hero spaces. Procedural tools may make a first distribution pass for debris, vegetation or ash, but an artist must curate sightlines, traversal, collision, landmarks, combat readability and repetition. Revisit routes from both travel directions and under real gameplay lighting. Adjacent rooms may share a kit but cannot read as copies.

## Animation
Combat must feel deliberate and impactful. Author idle, gait, sprint, directional strafe, lock-on turns, weapon transitions, dodge rolls by weight, stance/guard, attack preparation, motion, recovery, parry, riposte, firearm aim/reload/recoil, hit reactions, stagger, death, inhalation, geyser rest and mutation state changes. Use a shared compatible skeleton, then distinct weapon-specific movesets and IK for hand/foot contacts; blend transitions without canceling commitment windows. No sliding feet, snap-rotating rigs or animation-based hitboxes detached from silhouettes. Animation notifies gate gameplay events such as heal, parry and hit windows. Review from real third-person camera, not only cinematic angles. Boss moves need readable anticipation before contact; stylization can exaggerate silhouettes but not timing ambiguities.

## Environment, light and effects
Use carefully placed architecture, layered silhouette landmarks, weathered material breakup, atmospheric scattering, local volumetric ash/steam, falling ash particles and warm human lights. UE5 Lumen/virtual shadows are candidate desktop features; Nanite for suitable static assets, not a substitute for asset optimization. Regional atmosphere communicates contamination levels but remains navigable; do not make fog hide unavoidable attacks or reduce all scenes to gray. Hide seams with coherent geology/architecture, not dense omnipresent fog. Gas and steam should look industrial and biological, not supernatural.
A geyser is both system and ritual: audible pressure, warm steam, gentle first-person camera zoom, restrained menu, and third-person restoration on exit. The screen should not jar or teleport the player between perspectives. 
Last Breath: explicit change in physical posture/materials/respiration, additional health bar and legible timer. Mutation stages alter silhouette, texture and movement progressively, reversible on rest; no intense gore. Echo body uses authentic player gear snapshots and recognizable corrupted silhouette.

## UI
Use the approved emblem as the visual anchor: original gothic typographic restraint, etched metal/ink/engraving, layered dark cloth/stone tones, utilitarian icons, accent color derived from logo. Maintain legibility and strong hierarchy. No modern neon, generic web cards, arbitrary decoration or exact copies of proprietary interfaces. Menu transitions cinematic but quick to navigate. 
HUD: health/stamina/ammo, segmented mutation tiers and active effects, Remnants, optional lock-on; contextual info fades when unnecessary, but Last Breath timer never hides. Make positive and negative regulator changes explicit in build/stat UI. Inventory uses readable grid, character/equipment model and biology panel. Clear functional descriptions followed by optional cryptic lore. Keyboard/mouse and controller, remappable controls, text scale, color-independent status signals, subtitle options, reduced motion and camera shake. 
## Sound
Mostly environmental tension and silence, gas mask breathing, distant mechanisms, ash wind, footsteps differentiated by material, precise parry/impact sounds. Hubs have warm, restrained themes; bosses use bespoke industrial-orchestral material, Last Breath heartbeat/timer audio optional for accessibility, ending hopeful with closure. Original music, recorded or appropriately licensed sound, no reuse of commercial game assets.
## Visual production gate
Before producing an entire world, approve three in-engine comparisons against the original art: masked player in neutral light and ash-lit location; a frame of the warm Concord hub; a foggy traversal/combat shot with real UI. Use actual assets and playable camera, not images alone. Evaluate recognizable silhouette, materials, proportion, animation blending, texture consistency, UI typography, visibility, atmosphere and GPU performance. Once approved, use a small style-consistent asset kit and expand.

Every asset family then passes four gates: style-sheet review, technical review, in-engine gameplay-camera review, and contextual placement/repetition review. Review at representative high and low scalability settings. Approval can be revoked if later placement reveals repetition, style drift or technical flaws. Maintain a visual-consistency board with approved examples and explicit rejection examples. No region enters content-complete status while obvious duplicate patterns, generated artifacts, material mismatch, animation defects or placeholder-quality assets remain.

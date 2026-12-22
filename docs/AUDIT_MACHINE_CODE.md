# Audit of the machine-code claims (2026-12-14)

Question: does what the port says about Fable.exe (addresses, classes, numbers, rules) agree with the machine code and game.bin?
Run again: `python tools/fable_pc/audit_refs.py`, `audit_vtables.py`, `audit_values.py`, `audit_tables.py`.

## Result
| Check | Compared | Result |
|---|---|---|
| Addresses in docs, Java, native | 346 values | 225 function starts, 73 exact instructions, 31 data, 12 not on an instruction, 5 not addresses (colours, map ids, image base) |
| The 12 not on an instruction | 12 | 10 were off (nine by 1 to 16 bytes, 0x9071f0 by 128) and are corrected; 0x8ee494 is right (byte table inside a function); 0x403000 in FableUi is a colour |
| "Class has vtable" claims | 25 | 25 agree with RTTI (2663 vtables) |
| Number tables in WalkActivity | about 70 | one wrong (wrath), the rest found in game.bin or explained below |
| Combat rules read again in raw disassembly | bandit counters, hit counter, combo, blast | two port errors in the combo, one known simplification |

## Errors found in the port, all fixed
1. Divine wrath and unholy power, level 4: 2 damage, not 3 (both definitions: 1/2/2/2). Step 309 misread it.
2. Combo weight: damage types 9 and 10 have their own weights, 0.06/0.04/0.03/0.02/0.01 (half of the others on the first two tiers). The port used the common 0.12/0.08/0.04/0.02/0.01.
3. Fireball blast is damage type 5 (0x80ca20), which has no weight. 0x6d8790 writes it in the hit history and renews the time, but adds nothing to the combo. The port counted it as type 3.

## Checked and right, though it looked wrong
- Blast damage does not fall with distance: the code can do it (0x80ca20), but the byte is 0 in definitions 11221 to 11224.
- MULTI_ARROW, BULLET_TIME, GHOST_SWORD tables: their values stand with tags between them, so the first script reported them as different. Read by hand, they agree.
- BLAST_*, FIRE_DMG, COMBO_*, STAT_LEAN agree by hand reading. WRATH_TICKS, LIGHT_TICKS and similar are calculated from data; GUILD_* and TOUCH_* are the port's own values.

## Known difference, not changed
- Counter when hit (0x733cf0): the game also asks for a creature component (0x42), a filter (0x738a80), that the current action can be broken (0x6622a0) and the action's own consent (+0x6c). The port only uses chance, duration and pause.

## Limits
- audit_tables.py says "ok" when the numbers stand anywhere in the scanned definitions. Short common rows (1,2,3,4) can pass by accident; that is how wrath passed there. audit_values.py names the definition and caught it.
- 0x78xxxx-style addresses being exact does not prove the description next to them. Only the rules named above were read again; the other descriptions were not.
- native/ numbers were checked only as addresses. No comparison with the running PC game.

# Second pass (step 335, 2026-12-14)

Question left open by the first pass: the addresses are right, but do the functions do what the text next to them says?
Run again: `python tools/fable_pc/audit_fields.py`, `audit_ranges.py`.

| Check | Compared | Result |
|---|---|---|
| Fields (+0x..) named in the steps from 214 on, in the cited functions and one call below | 118 | 106 found by the script; 10 of the other 12 confirmed by hand in the class they belong to (lightning 0x79f8ef, enflame 0x7a4660, berserk 0x78bf00, push 0x7a56b0, multi arrow 0x7cc4d0, rush 0x7a9c0c, wrath 0x78f6e0); 2 are script globals of 0xf2d6e0 that the text itself says are not in the cited code |
| Rules read again in raw code | list below | two port errors, two open points closed |

## Errors found in the port, fixed
1. Fight ranges. 0x6e99b0: d = distance to the target minus the target's body radius (physics +0x34; without a physics mesh it is half of CPhysicsDef +0x28, so the hero has 0.5 m). Front = within 45 degrees (0x1261e50): near if d < +0x74, middle if d < +0x70, long if d < +0x6c + 0.6. Beyond 135 degrees: rear if d < +0x7c + 0.6. Between: side if d < +0x78 + 0.6, 8 or 16 by the side. Otherwise 0x40 = out of range. The port had used the bare numbers.
2. Choice of the sequence (0x6eae20), already fixed in step 334: an attack whenever it is the creature's turn.

## Read again and right
- Attack pattern (0x6e8600, 0x6e86a0): one place on after an attack, at a 0 after 0.5 s.
- Block (0x7332f0, 0x733360): random % 100 < chance, then the block time, then the pause.
- Berserk: damage dealt +0x88 and taken +0x98 are copied to the component in 0x78bf00 and read by 0x78be50 / 0x78be40.
- Shield (0x79e250): mana = damage x +0x138[level]; at 0 mana it ends.
- Multi strike (0x7cca80 factor, 0x7cca60 last blow).

## Open points closed
- Slow time: the player's creature is type 2 (constructor 0x52ab20 passes 2 to 0x666090) and 0x4c9920 says "not slowed" for it; carried things follow their owner; region exits (component 0x64) are not slowed either. This was INFERRED in step 307, now read.
- Counter when hit (0x733cf0): the consent of the current action (+0x6c, default 0x856170) needs two flags, +0xd8 and +0xdb, so the counter starts only where the hit clip may be broken off. The port starts it at the moment of the hit. Known difference, NOT changed: the events that set the flags were not read.

## Limits of the second pass
- audit_fields.py proves that a field is used in the function, not what it means.
- The radius rule was read, not measured in the running game. That the hero has no physics mesh comes from the mesh headers (the first number is 0) and was not seen at run time.
- Not read again: rules of steps before 300 that name no field, quests, camera, native/ (renderer, animation).

# Third pass (step 336, 2026-12-14)

What the second pass left: rules of steps before 300, native/ (camera, cutscenes, terrain, materials, animation), hornet range, time of the counter, guards, quests.

## Native code against the original code
The verify-*.ps1 scripts run the original functions from Fable.exe on the PC and compare the results with the port's. All were run again:
- camera (13 scripts), cutscenes, terrain, sphere, marker distance, Oakvale phase, father rule: PASS, most of them bit for bit.
- bump shader (1024 cases), environment shader (224 cases), lighting table (3990 pixels), material modes (2560), normals, placement (980 records, 976 matrices), coordinates (1107 cases, on both ABIs of the Huawei): PASS.
- 13 scripts had failed for a reason of their own: PowerShell 5.1 loses the quotes in "wb". Fixed; also stderr of adb and javac was taken for an error in verify-coordinates.ps1 and build-device-tests.ps1.
- verify-native.ps1 only tests the compiler and says nothing about the game.
- Quest replay (verify-quest-replay.ps1): the stateful gate and store rules of the father quest give the same results as the original code on both ABIs of the Huawei. It is not a replay of whole quests or dialogues. 34 Python tests pass.

## Animation, read in raw code for the first time
| Rule of the game | Port before | Now |
|---|---|---|
| Key = time x rate, rounded down; positions linear, stored as s16 x scale (0xa52650, 0xa4c1f0) | same | same |
| Rotation between keys: short way round, slerp when 1-dot > 0.05 (0x125a15c), else lerp | always normalised lerp, up to 8.1 degrees off | slerp, quatMix |
| Fade between two clips: the same slerp on the rotations (0xa9dc20) | mean of the matrices, so bones shrank in the middle of a fade | affineMix |
| A track without rotation keys = no rotation (0xa4c480) | rest pose, fingers 5-22 degrees, weapon point 3.6 degrees off | no rotation |
| A clip laid over a pose: rotation multiplied, position added (0xa9f540, 0xa88b60) | the same; until now only chosen by eye in step 295 | PROVEN |

Tools: tools/host/clipslerp.cpp, cliprest.cpp, clipreach.cpp, mixcheck.cpp.

## Rules before step 300, read again
Right: combo add / expiry / drop (0x6d8790, 0x6d8580, 0x6d80e0, 0x6d7550), tiers (0x6d72d0), XP (0x6d77c0), hero level (0x6d64b0), family level (0x7c9ad5), stat level weight (0x851bd0), damage taken (0x868b40), XP per hit (0x83a6cc, 0x8f5c50), spending (0x6d6f60), bow (0x789ce0, 0x78a78d), lightning (0x79f810), fireball (0x7c89a0, 0x7c89f0), mana cost (0x5eeb80), enflame (0x8ee33b, 0x8ba2cc), definition registry (0x44c72b).
Wrong in the port, fixed:
1. Mana came back while the shield was up. 0x57d65a: no mana while the hero has component 0x93 = CTCPhysicalShieldSpell, which 0x79e300 removes when the shield ends.
2. The counter of a bandit who was hit began at the moment of the hit. Event COMBT_ACTION_FINISHED of the clip sets +0xd8 / +0xdb (0x858a20, 0x859936), or less than 6 ticks are left (0x865cf0): 0.267 s for the bandit's clip, 0.6 s for the hobbe's. CORRECTS "known difference" of the second pass.

## Points closed without a change
- Hornet range: its attack clip does not move it (own movement 1 cm) and the sting reaches 0.35 m from its centre. The port's 1.8 m lies inside the game's middle and long ranges. How the game brings it to the hero was NOT found.
- Guards: no guard fights in the port, so there is nothing to test. Steps 334 and 335 named them by mistake.

## Limits of the third pass
- The blend tree above the single fade (C3DAnimationInterpolator, masks, lip sync weights) was not read.
- Not read again: descriptions of steps 213 and 214 (script variables of the running game), 0x838bc0 only in its first part, heal 0x7c3fb0 only in its healing of others.
- A lunge from under 4.4 m after the fix of step 335 still has not been seen.
- No comparison with the running PC game.

# Fourth and last pass (step 337, 2026-12-14)

Closes the points under "Limits of the third pass". THE AUDIT IS FINISHED; what it could not cover is listed at the end.

## Original code executed and compared (tools/fable_pc/emu_anim.py, build/samplevec.exe from tools/host/samplevec.cpp)
Functions of Fable.exe run in an emulator (unicorn) on the same numbers as the port's formulas:
| Function | Cases | Worst difference |
|---|---|---|
| 0xa4c1f0 sampling of a track between two keys (its tables filled by 0xa0db60) | 6000 | 0.0002 degrees, 0.00006 cm |
| 0xa4c1f0 track without keys | 1 | none: no rotation, position 0 |
| 0xa88b60 product used for clips laid over a pose | 500 | 7.5e-8 |
| 0xa52650 seconds to key + fraction | 2000 | none |
| 0x789ce0 bow curve (no hero component, so accuracy weight 1) | 200 | 2.3e-7 |
acos and tanh are in the C runtime DLL and are replaced by the same mathematics.

## Read for the first time
- Blend tree: 0xa9f1d0 a clip or a mix of two branches by weight, five levels deep; 0xa9f540 then goes through a list of layers. Flag bit 2 of a clip: difference, multiplied on. Flag bit 1: full pose, mixed towards by weight (0xa9f9b3), only on bones whose byte in the clip's mask (+0x68) is not 0.
- Masks are the AMSK chunk of the clip (tools/fable_pc/animmask.py): 105 clips have one.
- Lips: 0x6e3b90 puts every viseme on animation layer 0x13 with its weight; 0xa48f10 mixes the weights of two neighbouring frames evenly.
- Damage 0x838bc0 and damage taken 0x868b40 whole: weapon x multi strike x strength x optional factor x berserk, then toughness x berserk and the factors of components 0x85 and 0x86 (0x78e7b0, 0x793cb0). Heal 0x7c3fb0 whole: whole points only, the rest is kept, ends at the total of the level.
- Steps 213 and 214 confirmed: 0xf2d6e0 reads EXPERIENCE_GRANT_*, and the missing value is 0 (0x40e160).

## Wrong in the port, fixed
1. Lips moved too many bones: the mask was made by name and also took L_c_bone_1, R_c_bone_1, Stomach_01 and bip_01_Shoulder. Now the clip's own five: Chin, Chin_tip, Top_lip_st, both cheeks.
2. Viseme weights jumped from frame to frame; now mixed as in 0xa48f10.
3. Hornet hit from 1.8 m. Its attack (0x8b7350) is an ordinary STRIKE_MEDIUM_FRONT without movement, no function moves it to the target, and the sting (weapon_pos_sting) gets at most 0.58 m in front of it. With the hero's 0.5 m: 1.1 m, and it now flies closer first. CORRECTS the third pass: 0.35 m came from a mistake in clipreach.cpp (points are in mesh space, not bone space).
4. Stag beetle bit from 1.5 m; its mouth point gets 0.27 m in front of it: now 0.8 m. The scorpion's pincers reach 1.0 m, so its 1.5 m was right.

## Seen on the Huawei
- Lunge of a LEVEL3 bandit from under 4.4 m: 3.88, 4.29 and 3.48 m, hit after 0.45, 0.55 and 0.35 s; from 5.30 m it missed. (Test hook lunge_test.)
- Hornet strikes at 0.81-1.09 m, beetle at 0.79 m. 57.9-59.5 FPS, 0 FATAL.
- Talk with the Guildkeeper: four lines with lip sync. Close-up of 8 frames (build/shots/week-337-mouth.png): lips and chin take different shapes, eyes, brows and the rest of the head stay still.

## Known difference, left as it is
- Bow aim, lightning and fireball clips are upper body layers in the game: a standing hero's legs come from the clip under them. The port plays the whole clip when he stands (walking has its own legs since step 298). Measured with tools/host/maskdiff.cpp: feet 0-11 cm. Which clip lies under them during a spell was not found, and a wrong one would turn the body by up to 35 degrees.

## Cannot be done from here
- Side by side with the live PC game: DONE in the fifth and sixth passes below; what is still open is listed at the end of the sixth.
- 0x860000-0x8a0000 and the rest of the 20 MB exe were read only where a rule of the port comes from. The audit covers what the port claims, not the whole game.

# Fifth pass: the running PC game (step 338, 2026-12-14)

Fable.exe was started in a window, the new character's autosave loaded (child hero in Oakvale), walked and struck with, and its running code compared with the port (Frida; tools/fable_pc/live_capture.js + live_compare.py, live_rules.js + live_rules_check.py, live_hurt.js).
| What the live game did | Cases | Result |
|---|---|---|
| Sampling of bones (0xa4c1f0) with the game's own clips | 5092 (356 between different keys, 38 by slerp) | same, worst 0.0006 degrees |
| Seconds to key (0xa52650), rates 15, 20, 30 | 6000 | same |
| Strength and toughness at levels 0-7, hero's own definition | 8 + 8 | same |
| Bow curve (0x789ce0) with made-up but equal parameters | 41 | same |
| Combo falls by 0.2 a second, watched on the live counter | 1 run | same |
| Where the combo goes when the hero is hurt (0x6d73d0) | 90 | same |
| Combo table: time and weight (0x6d72d0) | 241 | WRONG in the port, fixed, now same |

Fixed: 0x6d72d0 returns the record of the NEXT step (key above the multiplier), from 20 on the last one. The port took the current step.
| Multiplier | Time before | Time now | Weight before | Weight now | Weight of types 9 and 10 before | now |
|---|---|---|---|---|---|---|
| 1-4 | 10 s | 8 s | 0.12 | 0.08 | 0.06 | 0.04 |
| 5-9 | 8 s | 6 s | 0.08 | 0.04 | 0.04 | 0.03 |
| 10-19 | 6 s | 4 s | 0.04 | 0.02 | 0.03 | 0.02 |
| 20-39 | 4 s | 2 s | 0.02 | 0.01 | 0.02 | 0.01 |
| 40+ | 2 s | 2 s | 0.01 | 0.01 | 0.01 | 0.01 |
So the combo, and with it experience, now grows more slowly. CORRECTS step 293 and the "Right: ... tiers (0x6d72d0)" of the third pass: reading the code alone had missed it.

Huawei: first blow gives combo 0.08 (was 0.12). The times on the phone come from the same table and were not timed.
Fights with a bow, spells and grown-up enemies: see the sixth pass.
The PC game was closed and its autosave put back from the copy in build/pc-save-backup-2026-12-14.

# Sixth pass: real fights in the running PC game (step 338, 2026-12-14)

The save only has a child, so the running game was given what was missing through its own functions (memory only): CGameScriptInterface 0x1260f0c (+0x16c create creature, +0x1e4 give object), component CTCInventoryAbilities (0x6f, levels at +0x160) and the cast 0x5eea9b. Tools: live_console.js + live_cmd.py (runs a command in the game's thread), live_fightlog.js, live_magic.js, live_combo.js + live_combo_check.py.

Same in the live game and the port:
- sword 3 x (1 + level/7) at strength 0, 1, 3, 4; blow of a bandit 3 x (1 - level/14) at toughness 0, 3, 4, 5
- combo: 480 hits of all 11 damage types in random series, largest difference 1e-6 (after the fixes below)
- bow: two arrows at 0.87 and 2.27 s of draw = 6 x curve
- enflame 8/18/30/50, its mana 180/280/440/640 and 5 will XP; force push mana 120/150/180, 1 will XP, 1 damage at the end or the rest of the way at a wall; mana of lightning 30

Found WRONG in the port and fixed:
| Rule | Port before | Game |
|---|---|---|
| Loss of health (0x6a68f0) | nearest whole number: 4.29 takes 4, 2.14 takes 2 | UP: 5 and 3 |
| What the combo counts | the rounded loss | the exact damage, at most the health left |
| Damage of an arrow of the yew bow | 1 x curve (CWeaponDef) | 6 x curve (projectile definition +0x54, 0x7bee10) |
| First blow with no earlier one | x1 | x1.5, it counts as another type (0x6d7080) |
| Memory of earlier blow types | until the combo is 0 | 3 s after the last hit (0x6d867d) |
| Time of the combo | from the step after the blow or wound | from the step before it |

Huawei, same case as on the PC (strength 3, bandit): 4.2857 damage, combo 0.5143 then 0.8571, dead after 4 blows (20 health); arrow 0.415 s = 4.85 damage, x2 after the sword.

Fireball, lightning, heal, drain life, shield, summons and the other abilities: see the seventh pass.
CORRECTION: "no answer" during spells was mostly a message box of the game (first bad deed), not a crash. The PC save folder was put back from build/pc-save-backup-2026-12-14 and compared.

# Seventh pass: every hero ability in the running PC game (step 339, 2026-12-14)

The spells were started wrongly before: the second argument of 0x5eea9b is 0 for a tap; with 1 the spell asks whether the button is still held (0x8edf3c). live_magic.js answers that question until S.hold, so all abilities run.
Ability ids: 1 force push, 2 slow time, 3 enflame, 4 shield, 5 turncoat, 6 drain life, 8 berserk, 9 multi strike, 10 summon, 11 lightning, 12 assassin rush with blast (charge), 13 rush, 14 heal, 15 ghost sword, 16 fireball, 17 multi arrow, 18 divine wrath, 19 unholy power. Never use 20: it is outside the array.

Same in the live game and the port (levels 1-4 unless noted):
- mana at the start or per second of all 18 abilities
- lightning 1.75 and 6 damage (levels 1, 4), 5 and 10 mana a tick; fireball blast 16.5 and 30, 130/360/560 mana; drain 2/4/6/8; charge falls off with distance; enflame and push as in the sixth pass
- push: sleepers get the damage by distance, the others 1 or the rest of the way at a wall
- shield: mana for a blow of 3 = 180/135/90 (levels 2-4)
- multi arrow x 0.5/0.5/0.45/0.5; multi strike 2-5 blows x 0.75/0.67/0.69/0.7
- berserk x 1.25/1.5/2/2.5 given, x 1.5 taken (level 2)
- slow time: the others act every 2nd/3rd/3rd/4th tick, the hero every tick

Found WRONG in the port and fixed:
| Rule | Port before | Game |
|---|---|---|
| Divine wrath and unholy power hit every | 9/9/8/7 ticks | 4/4/3/2 ticks, and once more at the end (0x791b21) |
| Berserk factor grows by 0.1 | with each blow the hero gives | with each blow he TAKES, also a guarded one (0x839ecb) |
| Heal | level 1 gives 15 | 14: health is added only when more than 1 is saved up (0x7c41d1) |
| Time between blows of multi strike | 0.5/0.4/0.35/0.3 s | 7/6/5/4 ticks |

Not changed: wrath does 100 x its damage at once to things and creatures outside the creature list (objects with 1 health); the port has no such things in its fights.

Huawei PASS: berserk 1.25 -> 1.35 after a blow taken; wrath level 4 every 0.13-0.15 s, level 1 18 hits + the last = 19, the same number as on the PC; five blows 0.27 s apart of 2.1; heal 15 -> 85 plus the normal 3.8 (data scale 5, so 14); 59.5 FPS.
Durations, what the called creatures do, prices and the missing mana: see the eighth pass.

# Eighth pass: durations, helpers, prices, morality, blows of the enemies (step 340, 2026-12-14)

Tools: live_watch.js (components of the hero with ticks, price(), lists() of an ability's definition), live_creatures.js (stat(def), near(def) and the blow of each kind).

Same in the live game and the port:
- mana and price lists of all 18 abilities on all 4 levels, read from the definitions in memory; unholy power 300 and 350 mana a second on levels 3 and 4
- ghost sword 30.1/35.1/40.1/45.1 s, summon 25.1/40.1/60.1/90.2 s, berserk 15.5/18.5/23.5/30.5 s, turncoat 18/28/42/58 s
- turncoat 8/16/32/64 points a second, threshold = health
- health of all the port's enemies; blows of wasps 1, beetle 1, queen 3, scorpion 1, hobbe 2, summoned wasp 5, thorns of the nymph 5, sword health 25. Wasp LEV_02 0.33 (3 blows).

Found WRONG in the port and fixed:
| Rule | Port before | Game |
|---|---|---|
| Limit of morality | 1000 (field +0x64 taken by mistake) | 2000 (+0xd0, 0x57a67e), a child 100 (+0xd4, 0x57c398) |
| so: effect on prices | twice too large | 46000 -> 44275 for a summon at 500 |
| so: last level of a good / evil spell | from 320 / -340 | from 640 / -680 |
| Birthday deed | 1 | 2 (0.001 of the limit, 0x899f55) |
| Blow of a ghost sword | 1 | 10: the attack itself multiplies (virtual +0x140 of thing +0x100, 0x838c9c) |
| Bandit grunts | all 2 | LEVEL1_A 2, the base kind and LEVEL1_B, C, D 3 |
| Bandit leader | 10 | 4.875 |
| Bolt of an archer | 1 | 2, and 3 with his blade |

CHOSEN: one blow of a ghost sword each 2.7 s, the mean of 13 live blows of 4 swords.
A blow without a weapon (kick or push) of grunts and archers does 1, type 1, seen now and then; the port does not have these blows.
Huawei PASS: four swords of 10 kill a leader (80) with 8 blows, he does 4.875 to a sword; morality 500 -> 502. Prices: with the sum in double the port's formula gives all 12 live prices (morality 500 and -500) exactly; calculated, not read on the phone. Deeds: the game's own script function (+0x270, 0x899ef0) with 0.001 and -0.001 changed the live morality 0 -> 2 -> -2. Huawei: grunt LEVEL1_A 2, LEVEL1_C 3, bolt of an archer 2. Archer's blade on Huawei: 7 blows of 3 (15 in port scale) after locking on and walking in; bolts 2.

Outside this audit: looks and sounds were not compared, they are not rules of the machine code.

AUDIT CLOSED (2026-12-14): the abilities, damage, prices, morality and enemy blows listed in the fifth to eighth passes were compared with the running game. Values marked CHOSEN or INFERRED in HANDOFF_CLAUDE.md are still the port's own, not read from the game.

# Ninth pass: CHOSEN values of the archer (step 341, 2026-12-18)

Live PC, CREATURE_BANDIT_ARCHER_LEVEL1 created 3-22 m from a standing hero, distance sampled each second:
- started at 3, 7, 11, 12 and 15 m he ran in and used his blade from 0.9-1.1 m, a blow each 60-90 ticks (4-6 s);
- started at 17 m he stopped at 11.34 m and shot: bolts at ticks 4703 4743 4784 4817 4855 4888 4935 4967 5000 (32-47 ticks, mean 2.5 s);
- at 18 m he walked to 13.8 m without shooting in 22 s, at 22 m he did not notice the hero.
What makes him charge or stay was NOT found (not the distance alone).
Port changed: shooting up to 11.5 m (was 10), a bolt each 2.5 s (was 3). Huawei PASS: bolts every 2.51 s, phone save SAME 12, PC save restored.
Still CHOSEN for the archer: 2.5 m as the edge between blade and bolt, and the port lets him shoot instead of always running in.
The other CHOSEN values (56 marks in WalkActivity.java) are not checked yet.

Archer's choice, read in the code (step 341b): CAIStateGroup_CreatureRangedCombat2 (vtable 0x128c814, name SG_CREATURE_RANGED_COMBAT_TWO) may run (0x91ea70) only when
the creature has the flags +0x24 & 0x100000 and +0x34 & 0x100000 and +0x24 & 8, its component 0x23 says yes in 0x65bfce (a count from 0x65a41c above 0, most likely bolts left),
its target is the one its component 8 attacks (0x864840) and the target's component 0xf3 is not set (0x7e2790). No distance is tested there:
which group wins (blade or crossbow) is decided by the AI's choice of state groups, NOT read yet. Live, 9 bolts were shot and then none (tick 5000), which fits a count of bolts; not confirmed.

# Tenth pass: how an archer chooses blade or crossbow (step 342, 2026-12-18)

BRAIN_BANDIT_ARCHER (game.bin; name = names.bin offset + 20) lists state groups with priorities, the higher one wins:
SG_MELEE_COMBAT_NEARBY2 241 and SG_MELEE_COMBAT_NEARBY_ATTACK_WHEN_VERY_CLOSE 240 above SG_CREATURE_RANGED_COMBAT_TWO 233 (also ADVANCE_IN_COVER 212, FIND_COVER 234, USE_COVER 235, PREFERRED_FIRE_POINT 238).
Both melee groups (test 0x93d800) need the target closer than component 0xaa +0x64 of the creature, read live = 10 m (3D distance, 0x93d9eb).
- NEARBY2 (0x93db10) also needs the target in the same navigation area (0x661d20 of both places).
- VERY_CLOSE (0x93dc10): height difference under 2 m and flat distance under 1.2 x (own radius + target's radius) + 2 = 1.2 x (0.6 + 0.3) + 2 = 3.08 m (live radii).
- RANGED_COMBAT_TWO (0x91ea70) tests no distance (see ninth pass).
So: within 10 m the archer runs in and uses his blade; farther he shoots. This explains the ninth pass (charges from 3-15 m once he had come within 10 m; stood at 11.34 m and shot).
Port changed: shooting only from 10 to 11.5 m (was from 2.5 m). Huawei PASS: an archer 5.6 m away ran in and struck 4 times for 3 (15 in port scale), shot build/shots/week-342-archer-charge-huawei.png; phone save SAME 12, PC save restored.
NOT PORTED: navigation areas (the port has none, so the same area is assumed), cover groups. Still not confirmed: that the count in 0x65a41c is bolts.

Blow intervals, first look (step 343, 2026-12-18), one creature 2.5 m from a standing hero for 20 s; NOTHING changed in the port, too few blows:
- PC ticks of blows: grunt LEVEL1_A 706 819 934 (7.6 s); grunt 1172 1227 1282 1387 1442 (3.7 s, once 7 s); leader LEVEL1 one blow; wasp LEV_02 every 54 ticks (3.6 s); LEV_03 every 24-26 (1.6 s); hobbe, beetle, scorpion, wasp LEV_01 did not strike in 20 s.
- Huawei (14 s): grunt A 9.8 s, grunt 9.2 s, leader 5.4-6.0 s, beetle 1.5 s; hobbe and scorpion no blow.
Next: longer runs with the hero fighting back, and the code of the combat sequences (COMBAT_SEQUENCE_*), before any change.
Grunt rhythm settled (step 343b): Huawei 40 s, blows at 32.65 36.63 46.25 49.19 53.89 s = 4.0 / 9.6 / 2.9 / 4.7 s. Every long gap follows "goes round a wall" (the test spot on the phone stands by a low wall, the path finder takes 3 s, CHOSEN).
Without the wall the port gives 2.9-4.7 s, the game 3.7 s (EASY pattern 1 0 0 0: clip 1.433 s + leap 0.967 s + 3 x 0.5 s). No change. The 14 s run above was too short and caught the detours.

Attack patterns of the port's enemies against the hero (step 344, first pattern of each style, game.bin):
grunt STYLE1 EASY (port 3 pauses ok), STYLE2 HARD (1 ok), STYLE3 CONTINUOUS (0 ok), BANDIT_LEADER_ATTACK_STYLE MEDIUM (port had 3, now 2), archers EASY (3 ok),
HOBBE_GRUNT_ATTACK_STYLE_BASIC EASY (3 ok), SCORPION_ATTACK_STYLE MEDIUM (2 ok), BEETLE_ATTACK_STYLE CONTINUOUS (0 ok), wasps as step 319 (ok).
Huawei PASS: leader's next turn 2.43 s (was 2.93), blows at 02.7 08.4 13.6 17.4 23.0 s. Phone save SAME 12. Backup %TEMP%/Walk49.bak.
The live leader (one blow in 20 s on PC) and hobbe, beetle and scorpion (none) are compared by these data only, not by a live rhythm.

Bolts (step 345): 0x65a41c adds the counts (+0x74, -1 = endless) of the items kept in component 0x23 (list +0x64); RANGED_COMBAT_TWO needs that sum above 0. INFERRED: these are the archer's bolts. The port's archers have endless bolts; the live stop after 9 bolts is not proven (the log keeps only recent lines).
The 56 CHOSEN marks are sorted in docs/CHOSEN_LIST.md.

Age per bought level (step 346): 0x6d8a1f adds the float at +0xd0 of the object at +0xd0 of 0x6869d0's result (the global hero definition); read live = 0.7 (port had 0.6, CHOSEN). Huawei: 28 levels -> age 37.6 = 18 + 28 x 0.7. Phone save SAME 12, PC save restored.

Charge and rush touch (step 347): the battle charge update (0x7a88e7) keeps a list of touched things (+0x70) and checks the new one (+0x24, set by the body contact) with a plain find (0x6c4060); there is no distance of its own, so the touch is the contact of the two bodies: hero radius 0.3 + bandit 0.6 (live) = 0.9 m (port had 1.1). Rush: 0.4 + both radii = 1.3 m for a bandit (port had 1.1).
Radii of other kinds were not read; the port uses the bandit's for all. Huawei PASS: charge level 4 hit a grunt at 0.78 m for 50, ended after 10 m. Phone save SAME 12. Backup %TEMP%/Walk51.bak.
Step 348: radius per kind from CPhysicsDef (tag 0x6de272e8 x 0.5): bandits, leader, archers, hobbe, nymph 0.6; stag beetle, scorpion 0.3; wasps, ghost sword 0.1 (queen not found under that name). The hero's data radius is 0.5 but the running game uses 0.3 ([+0x60]+0x34); the port keeps 0.3.
Huawei PASS: charge hit a beetle at 0.60 m (touch 0.3 + 0.3), rush put the hero 1.30 m behind a grunt (0.4 + 0.3 + 0.6). Phone save SAME 12. Backup %TEMP%/Walk52.bak.

Hit window (step 349): the animation event parser (0x856896 COMBT_STRIKE_EVENT sets the 'weapon hits' flag, 0x856912 COMBT_STOP clears it) keeps the weapon live for the whole window. The hero's blow in the port now lands at the first frame of the window with a target within 2.2 m, else at the window's end (was: one test in the middle). Huawei: 4 taps on a grunt, hits 85 and 70 hp; phone save SAME 12. Backup %TEMP%/Walk53.bak.
Still middle of the window: the creatures' blows (CHOSEN 36).
Step 350: the creatures' blows land at the start of their strike window (the game tests from there; the hero is in reach when they attack): bandit LEFT_1 0.367 (RIGHT_1 0.033), hobbe 0.367, scorpion pincers 0.367 (the tail 0.5 is not separated), wasp 0.433, beetle 0.433, ghost sword 0.35 (0.333 / 0.367). Huawei: grunt hit 0.38 s after its attack began, beetle 0.44 s. Phone save SAME 12. Backup %TEMP%/Walk54.bak.
Queen radius (step 350b): CREATURE_STAG_BEETLE_QUEEN 0.3 (as the beetle kind in bodyR), CREATURE_QUEEN_NYMPH_01 0.6, summoned wasps 0.1. Nothing to change.

Bolts settled (step 351, live): the archer shot bolts at ticks 715 882 968 1050 1134 1381 1469 1548 1631 (9 and on) while 0x65bfce returned 0 all the time (one object, 378 calls).
Re-read of 0x91eb05: a 0 there jumps straight to 'may run' (0x91eb54); only a count above 0 adds the test of the target's component 0xf3. So it is NOT a supply of bolts: the archer's bolts are endless, as in the port. The INFERRED line of step 345 was wrong.

Side and rear (step 352, CHOSEN 42): the engine's own split of directions (0x85beea, strafe jumps) is FORWARD within +-45 degrees, LEFT / RIGHT from 45 to 135, BACK beyond +-135 (constants 0x125d2b8, 0x1276938, 0x127693c, 0x1276948) - the same limits the port uses for side and rear.
NOT found: where the classes 8 / 16 / 32 of the BODGED side strikes are set, and the 90 degree reach of a blow. Port unchanged.

Fireball (step 353, CHOSEN 19): FIREBALL_1..4 in game.bin carry 20.0 under tag ef26c508 (also 20 for Briar Rose and Jack, 15 and 30 for other shots: the speed, not named) - the port's 20 m/s is right; damage 8/18/35/70 under tag 3c6e8b0a = port FIRE_DMG.
The ball leaves at PERFORM_ACTION of the deliver clip: ARMED_DELIVER_01 0.2 s, WITH_BOW_DELIVER_01 0.267 s (port had 0.15 s). Huawei: thrown 0.51 s after the cast began (0.3 s hold + 0.2 s). Phone save SAME 12. Backup %TEMP%/Walk55.bak.
Still CHOSEN in 19: target as with the bow, no blast radius for the direct target; "at least 130 mana" is the level 1 price.

Hero special clips (step 354, TMEV): berserk ANIM_HERO_SPECIAL_BERSERK_01 has one event, RUMBLE at 0.567 s - the port now starts the rage there (INFERRED, was 60 % of the clip); Huawei: rage on 0.58 s after the cast. Wrath MULTI_STRIKE_01..04 first COMBT_STRIKE_EVENT 0.033 / 0.133 / 0.133 / 0.133 s: the port already takes it (evHit, step 349), the 40 % comment was stale.
MULTI_ARROW_CAST, SLOW_TIME_*, HEAL_*, FORCE_PUSH, LIGHTNING_* have no events: their moments stay CHOSEN. DRAIN_LIFE_01 PERFORM_ACTION 0.5 and DRAIN_LIFE_INTO_01 0.767: drain not changed (the port's drain uses INTO / LOOP / RELEASE, not DRAIN_LIFE_01). Backup %TEMP%/Walk56.bak. Phone save SAME 12.
Step 355 (CHOSEN 6): [0,4]/[4,0] x2 and [3,2,3] x2.5 can never apply to the same hit (the last type would be 4 or 0 against 3); build/live_combo.json holds 78 and 12 such live hits and live_combo_check passes. Only a comment changed.

Fireball blast (step 356, CHOSEN 12, live PC pid 8028, ability list 16 = fireball): level 4 charged - the target takes type 3 x70, then everyone near, the same target too, type 5 x30 (0x80cb18). The port left the direct target out of the blast; now it does not. Huawei: "fireball hits 22", then "blast hits 22 at 1.1 m". OPEN: an uncharged level-0 ball in the game showed only the type 3 x8 hit and no blast; the port still blasts at charge 0 (one sample). PC save restored, diff -r clean. Phone save SAME 12. Backup %TEMP%/Walk57.bak.
Step 357: the OPEN point of step 356 is settled from game.bin - only FIREBALL_3 and FIREBALL_4 name an explosion definition (offset 131 -> FIREBALL_EXPLOSION_3 / _4); FIREBALL_1, _2 name none. The port now blasts only at charge 2..3 (0-based). Huawei: uncharged ball "hits 22", no blast. Phone save SAME 12. Backup %TEMP%/Walk58.bak. BLAST_DMG[0..1] are now unused.
Step 358 (CHOSEN 10): the step-248 comment "35 damage (3 hits) ... CHOSEN values" was stale - beetle health and damage are DEF_HEALTH / DEF_DAMAGE from game.bin (step 294), the blow moment from the clip events (349-350). Comment only.

Notice distance (step 359, CHOSEN 8, live PC pid 12864): a stag beetle put at 14.0 m walked to the hero (3.97 m after 7 s); from 14.5, 15, 15.5, 16, 17, 18 m it did not. A grunt from 14 m came to 1.58 m. Component 0xaa holds 5 (+0x60) and 10 (+0x64) for both, so the 14 m comes from elsewhere (not found). The port's 6 m (attack and the wander stop) is now 14.2 m. Huawei: no crash, the beetle walked to the hero (it was spawned 5.6 m away; the 14 m edge itself was not tried on the phone). The 12 m home leash is still CHOSEN. PC save restored, diff -r clean; phone SAME 12. Backup %TEMP%/Walk59.bak.
Step 360 (CHOSEN 20): ANIM_HERO_OUT_OF_ENFLAME_01 has one event, PERFORM_ACTION at 0.333 s; FLAME_HIT 0.36 -> 0.333 s. Huawei: enflame start 01.176, hits grunt 22 at 2.1 m at 01.887. Phone save SAME 12. Backup %TEMP%/Walk60.bak.
Step 361 (CHOSEN 50, not settled): ANIM_CREATURE_WOOD_NYMPH_THORNS_RISE_01 has no TMEV event; OBJECT_WOOD_NYMPH_THORN_TRAP and THING_EXPLOSION_WOOD_NYMPH_THORNS hold no time (only 1.5 radius, -2). Nymph clips: CAST_SPELL_01 STRIKE 0.033-0.833, CAST_SPELLS_02 PERFORM 0.833, SUMMON_BEETLES_01 0.167, APPEAR 0.067, DISAPPEAR 0.367. A live run (pid 8260) was started and closed without a measurement: no hook for thing creation is known. PC save restored.
Step 362 (CHOSEN 18, not settled): NULLDEF_SPECIAL_ABILITIES_LIGHTNING_SPELL_DEF is 30 tag fields all 0; HERO_ABILITY_WILL_LIGHTNING holds the price table only; the ANIM_HERO_SPECIAL_LIGHTNING_* clips have no TMEV events. The 10 m target range and the 0.2 s before the first hit stay CHOSEN until a live measurement.

Lightning live (step 363, PC pid 13528): ability 11 = lightning (damage type 2, 1.75 per hit at level 1, about 13-14 ticks apart = LIGHT_TICKS 13). First hit 2 ticks (0.133 s) after the cast, seen twice; the port waited 0.2 s, now 0.133 s. Range NOT settled: the grunt was hit at 3 m once, then not at 3-16 m with hold 20 and not at 4-14 m with hold 30 (the grunt is put on the hero's facing line, the hero turned while fighting; a cone or lock rule is likely). Ability 5 made no type 2 hits; 12 = physical blows (type 0). A spell (id 1, 2 or 6) gave "first bad deed" - the PC save was restored after the run, diff -r clean. Huawei: a short tap releases at 0.18 s without a bolt hit, no crash; phone SAME 12. Backup %TEMP%/Walk61.bak.

Kills by allies (step 364, CHOSEN 7): the morality of a kill is CKilledThing (vtable 0x127233c, applies [def+0x28] by 0x57c2e6), raised only in CEventDied::Process 0x8115a0, which first needs its owner to have the hero flag (0x10 at +0x20 of component 4). 0x664345 builds CEventDied and hands it to component 0x42 of the killer (esi). So a summoned creature that kills gets the event itself and no morality reaches the hero - INFERRED, not seen live. The port no longer adds morality for type BY_CREATURE. Huawei: ghost swords killed grunt 22 ("brawl 23/26 hits 22"), no morality line. Phone SAME 12. Backup %TEMP%/Walk62.bak.
Step 365: TMEV sweep of the hero clips for shield, multi arrow, slow time, battle charge, assassin rush, ghost swords, turncoat and summon: none has an event, so items 21, 28, 29, 31, 34, 35 cannot be settled from clip data; they need live measurements (as steps 356, 359, 363).
Step 366 Huawei (test hook gen_off moves the hero along x): hero 11.97 m from a stag beetle - it walks to the hero; hero 16.0 m - it only wanders near home (3286, 3399). The 14 m notice of step 359 works on the phone. Phone SAME 12. Backup %TEMP%/Walk63.bak.
Step 367 (CHOSEN 8 leash, not settled, PC pid 11416): moving the hero by writing his position (component 2 +0xc/+0x10, 2 m every 2 s) does not draw a beetle that was 6 m away; it stayed 3-7 m from its spawn while the hero went to 26 m. Teleporting is no way to measure the leash; a walking hero is needed. PC save restored.
Step 368 (CHOSEN 8 leash, PC pid 596): walking the hero away with the S key (bot.py) - a beetle put 5 m away followed him: beetle 6.3, 10.1, 13.8, 16.3, 20.3, 24.0, 27.0, 28.9 m from its spawn, gap to the hero 1-13 m; the hero got stuck at 29.6 m and the beetle stayed with him. So the leash is at least 29 m without any hit. The port had 12 m (30 m only when angry); now 30 m always. Huawei: beetle walks to the hero at 12 m, no crash; the leash itself not tried on the phone. PC save restored; phone SAME 12. Backup %TEMP%/Walk64.bak.
Step 369 (CHOSEN 18 range, not settled, PC pid 11468): with live_magic cast(11) only the first held lightning of a run hits (3 m, 1 s after the grunt appears); every later cast, also at 3 m, makes no type-2 hit - the tool state, not the range, blocks it (cast at once after near() never hits). Range stays CHOSEN 10 m; a fresh game per distance would be needed. PC save restored.
Step 370 (CHOSEN 18 range, still not settled, fresh PC run pid 4352): first cast at 7 m no hit; 3 m and 5 m no hit; 3 m with the hero facing the grunt (facing -0.09,-1.00, grunt at -0.09,-0.93) hit at once; then 3-13 m with 2.5 s waits all no hit. The same setup hits or not, so live_magic cast(11) is not a usable range probe; the target choice of the real cast (lock, cone, line of sight) is unknown. Port stays 10 m. PC save restored.
Step 371: the lightning damage site 0x7a2199 (function around 0x7a1xxx-0x7a2xxx) gets its target from the caller; the only float constant read in 0x7a0000-0x7a4000 is 1.0, so the range is chosen before (spell code), not found.
Step 372 (CHOSEN 55, prologue bully): ANIM_VILLAGER_BOY_PUNCH_ANOTHER_BOY_LEFT/RIGHT_01 have no events. game.bin: CREATURE_BS_VILLAGER_BOY (also the child template) damage 1.0 (tag f9f0a6a7), health 12 (tag 8687b478); CREATURE_HERO_CHILD health 32. The port uses hero HP 100 and a 15 HP punch in the prologue; in game units that is 32 HP and 1 per punch (about 32 punches). Not changed: the prologue HP scale is shared with its HUD and regen; a separate step.
Step 373 (CHOSEN 55): the port already maps game health x5 (DATA_SCALE = 100/20, level-0 hero 20 = 100), so the bully punch is 1.0 x 5 = 5 (was 15), also in the knockdown check. Build pass; NOT run on the Huawei (no prologue test save at hand). Backup %TEMP%/Walk65.bak.
Step 374: tried to see the 5 HP bully punch on the Huawei - new game (save moved away) with kick_test, 50 s: no kick and no bully punch in the log (the hook needs a prologue state this start does not reach). Not verified on the phone. Phone save SAME 12.
Step 375: fight_test on a copy of the player save, 45 s - no bully punch in the log (the save is not at the prologue bully). The 5 HP punch stays unverified on the phone; a prologue save is needed. Phone SAME 12.
Step 376: a new game (no save) with fight_test starts in region "guild", not in the Oakvale prologue, so the bully cannot be reached on the phone this way; the 5 HP punch stays unverified. Phone SAME 12.
Step 377: also with the guild0.* / lookout0.arrived markers moved away (restored after) a new game starts in "guild"; the prologue bully is not reachable in this build from a fresh start. The 5 HP punch is checked by build only. Phone save SAME 12, markers back.
Step 378 (CHOSEN 49, not settled, PC pid 14720): CREATURE_QUEEN_NYMPH_01 put 7 m from the hero in Oakvale for 45 s: one attacker only (4 damage calls, 0x1661bbc0 next to the queen), no beetles on screen (build/../scratchpad b5.png). The queen does not summon here (her brain may need her home area); two beetles per summon stay CHOSEN. PC save restored.
Step 379 (CHOSEN 49): game.bin family QUEEN_NYMPH_SUMMON_FAMILY = count 2 (tag 69030cc5) then member def indices 0x4fe, 0x4ff = CREATURE_NW_ICE_HORDE_01, CREATURE_NW_ICE_HORDE_02 (same layout: NYMPH_QUEEN_01 count 1 -> CREATURE_QUEEN_NYMPH_01; FROSTY_BALVS_AND_NYMPH_QUEEN count 4 -> 3 balverines + the queen). So "two per summon" is right, but the queen's summons are two ice horde creatures, not stag beetles as in the port. Port not changed: the port has no ice horde creature loaded; this is a design gap to decide, not a number.
Step 380: the indices are right (0x4cd balverine, 0x4df queen, 0x4fe/0x4ff ice horde 01/02; stag beetles are 0x510-0x513). No NYMPH definition refers to QUEEN_NYMPH_SUMMON_FAMILY, to the ice horde or to a stag beetle, so which family the queen summons is set elsewhere (script or code by name). The count 2 is the only settled part; the kind stays open (clip ANIM_CREATURE_NYMPH_SUMMON_BEETLES_01 speaks for beetles, the family for ice horde).
Step 381: Fable.exe holds only KING_SCORPION_SUMMON_FAMILY by name; QUEEN_NYMPH_SUMMON_FAMILY appears only in names.bin and as its own definition, referenced by nothing. Read as unused data; it does not decide the queen's summons. Port unchanged (beetles, two per summon, CHOSEN).
Step 382 (CHOSEN 49): the "two beetles per summon" comment was stale - since step 331 the port summons 3 (CSummonDef +0x30/+0x38/+0x3c) and notes that the queen wants the ice horde with beetles standing in; QUEEN_NYMPH_SUMMON_FAMILY (step 379, 2 ice horde) agrees on the kind. Step 381 "likely unused" is withdrawn as a guess. BRAIN_NYMPH refers to BEETLES_02 (2 beetles + 2 beetle queens). Comment only.
Step 383 (CHOSEN 49 rest): CNymphDef 10291 floats 5, 1, 4, 8, -2, 0.5, 1, 1 - no 0.4, so the 40 % teleport is not a field there; not settled. Audit paused here (usage limit): 16 G entries remain in docs/CHOSEN_LIST.md.

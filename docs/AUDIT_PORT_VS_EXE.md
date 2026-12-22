# Audit: SlopPort vs Fable.exe machine code (started 2026-12-19, step 417)

Source of truth: the full Ghidra decompilation of Fable.exe (step 416) in
`D:/gry/Fablr/fable_decomp/functions/<address>.c` (outside the repo) and the level data
`data/Levels/FinalAlbion.wad`. Pseudocode is Ghidra's, not original source; no PDB, so names are addresses.

## Sources that settled most guesses (step 419-422)
- **FableDecomp** (BuffJesus/FableDecomp, MIT licence, clone in `D:/gry/Fablr/FableDecomp`): names of functions, of the 922
  script API slots and of the fields of the script definition (`CScriptDef`, struct layouts from Ego_r.pdb).
- **script.bin / SCRIPT_DEF**: every tunable number of the quests, stored by field name (tag = CRC32 without final xor).
  Full dump: `docs/reference/SCRIPT_DEF.txt`; Arena waves: `docs/reference/ARENA_ROUNDS.txt`.
  In the code the same def is `DAT_0143e90c + offset`; retail offset = listed offset - 0xb0 in the middle part (checked:
  0xe78 = BAC_EnemiesToKillInFirstArea, 0xd74 = BanditReinforcementDelay); -0xa8 for the DB*/FH* part.
- **game.bin quest cards**: gold and renown of every quest, `docs/reference/QUEST_CARDS.txt` (`tools/fabledecomp/quest_cards.py`).
- **FinalAlbion.wad .tng**: placed enemies, spawn markers, puzzle tiles (`tools/fabledecomp/ents.py`).

## How the quest scripts look in Fable.exe
- Each quest is a C++ class; it calls `CGameScriptInterface` through the vtable at this+0x40 (slot = offset/4).
  Slots are named (FableDecomp `cgsi_slots_aligned.tsv`); annotated quest code: `D:/gry/Fablr/fable_decomp/quests/`.
- 0xcbfb7d = RunCutsceneMacro_Func, the cutscene interpreter (the one function Ghidra could not decompile).

## Verdicts
| Quest | Original (evidence) | Port now |
|---|---|---|
| Q_WaspBoss 0xe12580 | 2 placed hornets WaspChaser + WaspAttacker, then queen at MK_WQ_STARTING; helpers CREATURE_HORNET_PICNIC (WB_CreaturesSpawned) | same; helper count 3 still a guess. The quest code (0xe12580, 0xe13310) spawns no helpers and WB_CreaturesSpawned (offset 0xeec) is read by no function except the copy operator 0xf2a250, so the queen's creature AI must call them |
| Q_OrchardFarmRaidGood 0xdcd1d0/0xdcd350 | teams of 2, 3 waves, counter /6, 10 s pause (BanditReinforcementDelay) | same; spawn next to the farmer, no guards, no crates |
| Q_BanditCampBossBattle 0xd0ee70/0xd0f640 | alarm after 12 kills in each camp part, then CS_BANDITCAMP_ALARM_OUTER/_INNER | same count; guards come 4 at a time next to the hero (guess) |
| Q_Arena PlayWave 0xf1eed0 | SCRIPT_DEF.ArenaRounds: 5x4 waves, then 2 earth trolls, 2 rock trolls, scorpion king; 16 ArenaSpawn markers | same creatures, counts and spawn points; Whisper helps from round 3 (step 424); rounds 3/4 order corrected (balverines, then undead) |
| Q_BountyHunt 0xd18df0 | 4 grunts LEVEL3_A/B/C/D | same |
| Q_SummoningTheShip 0xdf2380 | 3 summoners one after another with 5, 3, 2 wardogs | same positions; no summoner spells |
| Q_DragonBossFight 0xd258c0 | below 1400/900/500 health: 2/2/3 wardogs, 0/1/1 summoner | same; refill every 20 s instead of between fly-bys; own dragon AI since step 425 |
| Q_FireHeart 0xd39960/0xd38000 | 4x4 sun/moon puzzle, 5 rounds, 44-28 s, -50 health | same rules; free walking; good and evil choice (425) |
| Q_HeroSouls* 0xd7fe90/0xd89710 | Arena 3 rounds x 2 waves; 10 screamers; 8 undead kept up while Nostro's shield lasts | same counts and places; Thunder fought in the Arena; Nostro's shield rule (425) |
| Rewards | quest cards + SCRIPT_DEF | paid out (questReward); boasts (425); reward objects (430) |
| Prison escape | 9 parts incl. race and lost key | ported (426) without the warden poem, torture minigame and cell years |
| Oracle | Snowspire -> Northern Wastes, 20 digging spots, 3 tablets, 11 named bunches, 4 generators, ice troll; awake Oracle talk V_Oracle, symbol game CTCOracleMinigame | 11 spots, all bunches and generators from the map (435); talk and symbol game (435); the awakening itself has no minigame |
| Building meshes | component "Meshes" (all parts, interior, shell flag) | read since 427; 11 families without a list are matched by mesh name |

## Done in steps 430-433
- Wasp queen: phases of CAIStateGroup_HoverHornetQueen::Update 0x95c1f0, two broods of 3, 3.5 s between attacks, strikes back after 3 hits in 3 s.
- Summoners: lightning orb, charge, death explosion (CSummonerDef 9071). BRAIN_SUMMONER holds no summoning group; the wardogs come from the quest script.
- Reward objects of the quest cards (QUEST_ITEMS). Not given: cards of side quests the port does not have.
- The warden's reading (0xddf060, 0xdde230, 0xdde940). There is NO torture minigame in the prison: 0xe6da80 TortureVictim belongs to the Chapel of Evil.
- Blow of an armed creature = damage of its weapon (0x838bc0), docs/reference/CREATURE_WEAPON_DAMAGE.txt.

## Still guessed / not ported (after step 435)
- Creature clips of actions the bandit set has no key for (STRAFE_BACKWARD) still use the name mapping; Northern Wastes 1 generators are not placed.
- Queen's dive phase 7; how far the warden hears and sees; speed of the summoner's charge.
- Music: the danger-track switch is a port rule (CMusicManager is stubbed in the symbols); Guild day/night not switched.
- Shops sell only longswords and clothes (no potions, other weapons, wardrobe or stock limits); trophy showing game.
- Test results and their limits (fast_test, strong_test): PROGRESS.md.

## Done in step 435
- Necropolis bunches and generators, Oracle talk and symbol game, shops (0x7742c0/0x7743b0), armour (0x869020/0x8687a0), creature clips by action key (CAppearanceDef.Animation).

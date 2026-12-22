# TODO – full playability of the campaign (state 2026-12-19, after step 395)

Status: `[x]` done and tested on the Huawei, `[~]` works with simplifications, `[ ]` missing.
Estimates are rough (1 session = one working session like 2026-12-18/19). Total about 70–120 sessions.
Each item: test on the Huawei with the player's save moved aside, document in HANDOFF_CLAUDE.md + PROGRESS.md.

## 0. Test tools (speed everything else up) – ~2 sessions
- [x] Test hooks per quest (`wasp_test`, `orchard_test`, `bandit_test`, `arena_test`), `region_tour`, `region_goto` (step 395).
- [x] Virtual pad (VirtualPad.java, tools/vpad.sh): buttons, bow, kick, stick walk, block and `seek` (walk to the enemy and attack) verified (step 397). Look (right stick) not verified.
- [~] Faster tests: fast_test + start-stage hooks (step 401, Arena only so far). [ ] One script per quest: start region → virtual-pad fight → expect `QUEST_COMPLETE` → restore save (replace the X-spamming loops).
- [ ] Full regression run: prologue → Guild → woods → dome → all finished quests, in one script.

## 1. Creatures missing in the port (they block most quests) – ~12–16 sessions
Each needs: template loading, animation names (like `queenClip`/`hobbeClip`), AI kind (melee/ranged/flying/caster), health/damage from game.bin, death, decapitation where it exists.
- [~] Undead: soldiers work (step 398); [ ] LIEUTENANT, GENERAL, rising from the ground (CREATURE_OK_UNDEAD_SOLDIER_SWORD/AXE, LIEUTENANT, GENERAL) – Arena round 3, Lychfield, Q_UndeadRising.
- [~] Balverines: basic fight works (step 399), look not verified; [ ] (CREATURE_BALVERINE_01/EASY, NW, FULLMOON, White Balverine) – Arena round 4, Q_WhiteBalverine*.
- [~] Earth Troll: melee only (step 400) (CREATURE_EARTH_TROLL*) – Arena round 6, wilds.
- [~] Rock Troll: melee only (step 400) (CREATURE_ROCK_TROLL*) – Arena round 7, wilds.
- [ ] Ice Troll (CREATURE_ICE_TROLL*) – Northern Wastes.
- [~] Arachanox = CREATURE_SCORPION_KING (step 402), works with the scorpion AI; size not checked.
- [ ] Minions (Q_MinionCamp, Q_MinionClifftopChase, Q_BreakSiege).
- [ ] Hobbe variants check (spellcaster, hammer, spike, lieutenant) – Hobbe Cave, Arena round 2.
- [ ] Rival heroes as proper duel opponents: Whisper (Arena), Thunder, Maze (Wizard Battle) – today they use the bandit AI.
- [ ] Jack of Blades (boss) and Jack as dragon (Q_DragonBossFight, Q_EndGameBossBattle).
- [ ] Kraken / tentacle (Q_TentacleKrakenBossFight, Prison secret passage).
- [ ] Hornet hovering height (screenshot step 388: hornet on the ground) and hornet queen look (never seen on a screenshot).
- [ ] Bandit weapon grip check (hero sword was upside down, fixed with `#focusx`; bandits still use `#focus`).

## 2. Game systems – ~15–20 sessions
- [ ] Quest cards + Guild quest board (accept quest, travel to start, OBJECT_QUEST_CARD_*); today quests start by walking into the region.
- [ ] Quest rewards: gold, renown, experience; the card's reward values (game data).
- [ ] Boasts before quests (TEXT boasts, extra reward, failure).
- [ ] Moral choices in scenes (spare/kill Twinblade, Whisper in the Arena, Orchard Farm Good/Evil, Trader Conflict Good/Evil, Hanging Tree Good/Evil, ending choice).
- [ ] Renown, titles, villager reactions (the gossip texts exist: TEXT_AI_GOSSIP_*).
- [ ] Shops / traders / money flow for the whole game (Bowerstone, Knothole Glade, Oakvale, Twinblade's Camp…).
- [ ] Equipment: weapons and armour from items, sheathing, sword saved as equipment (today: fixed iron sword in wild regions only).
- [ ] Death / respawn rules of the original (step 392 respawn point is the port's choice).
- [~] Region travel to quest-only places: Arena DONE by walking (step 403, map-boundary exits); remaining: Prison, Hall of Heroes, Dragon area – today Arena is not reachable from any exit (step 395); needs the quest-start teleport (HSP markers).
- [ ] Save/load of quest progress (today plain marker files: waspboss.done, orchard.done, bandit.a/.b/.done, arena.done) – move into the save slot.
- [ ] Day/night and region lighting per quest section; quest sections switched on/off from quest state (done ad hoc for BanditCamp* and Arena).

## 3. Main story quests – ~35–50 sessions (in rough story order)
Childhood / Guild
- [x] Q_NewOakValeIntro, Q_OakValeBanditRaid (prologue) – verified end to end 2026-12-18.
- [x] Q_GuildTraining (+ Melee, Skill, Will, Departure) – verified 2026-12-18 to the woods.
- [x] Woods + dome ceremony – re-run 2026-12-19 (step 407).
Early adult
- [~] Q_WaspBoss – simplified (wave sizes, no card/reward).
- [~] Q_OrchardFarmRaidGood – simplified; [ ] Q_OrchardFarmRaidEvil.
- [~] Q_BountyHunt – 4 stages playable (step 404), simplified.
- [ ] Q_AmbushTraders, Q_TraderEscort (Darkwood), QR_EscortTrader.
- [ ] Q_TraderConflictGood / Q_TraderConflictEvil.
- [ ] Q_HobbeCave (+ Granny, barrier), Q_HobbeToothContest.
- [~] Q_BanditCamp + Q_BanditCampBossBattle – simplified, no spare/kill choice.
- [~] Q_Arena – all 8 rounds + Whisper + outro (steps 395-402); simplified: trolls melee only, round counts partly guessed, Whisper uses the bandit AI, no cells/guard dialogue, reachable by walking since step 403 (no cells/guard).
Middle
- [ ] Q_BowerstoneTownLifeIntro.
- [ ] Q_HangingTreeGood / Q_HangingTreeEvil.
- [ ] Q_RansomVictim (+ Chief's House, Nature's Revenge, Revenge).
- [ ] Q_WhiteBalverineKnotholeGlade, Q_WhiteBalverineWW.
- [ ] Q_BreakSiege (Knothole Glade).
- [ ] Q_MinionCamp, Q_MinionClifftopChase.
- [ ] Q_OpeningGraveyardSecretPassage, Q_UndeadRising.
- [ ] Q_HerosOldHouse.
- [~] Q_AwakeningTheOracle: Necropolis tablet fight only (step 414).
- [~] Q_WizardBattle (Hook Coast): Maze fight runs (step 408), scenes not watched.
Late
- [~] Q_PrisonEscapeRescueMother: route runs (steps 405-406), mother scenes play with subtitles (camera framing partly wrong), capture not ported. [ ] Q_PrisonRace, Q_PrisonWardenGame, Q_SecretPassage (Kraken), items taken away.
- [~] Q_HeroSouls: Thunder, Mother, Nostro souls as scene+fight (step 414); Briar/Guildmaster parts skipped.
- [~] Q_FireHeart: intro+outro scenes only (step 414).
- [~] Q_SummoningTheShip: 3 summoners as melee bandits (step 408), no minions/spells, scenes not watched.
- [~] Q_EndGameBossBattle: Jack fight completes (step 409, bandit AI, Jack not seen on screenshot). [ ] Q_EndGame, Q_EndGameFocalSites.
- [~] Q_DragonBossFight, Q_TentacleKrakenBossFight: fights complete (step 409), bandit AI, scenes not watched.
- [~] Endings: good epilogue movies after Jack and dragon (step 413). [ ] evil/choice variants, credits.

## 4. Fidelity pass (after the game can be finished) – ~10+ sessions
- [ ] Decompile each quest's script in Fable.exe and replace the port's guesses (wave sizes, spawn places, triggers) – listed as SIMPLIFICATION in every quest's code comment.
- [ ] Side quests (V_*, QS_*, QR_*) and optional content: Hero Doll, demon doors, silver keys, fishing, pub games.
- [ ] Unresolved cutscene animations (log `outro anim … unresolved`) and skipped cutscene commands.

## 5. Recommended order
1. Arena: geometry missing on screen (step 395), finish rounds test; finish virtual-pad checks (stick, block).
2. Creatures: undead → balverines → trolls → spiders/Arachanox (unblocks the Arena and many quests).
3. Quest board + cards + rewards (makes quests start the original way).
4. Quests in story order from section 3.
5. Fidelity pass.
- [ ] Camera goes inside pillars and big creatures (steps 399, 400) - needs camera collision.
- [ ] FrescoDome: ground height correct (76.8, step 411) walls added (step 412), floor still drawn as grass.

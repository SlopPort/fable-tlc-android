# CHOSEN values in WalkActivity.java (2026-12-18)

56 marks. P = exists only in the port (camera, touch, look, scale), nothing in the game to read; G = the game has a rule for it, still to be read; D = done.
Counts: P 19, G 33, D 4.

| # | kind | text |
|---|---|---|
| 1 | P |   * LOOKOUT_TO_GUILD has no exit point in the data: its trigger is CHOSEN at the closed Guild gate, where the hero is blocked (3382.4,3577.5), 3.5 m behind the spawn. |
| 2 | P | 83: creature Health from game.bin (field tag = CRC32 of "Health" without the final xor; tools/dump_creature_health.py). Port HP = Health*5 (CHOSEN scale: grunt 20 -> 100  |
| 3 | D step 349 |  * CHOSEN: taken at the start of the blow; a multiplier raised by that blow gives a new one; right or left clip by turns; 1.4 s o |
| 4 | D step 349 (test through the whole window, first contact) |  blow may begin, ALLOW_MOVEMENT_INTERRUPT = walking ends the blow. Without them the old rule: hit at 40 %, the rest at the end of the clip. CHOSEN: one test in the middle |
| 5 | G | the last loss, modulo the list (0x733480): first KNOCKDOWN, second this one. Damage x2. INFERRED: every STRIKE_START in its clip is a blow. CHOSEN: it cannot be blocked,  |
| 6 | D step 355 (patterns cannot overlap; 78 + 12 live hits PASS) | e; HERO experience definition tag 0xc5f689ad: another type than the last hit x1.5, [0,4] and [4,0] x2 [3,2,3] x2.5. The larger factor wins (CHOSEN) *//* step 338: with no |
| 7 | D step 364 (INFERRED from code: kills by the hero's creatures add no morality) |  * Divine wrath and unholy power have lean 0, so the data ask no character for them. CHOSEN: kills by the hero's creatures count too. NOT PORTED: the hero's changing look |
| 8 | D steps 359, 368 (notice 14 m, leash at least 29 m, live) |    * plays ANIM_STAG_BEETLE_ATTACK_01 and after 0.45 s hits for 8 HP unless the hero blocks (cooldown 2.5 s). CHOSEN values. */ |
| 9 | D step 341-342 (archer range, rate, blade or bolt) | f);android.util.Log.i("SlopPortWalk","archer "+a+" fires");}continue;} /* step 276: crossbow archers shoot from 2.5-10 m (no visible bolt), CHOSEN values */ |
| 10 | D step 358 (stale comment; values from game.bin since step 294) |   * 35 damage (3 hits), ANIM_STAG_BEETLE_HIT_LEFT_01 briefly; at 0 HP ANIM_STAG_BEETLE_POSE_DEAD_01A loops and it leaves the AI. CHOSEN values. */ |
| 11 | P | ep 300: CTCBurntEffect (0x7cd9a0, definition 7367), looks only, no damage: black at once, flames for 0.5 s, the colour comes back in 0.9 s. CHOSEN: flame sprites and thei |
| 12 | D steps 356-357 (direct target takes the blast too; blast only at charge 3 and 4, from FIREBALL_3/_4 +131) |  /* step 300: FIREBALL_EXPLOSION_1..4 (component definitions 11221-11224, +0x28 damage, +0x2c radius, no falloff, damage type 5, 0x80ca20). CHOSEN: the target hit by the  |
| 13 | P |   * CHOSEN: target = best enemy within 25 m and 45 degrees of the camera in free sight, else the nearest within 12 m on any side ( |
| 14 | P |   * CHOSEN: the sword arm keeps the combat idle, the full stick towards an enemy farther than 3 m runs, no stick = dodge back, a d |
| 15 | P |  /* step 325 CHOSEN: while an enemy is locked the camera takes the shoulder with more free space behind it, and looks from higher up when a |
| 16 | P | AndRolling 0x6a40d0: the stick past 0.8, back under half within 10 ticks and pushed again the same way (dot > 0.707) within 7 ticks = roll; CHOSEN: 30 ticks a second, her |
| 17 | P |   * 14 m = farthest entry of the list in CTargetingDef. CHOSEN: turning speed, framing, how far to drag for the next target, the lock waits 12 s while a nymph is a light, |
| 18 | G (step 363: first hit 0.133 s live, fixed; range not settled - the game hit at 3 m but not at 4-14 m in later tries, likely facing) |   * CHOSEN: target choice as with the bow but within 10 m, 0.2 s before the first hit, hero stands still, without a target the bol |
| 19 | D step 353 (speed 20 and damage from game.bin, throw at PERFORM_ACTION; targeting still CHOSEN) |   * CHOSEN: fireball speed 20 m/s, launch 0.15 s into the throw, target as with the bow, at least 130 mana to start, no blast radi |
| 20 | D step 360 (hit at PERFORM_ACTION 0.333 s of OUT_OF_ENFLAME_01; look of the ring still CHOSEN) |   * on release one hit by charge (0x8ba2cc) on every valid target in the radius, damage type 3. CHOSEN: the hit comes when the fist reaches the ground, the look of the ri |
| 21 | G |   * CHOSEN: 0.2 s shortest hold, the damage is taken before toughness, fade 0.3 s, turning 1.2 rad/s. NOT READ: if mana still grow |
| 22 | P |   * CHOSEN: 3 s of standing, the look of the glows. NOT PORTED: footprints, horns, body size. */ |
| 23 | D step 346 (0.7 of a year, read live) |    * CHOSEN: 0.6 of a year per level (the number was not found). The port has one of the three skill stats (accuracy). */ |
| 24 | P | Math.cos(a),y+q*(float)Math.sin(a),heroZ+1.75f+0.2f*(float)Math.sin(e),0.022f,16,-1f,(float)a});} /* step 314: ALIGNMENT_FLY_SWARM / FLIES, CHOSEN: paths */ |
| 25 | D step 354 (INFERRED: RUMBLE 0.567 s of the clip) |   * CHOSEN: it starts 60 % into the cast clip, no second cast while it runs. NOT PORTED: berserk attack clips, its effects. */ |
| 26 | P |   * CHOSEN: berserk grows in / out over half a second. NOT PORTED: fat (no eating yet). Files missing = the plain body, as before. |
| 27 | P |   * CHOSEN: gravity, bounce, spin, red puff, the head is gone with the body. NOT PORTED: other attacks that carry the flag (attack |
| 28 | G |   * so always 4 shots, no time limit; damage of each arrow x 0.5/0.5/0.45/0.5 (+0x74, 0x7bdcfc). Mana 700/900/1100/1300, skill XP. CHOSEN: all arrows of a shot go for the |
| 29 | G |   * CHOSEN: it starts with the OUTOF clip, no second cast while it runs. NOT PORTED: its particles, the slower sounds (0x4c5f10).  |
| 30 | D step 354 (first blow at the clip's first strike event; the rest still CHOSEN) |   * each blow (the first one too, 0x838cf3) x 0.75/0.67/0.69/0.7 (+0x84). Mana 180/240/340/440, strength XP (ability 2521). CHOSEN: first blow 40 % into the clip, the oth |
| 31 | G |  /* step 308: direction of a dash: the stick when pushed (0x7a7000, 0x7a9960), else the enemy, else where the hero looks. CHOSEN: the enemy = the nearest one within the d |
| 32 | D step 347 (body contact 0.9 m) |   * INFERRED: CAST clip after a hit, MISS without; melee XP. CHOSEN: touch = 1.1 m. NOT PORTED: particles, camera shake, the glow on the sword. */ |
| 33 | D step 347-348 (radius per kind; 10 places still CHOSEN) |  else at a free place around it, and the world runs at 1/2 (+0x78) for 0.6 s (+0x70). No damage. Mana 75/70/65/60, skill XP (ability 2525). CHOSEN: touch = 1.1 m, both ra |
| 34 | G |   * INFERRED: the skill pool by the ability's name. CHOSEN: letting go cancels, no XP, sprites. NOT PORTED: the good alignment it needs and its evil twin (unholy power, t |
| 35 | G |   * (CTurncoatDef +0x38, +0x3c). Will XP each 1/0.8/0.6/0.4 s (+0x6c). CHOSEN: 1 XP each time, whom the creatures pick to fight (nearest within 15 m, enemies go for a tur |
| 36 | D step 350 (start of the strike window) |   * Hit moments and lengths from the clips: the middle of the hit window (CHOSEN, as for the hero). CHOSEN: near = 1.3 m, the pattern is the one of the creature that stri |
| 37 | G |   * CHOSEN: middle of the window, pincers or tail 1 : 1, the jump from 1.4 m (the style says 1 m; the port adds 0.4 as for the ban |
| 38 | G | narmed 20 / 50 / 50 %, no such weapon here yet). Grunts have no BlockProjectileWeaponAttack, so arrows always hit. Archers have none of it. CHOSEN: no guard in the middle |
| 39 | G | 0, 0x856170) from COMBT_ACTION_FINISHED of its clip or with less than 6 ticks left; both are 0.267 s for ANIM_BANDIT_BACK_NORMAL_GET_HIT_1. CHOSEN: his ordinary blow */ |
| 40 | G | rs back, his row of blows is over. ANIM_BANDIT_ATTACK_LEFT_RECOIL_1 1 s 1 m, RIGHT_RECOIL_LEFT_1 1.333 s 0.5 m (own movement of the clips). CHOSEN: which of the two follo |
| 41 | G | e attacker does not stagger, the defender reels (CCreatureAction_BlockBroken 0x8559e0, BLOCK_BROKEN_RESPONSE_LEFT / RIGHT, side at random). CHOSEN: no guard until the cli |
| 42 | G (45/135 = engine split of directions, step 352; the class code not found) |   * CHOSEN: side = more than 45 degrees off the way he looks, rear = more than 135; a blow reaches 90 degrees to each side of him  |
| 43 | D step 343b (wall detour seen, rhythm equal) | &dh>1.3f&&Math.hypot(p[0]-f[0],p[1]-f[1])<0.3)foeWalk.put(a,now+3_000_000_000L);} /* a wall in the way: the path finder takes over for 3 s (CHOSEN) */if(foeNext(a,p,dh,no |
| 44 | D step 319 patterns + 344 leader |  /* CHOSEN: the one that struck last lets another go first */boolean othersNear(int a){for(int b:wanderHome.keySet())if(b!=a&&!tur |
| 45 | D step 340 (ghost sword blow every 2.7 s, live) |   * CHOSEN: blow every 1.5 s, followed places, no new swords while any lives, how see-through they are, vanishing in 1 s. NOT PORT |
| 46 | P |   * CHOSEN: 1.5 m in front of the hero, it vanishes in 1 s, stars, kept in save/hero_summon, the first wasp looks like CREATURE_HO |
| 47 | P |   * Mana 120/150/180/220. The 3/6/10/16 of +0x8c goes only to things that cannot be pushed, which the port does not have. CHOSEN: moment of the burst (0.12 s into OUT_OF) |
| 48 | P |   * Mana 90/130/170/200 at the start. CHOSEN: range 25 m and targeting as the bow, hit 0.1 s into RELEASE, orb speed and path, sprites, no cast without a target. */ |
| 49 | D steps 331, 379-382 (count 3 from CSummonDef; the queen's kind is the ice horde, beetles stand in, NOT PORTED; distances and teleport still CHOSEN) |   * Her own damage in game.bin is 0.0 (CWeaponDef 10292), so only the beetles hurt. CHOSEN: distances, cooldowns, two beetles per summon, 40% teleport after a hit. */ |
| 50 | G (step 361: no event in THORNS_RISE_01, no time in OBJECT_WOOD_NYMPH_THORN_TRAP; the 0.35 s stays CHOSEN) | N_TRAP under the target; its THING_EXPLOSION_WOOD_NYMPH_THORNS does 5 within 1.5 m. CNymphDef 10291: between 5 and 8 m, one shot at a time. CHOSEN: the burst 0.35 s after |
| 51 | P |   * CHOSEN: at least one whole curve (2 s) first, after 12 s she appears at the next free place, look of the light (green for the  |
| 52 | G | r(id,x,y);creatureClip(id,"ANIM_CREATURE_SCORPION_RISE_UP_01");beetleIdleAt.put(id,now+1_633_000_000L);} /* RISE_UP of its animation table; CHOSEN: played when it is summ |
| 53 | P | WEAPON_FOCUS_01#focus;HEROBOW=MESH_BOW_YEW_01@WEAPON_FOCUS_02#focus";scene.setCreatureWeapons(wr); /* step 272: hero sword in wild regions (CHOSEN) */}catch(RuntimeExcept |
| 54 | P | ,sg=Math.signum(lockSide);sd*=scene.segmentClear(tx,ty,tz,tx+fy*sg*(sd+0.2f),ty-fx*sg*(sd+0.2f),tz);tx+=fy*sg*sd;ty-=fx*sg*sd;} /* step 323 CHOSEN: over the right shoulde |
| 55 | D step 373 (punch = damage 1.0 x DATA_SCALE = 5, was 15; hit moment and ranges still CHOSEN; not run on the phone) |   * Timing/damage/ranges are CHOSEN values: the engine's COMBAT_* tables are not decoded. */ |
| 56 | P |   * collision-checked with collideMove (radius 0.35). Distances CHOSEN, not engine data. */ |

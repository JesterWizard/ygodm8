# CARD_STATE — latest session

**Last worked on:** 2026-10-30 — Effect skeleton system (build-time registry, SK_* ops, triggers, six pilot conversions, streamlining report) and the pre-GX keep list (347 cards, with six newly kept cards converted to skeleton entries: Yellow Gadget, Gravekeeper's Guard, Gravekeeper's Spy, Gravekeeper's Cannonholder, The Creator, The Creator Incarnate). Later the same day: the designer's card decisions are in the streamlining data (Sorcerer of Dark Magic keeps the Trap lock; Nightmare Wheel and Triangle Power keep both effects, verdict `TWO_EFFECTS`), and the two-entry skeleton rule and RULE flags are documented in `documentation/effect-data-system.md`. See `documentation/session_logs/2026-10-30.md`.

**Outcome:** `make -j8` OK. `make test-host` has the same 16 failing tests as the recorded baseline. Six dead monster effects (Blue-Eyes Alternative White Dragon, Doom Virus Dragon, Vision HERO Increase, Reptilianne Gardna, Stardust Dragon, Gravekeeper's Chief) now run from manifest skeleton entries. Their bespoke files were removed.

**Open / next:** Cancelled picks and blocked steps still count as an activation (`EffectOp_RunScript` returns OK), so the OPT mark and `SK_DESTROY_SELF` still run. Systemic items are listed in the session log (APPEND_DATA audit, unk4 overload, OPT, effect-menu ID lists, fixed-row bugs, field spells leaving the field).

**Previous (2026-09-04):** Custom card keep list (build-time). `make` OK with `CUSTOM_CARD_KEEP_LIST=1` (default). `NUM_TOTAL_CARDS` = 0x3F0 (1008): 800 vanilla + 207 kept custom. Open then: wire or remove 51 unwired excluded cards.

**2026-07-23:** Harpie TCG ceilings — Conductor, Cyber Slash, Phantasmal, Feather Rest, Phoenix. See session log.

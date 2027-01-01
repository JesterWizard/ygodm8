"""Duel scenes for preview_anim.py, one to a card.

board: C run at the start of the player's turn, to put cards where the scene
needs them. gTurnZones[0] is the opponent's back row, [1] their monsters, [2]
yours, [3] your back row and [4] your hand; 0 is the left column.
keys: (frame, button) presses after the duel has started.
activate: the frame the effect starts from; capture begins there.
"""

# the duel's opening message is dismissed, then the cursor is on the hand
START = [(900, "A")]

SCENES = {
    "hourglass": {
        "board": """
    gTurnZones[2][0]->id = 1; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][2]->id = HOURGLASS_OF_LIFE;
    gTurnZones[2][4]->id = 2; gTurnZones[2][4]->isFaceUp = 1;""",
        "keys": START + [(1200, "UP"), (1240, "UP"), (1280, "RIGHT"), (1310, "RIGHT"),
                         (1360, "A"), (1420, "DOWN"), (1450, "RIGHT"), (1500, "A")],
        "activate": 1500,
    },
    "jinzo": {
        "board": """
    gTurnZones[2][2]->id = JINZO;
    gTurnZones[0][0]->id = WIDESPREAD_RUIN; gTurnZones[0][1]->id = 1;
    gTurnZones[0][2]->id = BEAR_TRAP; gTurnZones[0][4]->id = ACID_TRAP_HOLE;""",
        "keys": START,
        "activate": 900,
    },
    "crush": {
        "board": """
    gTurnZones[3][2]->id = CRUSH_CARD;
    gTurnZones[1][0]->id = JINZO; gTurnZones[1][0]->isFaceUp = 1;
    gTurnZones[1][2]->id = WICKED_MIRROR; gTurnZones[1][2]->isFaceUp = 1;
    gTurnZones[1][4]->id = 1;""",
        "keys": START + [(1100, "UP"), (1130, "RIGHT"), (1160, "RIGHT"),
                         (1200, "A")],
        "activate": 1200,
    },
    "obelisk": {
        "board": """
    gTurnZones[2][2]->id = OBELISK_THE_TORMENTOR;
    gTurnZones[1][0]->id = JINZO; gTurnZones[1][0]->isFaceUp = 1;
    gTurnZones[1][2]->id = WICKED_MIRROR; gTurnZones[1][2]->isFaceUp = 1;
    gTurnZones[1][4]->id = 1;""",
        "keys": START + [(1100, "UP"), (1130, "UP"), (1160, "RIGHT"), (1190, "RIGHT"),
                         (1240, "A"), (1300, "DOWN"), (1330, "RIGHT"), (1380, "A")],
        "activate": 1380,
    },
    "hoshiningen": {
        "board": """
    gTurnZones[2][2]->id = HOSHININGEN;
    gTurnZones[2][0]->id = DARK_MAGICIAN; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][4]->id = MYSTICAL_ELF; gTurnZones[2][4]->isFaceUp = 1;
    gTurnZones[1][1]->id = MYSTICAL_ELF; gTurnZones[1][1]->isFaceUp = 1;
    gTurnZones[1][3]->id = DARK_MAGICIAN; gTurnZones[1][3]->isFaceUp = 1;""",
        "keys": START,
        "activate": 900,
    },
    "witch": {
        "board": """
    gTurnZones[2][2]->id = WITCHS_APPRENTICE;
    gTurnZones[2][0]->id = DARK_MAGICIAN; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][4]->id = MYSTICAL_ELF; gTurnZones[2][4]->isFaceUp = 1;
    gTurnZones[1][1]->id = MYSTICAL_ELF; gTurnZones[1][1]->isFaceUp = 1;
    gTurnZones[1][3]->id = DARK_MAGICIAN; gTurnZones[1][3]->isFaceUp = 1;""",
        "keys": START,
        "activate": 900,
    },
    "swords": {
        "board": """
    gTurnZones[3][2]->id = SWORDS_OF_REVEALING_LIGHT;
    gTurnZones[1][0]->id = JINZO;
    gTurnZones[1][1]->id = WICKED_MIRROR;
    gTurnZones[1][3]->id = DARK_MAGICIAN;
    gTurnZones[1][4]->id = MYSTICAL_ELF;""",
        "keys": START + [(1100, "UP"), (1130, "RIGHT"), (1160, "RIGHT"),
                         (1200, "A")],
        "activate": 1200,
    },
    "binding": {
        "board": """
    gTurnZones[3][2]->id = SPELLBINDING_CIRCLE;
    gTurnZones[1][0]->id = JINZO; gTurnZones[1][0]->isFaceUp = 1;
    gTurnZones[1][2]->id = DARK_MAGICIAN; gTurnZones[1][2]->isFaceUp = 1;
    gTurnZones[1][3]->id = MYSTICAL_ELF; gTurnZones[1][3]->isFaceUp = 1;""",
        "keys": START + [(1100, "UP"), (1130, "RIGHT"), (1160, "RIGHT"),
                         (1200, "A")],
        "activate": 1200,
    },
}


# ---- the painted effects ---------------------------------------------------

def _foes(extra=""):
    return """
    gTurnZones[1][0]->id = JINZO; gTurnZones[1][0]->isFaceUp = 1;
    gTurnZones[1][2]->id = DARK_MAGICIAN; gTurnZones[1][2]->isFaceUp = 1;
    gTurnZones[1][4]->id = MYSTICAL_ELF;""" + extra


def _spell(card, board, later=0):
    """later: a full board takes the game longer to draw."""
    return {"board": f"""
    gTurnZones[3][2]->id = {card};""" + board,
            "keys": START + [(1100 + later, "UP"), (1130 + later, "RIGHT"),
                             (1160 + later, "RIGHT"), (1200 + later, "A")],
            "activate": 1200 + later}


def _monster(card, board):
    return {"board": f"""
    gTurnZones[2][2]->id = {card};""" + board,
            "keys": SCENES["obelisk"]["keys"], "activate": 1380}


def _trap(card, attacker):
    # an attack can't be made on the first turn, so spring the trap directly
    return {"board": f"""
    gTurnZones[2][2]->id = {attacker}; gTurnZones[2][2]->isFaceUp = 1;
    gTurnZones[0][1]->id = {card};
    UpdateDuelGfxExceptField();
    {{
      extern unsigned IsTrapTriggered(void);
      extern void ActivateTrapEffect();
      gTrapEffectData.originRow = 2; gTrapEffectData.originCol = 2;
      gTrapEffectData.originCardId = {attacker};
      IsTrapTriggered();
      ActivateTrapEffect(0);
    }}""",
            "keys": START, "activate": 900}


def _theirs(card, board):
    """The other player's spell, on their side of the field: the turn is theirs
    while it plays."""
    return {"board": board + f"""
    {{
      extern void SwitchTurn(void);
      extern void UpdateDuelZonePtrs(unsigned char);
      extern u32 AdjustBackgroundBeforeTurnStart(u8);
      extern void UpdateAllFieldMiniCardOamPositions(void);
      extern void ActivateSpellEffect(void);

      SwitchTurn();
      UpdateDuelZonePtrs(1);
      AdjustBackgroundBeforeTurnStart(1);
      UpdateAllFieldMiniCardOamPositions();
      gTurnZones[3][1]->id = {card};
      gSpellEffectData.id = {card};
      gSpellEffectData.row1 = 3;
      gSpellEffectData.col1 = 1;
      UpdateDuelGfxExceptField();
      ActivateSpellEffect();
      SwitchTurn();
      UpdateDuelZonePtrs(0);
    }}""",
            "keys": START, "activate": 900}


KETO_BOARD = """
    gTurnZones[2][0]->id = DARK_MAGICIAN; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][3]->id = MYSTICAL_ELF; gTurnZones[2][3]->isFaceUp = 1;"""

SCENES.update({
    "keto": _spell("DIAN_KETO_THE_CURE_MASTER", _foes(KETO_BOARD + """
    gDuelLifePoints[0] = 1350;""")),
    # the first column of the row, and life points that can't take all of it
    "ketoedge": {"board": """
    gTurnZones[3][0]->id = DIAN_KETO_THE_CURE_MASTER; gDuelLifePoints[0] = 62655;""",
                 "keys": START + [(1100, "UP"), (1200, "A")], "activate": 1200},
    "ketotrap": _spell("DIAN_KETO_THE_CURE_MASTER", """
    gTurnZones[0][2]->id = BAD_REACTION_TO_SIMOCHI;"""),
    "ketotheirs": _theirs("DIAN_KETO_THE_CURE_MASTER", _foes(KETO_BOARD + """
    gTurnZones[3][1]->id = 1; gDuelLifePoints[1] = 700;""")),
    "raigeki": _spell("RAIGEKI", _foes()),
    # a full row, a single card at the edge, a god among them, nobody
    "raigekifull": _spell("RAIGEKI", _foes("""
    gTurnZones[1][1]->id = WICKED_MIRROR; gTurnZones[1][1]->isDefending = 1;
    gTurnZones[1][1]->isFaceUp = 1;
    gTurnZones[1][3]->id = BLUE_EYES_WHITE_DRAGON; gTurnZones[1][3]->isFaceUp = 1;
    gTurnZones[2][1]->id = KURIBOH; gTurnZones[2][1]->isFaceUp = 1;
    gTurnZones[0][0]->id = 1; gTurnZones[0][2]->id = 1;"""), later=150),
    "raigekione": {"board": """
    gTurnZones[3][0]->id = RAIGEKI;
    gTurnZones[1][4]->id = JINZO; gTurnZones[1][4]->isFaceUp = 1;""",
                   "keys": START + [(1100, "UP"), (1200, "A")], "activate": 1200},
    "raigekigod": _spell("RAIGEKI", """
    gTurnZones[1][2]->id = OBELISK_THE_TORMENTOR; gTurnZones[1][2]->isFaceUp = 1;
    gTurnZones[1][1]->id = JINZO; gTurnZones[1][1]->isFaceUp = 1;"""),
    "raigekinone": _spell("RAIGEKI", """
    gTurnZones[1][2]->id = OBELISK_THE_TORMENTOR; gTurnZones[1][2]->isFaceUp = 1;"""),
    "raigekitrap": _spell("RAIGEKI", _foes("""
    gTurnZones[0][2]->id = ANTI_RAIGEKI;""")),
    "raigekitheirs": _theirs("RAIGEKI", _foes("""
    gTurnZones[2][0]->id = DARK_MAGICIAN; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][1]->id = MYSTICAL_ELF; gTurnZones[2][1]->isDefending = 1;
    gTurnZones[2][1]->isFaceUp = 1;
    gTurnZones[2][3]->id = JINZO; gTurnZones[2][3]->isFaceUp = 1;""")),
    "stopdefense": _spell("STOP_DEFENSE", """
    gTurnZones[1][0]->id = JINZO; gTurnZones[1][0]->isDefending = 1;
    gTurnZones[1][2]->id = DARK_MAGICIAN; gTurnZones[1][2]->isDefending = 1;
    gTurnZones[1][3]->id = MYSTICAL_ELF; gTurnZones[1][3]->isDefending = 1;"""),
    "heavystorm": _spell("HEAVY_STORM", _foes("""
    gTurnZones[0][1]->id = 1; gTurnZones[2][4]->id = 2;""")),
    "finaldestiny": _spell("FINAL_DESTINY", _foes("""
    gTurnZones[0][3]->id = 1; gTurnZones[2][0]->id = 2;""")),
    "cyclon": {"board": """
    gTurnZones[3][2]->id = CYCLON_LASER;
    gTurnZones[2][2]->id = GRADIUS; gTurnZones[2][2]->isFaceUp = 1;""",
               "keys": START + [(1100, "UP"), (1130, "RIGHT"), (1160, "RIGHT"),
                                (1200, "A"),
                                (1340, "A")],
               "activate": 1340},
    "pot": _spell("POT_OF_GREED", """
    gTurnZones[4][3]->id = CARD_NONE; gTurnZones[4][4]->id = CARD_NONE;"""),
    "potgaps": _spell("POT_OF_GREED", """
    gTurnZones[4][0]->id = CARD_NONE; gTurnZones[4][2]->id = CARD_NONE;"""),
    "potone": _spell("POT_OF_GREED", """
    gTurnZones[4][1]->id = CARD_NONE;"""),
    "spy": _spell("THE_INEXPERIENCED_SPY", _foes()),
    "brain": _spell("BRAIN_CONTROL", _foes()),
    "reborn": _spell("MONSTER_REBORN", _foes("""
    gDuel.duelistbattleState[1].graveyard = BLUE_EYES_WHITE_DRAGON;""")),
    "darkhole": _spell("DARK_HOLE", _foes("""
    gTurnZones[1][1]->id = WICKED_MIRROR; gTurnZones[1][1]->isDefending = 1;
    gTurnZones[2][0]->id = DARK_MAGICIAN; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][4]->id = MYSTICAL_ELF; gTurnZones[2][4]->isDefending = 1;
    gTurnZones[2][4]->isFaceUp = 1;""")),
    "beckon": _spell("BECKON_TO_DARKNESS", _foes()),
    "sparks": _spell("SPARKS", _foes()),
    "hinotama": _spell("HINOTAMA", _foes()),
    "finalflame": _spell("FINAL_FLAME", _foes()),
    "ookazi": _spell("OOKAZI", _foes()),
    "tremendous": _spell("TREMENDOUS_FIRE", _foes()),
    "restructer": _spell("RESTRUCTER_REVOLUTION", _foes()),
    "necrofear": _monster("DARK_NECROFEAR", _foes()),
    "reaper": _monster("REAPER_OF_THE_CARDS", """
    gTurnZones[0][0]->id = 1; gTurnZones[0][3]->id = WIDESPREAD_RUIN;"""),
    "jar": {"board": """
    gTurnZones[2][0]->id = BLUE_EYES_WHITE_DRAGON; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][2]->id = DARK_MAGICIAN; gTurnZones[2][2]->isFaceUp = 1;
    gTurnZones[2][3]->id = BLUE_EYES_WHITE_DRAGON; gTurnZones[2][3]->isFaceUp = 1;
    gTurnZones[0][2]->id = DRAGON_CAPTURE_JAR;""",
            "keys": START, "activate": 900},
    "castle": {"board": _foes() + """
    gTurnZones[2][2]->id = CASTLE_OF_DARK_ILLUSIONS;
    gTurnZones[2][0]->id = JINZO; gTurnZones[2][0]->isFaceUp = 1;""",
               "keys": START, "activate": 900},
    "adhesive": _trap("HOUSE_OF_ADHESIVE_TAPE", "KURIBOH"),
    "eatgaboon": _trap("EATGABOON", "KURIBOH"),
    "wire": _trap("INVISIBLE_WIRE", "MYSTICAL_ELF"),
    "acid": _trap("ACID_TRAP_HOLE", "DARK_MAGICIAN"),
    "ruin": _trap("WIDESPREAD_RUIN", "DARK_MAGICIAN"),
    "torrential": _trap("TORRENTIAL_TRIBUTE", "DARK_MAGICIAN"),
})


def _theirs_monster(card, board):
    """The other player's monster effect, on their side of the field."""
    scene = _theirs(card, board)
    old = scene["board"][scene["board"].index("gTurnZones[3][1]->id"):
                         scene["board"].index("SwitchTurn();\n      UpdateDuelZonePtrs(0)")]
    return dict(scene, board=scene["board"].replace(
        "extern void ActivateSpellEffect(void);",
        "extern void ActivateMonsterEffect(void);").replace(old, f"""gTurnZones[2][1]->id = {card};
      gTurnZones[2][1]->isFaceUp = 1;
      gMonEffect.id = {card};
      gMonEffect.row = 2;
      gMonEffect.zone = 1;
      UpdateDuelGfxExceptField();
      ActivateMonsterEffect();
      """))


SCENES.update({
    # two that age, one that doesn't
    "timewizard": _monster("TIME_WIZARD", _foes("""
    gTurnZones[2][0]->id = BABY_DRAGON; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][1]->id = KURIBOH; gTurnZones[2][1]->isFaceUp = 1;
    gTurnZones[2][3]->id = DARK_MAGICIAN; gTurnZones[2][3]->isFaceUp = 1;""")),
    # all four, one defending and one face down, with the card at the edge
    "timewizardfull": {"board": """
    gTurnZones[2][0]->id = TIME_WIZARD;
    gTurnZones[2][1]->id = BABY_DRAGON; gTurnZones[2][1]->isFaceUp = 1;
    gTurnZones[2][2]->id = DARK_MAGICIAN; gTurnZones[2][2]->isFaceUp = 1;
    gTurnZones[2][2]->isDefending = 1;
    gTurnZones[2][3]->id = BABY_DRAGON;
    gTurnZones[2][4]->id = DARK_MAGICIAN; gTurnZones[2][4]->isFaceUp = 1;""" + _foes("""
    gTurnZones[1][1]->id = WICKED_MIRROR; gTurnZones[1][1]->isFaceUp = 1;
    gTurnZones[3][0]->id = 1; gTurnZones[3][1]->id = 1; gTurnZones[3][3]->id = 1;"""),
                       "keys": START + [(1250, "UP"), (1280, "UP"), (1390, "A"),
                                        (1450, "DOWN"), (1480, "RIGHT"), (1530, "A")],
                       "activate": 1530},
    "timewizardnone": _monster("TIME_WIZARD", _foes("""
    gTurnZones[2][1]->id = KURIBOH; gTurnZones[2][1]->isFaceUp = 1;""")),
    # the one they keep face down must not be given away
    "timewizardtheirs": _theirs_monster("TIME_WIZARD", _foes("""
    gTurnZones[1][0]->id = BABY_DRAGON; gTurnZones[1][0]->isFaceUp = 1;
    gTurnZones[1][4]->id = BABY_DRAGON;
    gTurnZones[2][0]->id = MYSTICAL_ELF; gTurnZones[2][0]->isFaceUp = 1;
    gTurnZones[2][2]->id = JINZO; gTurnZones[2][2]->isFaceUp = 1;""")),
})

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

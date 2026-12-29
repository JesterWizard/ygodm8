#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "title_mods.h"


extern u16 gDigitValue;
extern u8 gOamTileIndex;
extern u8 gLanguage;


void InitSystemRamAndGfx(void);
void InitButtonMaps(void);
void m4aSoundInit(void);
void m4aSoundMode(u32);
void InitializeSramAccessHelpers(void);
void RepairSaveDataIfCorrupt(void);
void ResetLfsrStateBit(void);
void CopyLinkInterruptHandlersToIwram(void);
void InitLinkSerialHardware(void);
void TitleScreenMain(void);
void OverworldMain(void);

//TODO: no return value
int AgbMain (void)
{
#if MOD_TITLE_VIDEO
    bool8 fromVideo = gIntroVideoMagic == INTRO_VIDEO_MAGIC;

    gIntroVideoMagic = 0;
#endif
    gOamTileIndex = 0;
    gDigitValue = 0;
    gLanguage = 0;
    InitSystemRamAndGfx();
    InitButtonMaps();
    REG_IME = 0;
    REG_IE = INTR_FLAG_VBLANK | INTR_FLAG_GAMEPAK;
    REG_DISPSTAT = DISPSTAT_VBLANK_INTR;
    REG_IME = 1;
    REG_DISPCNT = DISPCNT_FORCED_BLANK;
    m4aSoundInit();
    m4aSoundMode(0x0097FC00);
    InitializeSramAccessHelpers();
#ifdef MODS
    LoadModSettings();
#endif
    RepairSaveDataIfCorrupt();
    ResetLfsrStateBit();
    CopyLinkInterruptHandlersToIwram();
    InitLinkSerialHardware();
#if MOD_TITLE_VIDEO
    gIntroVideoPlayed = fromVideo; /* once per power-on */
    if (!fromVideo)
#endif
    CopyrightScreensMain();
    TitleScreenMain();
    OverworldMain();
}

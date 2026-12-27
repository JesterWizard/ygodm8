#include "global.h"

extern struct DelayTimer {
  unsigned short ticks;
  unsigned short targetTicks;
  unsigned done:1;
} gDelayTimer;

void InitDelayTimer (void) {
  gDelayTimer.ticks = 0;
  gDelayTimer.targetTicks = 0;
  gDelayTimer.done = 1;
}

void UpdateDelayTimer (void) {
  if (++gDelayTimer.ticks == gDelayTimer.targetTicks)
    gDelayTimer.done = 1;
}

void StartDelayTimer (unsigned short arg0) {
  gDelayTimer.targetTicks = gDelayTimer.ticks + arg0;
  gDelayTimer.done = 0;
}

unsigned IsDelayTimerDone (void) {
  return gDelayTimer.done;
}



//split? (sound.c?)
void StopAllMusicPlayerInfos (void);
extern unsigned char gSoundModeTable[];

extern struct {
  struct MusicPlayerInfo* playerInfo;
  unsigned char filler4[8];
} gMusicPlayerInfoTable[];

extern struct {
  struct SongHeader* songHeader;
  unsigned short playerIndex;
} gSongInfoTable[];

static unsigned char IsSongNumberInvalid (unsigned short);
void m4aSongNumStartOrChange (unsigned short);
void m4aSongNumStart (unsigned short);
void m4aSongNumStop (unsigned short);
extern struct MusicPlayerInfo gMusicPlayerInfo;
void m4aMPlayFadeOut(struct MusicPlayerInfo *mplayInfo, unsigned short speed);
void m4aMPlayVolumeControl (struct MusicPlayerInfo*, unsigned short, unsigned short);

static inline unsigned char IsSongPlayingInline (struct MusicPlayerInfo *info) {
  //TODO: see MUSICPLAYER_STATUS_PAUSE define
  if (!(info->status & 0xFFFF))
    return 0;
  if (info->status & 0x80000000)
    return 0;
  return 1;
}

static inline unsigned char IsSongNumberInvalidInline (unsigned short arg0) {
  if (arg0 < 800 && arg0 < (unsigned short)UNK2C5)
    return 0;
  return 1;
}

void TryPlaySongUnlessPairedSongPlaying (unsigned short arg0) {
  unsigned r2;
  struct MusicPlayerInfo *info;
  if (IsSongNumberInvalidInline(arg0))
    return;
  switch (arg0) {
    case 0xF2:
      r2 = 0x17C;
      break;
    case 0xF4:
      r2 = 0x17D;
      break;
    case 0xF6:
      r2 = 0x17F;
      break;
    case 0x17C:
      r2 = 0xF2;
      break;
    case 0x17D:
      r2 = 0xF4;
      break;
    case 0x17F:
      r2 = 0xF6;
      break;
    default:
      return;
  }
  info = gMusicPlayerInfoTable[gSongInfoTable[r2].playerIndex].playerInfo;
  if (info->songHeader != gSongInfoTable[r2].songHeader || !IsSongPlayingInline(info))
    m4aSongNumStartOrChange(arg0);
}

void PlayMusic (int arg0) {
  unsigned short arg0_u16 = arg0;
  if (IsSongNumberInvalid(arg0_u16) == 1)
    return;
  //TODO: enums: SONG_NUM_START etc...
  switch (gSoundModeTable[arg0_u16]) {
    case 2:
    case 3:
      m4aSongNumStart(arg0_u16);
      break;
    case 4:
      m4aMPlayStop(&gMusicPlayerInfo);
      break;
    case 1:
    case 5:
      m4aSongNumStartOrChange(arg0_u16);
      break;
    case 6:
      TryPlaySongUnlessPairedSongPlaying(arg0_u16);
      break;
  }
}

void StopAllMusicPlayers (void) {
  StopAllMusicPlayerInfos();
}

void StopFootstepSound (void) {
  StopSongByNumber(0xD6);
}

void StopSongByNumber (unsigned arg0) {
  unsigned short arg0_u16 = arg0;
  if (!IsSongNumberInvalidInline(arg0_u16))
    m4aSongNumStop(arg0_u16);
}

void FadeOutMusic (unsigned arg0) {
  unsigned short arg0_u16 = arg0;
  m4aMPlayFadeOut(&gMusicPlayerInfo, arg0_u16);
}

void FadeOutAllMusic (unsigned short arg0) {
  unsigned i;
  for (i = 0; i < (unsigned short)UNK12; i++)
    m4aMPlayFadeOut(gMusicPlayerInfoTable[i].playerInfo, arg0);
}

static void FadeOutSongIfPlaying (unsigned short arg0, unsigned short arg1) {
  if (!IsSongNumberInvalidInline(arg0) &&
      gMusicPlayerInfoTable[gSongInfoTable[arg0].playerIndex].playerInfo->songHeader == gSongInfoTable[arg0].songHeader)
    m4aMPlayFadeOut(gMusicPlayerInfoTable[gSongInfoTable[arg0].playerIndex].playerInfo, arg1);
}

//unused?
static void FadeOutSongs701And702 (unsigned short arg0) {
  FadeOutSongIfPlaying(0x2BD, arg0);
  FadeOutSongIfPlaying(0x2BE, arg0);
}

static unsigned char IsSongPlaying (unsigned short arg0) {
  //TODO: see MUSICPLAYER_STATUS_PAUSE define
  if (gMusicPlayerInfoTable[gSongInfoTable[arg0].playerIndex].playerInfo->status & 0xFFFF)
    if (!(gMusicPlayerInfoTable[gSongInfoTable[arg0].playerIndex].playerInfo->status & 0x80000000))
      return 1;
  return 0;
}

static unsigned char IsSongNumberInvalid (unsigned short arg0) {
  if (arg0 < 800 && arg0 < (unsigned short)UNK2C5)
    return 0;
  return 1;
}

static void SetMusicPlayerVolume (unsigned short arg0) {
  m4aMPlayVolumeControl(&gMusicPlayerInfo, 0xFFFF, arg0 & 0x3FC);
}



//split?
extern unsigned char* gSaveBuffer;
extern struct {
  unsigned char* buffer;
  unsigned long length;
} gSoundDestTable[];

unsigned short GetSaveDataChecksum (void) {
  unsigned i;
  unsigned long total = 0;
  unsigned char* ptr = gSaveBuffer;
  for (i = 0; i < 0x747; i++)
    total += *ptr++;
  return total;
}

void CopySaveBufferToRamSegments (void) {
  unsigned r3 = 0, r5 = 0;
  for (; gSoundDestTable[r3].buffer; r3++) {
    unsigned long r1;
    unsigned char* dest = gSoundDestTable[r3].buffer;
    for (r1 = gSoundDestTable[r3].length; r1; r5++, dest++, r1--)
      *dest = gSaveBuffer[r5];
  }
}

void CopyRamSegmentsToSaveBuffer (void) {
  unsigned r4 = 0, r6 = 0;
  for (; gSoundDestTable[r4].buffer; r4++) {
    unsigned long r1;
    unsigned char* src = gSoundDestTable[r4].buffer;
    for (r1 = gSoundDestTable[r4].length; r1; src++, r6++, r1--)
      gSaveBuffer[r6] = *src;
  }
}

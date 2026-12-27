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
extern unsigned char g80D29D0[];

extern struct {
  struct MusicPlayerInfo* unk0;
  unsigned char filler4[8];
} g8AFBD0C[];

extern struct {
  struct SongHeader* unk0;
  unsigned short unk4;
} g8AFBDE4[];

static unsigned char IsSongNumberInvalid (unsigned short);
void m4aSongNumStartOrChange (unsigned short);
void m4aSongNumStart (unsigned short);
void m4aSongNumStop (unsigned short);
extern struct MusicPlayerInfo g2025840;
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
  info = g8AFBD0C[g8AFBDE4[r2].unk4].unk0;
  if (info->songHeader != g8AFBDE4[r2].unk0 || !IsSongPlayingInline(info))
    m4aSongNumStartOrChange(arg0);
}

void PlayMusic (int arg0) {
  unsigned short arg0_u16 = arg0;
  if (IsSongNumberInvalid(arg0_u16) == 1)
    return;
  //TODO: enums: SONG_NUM_START etc...
  switch (g80D29D0[arg0_u16]) {
    case 2:
    case 3:
      m4aSongNumStart(arg0_u16);
      break;
    case 4:
      m4aMPlayStop(&g2025840);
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
  m4aMPlayFadeOut(&g2025840, arg0_u16);
}

void FadeOutAllMusic (unsigned short arg0) {
  unsigned i;
  for (i = 0; i < (unsigned short)UNK12; i++)
    m4aMPlayFadeOut(g8AFBD0C[i].unk0, arg0);
}

static void FadeOutSongIfPlaying (unsigned short arg0, unsigned short arg1) {
  if (!IsSongNumberInvalidInline(arg0) &&
      g8AFBD0C[g8AFBDE4[arg0].unk4].unk0->songHeader == g8AFBDE4[arg0].unk0)
    m4aMPlayFadeOut(g8AFBD0C[g8AFBDE4[arg0].unk4].unk0, arg1);
}

//unused?
static void FadeOutSongs701And702 (unsigned short arg0) {
  FadeOutSongIfPlaying(0x2BD, arg0);
  FadeOutSongIfPlaying(0x2BE, arg0);
}

static unsigned char IsSongPlaying (unsigned short arg0) {
  //TODO: see MUSICPLAYER_STATUS_PAUSE define
  if (g8AFBD0C[g8AFBDE4[arg0].unk4].unk0->status & 0xFFFF)
    if (!(g8AFBD0C[g8AFBDE4[arg0].unk4].unk0->status & 0x80000000))
      return 1;
  return 0;
}

static unsigned char IsSongNumberInvalid (unsigned short arg0) {
  if (arg0 < 800 && arg0 < (unsigned short)UNK2C5)
    return 0;
  return 1;
}

static void SetMusicPlayerVolume (unsigned short arg0) {
  m4aMPlayVolumeControl(&g2025840, 0xFFFF, arg0 & 0x3FC);
}



//split?
extern unsigned char* g8E0CD10;
extern struct {
  unsigned char* unk0;
  unsigned long unk4;
} g80D2D00[];

unsigned short GetSaveDataChecksum (void) {
  unsigned i;
  unsigned long total = 0;
  unsigned char* ptr = g8E0CD10;
  for (i = 0; i < 0x747; i++)
    total += *ptr++;
  return total;
}

void CopySaveBufferToRamSegments (void) {
  unsigned r3 = 0, r5 = 0;
  for (; g80D2D00[r3].unk0; r3++) {
    unsigned long r1;
    unsigned char* dest = g80D2D00[r3].unk0;
    for (r1 = g80D2D00[r3].unk4; r1; r5++, dest++, r1--)
      *dest = g8E0CD10[r5];
  }
}

void CopyRamSegmentsToSaveBuffer (void) {
  unsigned r4 = 0, r6 = 0;
  for (; g80D2D00[r4].unk0; r4++) {
    unsigned long r1;
    unsigned char* src = g80D2D00[r4].unk0;
    for (r1 = g80D2D00[r4].unk4; r1; src++, r6++, r1--)
      g8E0CD10[r6] = *src;
  }
}

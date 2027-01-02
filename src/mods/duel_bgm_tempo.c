/*
 * Low-LP duel music tempo boost, from old-mods. When the player's life
 * points are at or below MOD_BGM_TEMPO_THRESHOLD (include/mods.h, 0 =
 * off), the duel music player runs at MOD_BGM_TEMPO_PERCENT tempo
 * (125 = 1.25x); above the threshold it returns to normal tempo.
 * Updated on every duel board refresh.
 */
#include "global.h"
#include "mods.h"
#include "duel.h"
#include "gba/m4a_internal.h"
#include "mods_audio.h"

#if MOD_BGM_TEMPO_THRESHOLD != 0

#define TEMPO_UNITY 0x100

extern struct MusicPlayer gMusicPlayerInfoTable[];

void UpdateDuelBgmTempoForLifePoints(void) {
  struct MusicPlayerInfo *info = gMusicPlayerInfoTable[MOD_MUSIC_PLAYER].info;
  u16 percent = MOD_BGM_TEMPO_PERCENT < 100 ? 100 : MOD_BGM_TEMPO_PERCENT;
  u16 desired;
  u16 expected;

  if (info->ident != ID_NUMBER)
    return;
  desired = gDuelLifePoints[DUEL_PLAYER] <= MOD_BGM_TEMPO_THRESHOLD
              ? (TEMPO_UNITY * percent) / 100
              : TEMPO_UNITY;
  expected = (info->tempoD * desired) >> 8;
  if (info->tempoU == desired && info->tempoI == expected)
    return;
  /* ident++ marks the player busy, as old-mods did, while tempoU and
     tempoI are rewritten. */
  info->ident++;
  info->tempoU = desired;
  info->tempoI = (info->tempoD * desired) >> 8;
  info->ident = ID_NUMBER;
}

#endif

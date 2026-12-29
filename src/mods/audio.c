/* The old mods' duel voice clips and extra music. Both are plain PCM played
 * through m4a with a song built in RAM, so no retail song table changes. */
#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "ai.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "gba/m4a_internal.h"
#include "mods_audio.h"
#include "overworld.h"

#if MOD_CUSTOM_VOICES || MOD_CUSTOM_MUSIC

#define VOICE_TURN_START        0
#define VOICE_ATTACK_CARD       1
#define VOICE_OPPONENT_LP_BELOW 2
#define ANY_OPPONENT            0xFFFF

/* Music volume, out of 256, while a clip plays. */
#define DUCKED_VOLUME 180

struct VoiceClip {
  u16 opponent; /* a DUELIST_* or ANY_OPPONENT */
  u16 duelistId; /* matched when opponent is ANY_OPPONENT */
  u16 cardId;
  u16 lifePoints;
  u8 trigger;
  const u8 *text;
  const u8 *wave;
  u16 frames;
  const char *title;
};

#include "audio_table.inc"

struct ModSong {
  u8 trackCount;
  u8 blockCount;
  u8 priority;
  u8 reverb;
  struct ToneData *tone;
  u8 *part[1];
  struct ToneData instrument;
  u8 track[32];
};

extern struct ModSong gModVoiceSong;
extern struct ModSong gModMusicSong;
extern u8 gModBgmDucked;

extern struct MusicPlayer gMusicPlayerInfoTable[];
void m4aMPlayVolumeControl(struct MusicPlayerInfo *info, u16 trackBits, u16 volume);

/* m4a part track commands. */
#define TRACK_W96   0xB0
#define TRACK_FINE  0xB1
#define TRACK_GOTO  0xB2
#define TRACK_TEMPO 0xBB /* 75 is one tick a frame */
#define TRACK_VOICE 0xBD
#define TRACK_VOL   0xBE
#define TRACK_W24   0x98
#define TRACK_EOT   0xCE
#define TRACK_TIE   0xCF

/* Holds the wave's note for `frames`, or for ever if the wave loops. */
static void StartSong(struct ModSong *song, u32 player, const u8 *wave, u32 frames) {
  u8 *track = song->track;
  u32 i = 0;

  song->trackCount = 1;
  song->blockCount = 0;
  song->priority = 0x80;
  song->reverb = 0;
  song->tone = &song->instrument;
  song->part[0] = track;
  song->instrument.type = 0;
  song->instrument.key = 60;
  song->instrument.length = 0;
  song->instrument.pan_sweep = 0;
  song->instrument.wav = (struct WaveData *)wave;
  song->instrument.attack = 0xFF;
  song->instrument.decay = 0;
  song->instrument.sustain = 0xFF;
  song->instrument.release = 0;

  track[i++] = TRACK_TEMPO;
  track[i++] = 75;
  track[i++] = TRACK_VOICE;
  track[i++] = 0;
  track[i++] = TRACK_VOL;
  track[i++] = 127;
  track[i++] = TRACK_TIE;
  track[i++] = 60;
  track[i++] = 127;
  if (frames == 0) {
    u32 loop = (u32)(track + i);

    track[i++] = TRACK_W96;
    track[i++] = TRACK_GOTO;
    track[i++] = loop;
    track[i++] = loop >> 8;
    track[i++] = loop >> 16;
    track[i++] = loop >> 24;
  } else {
    for (; frames >= 96; frames -= 96)
      track[i++] = TRACK_W96;
    for (; frames != 0; frames = frames > 24 ? frames - 24 : 0)
      track[i++] = TRACK_W24;
    track[i++] = TRACK_EOT;
    track[i++] = TRACK_FINE;
  }

  MPlayStart(gMusicPlayerInfoTable[player].info, (struct SongHeader *)song);
}

static void PlayClip(const struct VoiceClip *clip) {
  StartSong(&gModVoiceSong, MOD_VOICE_PLAYER, clip->wave, clip->frames);
  m4aMPlayVolumeControl(gMusicPlayerInfoTable[MOD_MUSIC_PLAYER].info, 0xFF, DUCKED_VOLUME);
  gModBgmDucked = TRUE;
}

static bool8 ClipFitsOpponent(const struct VoiceClip *clip) {
  if (clip->opponent != ANY_OPPONENT)
    return clip->opponent == gDuelData.opponent;
  return clip->duelistId == gDuelData.duelist.id;
}

/* The last listed clip for this opponent and trigger, or NULL. */
static const struct VoiceClip *FindClip(u32 trigger, u16 cardId) {
  const struct VoiceClip *found = NULL;
  u32 i;

  if (!MOD_ON(CUSTOM_VOICES))
    return NULL;
  for (i = 0; i < ARRAY_COUNT(sVoiceClips); i++) {
    const struct VoiceClip *clip = &sVoiceClips[i];

    if (clip->trigger != trigger || !ClipFitsOpponent(clip))
      continue;
    if (trigger == VOICE_ATTACK_CARD && clip->cardId != cardId)
      continue;
    if (trigger == VOICE_OPPONENT_LP_BELOW && gDuelLifePoints[DUEL_OPPONENT] >= clip->lifePoints)
      continue;
    found = clip;
  }
  return found;
}

static const struct VoiceClip *TurnClip(void) {
  const struct VoiceClip *clip = FindClip(VOICE_OPPONENT_LP_BELOW, CARD_NONE);

  if (clip == NULL)
    clip = FindClip(VOICE_TURN_START, CARD_NONE);
  return clip;
}

bool8 TryModTurnVoice(void) {
  const struct VoiceClip *clip = TurnClip();

  if (clip == NULL)
    return FALSE;
  PlayClip(clip);
  return TRUE;
}

const u8 *ModTurnText(void) {
  const struct VoiceClip *clip = TurnClip();

  return clip != NULL ? clip->text : NULL;
}

bool8 TryModAttackVoice(u16 cardId) {
  const struct VoiceClip *clip = FindClip(VOICE_ATTACK_CARD, cardId);

  if (clip == NULL)
    return FALSE;
  PlayClip(clip);
  return TRUE;
}

void RestoreModMusicVolume(void) {
  if (!gModBgmDucked)
    return;
  m4aMPlayVolumeControl(gMusicPlayerInfoTable[MOD_MUSIC_PLAYER].info, 0xFF, 256);
  gModBgmDucked = FALSE;
}

void UpdateModVoiceDuck(void) {
  if (!(gMusicPlayerInfoTable[MOD_VOICE_PLAYER].info->status & MUSICPLAYER_STATUS_TRACK))
    RestoreModMusicVolume();
}

struct MusicTrack {
  const char *title;
  const u8 *wave;
};

static const struct MusicTrack sMusicTracks[] = {
  MUSIC_TRACKS
};

u32 ModMusicCount(void) {
  return ARRAY_COUNT(sMusicTracks);
}

const char *ModMusicTitle(u32 index) {
  return sMusicTracks[index].title;
}

void PlayModMusic(u32 index) {
  StartSong(&gModMusicSong, MOD_MUSIC_PLAYER, sMusicTracks[index].wave, 0);
}

/* A clip is listed once for each duelist and card that plays it, in a row. */
u32 ModVoiceCount(void) {
  u32 count = 0;
  u32 i;

  for (i = 0; i < ARRAY_COUNT(sVoiceClips); i++)
    if (i == 0 || sVoiceClips[i].wave != sVoiceClips[i - 1].wave)
      count++;
  return count;
}

static const struct VoiceClip *NthVoice(u32 index) {
  u32 i;

  for (i = 0; i < ARRAY_COUNT(sVoiceClips); i++)
    if ((i == 0 || sVoiceClips[i].wave != sVoiceClips[i - 1].wave) && index-- == 0)
      break;
  return &sVoiceClips[i];
}

const char *ModVoiceTitle(u32 index) {
  return NthVoice(index)->title;
}

void PlayModVoice(u32 index) {
  PlayClip(NthVoice(index));
}

#endif

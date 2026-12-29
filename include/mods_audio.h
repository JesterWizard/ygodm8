#ifndef GUARD_MODS_AUDIO_H
#define GUARD_MODS_AUDIO_H

#define MOD_MUSIC_PLAYER 0
#define MOD_VOICE_PLAYER 3

/* Play the old mods' clip for this opponent, if there is one. */
bool8 TryModTurnVoice(void);
/* The line that goes with it, or NULL to keep the retail one. */
const u8 *ModTurnText(void);
bool8 TryModAttackVoice(u16 cardId);
/* Brings the music back up once a clip has finished. */
void UpdateModVoiceDuck(void);
void RestoreModMusicVolume(void);

u32 ModMusicCount(void);
const char *ModMusicTitle(u32 index);
void PlayModMusic(u32 index);
u32 ModVoiceCount(void);
const char *ModVoiceTitle(u32 index);
void PlayModVoice(u32 index);

#endif

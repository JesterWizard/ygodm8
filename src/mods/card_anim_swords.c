#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_swords.h"

/*
 * Swords of Revealing Light: the picture on the card rises out of it, the seal
 * spins up, and swords of light leave it for the other side. They hang over the
 * monsters, fall one after another, and stand joined by bars of light while the
 * face-down ones are turned up.
 *
 * There is a sword to each of their monsters, and never fewer than the three on
 * the card.
 */

#define TILE_SEAL CARD_ANIM_TILE(0, 0)
#define TILE_SWORD CARD_ANIM_TILE(4, 0)
#define TILE_SIDE CARD_ANIM_TILE(8, 0)
#define TILE_BURST CARD_ANIM_TILE(0, 8)
#define TILE_BEAM CARD_ANIM_TILE(4, 8)
#define TILE_GLOW CARD_ANIM_TILE(8, 8)
#define TILE_SPARK CARD_ANIM_TILE(12, 8)

#define MAX_SWORDS MAX_ZONES_IN_ROW
#define MIN_SWORDS 3

/* sprite ids, front to back */
#define ID_BURSTS 0  /* 5 */
#define ID_SWORDS 5  /* 5 */
#define ID_BEAMS 10  /* 4 */
#define ID_EMBLEM 14 /* 3 swords */
#define ID_SEAL 17
#define ID_GLOW 18
#define ID_SPARKS 19 /* 8 */
#define SPRITES_USED 27

/* matrices */
#define MTX_SWORDS 0 /* 5 */
#define MTX_BURSTS 5 /* 5 */
#define MTX_BEAMS 10 /* 4 */
#define MTX_EMBLEM 14 /* 3 */
#define MTX_SEAL 17
#define MTX_GLOW 18

#define PAL_ART CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define WHITE CARD_ANIM_RGB(31, 31, 31)
#define NIGHT CARD_ANIM_RGB(1, 2, 7)

#define CENTER_X 120
#define CENTER_Y 80

/* the frame each part of the animation starts on */
#define AT_RISE 4    /* the picture comes out of the card */
#define AT_SPIN 28   /* the seal spins up */
#define AT_FLY 44    /* the swords leave for the other side */
#define AT_DROP 68   /* and fall */
#define FALL 5       /* frames to fall */
#define AT_REVEAL 92
#define AT_LEAVE 118
#define AT_END 142

#define TIP 31  /* from the sword sprite's middle to its point */
#define HANG 30 /* how far above its place a sword waits */

void PlayMusic(int);
int GetFieldCardXCoord(unsigned char col, unsigned char row);
int GetFieldCardScrolledYCoord(unsigned char col, unsigned char row);

/* where the swords go */
struct Cage {
  u8 count;
  s16 x[MAX_SWORDS];
  s16 y; /* the middle of their monster row */
};

/* The screen row the other side's monsters are on. */
static u8 TheirRow(void) {
  u8 row;
  u8 col;

  for (row = 0; row < 5; row++)
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      if (gFixedZones[row][col] == gTurnZones[1][0])
        return row;
  return 1;
}

/* A sword to each monster, then to empty zones until there are three; left to
   right. */
static void FindCage(struct Cage *cage) {
  static const u8 sSpread[MAX_SWORDS] = {2, 0, 4, 1, 3};
  u8 row = TheirRow();
  u8 wanted = 0;
  u8 count = 0;
  u8 col;
  u8 i;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++)
    if (gFixedZones[row][col]->id != CARD_NONE) {
      wanted |= 1 << col;
      count++;
    }
  for (i = 0; i < MAX_SWORDS && count < MIN_SWORDS; i++)
    if (!(wanted >> sSpread[i] & 1)) {
      wanted |= 1 << sSpread[i];
      count++;
    }
  cage->count = 0;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++)
    if (wanted >> col & 1) {
      s16 x = GetFieldCardXCoord(col, row) + 16;
      u8 at = cage->count++;

      while (at > 0 && cage->x[at - 1] > x) {
        cage->x[at] = cage->x[at - 1];
        at--;
      }
      cage->x[at] = x;
    }
  cage->y = GetFieldCardScrolledYCoord(0, row) + 16;
}

void CardAnim_PrepareSwords(const struct CardAnimContext *ctx) {
  const struct CardAnimLayer *layers[3];
  u8 colors[64];
  u8 *art;
  u8 i;

  CardAnim_SetPalette(PAL_FX, gSwordsAnimPalette);
  CardAnim_Upload(&gSwordsAnimBurst, TILE_BURST);
  CardAnim_Upload(&gSwordsAnimBeam, TILE_BEAM);
  CardAnim_Upload(&gSwordsAnimGlow, TILE_GLOW);
  CardAnim_Upload(&gSwordsAnimSpark, TILE_SPARK);

  layers[0] = &gSwordsAnimSeal;
  layers[1] = &gSwordsAnimSword;
  layers[2] = &gSwordsAnimSwordSide;
  art = CardAnim_LoadArt(SWORDS_OF_REVEALING_LIGHT);
  CardAnim_ArtPalette(SWORDS_OF_REVEALING_LIGHT, art, layers, 3, PAL_ART, colors);
  for (i = 0; i < 3; i++)
    CardAnim_UploadLayer(SWORDS_OF_REVEALING_LIGHT, art, layers[i], colors,
                         layers[i]->height,
                         i == 0 ? TILE_SEAL : i == 1 ? TILE_SWORD : TILE_SIDE);
}

/* The picture on the card: seal and three swords, growing as one. spread moves
   the outer swords apart. */
static void Emblem(s16 x, s16 y, s16 size, u8 turn, s16 spread, u8 swords) {
  u8 i;

  CardAnim_AffineSprite(ID_SEAL, x, y - 20 * size / 256, 32, 32, TILE_SEAL,
                        PAL_ART, CARD_ANIM_BLEND, MTX_SEAL, size * 3 / 2, size * 3 / 2,
                        turn);
  if (!swords) {
    CardAnim_HideRange(ID_EMBLEM, 3);
    return;
  }
  CardAnim_AffineSprite(ID_EMBLEM, x, y + 8 * size / 256, 32, 64, TILE_SWORD,
                        PAL_ART, 0, MTX_EMBLEM, size, size, 0);
  for (i = 0; i < 2; i++) {
    s16 side = i ? 1 : -1;

    CardAnim_AffineSprite(ID_EMBLEM + 1 + i,
                          x + side * (24 + spread) * size / 256,
                          y + (8 - spread / 2) * size / 256, 32, 64, TILE_SIDE,
                          PAL_ART, 0, MTX_EMBLEM + 1 + i, -side * size, size, 0);
  }
}

void CardAnim_Swords(const struct CardAnimContext *ctx) {
  struct Cage cage;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 pan;
  u8 turn = 0;
  u16 t;
  u8 i;

  FindCage(&cage);
  /* bring their row far enough down for the swords to stand over it */
  pan = cage.y < 74 ? 74 - cage.y : cage.y > 128 ? 128 - cage.y : 0;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 slid;
    s16 shake = 0;
    s16 rowY;
    s16 homeY;

    CardAnim_Frame();
    slid = CardAnim_Mix(0, pan,
                        t < AT_LEAVE
                          ? CardAnim_EaseInOut(t - AT_FLY, AT_DROP - AT_FLY - 4)
                          : 256 - CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4));
    for (i = 0; i < cage.count; i++) {
      s16 since = t - (AT_DROP + i * 4 + FALL);

      if (since >= 0 && since < 6)
        shake = (since & 2 ? -1 : 1) * (6 - since) / 2;
    }
    CardAnim_Shake(slid + shake);
    rowY = cage.y + slid;
    homeY = CENTER_Y + slid / 4;

    /* ---- the picture from the card */
    turn += t < AT_SPIN ? 1 : t < AT_DROP ? CardAnim_Mix(1, 9, CardAnim_EaseInOut(t - AT_SPIN, 24)) : 2;
    if (t < AT_RISE || t >= AT_END - 4) {
      CardAnim_Hide(ID_SEAL);
      CardAnim_HideRange(ID_EMBLEM, 3);
    }
    else if (t < AT_SPIN) {
      s32 along = CardAnim_EaseInOut(t - AT_RISE, AT_SPIN - AT_RISE);

      Emblem(CardAnim_Mix(sx, CENTER_X, along), CardAnim_Mix(sy, CENTER_Y, along),
             CardAnim_Mix(40, 256, along), turn, 0, 1);
    }
    else if (t < AT_LEAVE) {
      s32 away = CardAnim_EaseInOut(t - AT_FLY, 20);
      /* once the swords have gone the seal drops out of their way */
      s16 y = CardAnim_Mix(homeY, homeY + 50, away);
      s16 size = CardAnim_Mix(256, 200, away);

      Emblem(CENTER_X, y, size, turn,
             CardAnim_Mix(0, 14, CardAnim_EaseInOut(t - AT_SPIN, AT_FLY - AT_SPIN)),
             t < AT_FLY);
    }
    else {
      s32 along = CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);

      Emblem(CardAnim_Mix(CENTER_X, sx, along),
             CardAnim_Mix(homeY + 50, sy + slid, along),
             CardAnim_Mix(200, 40, along), turn, 0, 0);
    }

    /* ---- the swords */
    for (i = 0; i < cage.count; i++) {
      s16 flight = t - AT_FLY - i * 2;
      s16 since = t - (AT_DROP + i * 4); /* since this one began to fall */
      s16 planted = rowY + 10 - TIP;
      s16 x = cage.x[i];
      s16 y = planted - HANG;
      s16 width = 256;
      s16 height = 256;
      u8 angle = 0;
      u8 flags = 0;

      if (t < AT_FLY || flight < 0 || t >= AT_LEAVE + 12) {
        CardAnim_Hide(ID_SWORDS + i);
        CardAnim_Hide(ID_BURSTS + i);
        continue;
      }
      if (flight < 18) {
        /* out of the picture, turning upright */
        s32 along = CardAnim_EaseInOut(flight, 18);
        s16 from = i * 2 - (cage.count - 1); /* -4..4 */

        x = CardAnim_Mix(CENTER_X + from * 9, x, along);
        y = CardAnim_Mix(homeY + 8, y, along) - CardAnim_Sin(along / 2) * 18 / 256;
        angle = CardAnim_Mix(-from * 8, 0, along);
      }
      else if (since < 0)
        y += CardAnim_Sin(t * 12 + i * 50) * 2 / 256 -
             CardAnim_Mix(0, 8, CardAnim_EaseOut(since + 8, 8));
      else if (since < FALL) {
        y = CardAnim_Mix(y - 8, planted, since * since * 256 / (FALL * FALL));
        width = 200;
        height = 320;
      }
      else {
        y = planted;
        if (since < FALL + 8) /* it quivers as it bites */
          angle = CardAnim_Sin(since * 56) * (FALL + 8 - since) / 640;
      }
      if (t >= AT_LEAVE) { /* and goes out */
        flags = CARD_ANIM_BLEND;
        width = CardAnim_Mix(256, 40, CardAnim_EaseInOut(t - AT_LEAVE, 12));
      }
      CardAnim_AffineSprite(ID_SWORDS + i, x, y, 32, 64, TILE_SWORD, PAL_ART,
                            flags, MTX_SWORDS + i, width, height, angle);

      if (since >= FALL && since < FALL + 12) {
        s16 scale = CardAnim_Mix(96, 420, CardAnim_EaseOut(since - FALL, 12));

        CardAnim_AffineSprite(ID_BURSTS + i, x, rowY + 8, 32, 32, TILE_BURST,
                              PAL_FX, since > FALL + 6 ? CARD_ANIM_BLEND : 0,
                              MTX_BURSTS + i, scale, scale / 2, 0);
      }
      else
        CardAnim_Hide(ID_BURSTS + i);
      if (since == FALL)
        PlayMusic(SFX_ATTACK_SUCCESSFUL);
    }

    /* ---- bars of light from sword to sword */
    for (i = 0; i + 1 < cage.count; i++) {
      s16 age = t - AT_REVEAL + 6 - i * 3;

      if (age < 0 || t >= AT_LEAVE)
        CardAnim_Hide(ID_BEAMS + i);
      else
        CardAnim_Line(ID_BEAMS + i, 1, cage.x[i], rowY - 18,
                      CardAnim_Mix(cage.x[i], cage.x[i + 1], CardAnim_EaseOut(age, 8)),
                      rowY - 18, TILE_BEAM, PAL_FX, MTX_BEAMS + i,
                      224 + CardAnim_Sin(t * 14) / 4);
    }

    /* ---- light gathering in the seal */
    for (i = 0; i < 8; i++) {
      u8 angle = i * 32 + t * 4;
      s16 radius = CardAnim_Mix(64, 14, CardAnim_EaseInOut((t + i * 3) % 16, 16));

      if (t < AT_SPIN || t >= AT_FLY)
        CardAnim_Hide(ID_SPARKS + i);
      else
        CardAnim_Sprite(ID_SPARKS + i, CENTER_X + CardAnim_Cos(angle) * radius / 256,
                        homeY - 20 + CardAnim_Sin(angle) * radius / 256, 16, 16,
                        TILE_SPARK, PAL_FX, 0);
    }
    if (t >= AT_FLY - 6 && t < AT_FLY + 12) {
      s16 scale = CardAnim_Mix(96, 500, CardAnim_EaseOut(t - AT_FLY + 6, 18));

      CardAnim_AffineSprite(ID_GLOW, CENTER_X, homeY - 20, 32, 32, TILE_GLOW,
                            PAL_FX, CARD_ANIM_BLEND, MTX_GLOW, scale, scale, 0);
    }
    else
      CardAnim_Hide(ID_GLOW);

    /* ---- their monsters are turned up */
    if (t == AT_SPIN)
      PlayMusic(SFX_TRIBUTE);
    if (t == AT_REVEAL) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
    }
    if (t >= AT_DROP - 10 && t < AT_DROP)
      CardAnim_TintBoard(NIGHT, CardAnim_Lerp(9, 13, t - AT_DROP + 10, 10));
    else if (t >= AT_REVEAL && t < AT_REVEAL + 10)
      CardAnim_TintBoard(WHITE, CardAnim_Lerp(14, 0, t - AT_REVEAL, 10));
    else if (t >= AT_REVEAL + 10 && t <= AT_REVEAL + 22)
      CardAnim_TintBoard(NIGHT, CardAnim_Lerp(0, 9, t - AT_REVEAL - 10, 12));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}

#include "global.h"
#include "common-chax.h"
#include "wave_motion_cannon.h"

extern const unsigned char g89A7ADE[][64];
extern const unsigned char g89A8A1E[];
extern u16 g8E116BC[];

/* PG31: the counter is the card's permStage (its Standby Phases since activation, added by the ON_STANDBY row). The digits show on
 * a face-up Wave-Motion Cannon; the card's effect (the SPELL_IGNITION row and the ON_STANDBY row) is in the skeleton manifest. */
static void DrawWaveMotionCannonCounter(u8 *tileBase, const struct DuelCard *zone)
{
  u8 turns;
  u8 tens;
  u8 ones;

  if (zone == NULL || zone->id != WAVE_MOTION_CANNON || zone->isFaceUp != TRUE)
    return;
  turns = zone->permStage;
  if (turns == 0)
    return;

  if (turns <= 3) {
    CpuCopy16(g89A7ADE[turns], tileBase, 64);
    return;
  }

  if (turns <= 9) {
    CpuCopy16(g89A8A1E + turns * 64, tileBase, 64);
    return;
  }

  if (turns > 99)
    turns = 99;

  tens = turns / 10;
  ones = turns % 10;
  CpuCopy16(g89A8A1E + tens * 64, tileBase, 64);
  CpuCopy16(g89A8A1E + ones * 64, tileBase + 0x40, 64);
}

void RefreshAllWaveMotionCannonFieldCounters(void)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    DrawWaveMotionCannonCounter(
        gBgVram.cbb0 + 0x10000 + g8E116BC[i] * 32,
        gFixedZones[OPPONENT_BACKROW][i]);
    DrawWaveMotionCannonCounter(
        gBgVram.cbb0 + 0x10000 + g8E116BC[i + 15] * 32,
        gFixedZones[PLAYER_BACKROW][i]);
  }
}

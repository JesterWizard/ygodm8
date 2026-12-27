#ifndef GUARD_DUEL_MAIN_H
#define GUARD_DUEL_MAIN_H

struct DuelText {
  unsigned short unk0;
  unsigned short unk2;
  unsigned short rewardAmount; // used for capacity/money yield
  unsigned short unk6;
  unsigned char textId;
};

void DuelMain (void);
void DisplayDuelText (struct DuelText*);
void ResetDuelTextData (struct DuelText*);
void MosaicEffect (void);
unsigned char GetRitualNumTributes (unsigned short);

void LinkDuelMain (void);
void WaitForLinkSync (void);

#endif // GUARD_DUEL_MAIN_H

#ifndef GUARD_MINI_CARD_H
#define GUARD_MINI_CARD_H

void CopyMiniCardAtkOverlayTiles (unsigned char*, struct DuelCard*);
void CopyMiniCardDefOverlayTiles (unsigned char*, struct DuelCard*);
void CopyMiniCardTiles (void*, unsigned short); //TODO: change type of void* arg?
void CopyMiniCardPalette (unsigned short*);
void CopyShopMiniCardTiles (unsigned char*, unsigned short);
void CopyFaceDownCardTiles (unsigned char*);
void SetFieldMiniCardOam (unsigned char, unsigned char);
int GetFieldCardXCoord (unsigned char, unsigned char);
int GetFieldCardScrolledYCoord(unsigned char, unsigned char);
void CopyFieldMiniCardAttributeIconTile (unsigned char*, unsigned short);
void CopyFieldMiniCardNumTributesTile (unsigned char*, unsigned short);
int GetFieldCardBaseYCoord (unsigned char, unsigned char);
void RefreshAllFieldMiniCardsAndOam (void);
void UpdateAllFieldMiniCardOamPositions (void);
void RefreshFieldMonsterStatOverlays (void);
/* Stamps shared with the expanded-hand renderer (src/mods/expanded_card_hand.c). */
void CopyMiniCardLockTile (unsigned char*);
void CopyMiniCardFaceDownIconTile (unsigned char*);
void CopyMiniCardArtIntoStridedBorderTiles (unsigned char*, unsigned char*, unsigned char*);

#endif // GUARD_MINI_CARD_H

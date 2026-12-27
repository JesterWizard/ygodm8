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

#endif // GUARD_MINI_CARD_H

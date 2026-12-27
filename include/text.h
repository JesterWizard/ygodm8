#ifndef GUARD_TEXT_H
#define GUARD_TEXT_H

unsigned short GetCurrentLanguageStringOffset (const unsigned char*);
const unsigned char* GetCurrentLanguageString (const unsigned char*);
void CopyCharTilesToVRAMBuffer(void*, u16, u16); //TODO: change type
void CopyStringTilesToVRAMBuffer(void *, const u8 *, unsigned); //TODO: change type
void CopyZeroTerminatedStringTilesToVRAMBuffer (u32*, const u8*, u16);

#endif // GUARD_TEXT_H

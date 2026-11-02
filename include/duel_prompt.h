#ifndef GUARD_DUEL_PROMPT_H
#define GUARD_DUEL_PROMPT_H

/* Labeled two-option duel prompt (src_custom/duel_prompt.c).
 *
 * text: the duel textbox text. Its last two lines are the options (the lines are split by "#0"), so the
 *       question sits above them, e.g. "Retry duel?#0  Yes#0  No". A "#2" token renders cardId's name.
 * cardId: the card whose name "#2" shows, or CARD_NONE (0) for none.
 * defaultSecond: the answer when the text is hidden (gHideEffectText): 1 (the second option) when TRUE, else 0.
 *
 * Returns 0 for the first option, 1 for the second. A confirms the highlighted option; B returns 1 (the second). The first
 * option is highlighted at the start. Up/Left selects the first option, Down/Right the second.
 * When gHideEffectText is TRUE nothing is drawn or waited for, and defaultSecond is returned. */
u8 Duel_PromptTwoOption(const u8 *text, u16 cardId, u8 defaultSecond);

/* TRUE when controllerFixed is DUEL_PLAYER and no AI simulation is running (gAiSimInBatch clear): the decision is the real
 * player's and may be asked. It does not look at gHideEffectText or the turn. Callers that prompt clear gHideEffectText around
 * Duel_PromptTwoOption, so a hidden permanent scan still shows the prompt. */
u8 Duel_IsRealPlayerDecision(u8 controllerFixed);

/* Re-enables the VBlank IRQ (IE bit 0) before a WaitForVBlank: the prompt's frame loop and the match fade use it. */
void Duel_EnsureVBlankInterruptEnabled(void);

#endif /* GUARD_DUEL_PROMPT_H */

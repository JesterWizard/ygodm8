#ifndef GUARD_CASINO_H
#define GUARD_CASINO_H

/* Blackjack and Concentration on the casino deck of the Domino Boat (map 25).
 * See documentation/domino-boat-casino.md. */

#define CASINO_SPECIAL_BLACKJACK     36
#define CASINO_SPECIAL_CONCENTRATION 37

void CasinoBlackjack(void);
void CasinoConcentration(void);

struct Script;
/* The script to run in place of one of the dealer's or the patron's. */
struct Script *CasinoMapScript(struct Script *script);

#endif

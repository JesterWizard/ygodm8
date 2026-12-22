# Card sets

The build has three card pools.

| Set | `make` | Debug menu `Card Set` | Cards |
| --- | --- | --- | --- |
| Retail | `make CARD_SET=retail` | `Ret` | The original game's cards. |
| Launch | `make CARD_SET=launch` | `Lch` | Retail, plus custom cards first printed in English by 2004-06-29 (the game's North American release). |
| All | `make` or `make CARD_SET=all` | `All` | Retail, plus every custom card. |

`CARD_SET` picks the set the game boots with. The debug menu's Runtime Config entry changes it while
playing, and the change lasts until the game is reset.

The set controls the trunk, the shop, duel shop drops and the password terminal. A custom card outside
the set is treated as blank wherever it already is, including a deck built under a bigger set. Tokens
work in every set.

## Launch set data

`tools/card_release_dates.json` holds each custom card's first English print date (`null` for cards
never printed, such as anime-only ones) and the `launch_cutoff` date. After adding cards or changing the
cutoff, run `python3 tools/update_card_release_dates.py`, or edit the file by hand. A card missing from
the file is left out of the launch set and the build prints a warning.

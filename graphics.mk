# Vanilla graphics conversion (gbagfx). Custom asset pipelines were removed
# with src_custom/; only retail art that the vanilla objects INCBIN remains.

CARD_TYPE_PNGS := $(wildcard graphics/cards/types/*.png)
CARD_TYPE_TILES := $(patsubst graphics/cards/types/%.png,graphics/cards/types/%.4bpp,$(CARD_TYPE_PNGS))
CARD_TYPE_PALETTES := $(patsubst graphics/cards/types/%.png,graphics/cards/types/%.gbapal,$(CARD_TYPE_PNGS))

CARD_ATTRIBUTE_PNGS := $(wildcard graphics/cards/attributes/*.png)
CARD_ATTRIBUTE_TILES := $(patsubst graphics/cards/attributes/%.png,graphics/cards/attributes/%.4bpp,$(CARD_ATTRIBUTE_PNGS))
CARD_ATTRIBUTE_PALETTES := $(patsubst graphics/cards/attributes/%.png,graphics/cards/attributes/%.gbapal,$(CARD_ATTRIBUTE_PNGS))

CARD_RENDER_ASSETS = $(CARD_TYPE_TILES) $(CARD_TYPE_PALETTES) $(CARD_ATTRIBUTE_TILES) $(CARD_ATTRIBUTE_PALETTES)

OVERWORLD_ENTITY_PNGS := $(wildcard src/overworld/entities/*.png)
OVERWORLD_ENTITY_TILES := $(patsubst src/overworld/entities/%.png,src/overworld/entities/%.4bpp,$(OVERWORLD_ENTITY_PNGS))

graphics-rules: $(CARD_TYPE_TILES) \
                $(CARD_TYPE_PALETTES) \
                $(CARD_ATTRIBUTE_TILES) \
                $(CARD_ATTRIBUTE_PALETTES) \
                $(OVERWORLD_ENTITY_TILES) src/overworld/entities/palette.gbapal

%.4bpp: %.png | tools-rules
	tools/gbagfx/gbagfx $< $@

%.8bpp: %.png | tools-rules
	tools/gbagfx/gbagfx $< $@

%.gbapal: %.png | tools-rules
	tools/gbagfx/gbagfx $< $@

.PHONY: graphics-rules

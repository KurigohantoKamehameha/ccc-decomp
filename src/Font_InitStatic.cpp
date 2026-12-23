#include "game/glyph_map.h"

struct T { int w[3]; };
extern "C" GlyphMap D_08B69B28, D_08B69B38, D_08B69B48;
extern "C" T D_08A297E0, D_08A297EC, D_08A297F8;
extern "C" void GlyphMap_Ctor(GlyphMap*);
extern "C" void __record_needed_destruction(T*);
extern "C" void Font_InitStatic(void){ GlyphMap_Ctor(&D_08B69B28); __record_needed_destruction(&D_08A297E0); GlyphMap_Ctor(&D_08B69B38); __record_needed_destruction(&D_08A297EC); GlyphMap_Ctor(&D_08B69B48); __record_needed_destruction(&D_08A297F8); }

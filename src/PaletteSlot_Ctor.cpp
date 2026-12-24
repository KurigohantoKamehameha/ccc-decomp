struct F { int palette, kind; };
extern "C" F* PaletteSlot_Ctor(F* f){ f->palette = 0; f->kind = -1; return f; }

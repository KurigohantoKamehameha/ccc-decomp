struct F { int f0, f4; };
extern "C" F* PaletteSlot_Ctor(F* f){ f->f0 = 0; f->f4 = -1; return f; }

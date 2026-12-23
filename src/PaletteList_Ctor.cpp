struct F { int f0, f4; };
extern "C" F* PaletteList_Ctor(F* f){ f->f0 = 0; f->f4 = 0; return f; }

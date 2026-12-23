struct F { int f0, f4, f8; };
extern "C" F* MaterialAnim_Ctor(F* f){ f->f0 = 0; f->f4 = -1; f->f8 = 0; return f; }

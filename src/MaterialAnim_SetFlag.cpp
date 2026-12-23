struct F { int a, b; unsigned int f8; };
extern "C" void MaterialAnim_SetFlag(F* f, unsigned int m){ f->f8 |= m; }

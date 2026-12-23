struct F { int a, b; unsigned int f8; };
extern "C" void MaterialAnim_ClearFlag(F* f, unsigned int m){ f->f8 &= ~m; }

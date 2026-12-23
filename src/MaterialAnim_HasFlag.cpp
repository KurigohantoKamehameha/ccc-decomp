struct F { int a, b; unsigned int f8; };
extern "C" int MaterialAnim_HasFlag(F* f, unsigned int m){ return (f->f8 & m) != 0; }

struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void PaletteAnim_SetParams(O* o, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float x){ o->col[0] = r; o->col[1] = g; o->col[2] = b; o->col[3] = a; o->x = x; }

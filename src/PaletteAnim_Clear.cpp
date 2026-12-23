struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void PaletteAnim_Clear(O* o){ o->f404 = 0; o->f408 = 0; o->cur = 0; o->t = 0.0f; }

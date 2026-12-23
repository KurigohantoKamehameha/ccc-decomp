#include "game/palette_anim.h"

struct Y { int a, b, c; Y* link; };

extern "C" void PaletteAnim_SetParams(PaletteAnim* o, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float x){ o->row = r; o->start = g; o->backwards = b; o->count = a; o->speed = x; }

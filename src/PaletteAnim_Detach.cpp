struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void PaletteAnim_Detach(O* o){ if (o->cur && o->cur->link) o->cur->link->link = o->f408; o->cur = 0; o->t = 0.0f; }

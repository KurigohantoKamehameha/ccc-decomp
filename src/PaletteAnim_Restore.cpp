struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void PaletteAnim_Restore(O* o){ if (o->cur && o->cur->link) o->cur->link->link = o->f404; }

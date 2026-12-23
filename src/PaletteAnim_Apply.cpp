struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void PaletteAnim_Apply(O* o){ if (o->cur && o->cur->link) { o->f404 = o->cur->link->link; o->cur->link->link = (Y*)o; } }

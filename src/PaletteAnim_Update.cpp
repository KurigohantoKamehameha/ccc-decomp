struct Node { char pad[0xC]; Node* fC; };
struct Obj { int w[256]; int f400; Node* f404; int f408; Node* f40C; unsigned char b410, b411, b412, b413; float f414; float f418; };
extern "C" void Palette_Rotate(Node*, int, int, int, int);
extern "C" void PaletteAnim_Update(Obj* o){ Node* p = o->f40C; if (!p) return; if (o->f414 >= 1.0f) o->f414 -= 1.0f; o->f414 += o->f418; if (o->f414 < 1.0f) return; if (!p->fC) return; o->f404 = p->fC->fC; p->fC->fC = (Node*)o; Palette_Rotate(o->f40C->fC, o->b410, o->b411, o->b413, o->b412); o->f40C->fC->fC = o->f404; }

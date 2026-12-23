struct Y { char pad[0x80]; int c; int d; char pad2[0x1C0 - 0x88]; unsigned char b; };
struct Z { struct Y *y; };
extern "C" void BattleProp_ResetMotion(struct Z **p){ struct Z *z = *p; if (z) { struct Y *y = z->y; if (y) { y->c = 0; y->d = 0; } } }

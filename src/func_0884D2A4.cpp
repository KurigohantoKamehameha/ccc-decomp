struct Vec { float x,y,z; int w; };
struct Unit { char pad[0x30]; Vec position; };
struct Battle { char pad[0xF4]; Unit *units[4]; };
extern "C" Vec D_08A2D670[2];
extern "C" void func_08846008(Unit *,void *,void *);
extern "C" int func_088673F8(Unit *,unsigned char,int,int);
extern "C" void func_0884D2A4(Battle *b)
{
    Unit **units = b->units;
    func_08846008(units[0], 0, 0);
    func_08846008(units[1], 0, 0);
    Vec *pos = D_08A2D670;
    units[0]->position = pos[0];
    units[1]->position = pos[1];
    func_088673F8(units[0], 1, 0, 0);
    func_088673F8(units[0], 1, 3, 0);
}

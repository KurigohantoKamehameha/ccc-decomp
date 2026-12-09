extern "C" int rand(void);
inline unsigned short rnd() { unsigned int s = (rand() * 0x343FD) + 0x269EC3; return (s >> 16) & 0x7FFF; }
struct O { char p[0x3C0]; int f3C0; };
extern "C" void func_0882A5C8(O *o){ o->f3C0 = rnd() % 150 + 150; }

struct O { int a; signed char f4; };
unsigned short *func_089441FC(int, unsigned char, int);
void func_08944210(struct O *o, int a, unsigned char b){ if (*func_089441FC(a, b, 1) != 0x4000) o->f4 |= 1; else o->f4 |= 0x10; }

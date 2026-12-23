struct O { int a; signed char f4; };
unsigned short *KeyAnim_GetKey(int, unsigned char, int);
void KeyAnim_CheckKeys(struct O *o, int a, unsigned char b){ if (*KeyAnim_GetKey(a, b, 1) != 0x4000) o->f4 |= 1; else o->f4 |= 0x10; }

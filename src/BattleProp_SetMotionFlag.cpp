struct Y { char pad[0x1C0]; unsigned char b; };
struct Z { struct Y *y; };
static inline void set(struct Y *y, unsigned char v){ if (y) y->b = v; }
extern "C" void BattleProp_SetMotionFlag(struct Z **p, unsigned char v){ if (*p) set((*p)->y, v); }

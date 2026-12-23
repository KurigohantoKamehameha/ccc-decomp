struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" unsigned char Pad_IsRepeat(Pad*, int, int, unsigned int);
extern "C" unsigned char Pad_IsMenuRepeat(Pad* p, int i){ return Pad_IsRepeat(p, i, 4, 8); }

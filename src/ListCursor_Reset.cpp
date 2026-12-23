struct S1;
struct S1 { int f0; int f4; unsigned char f8; };
extern "C" void ListCursor_Reset(S1* p0){ p0->f0 = 0; p0->f4 = 0; p0->f8 = 0; }

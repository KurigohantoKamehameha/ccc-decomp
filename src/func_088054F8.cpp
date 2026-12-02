struct S1;
struct S1 { int f0; };
extern "C" int File_Load(int, int, int, int, int, int);
extern "C" int func_088054F8(int p0, S1* p1, int p2){ if (p0 == 0) { return 0; } int r0 = File_Load(p0, 0, p2, -1, 0, 0); p1->f0 = r0; return (r0 != 0); }

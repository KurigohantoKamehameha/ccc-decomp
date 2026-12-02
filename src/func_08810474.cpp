/* 0x08810474 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S1 { char pad0[0x184]; unsigned char f184; };
extern "C" int memcpy(void*, int, int);
extern "C" int func_08810474(S1* p0, int p1, int p2, int p3){ memcpy(((char*)p0 + 192), p1, 0x40); memcpy(((char*)p0 + 256), p2, 0x40); memcpy(((char*)p0 + 320), p3, 0x40); memcpy((void*)p0, p1, 0x40); memcpy(((char*)p0 + 64), p2, 0x40); int r5 = memcpy(((char*)p0 + 128), p3, 0x40); p0->f184 = 0x1; return r5; }

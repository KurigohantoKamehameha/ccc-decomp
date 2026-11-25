/* 0x08808D8C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08808DB8();
extern "C" int func_088E41D0(int);
extern "C" int func_08808D8C(int p0){ func_08808DB8(); int r1 = func_088E41D0((p0 + 2332)); return r1; }

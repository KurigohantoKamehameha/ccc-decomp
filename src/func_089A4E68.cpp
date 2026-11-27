/* 0x089A4E68 — matches SNC 1.2.7503.0 -O2 -Xc=cp. Copied from an opcode-identical matched twin (tools/twins.py). */
extern "C" int func_088FB1C4(int, int);
extern "C" int func_088E1B34(int);
extern "C" void func_089A4E68(int p0, int p1){ if (p0 == 0) { return; } func_088FB1C4(p0, 0x2); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }


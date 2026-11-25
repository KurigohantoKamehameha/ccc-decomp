/* 0x08914F28 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { unsigned char f0; unsigned char f1; };
extern "C" int sceUtilityMsgDialogUpdate(int, int);
extern "C" void func_08914F28(S1* p0){ if (p0->f0 == 0) { return; } if (p0->f1 == 0) { return; } sceUtilityMsgDialogUpdate(0x2, p0->f0); return; }

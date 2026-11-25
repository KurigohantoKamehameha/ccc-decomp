/* 0x08911384 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True if a sound channel with this id is playing. */
extern "C" int func_089115C0(int);
extern "C" int func_08911384(int id){ if (func_089115C0(id) == -1) return 0; return 1; }

/* 0x08919B28 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" float func_08919A0C(void *); extern "C" float func_08919A74(float, float);
extern "C" float func_08919B28(void *a, void *b){ float x = func_08919A0C(a); return func_08919A74(x, func_08919A0C(b)); }

/* 0x08919B6C — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" float func_08919A54(void *); extern "C" float func_08919A74(float, float);
extern "C" float func_08919B6C(void *a, void *b){ float x = func_08919A54(a); return func_08919A74(x, func_08919A54(b)); }


/* 0x089A2F98 — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A2F98(const Fn *f, O *o){ if (*f) (o->**f)(); }


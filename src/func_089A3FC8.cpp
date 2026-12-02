/* 0x089A3FC8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A3FC8(const Fn *f, O *o){ if (*f) (o->**f)(); }


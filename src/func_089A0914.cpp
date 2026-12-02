/* 0x089A0914 — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A0914(const Fn *f, O *o){ if (*f) (o->**f)(); }


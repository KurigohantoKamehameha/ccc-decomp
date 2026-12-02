/* 0x089A2CE8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A2CE8(const Fn *f, O *o){ if (*f) (o->**f)(); }


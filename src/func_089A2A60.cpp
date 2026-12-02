/* 0x089A2A60 — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A2A60(const Fn *f, O *o){ if (*f) (o->**f)(); }


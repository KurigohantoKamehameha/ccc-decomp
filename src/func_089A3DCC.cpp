/* 0x089A3DCC — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A3DCC(const Fn *f, O *o){ if (*f) (o->**f)(); }


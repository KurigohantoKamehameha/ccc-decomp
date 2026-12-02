/* 0x089A1B9C — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A1B9C(const Fn *f, O *o){ if (*f) (o->**f)(); }


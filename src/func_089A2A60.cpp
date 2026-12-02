struct O;
typedef void (O::*Fn)();
extern "C" void func_089A2A60(const Fn *f, O *o){ if (*f) (o->**f)(); }

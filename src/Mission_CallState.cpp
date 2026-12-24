struct O;
typedef void (O::*Fn)();

extern "C" void Mission_CallState(const Fn *f, O *o)
{
    if (*f)
        (o->**f)();
}

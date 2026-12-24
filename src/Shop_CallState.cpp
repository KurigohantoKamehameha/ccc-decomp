struct O;
typedef void (O::*Fn)();

extern "C" void Shop_CallState(const Fn *f, O *o)
{
    if (*f)
        (o->**f)();
}

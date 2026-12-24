struct DeadEnd;
struct O;
typedef void (O::*Fn)();

extern "C" void DeadEnd_CallState(const void *f, DeadEnd *deadEnd)
{
    if (*((const Fn *)f))
        (((O *)deadEnd)->**((const Fn *)f))();
}

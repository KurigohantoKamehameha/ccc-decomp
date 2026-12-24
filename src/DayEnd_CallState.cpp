struct DayEnd;
struct O;
typedef void (O::*Fn)();

extern "C" void DayEnd_CallState(const void *f, DayEnd *dayEnd)
{
    if (*((const Fn *)f))
        (((O *)dayEnd)->**((const Fn *)f))();
}

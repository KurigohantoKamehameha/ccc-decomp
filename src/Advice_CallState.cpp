struct Advice;
struct O;
typedef void (O::*Fn)();

extern "C" void Advice_CallState(const Advice *advice, Advice *advice2)
{
    if (*((const Fn *)advice))
        (((O *)advice2)->**((const Fn *)advice))();
}

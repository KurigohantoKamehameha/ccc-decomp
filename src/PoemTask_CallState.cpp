struct PoemTask;
struct O;
typedef void (O::*Fn)();

extern "C" void PoemTask_CallState(const void *f, PoemTask *poemTask)
{
    if (*((const Fn *)f))
        (((O *)poemTask)->**((const Fn *)f))();
}

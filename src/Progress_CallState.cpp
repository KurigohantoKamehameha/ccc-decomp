struct Progress;
struct O;
typedef void (O::*Fn)();

extern "C" void Progress_CallState(const Progress *progress, Progress *progress2)
{
    if (*((const Fn *)progress))
        (((O *)progress2)->**((const Fn *)progress))();
}

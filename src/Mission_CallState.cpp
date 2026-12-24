struct Mission;
struct O;
typedef void (O::*Fn)();

extern "C" void Mission_CallState(const Mission *mission, Mission *mission2)
{
    if (*((const Fn *)mission))
        (((O *)mission2)->**((const Fn *)mission))();
}

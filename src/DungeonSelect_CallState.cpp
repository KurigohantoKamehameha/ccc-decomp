struct DungeonSelect;
struct O;
typedef void (O::*Fn)();

extern "C" void DungeonSelect_CallState(const void *f, DungeonSelect *dungeonSelect)
{
    if (*((const Fn *)f))
        (((O *)dungeonSelect)->**((const Fn *)f))();
}

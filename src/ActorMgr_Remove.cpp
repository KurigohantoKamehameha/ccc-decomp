extern "C" int ActorMgr_Unlink();
extern "C" int DList_Remove(int);
extern "C" int ActorMgr_Remove(int p0)
{
    ActorMgr_Unlink();
    int result = DList_Remove((p0 + 2332));
    return result;
}

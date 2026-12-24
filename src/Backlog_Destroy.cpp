extern "C" int Backlog_DestroyInstance();

extern "C" void Backlog_Destroy(void)
{
    Backlog_DestroyInstance();
}

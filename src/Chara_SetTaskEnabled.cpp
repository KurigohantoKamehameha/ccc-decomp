extern "C" void *g_CharaTask;
extern "C" void Task_SetEnabled(void *, unsigned char);

extern "C" void Chara_SetTaskEnabled(unsigned char a)
{
    if (g_CharaTask)
        Task_SetEnabled(g_CharaTask, a);
}

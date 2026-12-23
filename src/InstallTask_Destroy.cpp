struct T { char pad[0x34]; unsigned char b34; };
extern "C" T* g_InstallTask;
extern "C" void InstallTask_Destroy(void){ if (g_InstallTask) g_InstallTask->b34 = 1; g_InstallTask = 0; }

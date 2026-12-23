extern "C" int g_TriggerCurrent;
extern "C" int g_TriggerLeaveScript;
extern "C" int g_TriggerCurrentId;
extern "C" int g_TriggerLastId;
extern "C" int D_08A2B570;
extern "C" int D_08A2B574;
extern "C" void AreaTrigger_ClearCurrent(void){ g_TriggerCurrent = 0; g_TriggerLeaveScript = 0; g_TriggerCurrentId = -1; g_TriggerLastId = -1; D_08A2B570 = 0; D_08A2B574 = 0; }

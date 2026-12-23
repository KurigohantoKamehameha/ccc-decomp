extern "C" void *D_08A282E0;
extern "C" void Task_SetEnabled(void *, unsigned char);
extern "C" void Chara_SetTaskEnabled(unsigned char a){ if (D_08A282E0) Task_SetEnabled(D_08A282E0, a); }

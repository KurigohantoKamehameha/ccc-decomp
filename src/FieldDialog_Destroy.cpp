struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *g_FieldDialog;
extern "C" void FieldDialog_Destroy(void){ if (g_FieldDialog) { delete g_FieldDialog; g_FieldDialog = 0; } }

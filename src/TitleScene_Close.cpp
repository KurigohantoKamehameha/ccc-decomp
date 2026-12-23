extern "C" void* D_08A2B530;
extern "C" void Title_ReleasePack(void*);
extern "C" void TitleScene_Close(void){ if (D_08A2B530) Title_ReleasePack(D_08A2B530); }

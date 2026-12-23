struct T { char p0[0x34]; unsigned char f34; char p35[0x43]; void *f78; };
extern "C" T *D_08A2B620;
extern "C" int FieldScene_Unload(T *);
extern "C" int ScriptTask_Release(void *);
extern "C" void func_08816D48(void);
extern "C" void Backlog_Destroy(void);
extern "C" void Dialog_Destroy(void);
extern "C" void Event_CloseCurrent(void);
extern "C" void Field_ReleaseLevel(void);
extern "C" void Field_ReleaseResident(void);
extern "C" void BgField_Destroy(void);
extern "C" void Select_Close(void);
extern "C" void Choice_Close(void);
extern "C" void FieldAsset_Clear(void);
extern "C" void func_08871F7C(void);
extern "C" void func_0890DA30(void);
extern "C" void FieldScene_Destroy(void)
{
    if (D_08A2B620) {
        FieldScene_Unload(D_08A2B620);
        if (D_08A2B620->f78) ScriptTask_Release(D_08A2B620->f78);
        D_08A2B620->f34 = 1;
        D_08A2B620 = 0;
        func_08816D48();
        Backlog_Destroy();
        Dialog_Destroy();
        Event_CloseCurrent();
        Field_ReleaseLevel();
        Field_ReleaseResident();
        BgField_Destroy();
        Select_Close();
        Choice_Close();
        FieldAsset_Clear();
        func_08871F7C();
        func_0890DA30();
    }
}

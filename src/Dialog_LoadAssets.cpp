extern "C" int g_DialogMotionCount;
extern "C" char s_interface_dialog_0000_dat[];
extern "C" char s_interface_dialog_0000_mob[];
extern "C" char s_interface_cmn_dialog_bin[];
extern "C" char g_DialogText[];
extern "C" char g_DialogTextSize[];
extern "C" int LayoutRes_Load(void *, int, int);
extern "C" int LayoutRes_CenterScripts(int);
extern "C" int ResTable_Add(void *, int);
extern "C" int FileRef_Load(void *, void *, void *);

extern "C" int Dialog_LoadAssets(void)
{
    int r0 = LayoutRes_Load((&s_interface_dialog_0000_dat), 0x41E, g_DialogMotionCount);
    if (r0 == 0) {
        return 0;
    }
    int r1 = LayoutRes_CenterScripts(0x41E);
    if (r1 == 0) {
        return 0;
    }
    int r2 = ResTable_Add((&s_interface_dialog_0000_mob), 0x41E);
    if (r2 == 0) {
        return 0;
    }
    FileRef_Load((&s_interface_cmn_dialog_bin), (&g_DialogText), (&g_DialogTextSize));
    return 1;
}

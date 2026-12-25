#include "game/dialog_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/layout_funcs.h"
#include "game/dialog_globals.h"
#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/popup_dialog_funcs.h"

extern "C" {
extern int g_DialogMotionCount;
extern char s_interface_dialog_0000_dat[];
extern char s_interface_dialog_0000_mob[];
extern char s_interface_cmn_dialog_bin[];
extern "C++" {
struct Obj1 {
    int a;
};

struct Obj2 {
    int a;
};

inline Obj1 *Mgr()
{
    return (Obj1 *)g_SystemDialog;
}

inline Obj2 *Cur()
{
    return (Obj2 *)InstallNotice_Get();
}
}
extern int FieldDialog_Create();
extern int FieldDialog_Destroy();
extern int FieldDialog_Get();
extern int FieldDialog_Open(int, int, int, int);
extern int FieldDialog_OpenItem(int, int, int, int);
extern void FieldDialog_OpenMode3(void *, int);
extern void FieldDialog_OpenMode4(void *, int);
extern int FieldDialog_OpenMode5(int, int, int);
extern int FieldDialog_OpenMode6(int, int, int);
extern int FieldDialog_SetText(int, int, int);
int FieldDialog_IsYes(int);
}

int Dialog_LoadAssets(void)
{
    int r0 = (int)LayoutRes_Load((const char *)(&s_interface_dialog_0000_dat), 0x41E, (void *)g_DialogMotionCount);
    if (r0 == 0) {
        return 0;
    }
    int r1 = LayoutRes_CenterScripts(0x41E);
    if (r1 == 0) {
        return 0;
    }
    int r2 = (int)ResTable_Add((const char *)(&s_interface_dialog_0000_mob), 0x41E);
    if (r2 == 0) {
        return 0;
    }
    FileRef_Load((int)(&s_interface_cmn_dialog_bin), (FileRef *)(&g_DialogText), (int)(&g_DialogTextSize));
    return 1;
}

int Dialog_GetError(void)
{
    int p;
    if (Binder_Get()->usesNotice == 0) {
        p = (int)Mgr();
        if (!p)
            return 0;
        p = SystemDialog_IsBusy((SystemDialog *)p);
    } else {
        p = (int)Cur();
        if (!p)
            return 0;
        p = InstallNotice_IsOpen((InstallNotice *)p);
    }
    return p;
}

void Dialog_Create(void)
{
    FieldDialog_Create();
}

void Dialog_Destroy(void)
{
    FieldDialog_Destroy();
}

void Dialog_Open(int p0, int p1, int p2)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_Open(r0, p0, p1, p2);
    return;
}

void Dialog_OpenItem(int p0, int p1, int p2)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_OpenItem(r0, p0, p1, p2);
    return;
}

void Dialog_OpenMode3(int a)
{
    void *p = (void *)FieldDialog_Get();
    if (p)
        FieldDialog_OpenMode3(p, a);
}

void Dialog_OpenMode4(int a)
{
    void *p = (void *)FieldDialog_Get();
    if (p)
        FieldDialog_OpenMode4(p, a);
}

void Dialog_OpenMode5(int p0, int p1)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_OpenMode5(r0, p0, p1);
    return;
}

void Dialog_OpenMode6(int p0, int p1)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_OpenMode6(r0, p0, p1);
    return;
}

void Dialog_OpenMode1(int p0, int p1)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_Open(r0, p0, p1, 0x1);
    return;
}

void Dialog_OpenMode2(int p0, int p1, int p2)
{
    int r0 = FieldDialog_Get();
    if (r0 == 0) {
        return;
    }
    FieldDialog_Open(r0, p0, p2, 0x2);
    FieldDialog_SetText(r0, p1, 0x1);
    return;
}

int Dialog_GetYesNoResult(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = FieldDialog_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = FieldDialog_IsYes(temp_v0);
    }
    return var_v0;
}

int Dialog_StopScript(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = FieldDialog_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = PopupDialog_IsOpen((PopupDialog *)(temp_v0 + 0x50));
    }
    return var_v0;
}

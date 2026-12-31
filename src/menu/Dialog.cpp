#include "game/addr.h"
#include "game/field_dialog.h"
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
#include "game/field_dialog_funcs.h"

extern "C" {
extern int g_DialogMotionCount;
extern char s_interface_dialog_0000_dat[];
extern char s_interface_dialog_0000_mob[];
extern char s_interface_cmn_dialog_bin[];
extern "C++" {

struct Obj2 {
    int a;
};

inline SystemDialog *SystemDialogOf()
{
    return g_SystemDialog;
}

inline Obj2 *InstallNoticeOf()
{
    return (Obj2 *)InstallNotice_Get();
}
}
}

int Dialog_LoadAssets(void)
{
    if (!LayoutRes_Load((const char *)&s_interface_dialog_0000_dat, 0x41E, (int)g_DialogMotionCount))
        return 0;
    if (!LayoutRes_CenterScripts(0x41E))
        return 0;
    if (!ResTable_Add((const char *)&s_interface_dialog_0000_mob, 0x41E))
        return 0;
    FileRef_Load((Addr)(&s_interface_cmn_dialog_bin), (FileRef *)&g_DialogText, (Addr)(&g_DialogTextSize));
    return 1;
}

extern "C" {
void Dialog_Unload(void)
{
    FileRef_Free((FileRef *)&g_DialogText);
    *(int *)&g_DialogText = 0;
    *(int *)&g_DialogTextSize = 0;
    ResTable_Remove(0x41E);
    LayoutRes_Unload(0x41E);
}
}

Addr Dialog_GetError(void)
{
    Addr dialog;
    if (Binder_Get()->usesNotice == 0) {
        dialog = (Addr)SystemDialogOf();
        if (!dialog)
            return 0;
        dialog = SystemDialog_IsBusy((SystemDialog *)dialog);
    } else {
        dialog = (Addr)InstallNoticeOf();
        if (!dialog)
            return 0;
        dialog = InstallNotice_IsOpen((InstallNotice *)dialog);
    }
    return dialog;
}

void Dialog_Create(void)
{
    FieldDialog_Create();
}

void Dialog_Destroy(void)
{
    FieldDialog_Destroy();
}

void Dialog_Open(int text, int noPause, int mode)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (!dialog)
        return;
    FieldDialog_Open(dialog, text, noPause, mode);
}

void Dialog_OpenItem(Addr text, int noPause, int mode)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (!dialog)
        return;
    FieldDialog_OpenItem(dialog, text, noPause, mode);
}

void Dialog_OpenMode3(int text)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (dialog)
        FieldDialog_OpenMode3(dialog, text);
}

void Dialog_OpenMode4(int text)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (dialog)
        FieldDialog_OpenMode4(dialog, text);
}

void Dialog_OpenMode5(int text1, int text2)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (!dialog)
        return;
    FieldDialog_OpenMode5(dialog, text1, text2);
}

void Dialog_OpenMode6(int text1, int text2)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (!dialog)
        return;
    FieldDialog_OpenMode6(dialog, text1, text2);
}

void Dialog_OpenMode1(int text, int noPause)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (!dialog)
        return;
    FieldDialog_Open(dialog, text, noPause, 1);
}

void Dialog_OpenMode2(int text1, int text2, int noPause)
{
    FieldDialog *dialog = FieldDialog_Get();
    if (!dialog)
        return;
    FieldDialog_Open(dialog, text1, noPause, 2);
    FieldDialog_SetText(dialog, text2, 1);
}

int Dialog_GetYesNoResult(void)
{
    FieldDialog *dialog = FieldDialog_Get();
    return dialog ? FieldDialog_IsYes(dialog) : 0;
}

int Dialog_StopScript(void)
{
    FieldDialog *dialog = FieldDialog_Get();
    return dialog ? PopupDialog_IsOpen((PopupDialog *)&dialog->popup) : 0;
}

// The PC Settings: pages in the options of the game, made of the same rows, cursor, arrows, movements and sounds.
#ifndef PORT_PC_SETTINGS_H
#define PORT_PC_SETTINGS_H

struct OptionMenu;

#ifdef __cplusplus
extern "C" {
#endif

// The row of the options that opens them. The PSP's own, about copying data to the memory stick, has no use here.
#define PC_SETTINGS_ROW 6

// Called when the options open.
void PcSettings_Start(struct OptionMenu *menu);
void PcSettings_Open(struct OptionMenu *menu);
// These return whether a page is open, or about to be, and the options themselves have to wait.
bool PcSettings_Update(struct OptionMenu *menu);
bool PcSettings_IsOpen(void);
bool PcSettings_Draw(struct OptionMenu *menu);
// Writes the name of the row that opens them.
void PcSettings_DrawRow(struct OptionMenu *menu);
const char *PcSettings_GetRowHelp(void);
// Tells the mouse where the rows are.
void PcSettings_ReportRows(struct OptionMenu *menu);

#ifdef __cplusplus
}
#endif

#endif

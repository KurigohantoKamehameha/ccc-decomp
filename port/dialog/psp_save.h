// Saves in the form of the PSP, to go on playing in an emulator or to bring a game from there. They may be
// encrypted when they come in, and go out without encryption, which emulators read as well.
#ifndef PORT_PSP_SAVE_H
#define PORT_PSP_SAVE_H

#ifdef __cplusplus
extern "C" {
#endif

// Everything in the folder psp/import goes to a free place, so nothing is replaced. The result is told by a notice.
void PspSave_Import(void);
// Every save of the player is written to the folder psp/export.
void PspSave_Export(void);

#ifdef __cplusplus
}
#endif

#endif

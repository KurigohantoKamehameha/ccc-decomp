// Saves in the form of the PSP, to go on playing in an emulator or to bring a game from there. A PSP encrypts them; this program has no
// keys for that and reads and writes them as emulators do when their encryption is off.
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

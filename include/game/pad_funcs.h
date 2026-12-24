#ifndef GAME_PAD_FUNCS_H
#define GAME_PAD_FUNCS_H

struct Pad;
struct PadRepeat;

extern "C" {
void Pad_Clear(PadRepeat *padRepeat);
void Pad_Dtor(void *p, int flag);
PadRepeat *Pad_Init(PadRepeat *padRepeat);
void Pad_InitGlobal(void);
unsigned char Pad_IsFastRepeat(PadRepeat *padRepeat, int i);
unsigned char Pad_IsMenuRepeat(PadRepeat *padRepeat, int i);
unsigned char Pad_IsRepeat(PadRepeat *padRepeat, int i, int mod, unsigned int th);
void Pad_SetEnabled(PadRepeat *padRepeat, unsigned char a, unsigned char b);
void Pad_Update(Pad *pad);
}

#endif

struct Snd { char pad[0x19C61]; unsigned char b61; char p62[6]; int f68; int f6C; unsigned char b70; char p71[3]; int f74; int f78; int f7C; };
extern "C" void SeVoice_ReleaseAll(void);
extern "C" void Sound_StopStream(Snd* s){ SeVoice_ReleaseAll(); s->f68 = -1; s->f6C = -1; s->b70 = 0; s->f74 = 0; s->f78 = 0x7F; s->f7C = 0x40; }

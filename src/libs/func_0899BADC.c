struct Level { unsigned char volume[4]; int addPitch; };
struct Param {
    int group, bank, sustain;
    int isNoise;
    int data, size;
    unsigned char noise;
    int rate, pitch;
    int leftVolume;
    unsigned char leftPan;
    int rightVolume;
    unsigned char rightPan;
    int adsr1, adsr2;
    signed char fineTune;
    unsigned char rootKey;
    signed char rootFine;
    unsigned char f3F, f40;
    int exclusive;
    unsigned priority;
    unsigned char channel, note;
    struct Level level;
};
extern int D_08AF4A78;
extern unsigned sceSasGetPauseFlag(void);
extern int func_0899BD58(int, int, int, int, int, int, int, struct Level *, struct Param *);
extern unsigned _sceSsVoice_getVoiceByGroup(int, unsigned);
extern int _sceSsVoice_setSustain(unsigned, int, int);
extern int _sceSsVoice_noteOff(unsigned, int);
extern int _sceSsVoice_allocVoice(unsigned, unsigned);
extern int _sceSsVoice_noteOn(unsigned, int, struct Param *);

int func_0899BADC(int bank, int tone, int channel, int note, int pitch, int sustain, int group, struct Level *level)
{
  int i;
  int result;
  unsigned paused;
  unsigned voices;
  unsigned flags;
  struct Param param;
  result = func_0899BD58(bank, tone, channel, note, pitch, sustain, group, level, &param);
  if (result != 0)
    return result;
  paused = sceSasGetPauseFlag();
  flags = paused;
  if (param.exclusive != 0)
  {
    voices = _sceSsVoice_getVoiceByGroup(param.exclusive, param.priority);
    for (i = 0; i < D_08AF4A78; i++)
    {
      if (voices == 0)
        break;
      if (voices & 1)
      {
        _sceSsVoice_setSustain(i, flags & 1, 0);
        _sceSsVoice_noteOff(i, flags & 1);
      }
      voices >>= 1;
      flags >>= 1;
    }

  }
  i = _sceSsVoice_allocVoice(param.priority, paused);
  if (i < 0)
    return 0x80450010;
  result = _sceSsVoice_noteOn(i, (paused >> i) & 1, &param);
  if (result != 0)
    return result;
  return i;
}

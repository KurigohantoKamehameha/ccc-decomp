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
extern unsigned D_08AF4A78;
extern unsigned sceSasGetPauseFlag(void);
extern int func_0899BD58(int, int, int, int, int, int, int, struct Level *, struct Param *);
extern unsigned _sceSsVoice_getVoiceByGroup(int, unsigned);
extern int _sceSsVoice_setSustain(unsigned, int, int);
extern int _sceSsVoice_noteOff(unsigned, int);
extern int _sceSsVoice_allocVoice(unsigned, unsigned);
extern int _sceSsVoice_noteOn(unsigned, int, struct Param *);

int func_0899BC04(int bank, int voice, int tone, int channel, int note, int pitch, int sustain, int group, struct Level *level)
{
  int i = 0; int result; unsigned flags; unsigned paused; unsigned voices; struct Param param;
  if (voice >= (unsigned)D_08AF4A78) return 0x80450011;
  result = func_0899BD58(bank, tone, channel, note, pitch, sustain, group, level, &param);
  if (result != 0) return result;
  paused = flags = sceSasGetPauseFlag();
  if (param.exclusive != 0) {
    
    voices = _sceSsVoice_getVoiceByGroup(param.exclusive, param.priority);
    for (i = 0; i < D_08AF4A78; i++) { if (voices == 0) break;
      if (voices & 1) { _sceSsVoice_setSustain(i, flags & 1, 0); _sceSsVoice_noteOff(i, flags & 1); }
      voices >>= 1; flags >>= 1;
    }
  }
  out:
  paused >>= voice; result = _sceSsVoice_noteOn(voice, paused & 1, &param); if (result < 0) return result; return voice;
}

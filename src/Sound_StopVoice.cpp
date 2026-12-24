struct Sound;
extern "C" {
typedef struct Ch {
    int state;
    float t;
    float rate;
    int pad;
} Ch;

typedef struct Bank {
    int pad[9];
    int id;
    int pad2[6];
} Bank;

typedef union Snd {
    Bank bank[8];

    struct {
        char pad[0x84];
        Ch ch[8];
    } c;
} Snd;

int Sound_IsStreamPlaying(void *, int);
void Sound_StopAt3(int);

void Sound_StopVoice(Sound *sound, int i, int n)
{
    Snd *s = (Snd *)sound;
    if (Sound_IsStreamPlaying(s, i)) {
        if (n == 0) {
            Sound_StopAt3(i);
            s->bank[i].id = -1;
        } else {
            s->c.ch[i].state = 1;
            s->c.ch[i].t = 0.0f;
            s->c.ch[i].rate = 1.0f / (float)n;
        }
    }
}
}

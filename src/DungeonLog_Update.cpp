typedef struct Mob { int flags; void *model; } Mob;
typedef struct Talk {
    char pad00[0x4C];
    Mob *mob;
    char pad50[0x1344];
    int timer;
    int f1398;
    int limit;
    int wait;
    int state;
    char pad13A8[8];
    int f13B0;
    int f13B4;
    int voice;
} Talk;
typedef struct Save { char pad00[0x44]; int f44; } Save;
extern "C" {
extern Save g_Save;
extern void *g_Sound;
int DungeonLog_Pop(Talk *);
void Sound_PlayVoice(void *, int, int, int, int, int);
void Mob_Play(Mob *, int, int, int);
void func_088E6D64(Mob *);
void func_088E48E4(void *, int, int, int);
int func_088160E0(int);
int Sound_IsChannelStarted(void *, int);
}
static inline void PlayVoice(int id, bool k)
{
    Sound_PlayVoice(g_Sound, id, 1, k, 0, 0x7F);
}
extern "C" void DungeonLog_Update(Talk *s)
{
    switch (s->state) {
    case 0:
        if (!DungeonLog_Pop(s)) break;
        if (s->voice != -1 && g_Save.f44) PlayVoice(s->voice, 0);
        if (!g_Save.f44 && s->limit < 0) s->wait = 90;
        Mob_Play(s->mob, -1, 4, 0);
        s->state++;
    case 1:
        func_088E6D64(s->mob);
        func_088E48E4(s->mob->model, 0, 0, 0);
        if (s->mob->flags & 2) {
            s->timer = 0;
            s->state++;
        }
        break;
    case 2: {
        bool waiting = false;
        int playing = func_088160E0(1);
        if (s->limit == -3 || s->limit == -2 || s->limit == -1 || s->timer >= s->limit) {
            if (s->wait == -1) {
                if (s->limit == -1 && Sound_IsChannelStarted(g_Sound, 1)) break;
                if (s->limit == -2 && (playing || Sound_IsChannelStarted(g_Sound, 1))) break;
                if (s->limit == -3 && (playing || Sound_IsChannelStarted(g_Sound, 1))) break;
                if (s->limit == -2) {
                    s->timer = 0;
                    s->limit = 15;
                    break;
                }
            } else if (s->wait) {
                s->wait--;
                if (s->limit == -2 || s->limit == -3) break;
                waiting = true;
            }
            if (DungeonLog_Pop(s)) {
                s->timer = 0;
                if (s->voice != -1 && g_Save.f44) PlayVoice(s->voice, 0);
                if (!g_Save.f44 && s->limit < 0) s->wait = 90;
                break;
            }
            int held = 1;
            if (waiting == held) break;
            if (playing) break;
            Mob_Play(s->mob, -1, 5, 0);
            s->state++;
        } else {
            int done = 0;
            if (s->voice != -1) {
                switch (playing) {
                case 0:
                    if (Sound_IsChannelStarted(g_Sound, 1)) break;
                case 3:
                    done = 1;
                    break;
                }
            } else {
                done = 1;
            }
            if (done) s->timer++;
        }
        break;
    }
    case 3:
        func_088E6D64(s->mob);
        func_088E48E4(s->mob->model, 0, 0, 0);
        if (s->mob->flags & 2) {
            s->state = 0;
            s->f13B0 = 0;
            s->f13B4 = 0;
        }
        break;
    }
}

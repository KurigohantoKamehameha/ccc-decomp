struct Scene {
    virtual ~Scene();
    virtual int v10();
    virtual int v18();
    virtual void v20();
    virtual void v28();
    virtual int v30();
    virtual Scene *v38();
};
struct SceneMgr {
    Scene *f00;
    int f04;
    void (*f08)(void);
    void (*f0C)(void);
    Scene *f10;
    int f14;
};
extern "C" void GameFlow_Update(SceneMgr *s);
void GameFlow_Update(SceneMgr *s) {
    if (s->f10) {
        switch (s->f14) {
        case 2:
            s->f10->v20();
            break;
        case 0:
            if (s->f10->v10()) {
                s->f14++;
            }
            break;
        case 1:
            if (s->f10->v18()) {
                s->f14 = 2;
            }
            break;
        case 3:
            s->f10->v28();
            s->f14++;
            break;
        case 4:
            if (s->f10->v30()) {
                if (s->f10) {
                    delete s->f10;
                    s->f10 = 0;
                }
                s->f14 = 0;
            }
            break;
        }
    } else if (s->f00) {
        switch (s->f04) {
        case 2:
            s->f00->v20();
            break;
        case 0:
            if (s->f00->v10()) {
                s->f04++;
            }
            break;
        case 1:
            if (s->f00->v18()) {
                if (s->f0C) {
                    s->f0C();
                }
                s->f04 = 2;
            }
            break;
        case 3:
            if (s->f08) {
                s->f08();
            }
            s->f00->v28();
            s->f04++;
            break;
        case 4:
            if (s->f00->v30()) {
                Scene *next = s->f00->v38();
                if (next) {
                    s->f04 = 0;
                    if (s->f00) {
                        delete s->f00;
                        s->f00 = 0;
                    }
                    s->f00 = next;
                }
            }
            break;
        }
    }
}

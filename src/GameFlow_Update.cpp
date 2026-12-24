struct Scene {
    virtual ~Scene();
    virtual int Open();
    virtual int UpdateOpen();
    virtual void Update();
    virtual void Close();
    virtual int UpdateClose();
    virtual Scene *NewNextState();
};

struct SceneMgr {
    Scene *scene;
    int phase;
    void (*onClose)(void);
    void (*onOpened)(void);
    Scene *loadScene;
    int loadPhase;
};

extern "C" void GameFlow_Update(SceneMgr *s);

void GameFlow_Update(SceneMgr *s)
{
    if (s->loadScene) {
        switch (s->loadPhase) {
        case 2:
            s->loadScene->Update();
            break;
        case 0:
            if (s->loadScene->Open()) {
                s->loadPhase++;
            }
            break;
        case 1:
            if (s->loadScene->UpdateOpen()) {
                s->loadPhase = 2;
            }
            break;
        case 3:
            s->loadScene->Close();
            s->loadPhase++;
            break;
        case 4:
            if (s->loadScene->UpdateClose()) {
                if (s->loadScene) {
                    delete s->loadScene;
                    s->loadScene = 0;
                }
                s->loadPhase = 0;
            }
            break;
        }
    } else if (s->scene) {
        switch (s->phase) {
        case 2:
            s->scene->Update();
            break;
        case 0:
            if (s->scene->Open()) {
                s->phase++;
            }
            break;
        case 1:
            if (s->scene->UpdateOpen()) {
                if (s->onOpened) {
                    s->onOpened();
                }
                s->phase = 2;
            }
            break;
        case 3:
            if (s->onClose) {
                s->onClose();
            }
            s->scene->Close();
            s->phase++;
            break;
        case 4:
            if (s->scene->UpdateClose()) {
                Scene *next = s->scene->NewNextState();
                if (next) {
                    s->phase = 0;
                    if (s->scene) {
                        delete s->scene;
                        s->scene = 0;
                    }
                    s->scene = next;
                }
            }
            break;
        }
    }
}

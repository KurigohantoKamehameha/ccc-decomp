extern "C" {
struct V4 { float x, y, z; int w; V4() {} V4(float a, float b, float c) { x = a; y = b; z = c; } };
struct Obj { char pad[0x20]; char sub[0x68]; int fogEnabled; int fogColor; float fogNear; float fogFar; char pad2[0xC]; int lightOn; char pad3[8]; V4 lightDirection; V4 lightPosition; int shadowColor; char pad4[0xC]; int waveOn; float waveAmplitude; float waveSpeed; int pad5; int dungeonAnimStep; int waveColor; };
void CollisionGroup_Init(void *);
void BgField_ResetState(Obj *o)
{
    o->lightOn = 1;
    o->lightDirection = V4(0.0f, 0.93969297f, 0.34202f);
    o->lightPosition = V4(0.0f, 0.0f, 0.0f);
    o->shadowColor = 0x80FFFFFF;
    o->fogEnabled = 0;
    o->fogNear = 0.0f;
    o->fogFar = 1000.0f;
    o->fogColor = 0;
    o->waveOn = 0;
    o->waveAmplitude = 0.0f;
    o->dungeonAnimStep = 0;
    o->waveSpeed = 0.0f;
    o->waveColor = 0;
    CollisionGroup_Init(o->sub);
}

}

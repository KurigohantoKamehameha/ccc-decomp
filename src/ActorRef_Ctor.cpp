struct R {
    void *effect;
};

extern "C" void *ActorRef_Ctor(void *rArg)
{
    R *r = (R *)rArg;
    r->effect = 0;
    return r;
}

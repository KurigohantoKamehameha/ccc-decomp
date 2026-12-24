struct R {
    void *effect;
};

extern "C" R *ActorRef_Ctor(R *r)
{
    r->effect = 0;
    return r;
}

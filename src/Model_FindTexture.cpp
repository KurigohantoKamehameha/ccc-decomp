extern "C" int Model_FindTextureIndex(void *);
extern "C" int Model_GetTexture(void *, int);

extern "C" int Model_FindTexture(void *o, int arg1)
{
    return Model_GetTexture(o, Model_FindTextureIndex(o));
}

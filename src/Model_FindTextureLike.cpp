struct Model;
extern "C" int Model_FindTextureIndexLike(void *);
extern "C" int Model_GetTexture(void *, int);

extern "C" int Model_FindTextureLike(Model *model, const char *arg1)
{
    return Model_GetTexture(model, Model_FindTextureIndexLike(model));
}

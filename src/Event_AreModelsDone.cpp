#ifdef __cplusplus
extern "C" {
#endif
int EventModel_IsDone(int);
int EventRes_GetCount(int, int);
int *EventRes_GetModel(int, int);

int Event_AreModelsDone(void *arg0)
{
    int var_s1;
    int var_s2;
    int var_s3;

    var_s3 = 0;
    var_s2 = 0;
    var_s1 = 0;
    do {
        if (((*(int *)((char *)(EventRes_GetModel((*(int *)((char *)arg0 + 0x1C0)), var_s1)) + 4)) != 0) &&
            (*EventRes_GetModel((*(int *)((char *)arg0 + 0x1C0)), var_s1) >= 0) &&
            (EventModel_IsDone((*(int *)((char *)(EventRes_GetModel((*(int *)((char *)arg0 + 0x1C0)), var_s1)) + 4))) !=
                0)) {
            var_s2 += 1;
        }
        var_s1 += 1;
    } while (var_s1 < 0xA);
    if (var_s2 == EventRes_GetCount((*(int *)((char *)arg0 + 0x1C0)), 0xA)) {
        var_s3 = 1;
    }
    return var_s3;
}

#ifdef __cplusplus
}
#endif

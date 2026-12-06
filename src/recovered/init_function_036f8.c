/* SF3 retail BIN/INIT.OVL +0x36F8..+0x3D18: InitFunction_036F8 (1,568 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* InitFunction_036F8 (offset placeholder; SF2 twin InitFunction_037B0). Renamed labels: D_8011F560->D_801222B0, D_80158B08->D_8015EB64, D_80158B10->D_8015EB6C, D_80158B18->D_8015EB74, D_80158B20->D_8015EB7C, InitGlobal_80168AE4->InitGlobal_8016EE04. */
/* InitFunction_036F8: Level model lookup: registers the infrared model when one is named, then for every game-object model entry tries the primary and secondary model names in the permanent hog with three extensions in turn, falling back to a 0xBADBAD00-marked placeholder and a default extension; finally posts a 'create' message for every game object, first those of type 0x6C and then the rest. */
void InitFunction_036F8(void)
{
    struct ModelInfo { int32_t unk0; char *name; void *model; char *name2; void *model2; };
    extern char *InitGlobal_8016EE04;
    extern SfAddress sf_level_permanent_hog_word;
    extern int32_t D_801222B0;
    extern struct ModelInfo *gameObjectsModelInfo;
    extern int32_t gLevelGameObjCount;
    extern char D_8015EB64[];
    extern char D_8015EB6C[];
    extern char D_8015EB74[];
    extern char D_8015EB7C[];
    extern int32_t EGSHogGetBlockByName();
    extern char *strcat(char *a, const char *b);
    SfAddress model;
    int16_t i;
    struct Marker { uint32_t magic; } *mem;
    struct Marker *mem2;
    struct ModelInfo *p;

    if (InitGlobal_8016EE04 && !EGSHogGetBlockByName(sf_level_permanent_hog_word, InitGlobal_8016EE04, &model))
        EGSDisplayRegisterInfraredModel(model);
    for (i = 0; i < D_801222B0; i++) {
        if (gameObjectsModelInfo[i].name[0]) {
            gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
            strcat(gameObjectsModelInfo[i].name, D_8015EB64);
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                strcat(gameObjectsModelInfo[i].name, D_8015EB6C);
                if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                    gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                    strcat(gameObjectsModelInfo[i].name, D_8015EB74);
                    if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                        mem = (struct Marker *)EGSMemMalloc(0x28);
                        mem->magic = 0xBADBAD00;
                        gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                        if (strcmp(gameObjectsModelInfo[i].name, D_8015EB7C) == 0)
                            strcat(gameObjectsModelInfo[i].name, D_8015EB64);
                        else
                            strcat(gameObjectsModelInfo[i].name, D_8015EB6C);
                        gameObjectsModelInfo[i].model = mem;
                    }
                }
            }
        }
        if (gameObjectsModelInfo[i].name2[0]) {
            gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
            strcat(gameObjectsModelInfo[i].name2, D_8015EB64);
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                strcat(gameObjectsModelInfo[i].name2, D_8015EB6C);
                if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                    gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                    strcat(gameObjectsModelInfo[i].name2, D_8015EB74);
                    if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                        mem2 = (struct Marker *)EGSMemMalloc(0x28);
                        mem2->magic = 0xBADBAD00;
                        gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                        strcat(gameObjectsModelInfo[i].name2, D_8015EB6C);
                        gameObjectsModelInfo[i].model2 = mem2;
                    }
                }
            }
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++)
        if (gameObjectsInfo[i * 76 + 0x2A] == 0x6C)
            SysPostMessage(2, 5, 0xFFFE, i, 0, 0, 0, 0);
    for (i = 0; i < gLevelGameObjCount; i++)
        if (gameObjectsInfo[i * 76 + 0x2A] != 0x6C)
            SysPostMessage(2, 5, 0xFFFE, i, 0, 0, 0, 0);
}

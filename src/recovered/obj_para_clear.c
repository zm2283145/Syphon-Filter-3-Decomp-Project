#include <stdint.h>

extern uint32_t sf3ObjParaMainWord801223CC;
extern uint32_t sf3ObjParaMainWord80122394;

void SF3ObjParaClearMainWords(void)
{
    sf3ObjParaMainWord801223CC = 0;
    sf3ObjParaMainWord80122394 = 0;
}

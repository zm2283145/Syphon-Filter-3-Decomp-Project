/* CASProcess: names from the SF2 prototype SYPHON.MAP (0x80042928); CASNode layout is a guess. */
#include <stdint.h>
#include <stddef.h>

typedef struct CASNode {
    uint8_t *gobj;
    struct CASNode *prev;
    struct CASNode *next;
} CASNode;

extern CASNode *mCASGobjList;
extern uint8_t gPlayerInfo[]; /* player info records, 1428 bytes each; first word is the player gobj */
extern uint8_t mCASRtBuf[];
extern void EGSListRemove(CASNode **list, CASNode *node);
extern void iCASProcessAnimDep(uint8_t *gobj, int32_t req);
extern void iCASCopyRequestList(int32_t req);
extern void iProcessActionReqList(uint8_t *gobj, uint8_t *buf);

void CASProcess(void)
{
    CASNode *node = mCASGobjList;
    uint8_t *gobj;
    int32_t req;

    while (node != NULL) {
        CASNode *next;
        gobj = node->gobj;
        req = *(int32_t *)(*(uint8_t **)(gobj + 16) + 16);
        next = node->next;
        EGSListRemove(&mCASGobjList, node);
        node = next;
        if (gobj == *(uint8_t **)gPlayerInfo || gobj == *(uint8_t **)(gPlayerInfo + 1428) ||
            (**(int32_t **)(gobj + 28) & 0x80)) {
            iCASProcessAnimDep(gobj, req);
            iCASCopyRequestList(req);
            iProcessActionReqList(gobj, mCASRtBuf);
        }
    }
}



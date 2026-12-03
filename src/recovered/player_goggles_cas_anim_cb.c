/* PlayerGogglesCASAnimCB: name from the SF2 prototype SYPHON.MAP; the IR-mode global name is a GUESS. */
extern int gInfraredMode;
extern void IRModeCB();
extern void EGSDisplayQueueInterrupt(void (*fn)(), int a, int b);

void PlayerGogglesCASAnimCB(int id, int event)
{
    if (event == 127) {
        if (gInfraredMode != 3)
            EGSDisplayQueueInterrupt(IRModeCB, 1, 1);
    } else {
        if (gInfraredMode == 3)
            EGSDisplayQueueInterrupt(IRModeCB, 1, 0);
    }
}


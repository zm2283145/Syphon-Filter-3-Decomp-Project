/* MovementInfoInit: name by position from the SF2 prototype SYPHON.MAP (SF3 just clears the 400-byte record). */
extern void *memset(void *, int, unsigned int);

void MovementInfoInit(void *info)
{
    memset(info, 0, 400);
}


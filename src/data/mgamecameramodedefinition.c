/* mGameCameraModeDefinition: MAIN data 0x80110884, 16 bytes. Name from the SF2 prototype SYPHON.MAP
 * (0x801072A8); same layout as the prototype with SF3 addresses in the 4 pointer slots.
 * Pointer targets are named after matched symbols where known, otherwise by address.
 * Element type is the storage width only; the original declaration is not reconstructed. */

extern char func_800336F8[];
extern char func_80035548[];
extern char func_8003622C[];
extern char mGameCameraCoordDefinition[];

unsigned int mGameCameraModeDefinition[4] = {
    (unsigned int)func_800336F8, (unsigned int)func_80035548, (unsigned int)func_8003622C, (unsigned int)mGameCameraCoordDefinition,
};

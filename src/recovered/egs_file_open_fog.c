#include <stdint.h>

/* EGSFileOpenFog: SF2 prototype SYPHON.MAP name (positional between FileCloseFog and FindFreeFile).
 * Opens the level fog file, copies its 576-byte header into a static buffer and records the CD
 * position of its data. Returns 1 on success (recovered.h declares it void; callers ignore the
 * result, so this file carries its own declarations). Buffer/global names are guesses. */
typedef uint32_t SfAddress;
extern void FileCloseFog(void);
extern int32_t EGSFileOpen(const char *name, SfAddress *file);
extern int32_t EGSFileRead(void *file, void *buffer, uint32_t size, uint32_t *read);
extern void EGSMiscMemcpy(void *destination, const void *source, uint32_t words);
extern int32_t CdPosToInt(const uint8_t *position);
extern SfAddress sf3_fog_file_pointer;
extern uint8_t *sf3_fog_header;
extern uint8_t sf3_fog_header_buffer[]; /* guess: 0x80129220 */

int EGSFileOpenFog(const char *name)
{
    uint8_t buffer[2048];
    uint32_t read;

    FileCloseFog();
    if (EGSFileOpen(name, &sf3_fog_file_pointer) == 0) {
        EGSFileRead((void *)sf3_fog_file_pointer, buffer, 2048, &read);
        EGSMiscMemcpy(sf3_fog_header_buffer, buffer, 144);
        sf3_fog_header = sf3_fog_header_buffer;
        *(int32_t *)(sf3_fog_header + 8) = CdPosToInt((const uint8_t *)sf3_fog_file_pointer);
        return 1;
    }
    return 0;
}

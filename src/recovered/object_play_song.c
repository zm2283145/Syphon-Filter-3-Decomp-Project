/* ObjectPlaySong: name from the SF2 prototype SYPHON.MAP. Looks up the bank/song for the object with ObjectGetSong
 * (which fills 'bank' and 'song' through pointers); bank 0 / song 0 plays the periodic song instead, song -1 plays
 * nothing, and song 36 of bank 0 is played without its source object. Returns the voice from SysPlaySong (or the
 * song id). Parameter names are guesses. */
#include <stdint.h>

extern void ObjectGetSong(int32_t a, int32_t b, int32_t c, int32_t *bank, int32_t *song);
extern int32_t SysPlaySong(int32_t bank, int32_t song, int32_t source, int32_t flags);
extern void SysSoundPlayPeriodicSong(int32_t a, int32_t b, int32_t source, int32_t flags);

int16_t ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t bank, int32_t song, int32_t source, int32_t flags)
{
    int32_t src;

    ObjectGetSong(a, b, c, &bank, &song);
    if (bank != 0 || song != 0) {
        if (song == -1) {
            return -1;
        }
        src = source;
        if (bank == 0 && song == 36) {
            src = 0;
        }
        return SysPlaySong(bank, song, src, flags);
    }
    SysSoundPlayPeriodicSong(0, 0, source, flags);
    return song;
}
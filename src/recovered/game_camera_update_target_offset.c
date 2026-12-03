#include <stdint.h>
#include <stddef.h>

/* Retail copies the default target offset into an unused local array and
 * returns; the array view and the global name are authored guesses. */
typedef struct SfCameraOffset16 {
    int word[4];
} SfCameraOffset16;

extern SfCameraOffset16 sf3_game_camera_default_target_offset;

void iGameCameraUpdateTargetOffset(void)
{
    SfCameraOffset16 offsets[7];
    offsets[1] = sf3_game_camera_default_target_offset;
}
#include "sf3/recovered.h"

/* SF2's mapped callees name these roles; SF3 call addresses come from INIT. */
extern void sf3_face_list_init_bounding_box_pool_role(SfAddress object);
extern void sf3_face_list_init_fake_face_pool_role(SfAddress object);

void FaceListGobjInit(SfAddress object)
{
    sf3_face_list_init_bounding_box_pool_role(object);
    sf3_face_list_init_fake_face_pool_role(object);
}

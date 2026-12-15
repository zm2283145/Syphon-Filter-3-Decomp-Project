/* SF3 unit: beam_obj_init_overlay | BEAMObjInit */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round93.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void BEAMObjInit(uint8_t *object)
{
    extern void Sf3InitLookupObjectRole(int16_t id, int32_t option);
    extern SfAddress Sf3InitObjectTableRole;
    SfAddress outer;
    SfAddress inner;
    int16_t id;
    object[0x26] = 0;
    Sf3InitLookupObjectRole(*(int16_t *)(object + 2), 0);
    outer = *(SfAddress *)(object + 8);
    inner = *(SfAddress *)(uintptr_t)(outer + 0x10);
    *(uint32_t *)(uintptr_t)(inner + 0x28) |= 0x100000;
    object[0] &= 0xBD;
    id = *(int16_t *)(object + 2);
    *(int16_t *)(uintptr_t)(Sf3InitObjectTableRole + id * 76 + 0x48) = -1;
    *(SfAddress *)(object + 4) = 0;
}

/* SF3 unit: collision_list_overlay | CollisionDetectorAddToList */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round45.c
 * (2026 Timur Gagiev); see the project LICENSE. */
int32_t CollisionDetectorAddToList(uint8_t *node, int32_t index, uint8_t **head)
{
    uint8_t *previous = 0;
    int32_t count = 0;
    uint8_t *current = *head;
    while (current != 0) {
        if (count >= index && index >= 0) {
            break;
        }
        previous = current;
        current = *(uint8_t **)(current + 0x16C);
        count++;
    }
    if (previous != 0) {
        *(uint8_t **)(previous + 0x16C) = node;
    } else {
        *head = node;
    }
    *(uint8_t **)(node + 0x16C) = current;
    return 1;
}

/* SF3 unit: door_obj_init | DOORObjInit */
#include "sf3/recovered.h"

/* Callee roles follow the mapped SF2 prototype; SF3 targets are per build. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_path_setup_ex_role(uint8_t *object, uint32_t mode);
extern void sf3_path_set_position_to_point_role(uint8_t *object, uint32_t zero);
extern uint8_t sf3_is_wide_door_role(uint8_t *object);

void DOORObjInit(uint8_t *object, uint32_t mode)
{
    uint32_t style;

    object[0x26] = 8;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    (*(uint8_t **)(object + 8))[9] = 0x40;
    sf3_path_setup_ex_role(object, 1);
    if (*(uint32_t *)(object + 0xc)) {
        sf3_path_set_position_to_point_role(object, 0);
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7f;
    }
    object[0] &= 0x96;
    object[1] &= 0xf8;
    object[0] &= 0xef;
    if ((unsigned)(mode - 17) > 1) {
        object[0x24] |= 0x80;
        object[0] &= 0xfd;
    } else {
        object[0] |= 2;
    }
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    if (!sf3_is_wide_door_role(object))
        style = 6;
    else
        style = 15;
    object[1] = style | (object[1] & 0x80);
    *(uint32_t *)(object + 4) = 0xffffffff;
    if ((*(uint32_t *)object & 0x8002) == 0x8000)
        object[0] &= 0x7f;
}

/* SF3 unit: effects2_obj_init | EFFECTS2ObjInit */
#include "sf3/recovered.h"

/* SF2 maps these roles as LevelCreateGOBJ and LevelGetPathInfo. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_level_get_path_info_role(int16_t type, SfAddress *first,
                                          SfAddress *second);

void EFFECTS2ObjInit(uint8_t *object, uint32_t mode)
{
    uint8_t flags;
    SfAddress first;
    SfAddress second;

    object[0x26] = 0x10;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    flags = object[0];
    object[0] = flags & 0xbf;
    if (mode == 0x52) {
        (*(uint8_t **)(object + 8))[8] |= 8;
    } else if (mode == 0x53) {
        object[0] = flags & 0xbd;
        sf3_level_get_path_info_role(*(int16_t *)(object + 2), &first, &second);
        if (second)
            *(SfAddress *)(second + 4) = second + 8;
    }
}

/* SF3 unit: egs_anim_create_master | EGSAnimCreateMasterAnim */
#include "sf3/recovered.h"

/* SF2's mapped callees name these roles; SF3 destinations are pinned per build. */
extern SfAddress sf3_find_master_anim_role(SfAddress object, uint32_t zero,
                                            uint32_t flags);
extern void sf3_egs_anim_init_box_role(SfAddress master, SfAddress object);

SfAddress EGSAnimCreateMasterAnim(SfAddress object, uint32_t flags)
{
    SfAddress master;

    if (object == 0)
        return 0;
    master = sf3_find_master_anim_role(object, 0, flags);
    if (!(flags & 0x01000000))
        sf3_egs_anim_init_box_role(master, object);
    *(SfAddress *)(master + 0x20) = object;
    return master;
}

/* SF3 unit: egs_anim_hmd_link | EGSAnimHMDLink */
#include "sf3/recovered.h"

/* SF2 maps the callee as EGSAnimCreateHMDCache; SF3's role is inferred. */
extern void sf3_egs_anim_create_hmd_cache_role(uint8_t *model,
                                               uint8_t *object,
                                               uint32_t mode);

void EGSAnimHMDLink(uint8_t *object, uint8_t *model, SfAddress value,
                    uint32_t mode)
{
    *(uint8_t **)(*(uint8_t **)(object + 0x10) + 0x20) = model;
    *(uint32_t *)(*(uint8_t **)(object + 0x10) + 0x28) |= 0x400000;
    *(uint32_t *)(object + 0x18) = 0;
    *(uint32_t *)(object + 0x24) = 0;
    if (!(*(uint32_t *)(*(uint8_t **)(object + 0x10) + 0x28) & 0x800000)
        && (mode == 0 || *(uint32_t *)(model + 0x10) == 0))
        sf3_egs_anim_create_hmd_cache_role(model, object, mode);
    *(SfAddress *)(*(uint8_t **)(object + 0x10) + 0x2c) = value;
    *(uint32_t *)(object + 0x20) = 0;
}

/* SF3 unit: egs_anim_simple_create | EGSAnimSimpleCreate */
#include "sf3/recovered.h"

/* SF2's map identifies malloc, master lookup, and animation box init roles. */
extern SfAddress sf3_egs_mem_malloc_role(uint32_t size);
extern SfAddress sf3_find_master_anim_role(SfAddress object, SfAddress state,
                                            uint32_t flags);
extern void sf3_egs_anim_init_box_role(SfAddress master, SfAddress object);

uint32_t EGSAnimSimpleCreate(SfAddress object, SfAddress value, uint32_t flags,
                              SfAddress *output)
{
    SfAddress master;

    if (object == 0)
        return 1;
    *output = sf3_egs_mem_malloc_role(28);
    master = sf3_find_master_anim_role(object, *output, flags);
    *(SfAddress *)(*output + 0x10) = master;
    if (!(flags & 0x01000000))
        sf3_egs_anim_init_box_role(master, object);
    *(SfAddress *)(master + 0x20) = object;
    *(uint8_t *)(*output + 8) = 0;
    *(uint8_t *)(*output + 9) = 0x40;
    *(uint8_t *)(*output + 10) = 0;
    *(uint8_t *)(*output + 11) = 0;
    *(SfAddress *)(*output + 0xc) = value;
    *(SfAddress *)(*output + 0) = 0;
    *(SfAddress *)(*output + 4) = 0;
    *(uint16_t *)(*output + 0x14) = 0;
    *(SfAddress *)(*output + 0x18) = 0;
    return 0;
}

/* SF3 unit: egs_lens_flare_init_system_overlay | EGSLensFlareInitSystem */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round33.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void EGSLensFlareInitSystem(void *context)
{
    extern SfAddress Sf3LensFlareSourcesRole;
    extern SfAddress Sf3LensFlareResultsRole;
    extern SfAddress Sf3LensFlareCreateRole(SfAddress source, void *context);
    int32_t i = 0;
    SfAddress *dest = &Sf3LensFlareResultsRole;
    SfAddress *source = &Sf3LensFlareSourcesRole;
    while (i < 4) {
        *dest = Sf3LensFlareCreateRole(*source, context);
        source++;
        dest++;
        i++;
    }
}

/* SF3 unit: face_list_gobj_init | FaceListGobjInit */
#include "sf3/recovered.h"

/* SF2's mapped callees name these roles; SF3 call addresses come from INIT. */
extern void sf3_face_list_init_bounding_box_pool_role(SfAddress object);
extern void sf3_face_list_init_fake_face_pool_role(SfAddress object);

void FaceListGobjInit(SfAddress object)
{
    sf3_face_list_init_bounding_box_pool_role(object);
    sf3_face_list_init_fake_face_pool_role(object);
}

/* SF3 unit: finish_helicopter_init | iFinishHelicopterInit */
#include "sf3/recovered.h"

/* SF2's mapped callee is iObjectHelicopterAttachRotor. */
extern void sf3_helicopter_attach_rotor_role(uint8_t *object, uint32_t part);

void iFinishHelicopterInit(uint8_t *object)
{
    object[0x25] = 255;
    sf3_helicopter_attach_rotor_role(object, 46);
    sf3_helicopter_attach_rotor_role(object, 25);
}

/* SF3 unit: gen_obj_init | GENObjInit */
#include "sf3/recovered.h"

/* Callee roles follow the SF2 map; SF3 addresses are pinned per build. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_init_bxv_role(uint8_t *box);
extern void sf3_object_make_minimum_box_role(uint8_t *object, uint32_t x,
                                              uint32_t y, uint32_t z);

void GENObjInit(uint8_t *object, uint32_t mode)
{
    object[0x26] = 0;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    object[0] = (object[0] & 0xbf) | 3;
    if (mode == 0x23) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
    } else if (mode == 0x42) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x20;
        object[0] &= 0xfe;
    } else if (mode == 0x43) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 8;
    } else if (mode == 0x0a) {
        *(uint32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
        (*(uint8_t **)(object + 8))[9] = 0x17;
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x28) |= 0x100000;
        goto common_flags;
    } else if (mode == 0x7a) {
        (*(uint8_t **)(object + 8))[8] |= 8;
    } else if (mode == 0x2a) {
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
        sf3_init_bxv_role(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
        *(uint16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3a) = 0x180;
    } else if (mode == 4) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
common_flags:
        object[0x24] |= 0x80;
        object[0] &= 0xfd;
    }
    sf3_object_make_minimum_box_role(object, 16, 16, 16);
}

/* SF3 unit: helicopter_attach_rotor | iObjectHelicopterAttachRotor */
#include "sf3/recovered.h"

/* Roles follow the SF2 map; SF3 callee addresses are pinned per build. */
extern uint8_t *sf3_object_match_to_ref_id_role(int16_t object_id,
                                                int16_t reference_id);
extern void sf3_create_gobj_frame_role(uint8_t *object, SfAddress matrix);

void iObjectHelicopterAttachRotor(uint8_t *object, int16_t reference_id)
{
    uint8_t *rotor = sf3_object_match_to_ref_id_role(
        *(int16_t *)(object + 2), reference_id);
    if (*(int16_t *)(rotor + 2) != *(int16_t *)(object + 2)) {
        sf3_create_gobj_frame_role(
            rotor, *(SfAddress *)(*(uint8_t **)(object + 8) + 0xc));
        rotor[0x25] = 255;
        *(uint16_t *)(*(uint8_t **)(rotor + 0x18) + 8) =
            *(uint16_t *)(*(uint8_t **)(rotor + 0x18) + 6);
        rotor[0x24] |= 0x10;
    }
}

/* SF3 unit: i_path_setup_ex_overlay | iPathSetupEX */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round81.c
 * (2026 Timur Gagiev); see the project LICENSE. */
int32_t iPathSetupEX(uint8_t *object, uint8_t useGate, uint8_t initialize)
{
    extern void Sf3InitGetPathRole(int16_t id, SfAddress *path, SfAddress *data);
    extern void Sf3InitPathInitializeRole(uint8_t *object);
    SfAddress path;
    SfAddress data = 0;
    if (*(SfAddress *)(object + 0xC)) {
        return 1;
    }
    Sf3InitGetPathRole(*(int16_t *)(object + 2), &path, &data);
    if (!data || !path) {
        return 1;
    }
    if (useGate && *(int32_t *)(uintptr_t)data < 2) {
        return 1;
    }
    *(SfAddress *)(uintptr_t)(data + 4) = data + 8;
    if (initialize) {
        SfAddress state;
        SfAddress savedPath;
        Sf3InitPathInitializeRole(object);
        state = *(SfAddress *)(object + 0xC);
        savedPath = path;
        *(SfAddress *)(uintptr_t)(state + 0x124) = 0;
        *(SfAddress *)(uintptr_t)(state + 0x128) = 0;
        *(SfAddress *)(uintptr_t)(state + 0x140) = savedPath;
    }
    return 1;
}

/* SF3 unit: init_flag_setup_overlay | InitFunction_0B68C */
#include "sf3/init_names.h"
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round20.c
 * (2026 Timur Gagiev); see the project LICENSE. The neutral name records
 * this function's SF3 retail INIT.OVL offset. */
void InitPlayerAttachment(uint8_t *attachment, uint32_t actor, uint32_t frame)
{
    typedef struct {
        uint8_t unknown00[0x14];
        SfAddress actor, frame;
        uint32_t word1C, word20, word24;
        uint8_t unknown28[4];
        uint16_t half2C, half2E;
        uint32_t flags;
    } PlayerAttachment;
    PlayerAttachment *link = (PlayerAttachment *)attachment;
    uint32_t flags = link->flags;
    link->actor = actor;
    link->frame = frame;
    link->word1C = 0;
    link->word20 = 0;
    link->word24 = 0;
    link->half2C = 0;
    link->half2E = 0;
    flags |= 1;
    flags &= ~2U;
    flags &= ~4U;
    flags &= ~8U;
    flags &= ~16U;
    flags &= ~32U;
    link->flags = flags;
    ((uint8_t *)&link->flags)[1] = 0;
}

/* SF3 unit: init_selected_value_overlay | InitFunction_0AFCC */
#include "sf3/init_names.h"
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round19.c
 * (2026 Timur Gagiev); see the project LICENSE. The callee is assigned
 * a role name pending a confirmed SF3 symbol. */
int32_t InitSetPlayerCollisionList(void *object, int32_t list)
{
    extern uint8_t Sf3InitSelectObjectRole(void *object, SfAddress *out);
    SfAddress selected;
    uint8_t status = Sf3InitSelectObjectRole(object, &selected);
    if (selected == 0 || status == 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(selected + 0x134) = list;
    return 1;
}

/* SF3 unit: interface_init_overlay | InterfaceInit */
#include "sf3/recovered.h"

/* Name and complete boundary from the SF2 December 1999 INIT map;
 * reconstructed and compiled against SF3 retail native code. */
void InterfaceInit(void)
{
    extern void Sf3InterfaceClearRole(void *buffer, int32_t value, int32_t size);
    extern uint8_t Sf3InterfaceBuffer;
    extern int32_t Sf3InterfaceGlobal0;
    extern int32_t Sf3InterfaceGlobal1;
    Sf3InterfaceClearRole(&Sf3InterfaceBuffer, 0, 0x374);
    Sf3InterfaceGlobal0 = -1;
    Sf3InterfaceGlobal1 = -1;
}

/* SF3 unit: load_hog_file_overlay | LoadHogFile */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round11.c
 * (2026 Timur Gagiev); see the project LICENSE. */
int32_t LoadHogFile(const char *directory, const char *stem,
                    SfAddress *hog, uint32_t parameter)
{
    extern const char Sf3LoadHogFormatRole[];
    char path[32];
    sprintf(path, Sf3LoadHogFormatRole, directory, stem);
    return EGSHogOpen(path, parameter, hog) == 0;
}

/* SF3 unit: npc_dispatch_init_overlay | NPCDispatchInit */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round95.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void NPCDispatchInit(uint8_t *npc)
{
    extern void Sf3InitLookupObjectRole(int16_t id, void *destination);
    extern SfAddress Sf3InitAllocateRole(int32_t size);
    extern void Sf3InitNpcDataRole(int16_t id, void *out);
    extern void Sf3InitNpcOptionsRole(SfAddress data, int32_t option, void *out);
    extern void Sf3InitNpcFinishRole(uint8_t *npc);
    extern uint8_t Sf3InitNpcGlobalRole;
    uint8_t local[0x1C];
    if (!*(SfAddress *)(npc + 0x1C)) {
        Sf3InitLookupObjectRole(*(int16_t *)(npc + 2), &Sf3InitNpcGlobalRole);
        *(SfAddress *)(npc + 0x1C) = Sf3InitAllocateRole(0x1C);
        Sf3InitNpcDataRole(*(int16_t *)(npc + 2), local);
        Sf3InitNpcOptionsRole(*(SfAddress *)(uintptr_t)(*(SfAddress *)(npc + 8) + 0xC), 0, local);
        npc[0x24] |= 0x40;
        Sf3InitNpcFinishRole(npc);
        npc[0x25] = 0;
    }
    *(int32_t *)(npc + 4) = -1;
}

/* SF3 unit: obj_has_path_overlay | iObjHasPath */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round52.c
 * (2026 Timur Gagiev); see the project LICENSE. */
int32_t iObjHasPath(const int16_t *object)
{
    extern void Sf3InitGetPathRole(int32_t id, uint32_t *first,
                                   uint32_t *second);
    uint32_t first;
    uint32_t second = 0;
    Sf3InitGetPathRole(object[1], &first, &second);
    return second && first;
}

/* SF3 unit: object_bounds_overlay | ObjectMakeMaximumBox ObjectMakeMinimumBox */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round63.c and
 * overlay_init_round65.c (2026 Timur Gagiev); see the project LICENSE. */

void ObjectMakeMinimumBox(int32_t *object, int32_t minX, int32_t minY, int32_t minZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (diff < minX) {
        diff = (minX - diff) >> 1;
        object[0] -= diff;
        object[4] += diff;
    }
    if (object[5] - object[1] < minY) {
        half = (minY - (object[5] - object[1])) >> 1;
        object[1] -= half;
        object[5] += half;
    }
    if (object[6] - object[2] < minZ) {
        half = (minZ - (object[6] - object[2])) >> 1;
        object[2] -= half;
        object[6] += half;
    }
}


void ObjectMakeMaximumBox(int32_t *object, int32_t maxX, int32_t maxY, int32_t maxZ)
{
    SfAddress geometry = *(SfAddress *)(object + 2);
    int32_t diff;
    int32_t half;
    if (!geometry) {
        return;
    }
    object = (int32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(geometry + 0x10);
    diff = object[4] - object[0];
    if (maxX < diff) {
        diff = (diff - maxX) >> 1;
        object[0] += diff;
        object[4] -= diff;
    }
    if (maxY < object[5] - object[1]) {
        half = ((object[5] - object[1]) - maxY) >> 1;
        object[1] += half;
        object[5] -= half;
    }
    if (maxZ < object[6] - object[2]) {
        half = ((object[6] - object[2]) - maxZ) >> 1;
        object[2] += half;
        object[6] -= half;
    }
}

/* SF3 unit: path_obj_init | PATHObjInit */
#include "sf3/recovered.h"

/* SF2 maps these roles as LevelCreateGOBJ and PathSetupEX. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_path_setup_ex_role(uint8_t *object, uint32_t mode);

void PATHObjInit(uint8_t *object)
{
    object[0x26] = 0;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    *(uint8_t *)(*(uint8_t **)(object + 8) + 9) = 0x40;
    object[0] &= 0xd7;
    sf3_path_setup_ex_role(object, 1);
    if (*(uint32_t *)(object + 0xc))
        object[1] |= 0x80;
    else
        object[1] &= 0x7f;
}

/* SF3 unit: path_setup_ex | PathSetupEX PathSetupEX_NoMoveInfo */
#include "sf3/recovered.h"

/* SF2's mapped callee is iPathSetupEX; this role is inferred for SF3. */
extern uint8_t sf3_i_path_setup_ex_role(SfAddress path, uint8_t value,
                                        uint32_t move_info);

uint8_t PathSetupEX(SfAddress path, uint8_t value)
{
    return sf3_i_path_setup_ex_role(path, value, 1);
}

uint8_t PathSetupEX_NoMoveInfo(SfAddress path, uint8_t value)
{
    return sf3_i_path_setup_ex_role(path, value, 0);
}

/* SF3 unit: rotating_flashlight_setup | iLightRotatingFlashlightSetup */
#include "sf3/recovered.h"

/* SF2's mapped callees identify the two graphics roles. */
extern void sf3_flashlight_init_role(SfAddress object);
extern void sf3_flashlight_params_role(uint8_t *object, uint32_t a,
                                       uint32_t b, uint32_t c);

void iLightRotatingFlashlightSetup(SfAddress unused, uint8_t *object,
                                   uint32_t value)
{
    sf3_flashlight_init_role((SfAddress)object);
    sf3_flashlight_params_role(object, 100, 14, 4);
    *(uint32_t *)(object + 0x1c) = value;
}

/* SF3 unit: shadow_create_load | ShadowCreateAndLoadTexture */
#include "sf3/recovered.h"

/* SF2's mapped callees name these roles; SF3 call addresses come from INIT. */
extern void sf3_shadow_create_texture_role(void);
extern void sf3_shadow_load_texture_role(void);

void ShadowCreateAndLoadTexture(void)
{
    sf3_shadow_create_texture_role();
    sf3_shadow_load_texture_role();
}

/* SF3 unit: sniper_gobj_init_overlay | SniperGobjInit */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init.c
 * (2026 Timur Gagiev); see the project LICENSE. SF3 uses later fields. */
void SniperGobjInit(uint8_t *object)
{
    *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x274) = 0x33B;
    *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x278) = 0x33B;
}

/* SF3 unit: sprite_create_foot_fx_overlay | SpriteCreateFootFx */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round91_candidate.c
 * (2026 Timur Gagiev); see the project LICENSE. This SF3 body is exact. */
void SpriteCreateFootFx(uint8_t *object)
{
    extern int32_t SpriteInitTextureRam(void *object, int32_t effect, void *buffer);
    extern SfAddress Sf3FootEffect0;
    extern SfAddress Sf3FootEffect1;
    extern uint8_t Sf3FootEffectBuffer[];
    SpriteInitTextureRam(object, Sf3FootEffect0, Sf3FootEffectBuffer);
    SpriteInitTextureRam(object, Sf3FootEffect1, Sf3FootEffectBuffer + 44);
}

/* SF3 unit: sprite_init_texture_ram | SpriteInitTextureRam */
#include "sf3/recovered.h"

/* SF2's mapped callees are EGSHogGetBlockByName and EGSTextureCreate. */
extern SfAddress sf3_egs_hog_get_block_by_name_role(SfAddress hog,
                                                     SfAddress name,
                                                     SfAddress texture);
extern SfAddress sf3_egs_texture_create_role(SfAddress texture);

uint8_t SpriteInitTextureRam(SfAddress hog, SfAddress name, SfAddress texture)
{
    uint8_t missing = sf3_egs_hog_get_block_by_name_role(hog, name, texture) == 0;
    if (missing == 1 && sf3_egs_texture_create_role(texture))
        missing = 0;
    return missing;
}

/* SF3 unit: sprite_setup_interface_overlay | SpriteSetupInterface */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round68.c
 * (2026 Timur Gagiev); see the project LICENSE. SF3 has 0x53 entries. */
int32_t SpriteSetupInterface(uint8_t *object)
{
    extern SfAddress Sf3SpriteInterfaceTableRole[];
    extern int32_t SpriteInitTextureRam(uint8_t *object, SfAddress image, void *out);
    extern int32_t Sf3SpriteSetupCheckRole(void *out);
    extern void SpriteCreateMap(void *out, int32_t index);
    extern void InterfaceHealthMeterTexture(void *out);
    uint8_t scratch[0x30];
    int32_t index;
    SfAddress *table;
    int32_t status = 0;
    index = 0;
    table = Sf3SpriteInterfaceTableRole;
    for (; index < 0x53; index++) {
        status = SpriteInitTextureRam(object, *table, scratch);
        if ((uint8_t)status) {
            if (Sf3SpriteSetupCheckRole(scratch)) {
                status = 0;
            }
            SpriteCreateMap(scratch, index);
            if (index == 0) {
                InterfaceHealthMeterTexture(scratch);
            }
        }
        ++table;
    }
    return (uint8_t)status;
}

/* SF3 unit: sys_camera_init_overlay | SYSCameraInit */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round92.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void SYSCameraInit(void)
{
    extern void Sf3CameraClearRole(void *destination, int32_t value, int32_t size);
    extern void Sf3CameraSmallClearRole(void *destination, int32_t value, int32_t size);
    extern uint8_t Sf3CameraBuffer0;
    extern uint8_t Sf3CameraBuffer1;
    extern uint8_t Sf3CameraBuffer2;
    extern int16_t Sf3CameraGlobal0;
    extern int32_t Sf3CameraGlobal1;
    extern int32_t Sf3CameraGlobal2;
    extern int32_t Sf3CameraGlobal3;
    Sf3CameraGlobal0 = 0;
    Sf3CameraGlobal1 = 0;
    Sf3CameraGlobal2 = 0;
    Sf3CameraClearRole(&Sf3CameraBuffer0, 0, 0x230);
    Sf3CameraClearRole(&Sf3CameraBuffer1, 0, 0x1950);
    Sf3CameraSmallClearRole(&Sf3CameraBuffer2, 0, 8);
    Sf3CameraGlobal3 = 0;
}

/* SF3 unit: target_init_overlay | TargetInit */
#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round42.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void TargetInit(void)
{
    extern uint8_t Sf3TargetArrayRole[];
    extern SfAddress Sf3TargetOwnerRole;
    extern uint32_t Sf3TargetMarkerRole;
    extern uint8_t Sf3TargetResultRole;
    int16_t sentinel = -1;
    int32_t offset = 0x38;
    uint16_t value;
    for (; offset >= 0; offset -= 8)
        *(int16_t *)(Sf3TargetArrayRole + offset) = sentinel;
    value = *(uint16_t *)(uintptr_t)(Sf3TargetOwnerRole + 0x4C);
    Sf3TargetMarkerRole = 0;
    *(uint16_t *)&Sf3TargetResultRole = value;
}

/* SF3 unit: init_level_load_world_bin | LevelLoadWorldBin iLevelLoadDatFileInit */
/* SF3 retail BIN/INIT.OVL +0x524..+0xB34: LevelLoadWorldBin (868 bytes) and iLevelLoadDatFileInit (684 bytes), linked as one 1,552-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* LevelLoadWorldBin (SF2 SYPHON.MAP order name): loads or locates the level world .BIN and relocates its model, object, generator and sector-activation tables. */
struct WorldBin {
    int32_t f00;
    int32_t numSectors;
    int32_t objCount;
    int32_t uniqueObjCount;
    int32_t generatorCount;
    int32_t f14;
    int32_t f18;
    int32_t modelInfo;
    int32_t objInfo;
    int32_t objActivation;
    int32_t generators;
    int32_t generatorActivation;
    int32_t data30;
};
struct LoadHeader { uint8_t pad00[12]; int32_t worldOffset; uint8_t pad10[32]; int32_t base; };
struct ModelReloc { int32_t f00; int32_t name; int32_t f08; int32_t word0c; int32_t f10; };
struct ObjInfo { uint8_t pad00[44]; int32_t path; uint8_t pad30[28]; };
struct Generator { int32_t f00; uint8_t count; uint8_t pad05[3]; int32_t *list; int32_t word0c; };
struct Activation { int32_t count; int32_t *ids; };

void LevelLoadWorldBin(uint8_t preloaded)
{
    extern struct LoadHeader *levelLoadHeader_801222E8;
    extern struct WorldBin *gWorldBin_801222F4;
    extern int16_t gSysInfo[];
    extern char *gLevelNames[];
    extern char D_8015EB1C[];
    extern int32_t gNumSectors;
    extern int32_t gLevelGameObjCount;
    extern int32_t gLevelUniqueGameObjCount_801222B0;
    extern int32_t gNPCGeneratorCount;
    extern int32_t D_80121F78;
    extern int32_t D_801222B8;
    extern int32_t *D_80121F80;
    extern struct ModelReloc *gModelInfo __asm__("gameObjectsModelInfo");
    extern struct ObjInfo *gObjInfo __asm__("gameObjectsInfo");
    extern struct Activation *objActivationList;
    extern struct Generator *generatorInfo;
    extern struct Activation *generatorActivationList_801222DC;
    extern int32_t SysLoadData();
    extern void NPCInitTerrainGenerator();
    char path[32];
    int32_t base;
    int32_t i;
    int32_t j;
    int32_t k;
    struct ModelReloc *mi;
    struct ObjInfo *info;
    struct Generator *gen;
    struct Activation *obj;
    struct Activation *genAct;
    char *name;

    if (preloaded) {
        gWorldBin_801222F4 = (struct WorldBin *)(levelLoadHeader_801222E8->base + levelLoadHeader_801222E8->worldOffset);
        base = (int32_t)gWorldBin_801222F4;
    } else {
        name = gLevelNames[gSysInfo[0]];
        sprintf(path, D_8015EB1C, name, name);
        SysLoadData(path, &gWorldBin_801222F4, 0);
        base = (int32_t)gWorldBin_801222F4;
    }
    gNumSectors = gWorldBin_801222F4->numSectors;
    gLevelGameObjCount = gWorldBin_801222F4->objCount;
    gLevelUniqueGameObjCount_801222B0 = gWorldBin_801222F4->uniqueObjCount;
    gNPCGeneratorCount = gWorldBin_801222F4->generatorCount;
    D_80121F78 = gWorldBin_801222F4->f14;
    D_801222B8 = gWorldBin_801222F4->f18;
    gModelInfo = (struct ModelReloc *)(base + gWorldBin_801222F4->modelInfo);
    gObjInfo = (struct ObjInfo *)(base + gWorldBin_801222F4->objInfo);
    objActivationList = (struct Activation *)(base + gWorldBin_801222F4->objActivation);
    if (gNPCGeneratorCount > 0)
        generatorInfo = (struct Generator *)(base + gWorldBin_801222F4->generators);
    else
        generatorInfo = 0;
    D_80121F80 = &gWorldBin_801222F4->data30;
    generatorActivationList_801222DC = (struct Activation *)(base + gWorldBin_801222F4->generatorActivation);
    for (i = 0; i < gLevelUniqueGameObjCount_801222B0; i++) {
        mi = &gModelInfo[i];
        mi->name = base + mi->name;
        mi->word0c = base + mi->word0c;
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        info = &gObjInfo[i];
        if (info->path != 0)
            info->path = base + info->path;
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        gen = &generatorInfo[i];
        NPCInitTerrainGenerator(i);
        gen->list = (int32_t *)(base + (int32_t)gen->list);
        gen->word0c = base + gen->word0c;
        for (j = 0; j < gen->count; j++)
            gen->list[j] = base + gen->list[j];
    }
    for (i = 0; i < gNumSectors; i++) {
        obj = &objActivationList[i];
        genAct = &generatorActivationList_801222DC[i];
        obj->ids = (int32_t *)(base + (int32_t)obj->ids);
        genAct->ids = (int32_t *)(base + (int32_t)genAct->ids);
        for (k = 0; k < obj->count; k++)
            obj->ids[k] = (int32_t)&gObjInfo[obj->ids[k]];
    }
}

/* iLevelLoadDatFileInit (SF2 SYPHON.MAP order name): resets the level objective, briefing and level sound state before a level .DAT is read. */
struct LevelObjectives {
    int32_t f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
    int32_t a28[11];
    int16_t b54[11];
    int16_t c6a[11];
    uint8_t d80[11];
    uint8_t e8b[11];
    uint8_t f96[11];
    uint8_t pad_a1[47];
    int16_t subA[6];
    int16_t subB[6];
    uint8_t subC[6];
    uint8_t pad_ee[26];
    int32_t g88[2];
    int32_t h90[2];
    int32_t i98[2];
    int16_t ja0[2][11];
    uint8_t ke4[2];
    uint8_t le6[2];
};
struct LevelEntry92 { int32_t f00; uint8_t pad[88]; };
struct LevelBriefing { uint8_t pad[12]; int32_t f0c; uint8_t pad2[8]; };
struct AmbientSounds { int32_t f00; int16_t a[8]; int16_t b[8]; uint8_t c[8]; uint8_t d[8]; };

void iLevelLoadDatFileInit(void)
{
    extern int32_t D_801222D0;
    extern int32_t mNextTickAllowMsgIncompleteObjectives;
    extern int32_t sf_level_objective_tick_801222BC;
    extern struct LevelEntry92 D_8012B1E4[8];
    extern struct LevelBriefing mLevelBriefings_8012B4C0[2];
    extern struct LevelBriefing *gBriefings;
    extern struct LevelObjectives mLevelObjectives;
    extern struct LevelObjectives *gObjectives;
    extern uint8_t D_8012E32C[30];
    extern int32_t mLevelInitSounds;
    extern int32_t gLevelSOLMSounds;
    extern int32_t gLevelEOLMSounds;
    extern struct AmbientSounds gLevelAmbientObjectSounds;
    extern int32_t InitGlobal_8016EE04;
    extern uint8_t *D_801223D8;
    extern int32_t gStallLoadedWord __asm__("gStallLoaded");
    extern void PickupInitData();
    extern void ObjectInitData();
    extern void NPCInitData();
    int32_t i;
    int32_t j;

    gExeTick = 0;
    D_801222D0 = 0;
    mNextTickAllowMsgIncompleteObjectives = 0;
    sf_level_objective_tick_801222BC = 0;
    PickupInitData();
    ObjectInitData();
    NPCInitData();
    for (i = 0; i < 8; i++)
        D_8012B1E4[i].f00 = 0;
    gBriefings = mLevelBriefings_8012B4C0;
    for (i = 0; i < 2; i++)
        mLevelBriefings_8012B4C0[i].f0c = 0;
    gObjectives = &mLevelObjectives;
    for (i = 0; i < 11; i++) {
        mLevelObjectives.a28[i] = -1;
        mLevelObjectives.b54[i] = -1;
        mLevelObjectives.c6a[i] = -1;
        mLevelObjectives.d80[i] = 0;
        mLevelObjectives.e8b[i] = 0;
        mLevelObjectives.f96[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        mLevelObjectives.h90[i] = 0;
        mLevelObjectives.i98[i] = 0;
        for (j = 0; j < 11; j++)
            mLevelObjectives.ja0[i][j] = -1;
        mLevelObjectives.g88[i] = -1;
        mLevelObjectives.ke4[i] = 0;
        mLevelObjectives.le6[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        mLevelObjectives.subA[i] = -1;
        mLevelObjectives.subB[i] = -1;
        mLevelObjectives.subC[i] = 0;
    }
    mLevelObjectives.f00 = 0;
    mLevelObjectives.f24 = 0;
    mLevelObjectives.f18 = 0;
    mLevelObjectives.f04 = 0;
    mLevelObjectives.f08 = 0;
    mLevelObjectives.f0c = 0;
    mLevelObjectives.f10 = 0;
    mLevelObjectives.f14 = -1;
    mLevelObjectives.f1c = 0;
    mLevelObjectives.f20 = 0;
    for (i = 0; i < 30; i++)
        D_8012E32C[i] = 19;
    mLevelInitSounds = 0;
    gLevelSOLMSounds = 0;
    gLevelEOLMSounds = 0;
    gLevelAmbientObjectSounds.f00 = 0;
    for (i = 0; i < 8; i++) {
        gLevelAmbientObjectSounds.a[i] = -1;
        gLevelAmbientObjectSounds.b[i] = -1;
        gLevelAmbientObjectSounds.c[i] = 0;
        gLevelAmbientObjectSounds.d[i] = 0;
    }
    InitGlobal_8016EE04 = 0;
    gStallLoadedWord = 0;
    *D_801223D8 = 0;
}

/* SF3 unit: init_i_load_common_dat_file_init | iLoadCommonDatFileInit */
/* SF3 retail BIN/INIT.OVL +0xB34: iLoadCommonDatFileInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round112.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * SF3 table sizes differ (39 entries, 36/43 clears). */
#include "sf2/recovered.h"

void iLoadCommonDatFileInit(void)
{
    extern uint32_t InitArray_8013C450;
    extern uint32_t InitArray_8013C3B4;
    extern uint32_t InitArray_8013C078;
    extern int8_t InitBytes_8012E358[];
    uint32_t *words;
    int32_t j;
    int32_t i;
    uint32_t *row;
    int32_t zero = 0;
    i = 38;
    words = &InitArray_8013C450;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 35;
    words = &InitArray_8013C3B4;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 0;
    do {
        row = &InitArray_8013C078 + i * 4;
        j = 3;
        words = row + 3;
        do { *words = zero; j--; words--; } while (j >= 0);
        i++;
    } while (i < 42);
    for (i = 0; i < 39; i++) {
        InitBytes_8012E358[i] = -1;
        InitBytes_8012E358[i + 39] = -1;
    }
}

/* SF3 unit: level_dat_overlay | iLevelDatGetLong iLevelDatGetShort */
#include "sf3/recovered.h"

void iLevelDatGetShort(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 2;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}

void iLevelDatGetLong(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 4;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}

/* SF3 unit: init_i_lev_file_textures | iLevFileBriefing iLevFileObjectives iLevFileTextures */
/* SF3 retail BIN/INIT.OVL +0xC54..+0x1224: iLevFileTextures (664 bytes), iLevFileBriefing (372) and iLevFileObjectives (452), linked as one 1,488-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iLevFileTextures (SF2 SYPHON.MAP order name): level-file texture-animation section reader. */
typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
typedef struct {
    int16_t id;
    int16_t id2;
    int32_t count;
    struct { int16_t a, b; } pair[16];
    uint8_t flag[16];
    uint8_t b88;
    uint8_t b89;
    uint8_t pad[2];
} LevelTexture;

void iLevFileTextures(LevFile *f)
{
    extern LevelTexture D_8012B1E0[];
    extern void iLevelDatGetShort();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    int32_t i, j, n, cnt;
    int16_t v;
    uint8_t b;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &D_8012B1E0[i].id);
        iLevelDatGetShort(f, &D_8012B1E0[i].id2);
        iLevelDatGetByte(f, &D_8012B1E0[i].b88);
        iLevelDatGetByte(f, &D_8012B1E0[i].b89);
        iLevelDatGetShort(f, &v);
        cnt = v;
        D_8012B1E0[i].count = cnt;
        for (j = 0; j < cnt; j++) {
            iLevelDatGetShort(f, &D_8012B1E0[i].pair[j].a);
            iLevelDatGetShort(f, &D_8012B1E0[i].pair[j].b);
        }
        for (; j < 16; j++) {
            iLevelDatGetShort(f, &v);
            iLevelDatGetShort(f, &v);
            D_8012B1E0[i].pair[j].a = 0;
            D_8012B1E0[i].pair[j].b = 0;
        }
        for (j = 0; j < cnt; j++)
            iLevelDatGetByte(f, &D_8012B1E0[i].flag[j]);
        for (; j < 16; j++) {
            iLevelDatGetByte(f, &b);
            D_8012B1E0[i].flag[j] = 0;
        }
    }
}

/* iLevFileBriefing (SF2 SYPHON.MAP order name): level-file briefing section reader. */
typedef struct { char *text[3]; int32_t count; char *extra[2]; } LevelBriefing;

void iLevFileBriefing(LevFile *f)
{
    extern LevelBriefing mLevelBriefings[];
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int32_t i, j, n, m;
    uint8_t c;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        for (j = 0; j < 3; j++)
            iLevelDatGetString(f, &mLevelBriefings[i].text[j]);
        iLevelDatGetByte(f, &c);
        m = c;
        mLevelBriefings[i].count = m;
        for (j = 0; j < m; j++)
            iLevelDatGetString(f, &mLevelBriefings[i].extra[j]);
    }
}

/* iLevFileObjectives (SF2 SYPHON.MAP order name): level-file objective section reader. */
typedef struct {
    int32_t count;
    int32_t f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
    int32_t a28[11];
    int16_t b54[11];
    int16_t c6a[11];
    uint8_t d80[11];
    uint8_t e8b[11];
    uint8_t f96[11];
    char *str[11];
} LevelObjectives;

void iLevFileObjectives(LevFile *f)
{
    extern LevelObjectives mLevelObjectives;
    extern void LevelObjectiveAdd();
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int32_t i, n, idx;
    uint8_t c;
    uint8_t flag;

    mLevelObjectives.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &c);
        idx = c;
        iLevelDatGetByte(f, &flag);
        if (flag)
            LevelObjectiveAdd(idx, -1);
        iLevelDatGetByte(f, &mLevelObjectives.f96[idx]);
        iLevelDatGetByte(f, &c);
        mLevelObjectives.a28[idx] = c;
        iLevelDatGetByte(f, &mLevelObjectives.e8b[idx]);
        iLevelDatGetByte(f, &mLevelObjectives.d80[idx]);
        iLevelDatGetShort(f, &mLevelObjectives.b54[idx]);
        iLevelDatGetShort(f, &mLevelObjectives.c6a[idx]);
        iLevelDatGetString(f, &mLevelObjectives.str[idx]);
    }
}

/* SF3 unit: init_i_lev_file_subobjectives | iLevFileAmbientObjectSounds iLevFileLockStrings iLevFileNpcStrings iLevFileObjectStrings iLevFileParameters iLevFileSubobjectives iLevFileUseObjectSounds iLevFileUseStrings */
/* SF3 retail BIN/INIT.OVL +0x1224..+0x1CA4: iLevFileSubobjectives (584 bytes), iLevFileParameters (380), iLevFileUseStrings (324), iLevFileLockStrings (260), iLevFileObjectStrings (260), iLevFileNpcStrings (288), iLevFileUseObjectSounds (308) and iLevFileAmbientObjectSounds (284), linked as one 2,688-byte .text that is exactly the retail allocation. Level-file section readers named by SF2 SYPHON.MAP order. */
#include "sf2/recovered.h"

/* iLevFileSubobjectives (SF2 SYPHON.MAP order name): level-file subobjective section reader. */
typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
typedef struct {
    int32_t count;
    int32_t f04, f08, f0c, f10, f14, f18, f1c, f20;
    int32_t subCount;
    int32_t a28[11];
    int16_t b54[11];
    int16_t c6a[11];
    uint8_t d80[11];
    uint8_t e8b[11];
    uint8_t f96[11];
    char *str[11];
    int16_t subA[6];
    int16_t subB[6];
    uint8_t subC[6];
    uint8_t pad_ee[26];
    int32_t subObjective[2];
    int32_t h110[2];
    int32_t i118[2];
    int16_t j120[2][11];
    uint8_t k14c[2];
    uint8_t l14e[2];
    char *text0[2];
    char *text1[2];
    char *text2[2];
    char *text3[2];
    char *text4[2];
    char buffer[2][256];
} LevelObjectives;

void iLevFileSubobjectives(LevFile *f)
{
    extern LevelObjectives mLevelObjectives;
    extern char D_8012AFE0[][256];
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int32_t i, n, idx;
    uint8_t c;

    mLevelObjectives.subCount = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &c);
        idx = c;
        iLevelDatGetByte(f, &mLevelObjectives.k14c[i]);
        iLevelDatGetByte(f, &mLevelObjectives.l14e[i]);
        mLevelObjectives.subObjective[i] = idx;
        iLevelDatGetString(f, &mLevelObjectives.text0[i]);
        iLevelDatGetString(f, &mLevelObjectives.text1[i]);
        iLevelDatGetString(f, &mLevelObjectives.text2[i]);
        if (mLevelObjectives.text0[i][0] != '.' || mLevelObjectives.text0[i][1] != 0)
            mLevelObjectives.str[idx] = mLevelObjectives.buffer[i];
        iLevelDatGetString(f, &mLevelObjectives.text3[i]);
        iLevelDatGetString(f, &mLevelObjectives.text4[i]);
    }
}

/* iLevFileParameters (map-order name): per entry reads an objective index and flag, marks the objective in gObjectives, then reads two shorts, a byte and a string for that index. Register hint on n documented above (retail s4). */
void iLevFileParameters(uint8_t *file) {
    typedef struct { int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[8]; } LevelParamInfo;
    typedef struct { int32_t count; uint8_t pad[180]; LevelParamInfo info; } LevelParamSet;
    typedef struct { uint8_t pad[32]; uint32_t mask; } ObjectiveState;
    extern LevelParamSet gLevelParameters;
    extern ObjectiveState *gObjectives;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelParamSet *set = &gLevelParameters;
    LevelParamInfo *info;
    char **sp;
    int32_t i;
    register int32_t n __asm__("$20");
    int32_t idx;
    uint8_t *cursor;
    uint8_t e[2];

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        {
            uint8_t c0, c1;
            c0 = **(uint8_t * volatile *)(file + 4);
            cursor = (*(uint8_t * volatile *)(file + 4))++;
            idx = c0;
            e[0] = c0;
            c1 = cursor[1];
            (*(uint8_t **)(file + 4))++;
            e[1] = c1;
            if (c1 != 0 && gObjectives != 0)
                gObjectives->mask |= 1 << idx;
        }
        {
            int32_t off = idx << 1;
            int16_t *p1 = info->ids;
            int16_t *p2;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p1));
            p2 = info->ids2;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
        }
        { uint8_t *pa = info->a; *(uint8_t *)(idx + (int32_t)pa) = **(uint8_t **)(file + 4); }
        sp[idx] = ++*(char **)(file + 4);
        i++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileUseStrings (map-order name): per entry three shorts and two strings. */
void iLevFileUseStrings(uint8_t *file) {
    typedef struct { int16_t ids[25]; int16_t ids2[25]; int16_t ids3[25]; char *str1[25]; char *str2[25]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelUseStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelUseStrings;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str2; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        {
            int32_t off = i << 1;
            int16_t *p2 = info->ids2;
            int16_t *p3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
            p3 = info->ids3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p3));
        }
        idp++;
        { int32_t off4 = i << 2; char **ps = info->str1; *(char **)(off4 + (int32_t)ps) = *(char **)(file + 4); }
        i++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileLockStrings (map-order name): per entry two shorts and one string. */
void iLevFileLockStrings(uint8_t *file) {
    typedef struct { int16_t ids[4]; int16_t ids2[4]; char *str[4]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelLockStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelLockStrings;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        idp++;
        i++;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileObjectStrings (map-order name): per entry two shorts and one string. */
void iLevFileObjectStrings(uint8_t *file) {
    typedef struct { int16_t ids[20]; int16_t ids2[20]; char *str[20]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelObjectStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelObjectStrings;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        idp++;
        i++;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileNpcStrings (map-order name): per entry two shorts, a byte and a string. Register hint on n documented above (retail s4). */
void iLevFileNpcStrings(uint8_t *file) {
    typedef struct { int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[6]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelNpcStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelNpcStrings;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    register int32_t n __asm__("$20");
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        idp++;
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        i++;
        *sp = ++*(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileUseObjectSounds (map-order name): per entry three shorts (sound ids), a byte and a word-sized byte value. */
void iLevFileUseObjectSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; int16_t ids2[8]; int16_t ids3[8]; uint8_t a[8]; int32_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelUseObjectSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelUseObjectSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    int32_t *bp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;
    uint8_t keep[2];

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        {
            int32_t off = i << 1;
            int16_t *p2 = info->ids2;
            int16_t *p3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
            p3 = info->ids3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p3));
        }
        idp++;
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        i++;
        { uint8_t c;
        cursor = (*(uint8_t * volatile *)(file + 4))++;
        c = cursor[1];
        (*(uint8_t **)(file + 4))++;
        *bp = c; keep[0] = c; }
        bp++;
    if (i < n) goto next;
    }
}

/* iLevFileAmbientObjectSounds (map-order name): per entry two shorts and two bytes. Register hint on n documented above (retail s4). */
void iLevFileAmbientObjectSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelAmbientObjectSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelAmbientObjectSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i;
    register int32_t n __asm__("$20");
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        cursor = (*(uint8_t **)(file + 4))++;
        idp++;
        i++;
        *bp = cursor[1];
        (*(uint8_t **)(file + 4))++;
        bp++;
    if (i < n) goto next;
    }
}

/* SF3 unit: init_i_lev_file_foot_sounds | iLevFileFootSounds iLevFileInitSounds */
/* SF3 retail BIN/INIT.OVL +0x1CA4..+0x1E74: iLevFileFootSounds (204 bytes) and iLevFileInitSounds (260), linked as one 464-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iLevFileFootSounds (SF2 SYPHON.MAP order name; formerly InitFunction_01CA4): Reads a count of level-data entries, skipping 254 padding bytes, and stores each short value into a byte-indexed table. */
void iLevFileFootSounds(uint8_t *s)
{
    typedef struct { uint16_t a; uint8_t b; } Ent;
    extern void iLevelDatGetShortEnt(uint8_t *, Ent *) __asm__("iLevelDatGetShort");
    extern uint8_t D_8012E32C[];
    int32_t i;
    int32_t n = *(int16_t *)s;
    Ent e;

    for (i = 0; i < n; i++) {
        while (**(uint8_t **)(s + 4) == 254)
            (*(uint8_t **)(s + 4))++;
        iLevelDatGetShortEnt(s, &e);
        { uint8_t c = **(uint8_t * volatile *)(s + 4); (*(uint8_t **)(s + 4))++; e.b = c; }
        D_8012E32C[e.b] = e.a;
    }
}

/* iLevFileInitSounds: January SYPHON.MAP name. Reads the level file initial-sound list (count, ids and two byte fields per entry), skipping 0xFE padding. */
void iLevFileInitSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet mLevelInitSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &mLevelInitSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i, n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        cursor = (*(uint8_t **)(file + 4))++;
        idp++;
        i++;
        *bp = cursor[1];
        (*(uint8_t **)(file + 4))++;
        bp++;
    if (i < n) goto next;
    }
}

/* SF3 unit: init_i_lev_file_solm_sounds | iLevFileEOLMSounds iLevFileSOLMSounds */
/* SF3 retail BIN/INIT.OVL +0x1E74..+0x2054: iLevFileSOLMSounds (260 bytes) and iLevFileEOLMSounds (220), linked as one 480-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 INIT +0x1E74: ported from SF2 src/recovered/overlay_sweep_round9.c (iLevFileSOLMSounds) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */

/* iLevFileSOLMSounds: January SYPHON.MAP name. Same reader as iLevFileInitSounds for the start-of-level music sound list. */
void iLevFileSOLMSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelSOLMSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelSOLMSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i, n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        cursor = (*(uint8_t **)(file + 4))++;
        idp++;
        i++;
        *bp = cursor[1];
        (*(uint8_t **)(file + 4))++;
        bp++;
    if (i < n) goto next;
    }
}

/* iLevFileEOLMSounds (SF2 SYPHON.MAP order name): reads the end-of-level music sound list - a count, then per entry (skipping 0xFE padding bytes) a short sound id and one byte. */
void iLevFileEOLMSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelEOLMSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelEOLMSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *ap;
    int32_t i, n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; ap = info->a; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        idp++;
        i++;
        *ap = **(uint8_t **)(file + 4);
        (*(uint8_t **)(file + 4))++;
        ap++;
    if (i < n) goto next;
    }
}

/* SF3 unit: init_i_lev_file_irmodel | iLevFileIRModel */
/* SF3 retail BIN/INIT.OVL +0x2054: iLevFileIRModel. Ported from the SF2 recovered
 * src/recovered/overlay_init_round113.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iLevFileIRModel(uint8_t *file)
{
    extern SfAddress InitGlobal_8016EE04;
    extern int32_t InitCallee_800FB5B4(const char *text);
    if (*(int16_t *)file == 1) {
        uint8_t *cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        {
            SfAddress address = *(volatile SfAddress *)(file + 4);
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            InitGlobal_8016EE04 = address;
            length = InitCallee_800FB5B4(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
    }
}

/* SF3 unit: init_i_lev_file_movies | iLevFileMovies */
/* SF3 retail BIN/INIT.OVL +0x20E4. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_d.c (MIT). */
#include "sf2/recovered.h"

void iLevFileMovies(uint8_t *file)
{
    typedef struct { char buffer[120]; int16_t id; char *name; } SfLevelMovie;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *text);
    SfLevelMovie movie;
    int32_t count = *(int16_t *)file;
    int32_t i = 0;
    uint8_t *cursor;

    movie.name = movie.buffer;
    if (i < count) {
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, &movie.id);
        {
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            movie.name = *(char * volatile *)(file + 4);
            i++;
            length = strlen(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
        if (i < count)
            goto next;
    }
}

/* SF3 unit: init_i_lev_file_movie_data | iCmnFileItemStringTable iCmnFileStringTable iLevFileMovieData */
/* SF3 retail BIN/INIT.OVL +0x2198..+0x26B0: iLevFileMovieData (212 bytes), iCmnFileStringTable (688) and iCmnFileItemStringTable (404); the assembler pads the 1,304-byte .text to 1,312 (8 unowned alignment bytes, flagged on the last row). */
#include "sf2/recovered.h"

/* iLevFileMovieData (SF2 SYPHON.MAP order name): level-file movie data section reader. */
typedef struct { int16_t count; int16_t pad; uint8_t *cursor; uint8_t common; } LevFile;

void iLevFileMovieData(LevFile *f)
{
    extern struct { uint8_t a[39]; uint8_t b[39]; } D_8012E358;
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    int32_t i, n;
    uint8_t idx;
    uint8_t val;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &idx);
        iLevelDatGetByte(f, &val);
        D_8012E358.a[idx] = val;
        iLevelDatGetByte(f, &val);
        D_8012E358.b[idx] = val;
    }
}

/* iCmnFileStringTable (SF2 SYPHON.MAP order name): common/level string table reader. */
void iCmnFileStringTable(LevFile *f)
{
    extern char *D_8013C3B8[];
    extern char *D_8013C328[];
    extern int32_t D_801223C4;
    extern char *D_801223D8;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    int16_t id;
    char *tmp;
    char **p;
    int32_t i, n;

    if (f->common == 0) {
        n = 39;
        if (f->count < 40)
            n = f->count;
        i = 0;
        if (i < n) {
        next1:
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            D_8013C3B8[id] = f->cursor;
            i++;
            f->cursor += strlen(f->cursor) + 1;
            if (i < n)
                goto next1;
        }
        n = 75;
        if (f->count < 76)
            n = f->count;
        if (i < n) {
        next2:
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            D_8013C328[id] = f->cursor;
            i++;
            f->cursor += strlen(f->cursor) + 1;
            if (i < n)
                goto next2;
        }
        n = f->count;
        for (; i < n; i++) {
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            tmp = f->cursor;
            f->cursor += strlen(f->cursor) + 1;
        }
    } else {
        D_801223C4 = f->count;
        i = 0;
        if (i < D_801223C4) {
        next3:
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            p = &D_801223D8;
            if (i != 0)
                p = &tmp;
            *p = f->cursor;
            i++;
            f->cursor += strlen(f->cursor) + 1;
            if (i < D_801223C4)
                goto next3;
        }
    }
}

/* iCmnFileItemStringTable (SF2 SYPHON.MAP order name): item string table reader. */
void iCmnFileItemStringTable(LevFile *f)
{
    extern char *D_8013C078[][4];
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int16_t id;
    char *tmp;
    int32_t i, j, n;

    n = 42;
    if (f->count < 43)
        n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &id);
        for (j = 0; j < 4; j++) {
            iLevelDatGetString(f, &D_8013C078[id][j]);
        }
    }
    n = f->count;
    for (; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &id);
        for (j = 0; j < 4; j++) {
            iLevelDatGetString(f, &tmp);
        }
    }
}

/* SF3 unit: init_i_cmn_file_weapon_table | iCmnFileWeaponTable */
#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x26B0 (1932 bytes): iCmnFileWeaponTable. Name from the SF1 SYPHON.MAP init.text
 * order, which SF3 keeps (it follows iCmnFileItemStringTable). Reads the common weapon table from the common
 * data file. Fresh C from the SF3 disassembly. */
#include <stddef.h>

void iCmnFileWeaponTable(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct {
        char *name;
        int32_t x04;
        uint16_t count;
        uint16_t sprite;
        uint8_t b0c, b0d, b0e;
        unsigned int f0f_0 : 3;
        unsigned int f0f_3 : 3;
        unsigned int f10_0 : 3;
        unsigned int f10_3 : 3;
        unsigned int f10_6 : 1;
        unsigned int f10_7 : 1;
        unsigned int f10_8 : 6;
        uint8_t b12, b13;
        int16_t s14, s16;
        unsigned int f18_0 : 6;
        unsigned int f18_6 : 10;
        unsigned int f18_16 : 10;
        unsigned int f18_26 : 5;
        uint8_t b1c, b1d, b1e, b1f;
        int32_t x20;
    } WeaponInfo;
    extern WeaponInfo gWeaponInfo[];
    extern char *Sf3SpriteInterfaceTableRole[];
    extern void iLevelDatGetShort();
    extern void iLevelDatGetLong();
    extern void WeaponSetPreviousNextIDs(int id, int prev, int next);
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, j, n;
    uint16_t id;
    uint16_t sprite;
    uint8_t c;
    int32_t v;
    uint8_t d;
    uint8_t e;
    char *skip;
    uint16_t cnt;

    n = f->count > 40 ? 40 : f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &id);
        iLevelDatGetShort(f, &sprite);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0c);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0d);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0e);
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f0f_0 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_6 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_8 = c;
        iLevelDatGetByte(f, &gWeaponInfo[id].b12);
        iLevelDatGetByte(f, &gWeaponInfo[id].b13);
        iLevelDatGetShort(f, &gWeaponInfo[id].s14);
        gWeaponInfo[id].s14 *= 32;
        iLevelDatGetShort(f, &gWeaponInfo[id].s16);
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_0 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_6 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_16 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_26 = v;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_0 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_3 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f0f_3 = c;
        iLevelDatGetByte(f, &gWeaponInfo[id].b1c);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1d);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1e);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1f);
        iLevelDatGetByte(f, &c);
        iLevelDatGetByte(f, &d);
        iLevelDatGetByte(f, &e);
        gWeaponInfo[id].x20 = c | ((e << 16) + (d << 8));
        iLevelDatGetByte(f, &c);
        iLevelDatGetByte(f, &d);
        WeaponSetPreviousNextIDs(i, c, d);
        iLevelDatGetString(f, &gWeaponInfo[id].name);
        gWeaponInfo[id].x04 = 0;
        iLevelDatGetByte(f, &c);
        cnt = c;
        if (sprite != 0xFFFF) {
            for (j = 0; j < cnt; j++)
                iLevelDatGetString(f, &Sf3SpriteInterfaceTableRole[sprite + j]);
            gWeaponInfo[id].count = cnt;
            gWeaponInfo[id].sprite = sprite;
        } else {
            iLevelDatGetString(f, &skip);
        }
    }
}

/* SF3 unit: init_init_function_02edc | InitFunction_02EDC */
/* SF3 retail BIN/INIT.OVL +0x2E3C: InitFunction_02EDC. Ported from the SF2 recovered
 * src/recovered/overlay_init_round7.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_02EDC(void *object)
{
    extern uint8_t initData_80122404;
    extern uint8_t initData_801223FC;
    extern void InitCallee_8015F590(void *object, void *data);
    InitCallee_8015F590(object, &initData_80122404);
    InitCallee_8015F590(object, &initData_801223FC);
}

/* SF3 unit: init_i_level_load_string_dat_file | iLevelLoadStringDatFile */
/* SF3 retail BIN/INIT.OVL +0x2E7C..+0x2FAC: iLevelLoadStringDatFile (304 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iLevelLoadStringDatFile (SF2 twin): level string-file reader. Renamed labels: D_8012B114->D_8012E3A8, D_8016881C->D_8016EB04. */
/* iLevelLoadStringDatFile: Level string-file reader: points the string data and the read cursor at the word-aligned block after the level data header, then dispatches each section through the section-reader table at 0x8016EB04. */
void iLevelLoadStringDatFile(void)
{
    extern void iLevelDatGetShort();
    struct LevFile { int16_t f0; uint8_t *cursor; uint8_t f8; };
    extern int32_t D_8012E3A8[];
    extern uint8_t *gLevData;
    extern int32_t *gLevData2;
    extern void (*D_8016EB04[])(struct LevFile *);
    struct LevFile file;
    register struct LevFile *f __asm__("$17"); /* register hint: file pointer in s1 as in retail; emits no code */
    void (**tbl)(struct LevFile *);
    int16_t count;
    int16_t type;
    int32_t i;
    int32_t n;
    uint8_t *p;
    register uint32_t idx __asm__("$3"); /* register hint: word index in v1 as in retail; emits no code */
    uint8_t *q;

    q = gLevData + (*(int32_t *)(gLevData + 0x88) * 16 + 0x90);
    idx = ((uint32_t)q - (uint32_t)D_8012E3A8) / 4;
    gLevData2 = &D_8012E3A8[idx];
    file.f8 = 1;
    idx += 0x10;
    file.cursor = (uint8_t *)&D_8012E3A8[idx];
    iLevelDatGetShort(&file, &count);
    n = count;
    i = 0;
    if (i < n) {
        f = &file;
        tbl = D_8016EB04;
    next:
        if (*file.cursor == 0xFE) {
            do {
                p = f->cursor++;
            } while (p[1] == 0xFE);
        }
        iLevelDatGetShort(&file, &type);
        iLevelDatGetShort(&file, &file.f0);
        tbl[type](&file);
        i++;
    if (i < n) goto next;
    }
}

/* SF3 unit: init_function_02fac | InitFunction_02FAC */
#include <stdint.h>

/* SF3 INIT +0x2FAC: returns the constant 0x188 (a record size). It sits between
 * InitFunction_02EDC and InitFunction_030A8. Placeholder offset name; no SF1/SF2 name
 * is attested. */
int32_t InitFunction_02FAC(void)
{
    return 0x188;
}
/* SF3 unit: init_init_function_030a8 | InitFunction_030A8 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x2FB4: InitFunction_030A8. Ported from the SF2 recovered
 * src/recovered/overlay_init_round30.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitDisplayCollisionBounds(void)
{
    extern SfAddress initObject_80122430;
    extern int16_t initResult_8012242C;
    extern void InitCallee_80017C50(int16_t a, int16_t b);
    extern int32_t InitFunction_0304C(void);
    extern void InitCallee_80017C60(int16_t a);
    SfAddress object = initObject_80122430;
    int32_t result;
    InitCallee_80017C50(*(int16_t *)(uintptr_t)(object + 0x4E),
                          *(int16_t *)(uintptr_t)(object + 0x50));
    result = InitFunction_0304C();
    initResult_8012242C = result;
    InitCallee_80017C60((int16_t)result);
}

/* SF3 unit: init_i_level_load_dat_file | iLevelLoadDatFile iLoadCommonDatFile */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x3000..+0x31F8: iLevelLoadDatFile (252 bytes) and iLoadCommonDatFile (252 bytes); the assembler pads the 504-byte .text to 512 (8 unowned alignment bytes, flagged on the last row). */
#include "sf2/recovered.h"

/* iLevelLoadDatFile (SF2 twin): level .DAT loader; SF3 picks the TITLE or TITLE2 overlay origin by the alternate-title flag. Renamed labels: D_8010C874->D_8010F594, D_8012B114->D_8012E3A8, D_80158AD0->D_8015EB2C, D_80158AE0->D_8015EB3C, D_80168770->D_8016EA68, func_801591A0->iLevelLoadDatFileInit, func_8015B794->func_801617F4. */
/* iLevelLoadDatFile: Level data file loader: builds the level .DAT name, initialises the level data state, optionally loads the file, reads the level string file, then loads the level's title overlay and sets the radar world radius. */
void iLevelLoadDatFile(uint8_t load)
{
    extern void iLevelLoadDatFileInit();
    extern int32_t SysLoadData();
    extern void func_801617F4();
    extern void InitDisplayCollisionBounds();
    extern int16_t gSysInfo[];
    extern char *D_8010F594[];
    extern char *D_8016EA68[];
    extern char D_8015EB2C[];
    extern char D_8015EB3C[];
    extern uint8_t D_8012E3A8[];
    extern uint8_t *gLevData;
    extern uint8_t _SN_OVL_title_org[];
    extern uint8_t _SN_OVL_title2_org[];
    extern uint8_t titleFlagA_80121B78;
    char name[32];
    char ovl[16];

    sprintf(name, D_8015EB2C, D_8010F594[gSysInfo[0]], D_8010F594[gSysInfo[0]]);
    iLevelLoadDatFileInit();
    gLevData = D_8012E3A8;
    if (load)
        SysLoadData(name, &gLevData, 0x1000);
    func_801617F4();
    sprintf(ovl, D_8015EB3C, D_8016EA68[gSysInfo[0]]);
    SysLoadOverlay(ovl, titleFlagA_80121B78 ? _SN_OVL_title2_org : _SN_OVL_title_org, 1);
    InitDisplayCollisionBounds();
    InterfaceSetRadarWorldRadius(0x3C);
}

/* iLoadCommonDatFile (SF2 twin): common .DAT loader and section dispatch. Renamed labels: D_80158AE8->D_8015EB44, D_8016881C->D_8016EB04. */
/* iLoadCommonDatFile: Common data file loader: loads the common .DAT file and dispatches each section (skipping 0xFE padding) through the section-reader table at 0x8016EB04. */
void iLoadCommonDatFile(void)
{
    extern void iLoadCommonDatFileInit();
    extern int32_t SysLoadData();
    extern void iLevelDatGetShort();
    struct LevFile { int16_t f0; uint8_t *cursor; uint8_t f8; };
    extern char D_8015EB44[];
    extern void (*D_8016EB04[])(struct LevFile *);
    struct LevFile file;
    register struct LevFile *f __asm__("$17"); /* register hint: file pointer in s1 as in retail; emits no code */
    void (**tbl)(struct LevFile *);
    int16_t count;
    int16_t type;
    int32_t i;
    int32_t n;
    uint8_t *p;

    file.f8 = 0;
    iLoadCommonDatFileInit();
    SysLoadData(D_8015EB44, &file.cursor, 0);
    iLevelDatGetShort(&file, &count);
    n = count;
    i = 0;
    if (i < n) {
        f = &file;
        tbl = D_8016EB04;
    next:
        if (*file.cursor == 0xFE) {
            do {
                p = f->cursor++;
            } while (p[1] == 0xFE);
        }
        iLevelDatGetShort(&file, &type);
        iLevelDatGetShort(&file, &file.f0);
        tbl[type](&file);
        i++;
    if (i < n) goto next;
    }
}

/* SF3 unit: init_level_create_gobj | LevelCreateGOBJ */
/* SF3 retail BIN/INIT.OVL +0x31F8: LevelCreateGOBJ (1,280 bytes), the last routine of INIT. Name: the INIT symbol 0x80161B70 that
 * OBJ_SCEN / OBJ_FNPC call (bnr_module_scope init_references, SF2 LevelCreateGOBJ binding); no SF1/SF2 C for it (SF1's INIT twin
 * 0x8014C94C has no counting loops - shape guide only). Written for SF3 from the retail disassembly. Creates the animation of
 * game object 'id': HMD (shared block or counted instances), EMD or simple model; then position/matrix, display flags, aux model.
 * FORCED (owner rule, last resort): five constructs, each marked below; each removal was tested to break the match. */
#include <stdint.h>

typedef struct LcgObjectInfo {
    int32_t model;
    uint8_t attributes[0x20];
    int32_t f24;
    uint8_t unknown28[0x10];
    uint8_t state[0x14];
} LcgObjectInfo;

typedef struct LcgModelInfo {
    uint16_t unknown00;
    uint16_t flags;
    char *name;
    uint32_t data;
    uint32_t unknown0C;
    uint32_t aux;
} LcgModelInfo;

typedef struct LcgGenerator {
    uint8_t unknown00[5];
    uint8_t count;
    uint8_t unknown06[6];
    uint8_t *models;
} LcgGenerator;

typedef struct LcgSub {
    uint8_t unknown00[0x28];
    int32_t f28;
} LcgSub;

typedef struct LcgFrame {
    uint8_t unknown00[0x20];
    LcgSub *sub;
} LcgFrame;

typedef struct LcgAnimModel {
    uint8_t unknown00[0x24];
    uint32_t aux;
    uint32_t flags;
} LcgAnimModel;

typedef struct LcgAnim {
    uint8_t unknown00[8];
    uint8_t flags;
    uint8_t unknown09;
    uint8_t displayFlags;
    uint8_t extraFlags;
    LcgFrame *frame;
    LcgAnimModel *model;
    uint16_t id;
} LcgAnim;

typedef struct LcgGobj {
    uint8_t unknown00[2];
    int16_t id;
    uint8_t unknown04[4];
    LcgAnim *anim;
    uint8_t unknown0C[0xC];
    uint8_t *info;
} LcgGobj;

typedef struct LcgMatrix {
    int16_t m[9];
    int16_t pad;
    int32_t t[3];
} LcgMatrix;

extern LcgObjectInfo *gameObjectsInfo;
extern LcgGobj **gGobjArray;
extern LcgModelInfo *gameObjectsModelInfo;
extern LcgGenerator *generatorInfo;
extern int32_t gLevelGameObjCount, gNPCGeneratorCount;
extern uint32_t sf_level_permanent_hog_word;
extern char D_8015EB5C[];
extern int strlen(const char *);
extern char *strcat(char *, const char *);
extern void EGSHogGetBlockByName(uint32_t, const char *, uint32_t *);
extern void EGSAnimHMDCreate(uint32_t, uint32_t, int32_t, int32_t, LcgAnim **, int32_t);
extern void EGSAnimSimpleCreate(uint32_t, void *, uint32_t, LcgAnim **);
extern void FixupEMDGameObject(uint32_t, LcgAnim *);
extern void LevelGetGameObjectStartPosition(int32_t, int32_t *);
extern void EGSFrameSetPosition(LcgFrame *, int32_t, int32_t *);
extern void LevelGetGameObjectMatrix(int32_t, LcgMatrix *);
extern void EGSFrameSetRotationMatrix(LcgFrame *, int32_t, LcgMatrix *);
extern void EGSFrameUpdateHierarchy(LcgFrame *);

void LevelCreateGOBJ(int16_t id, uint32_t hmd)
{
    LcgMatrix matrix;
    int32_t position[4];
    uint32_t block;
    LcgAnim *anim;
    LcgModelInfo *model;
    LcgGobj *object;
    LcgGenerator *generator;
    LcgObjectInfo *info;
    LcgFrame *frame;
    uint32_t data, aux;
    int32_t kind, instances, i, j;
    /* FORCED: register hint - without it count/i take a3/a2 swapped in the first counting loop (12 words). */
    register int32_t count asm("$6");
    uint8_t found;
    uint16_t flags;
    char *name;
    int32_t ext;
    int32_t n;
    uint8_t *models;
    /* FORCED: test variable - node is set once to 0 (see below) and is the first loop's start index. local-alloc
     * update_equiv_regs then substitutes the constant at its single use and recog swaps the test to retail's
     * 'slt v0,zero,v1'; with a literal 0 cse keeps count canonical ('slt v0,a3,v1', 50 lines off). */
    int32_t node;

    object = gGobjArray[id];
    /* FORCED (part of the node construct): set here, after object, so sched1 picks it (deleted later as a constant
     * equivalence) for the name-load delay slot -> retail's gGobjArray load next to the gameObjectsInfo load and nop at +0x88. */
    node = 0;
    kind = gameObjectsInfo[id].model;
    /* FORCED: integer address arithmetic (as SF1's twin) - &gameObjectsModelInfo[kind] swaps an addu operand order (1 word). */
    model = (LcgModelInfo *)(kind * 20 + (uint32_t)gameObjectsModelInfo);
    name = model->name;
    if (name[0] == 0) {
        object->anim = 0;
        return;
    }
    data = model->data;
    aux = model->aux;
    if (data) {
        ext = model->name[strlen(name) - 3];
        if (ext == 'H') {
            if (hmd == 0) {
                /* FORCED: integer address arithmetic again (the &gameObjectsModelInfo[kind] form is 1 word off). */
                LcgModelInfo *m = (LcgModelInfo *)(kind * 20 + (uint32_t)gameObjectsModelInfo);

                m->name[strlen(m->name) - 4] = 0;
                strcat(gameObjectsModelInfo[kind].name, D_8015EB5C);
                EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[kind].name, &block);
                EGSAnimHMDCreate(data, block, 0, 0, &anim, 0);
                anim->flags |= 0x20;
            } else {
                count = 0;
                found = 0;
                for (i = node; i < gLevelGameObjCount; i++) {
                    if (gameObjectsInfo[i].model == kind)
                        count++;
                }
                for (i = 0; i < gNPCGeneratorCount; i++) {
                    generator = &generatorInfo[i];
                    n = generator->count;
                    models = generator->models;
                    for (j = 0; j < n; j++) {
                        if (models[j] == kind) {
                            found = 1;
                            count += 5;
                        }
                    }
                }
                if (count >= 2) {
                    if (count < 5)
                        instances = count;
                    else
                        instances = 5;
                } else
                    instances = 1;
                EGSAnimHMDCreate(data, hmd, 0, 1, &anim, instances);
                if (found)
                    anim->frame->sub->f28 = 0;
            }
        } else if (ext == 'E') {
            EGSAnimSimpleCreate(data, gameObjectsInfo[id].attributes, 0x1100000, &anim);
            if (aux)
                FixupEMDGameObject(aux, anim);
            FixupEMDGameObject(data, anim);
        } else {
            info = &gameObjectsInfo[id];
            info->f24 = 0;
            EGSAnimSimpleCreate(data, info->attributes, 0x4000000, &anim);
        }
        if (anim) {
            frame = anim->frame;
            anim->id = id + 0x2000;
            LevelGetGameObjectStartPosition(id, position);
            EGSFrameSetPosition(frame, 0, position);
            LevelGetGameObjectMatrix(id, &matrix);
            EGSFrameSetRotationMatrix(frame, 0, &matrix);
            EGSFrameUpdateHierarchy(frame);
            flags = gameObjectsModelInfo[kind].flags;
            if (flags & 1) {
                anim->displayFlags |= 0x20;
                anim->model->flags |= 0x8000;
            } else if (flags & 2) {
                anim->extraFlags |= 1;
            }
            if (gameObjectsModelInfo[kind].flags & 4)
                anim->extraFlags |= 8;
        }
    } else {
        anim = 0;
    }
    object->anim = anim;
    if (anim && aux) {
        anim->model->aux = aux;
        object->anim->displayFlags |= 8;
    }
    object->info = gameObjectsInfo[object->id].state;
    /* FORCED: dead store - keeps node alive past count at cse time so node becomes the class canonical (removing it: 1,272 B). */
    i = node;
}
/* SF3 unit: init_function_036f8 | InitFunction_036F8 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x36F8..+0x3D18: InitFunction_036F8 (1,568 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* InitFunction_036F8 (offset placeholder; SF2 twin InitFunction_037B0). Renamed labels: D_8011F560->D_801222B0, D_80158B08->D_8015EB64, D_80158B10->D_8015EB6C, D_80158B18->D_8015EB74, D_80158B20->D_8015EB7C, InitGlobal_80168AE4->InitGlobal_8016EE04. */
/* InitFunction_036F8: Level model lookup: registers the infrared model when one is named, then for every game-object model entry tries the primary and secondary model names in the permanent hog with three extensions in turn, falling back to a 0xBADBAD00-marked placeholder and a default extension; finally posts a 'create' message for every game object, first those of type 0x6C and then the rest. */
void InitModelsAndCreateObjects(void)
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

/* SF3 unit: init_allocate_gobj | AllocateGOBJ */
/* SF3 retail BIN/INIT.OVL +0x3D18..+0x3EB8: AllocateGOBJ (416 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* AllocateGOBJ (SF2 twin): GOBJ pool allocation. */
/* AllocateGOBJ: GOBJ allocation: allocates the GOBJ pool and gGobjArray for every level game object, initialises each GOBJ and links it to its gameObjectsInfo entry, or clears the entry for invisible-class objects. */
void AllocateGOBJ(void)
{
    struct GOI { int32_t def; char pad04[0x20]; uint8_t f24; uint8_t f25; uint8_t pad26[4]; uint8_t f2a; uint8_t pad2b[9]; void *f34; char f38[0x14]; };
    struct GMI { uint16_t f0; char pad[18]; };
    struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; int32_t f8; int32_t fc; int32_t f10; int32_t f14; void *f18; int32_t f1c; int32_t f20; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int32_t gLevelGameObjCount;
    extern uint8_t LevelGameObjectIsInvisibleClass(int16_t id);
    int32_t n;
    int32_t i;
    struct Gobj *g;
    struct GOI *info;

    n = gLevelGameObjCount;
    g = (struct Gobj *)EGSMemMalloc(n * 40);
    gGobjArray = (SfAddress *)EGSMemMalloc(n * 4);
    for (i = 0; i < gLevelGameObjCount; i++) {
        gGobjArray[i] = 0;
        info = &gGOI[i];
        g->f18 = info->f38;
        g->f10 = 0;
        g->f14 = 0;
        g->f8 = 0;
        g->fc = 0;
        g->f20 = 0;
        info->f2a = gGMI[info->def].f0;
        if (!LevelGameObjectIsInvisibleClass(i)) {
            g->f2 = i;
            g->f0 = 0;
            g->f1 = 0;
            g->f27 = 0;
            g->f4 = 0;
            g->f24 = 6;
            g->f25 = 0;
            g->f26 = 0;
            g->f1c = 0;
            gGOI[i].f34 = g;
            gGobjArray[i] = (SfAddress)g;
            g++;
        } else {
            struct GOI *o = &gGOI[(int16_t)i];
            o->f25 = 0;
            o->f24 = 0;
            o->f34 = 0;
        }
    }
}

/* SF3 unit: init_setup_textures | LevelLoadCallback SetupTextures iProgressSetValue */
/* SF3 INIT +0x3EB8: ported from SF2 src/recovered/overlay_sweep_round8.c (SetupTextures) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_80114678->D_801173D0, D_80158B28->D_8015EB84, D_80158B3C->D_8015EB98, D_80190418->D_8018B338, func_80165FA8->SetupMultiTextures, func_80166100->SpriteCreateFootFx. */
#include "sf2/recovered.h"
#include "sf3/scratchpad.h"

/* SetupTextures: January SYPHON.MAP name. Picks the interface hog (gINTRFACEHog when name[8] is 0x49), creates and
 * loads every texture block, then runs the interface sprite setup or the two-step hog setup by level name. */
void SetupTextures(char *name) {
    extern uint8_t gINTRFACEHog[];
    extern uint8_t D_8018B338[];
    extern char D_8015EB84[];
    extern char D_8015EB98[];
    extern uint8_t D_801173D0[];
    extern void EGSTextureCreate(void *);
    extern void EGSTextureLoad(void *);
    extern void SpriteSetupInterface(SfHog *);
    extern void SetupMultiTextures(SfHog *, int32_t, void *);
    extern void SpriteCreateFootFx(SfHog *);
    uint8_t pad[0x20];
    uint32_t tex[12];
    SfHog hog;

    int32_t n, i;
    SfHog *hp;
    if ((uint8_t)name[8] == 0x49) {
        (hog).header = (SfAddress)gINTRFACEHog;
    } else {
        (hog).header = (SfAddress)D_8018B338;
    }
    hp = &hog;
    n = EGSHogGetBlockCount(hp);
    for (i = 0; i < n; i++) {
        EGSHogGetBlock(hp, i, (SfAddress *)&tex);
        EGSTextureCreate(&tex);
        EGSTextureLoad(&tex);
    }
    if (strcmp(name, D_8015EB84) == 0) {
        SpriteSetupInterface(hp);
    } else if (strcmp(name, D_8015EB98) == 0) {
        SetupMultiTextures(hp, 3, D_801173D0);
        SpriteCreateFootFx(hp);
    }
}

/* LevelLoadCallback (INIT +0x3FCC, 356 bytes) and iProgressSetValue (+0x4130, 104 bytes) follow SetupTextures (+0x3EB8, 276 bytes) in this source: the 736-byte .text is exactly the retail allocation 0x3EB8-0x4198. All three rows assemble with --expand-div (LevelLoadCallback's retail divide carries the break 7 trap sequence). */
/* SF3 port of SF2 src/recovered/overlay_sweep_round9.c (LevelLoadCallback, SF2 637040a). SF3 tests interface mode 14 at gInterface+0x68 (SF2: 13 at +0x64). Renamed SF2-address labels: D_8011F668->D_801223B8, D_8016888C->D_8016EB78, D_80168890->D_8016EB7C, D_8016893C->D_8016EC18, D_80169BC0->D_8016FEE0, func_8001413C->func_800142F4, func_800C26D4->func_800C54EC, func_8015CA60->iProgressSetValue. */

/* LevelLoadCallback: January SYPHON.MAP name. Per-frame loading callback: guarded by a re-entry flag, it updates text, animates the interface, draws and advances the loading bar. */
void LevelLoadCallback(void) {
    extern int32_t D_8016EC18;
    extern uint32_t D_8016EB78;
    extern int32_t D_801223B8;
    extern uint8_t *gInterface;
    extern int16_t gSysInfo;
    extern int32_t D_8016EB7C[];
    extern uint8_t D_8016FEE0[];
    extern void TextUpdate(void);
    extern void InterfaceAnimate(int32_t);
    extern void func_800C54EC(void *);
    extern void iProgressSetValue(int32_t);
    extern void func_800142F4(int32_t, int32_t);
    int32_t frames;
    if (D_8016EC18 == 0) {
        D_8016EC18 = 1;
        D_8016EB78++;
        D_801223B8++;
        TextUpdate();
        if (*(int32_t *)(gInterface + 0x68) == 0xE) {
            SF_SCRATCHPAD_CALL(InterfaceAnimate(0));
        }
        func_800C54EC(D_8016FEE0);
        frames = D_8016EB7C[gSysInfo];
        if (D_8016EB78 <= (uint32_t)(frames + 1)) {
            frames = (int32_t)(D_8016EB78 * 100) / frames;
            if (frames < 0x65) {
                iProgressSetValue(frames);
            }
        }
        SF_SCRATCHPAD_CALL(func_800142F4(1, 0x7FFFFFFF));
        D_8016EC18 = 0;
    }
}

/* iProgressSetValue: SF2 SYPHON.MAP name (after LevelLoadCallback, 104 bytes). Own reconstruction from the SF3 retail code. */
typedef struct {
    int32_t xy0;
    int32_t xy1;
    uint8_t unknown_08[16];
} InitProgressLine;

void iProgressSetValue(int32_t value)
{
    extern uint8_t *gInterface;
    extern InitProgressLine InitProgressLines_8016FA48[];
    int32_t i;
    uint16_t x;

    if (*(int32_t *)(gInterface + 104) == 9) {
        x = value - 126;
        for (i = 0; i < 5; i++) {
            InitProgressLines_8016FA48[i].xy0 = ((uint16_t)(i + 79) << 16) | 0xFF82;
            InitProgressLines_8016FA48[i].xy1 = x | ((uint16_t)(i + 79) << 16);
        }
    }
}

/* SF3 unit: init_function_04198 | InitFunction_04198 */
#include "sf3/init_names.h"
#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x4198 (1,212 bytes): InitFunction_04198. Placeholder offset name; no SF3 or SF2
 * name is attested. Mission briefing screen setup: its opening (briefing window, title lines and up to two
 * objective strings drawn into the init heap's text sprites) follows SF1's authored LevelShowBriefing
 * (SF1 INIT 0x8014D5A0), and SF3 adds the plasma backdrop, its POLY_FT4, the title border/grid packets and
 * five shaded border lines. Fresh C from the SF3 disassembly; assembled with --expand-div for the
 * divide-trap checks of the line shading. */
typedef struct {
    uint32_t type : 8;
    uint32_t flag : 1;
    uint32_t mode : 7;
    uint32_t width : 8;
    uint32_t height : 8;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    int32_t speed;
} SfInitPlasma;

typedef struct {
    char *lines[3];
    int32_t count;
    char *objectives[2];
} SfInitBriefing;

void InitMissionBriefing(void)
{
    extern int32_t InitGlobal_80117478[];
    extern SfInitBriefing *menuValues_80122318;
    extern uint8_t *gInitHeap;
    extern uint8_t *menuDisplay;
    extern char D_8015EBA8[];
    extern uint8_t D_8015EA5C[];
    extern uint8_t D_8016EB64[];
    extern uint8_t D_8016EE08[21][48];
    extern uint8_t D_8016F1F8[42][24];
    extern uint8_t D_8016F5E8[44][24];
    extern uint8_t D_8016FA08[48];
    extern uint8_t D_8016FA38[5][24];
    extern SfInitPlasma D_8016FEE0;
    extern void MenuCallee_80062D10(int32_t a, int32_t b);
    extern int32_t TextAddWindow(int32_t x, int32_t y, int32_t w, int32_t h);
    extern void TextSetWindowColor(int32_t window, int32_t r, int32_t g, int32_t b);
    extern int sprintf(char *out, const char *format, ...);
    extern int32_t TextAddString(int32_t window, char *text, int32_t a, void *sprites);
    extern int strlen(const char *s);
    extern void TextSpriteInitialize(void *sprites, int32_t length);
    extern int32_t TextStringLength(int32_t string, int32_t a);
    extern void PlasmaInitPalette(int32_t count, void *keys);
    extern void PlasmaInit(SfInitPlasma *plasma, int32_t width, int32_t height, int32_t type);
    extern void MenuPlasmaCallee_800C5168(SfInitPlasma *plasma, uint8_t *sprite, int32_t a, int32_t b);
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    extern void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0, uint32_t xy1);
    extern void TitleCallee_80064664(int32_t kind, void *style, void *frame, void *line, void *packets);
    extern void TitleCallee_80064858(void *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    char text[80];
    int32_t i;
    int32_t count;
    int32_t len;
    uint8_t *sprites;
    int32_t k;
    int32_t r;
    int32_t g;
    int32_t b;
    int32_t d;
    uint8_t *line;

    MenuCallee_80062D10(0, 9);
    InitGlobal_80117478[0] = TextAddWindow(-155, -90, 310, 170);
    TextSetWindowColor(InitGlobal_80117478[0], 110, 130, 200);
    sprintf(text, D_8015EBA8, menuValues_80122318->lines[0], menuValues_80122318->lines[1],
            menuValues_80122318->lines[2]);
    TextAddString(InitGlobal_80117478[0], text, -1, 0);
    if (gInitHeap != 0) {
        count = menuValues_80122318->count;
        len = 0;
        if (count >= 3)
            count = 2;
        for (i = 0; i < count; i++)
            len += strlen(menuValues_80122318->objectives[i]);
        sprites = gInitHeap;
        TextSpriteInitialize(sprites, len);
        for (i = 0; i < count; i++)
            sprites += TextStringLength(TextAddString(InitGlobal_80117478[0], menuValues_80122318->objectives[i], -1, sprites), 0) * 16;
        gInitHeap = sprites;
    }
    PlasmaInitPalette(4, D_8016EB64);
    PlasmaInit(&D_8016FEE0, 10, 32, 26);
    D_8016FEE0.b4 = 8;
    D_8016FEE0.b6 = 4;
    D_8016FEE0.b5 = 16;
    D_8016FEE0.b7 = 16;
    D_8016FEE0.mode |= 2;
    D_8016FEE0.mode |= 1;
    D_8016FEE0.speed = 0xF33;
    MenuPlasmaCallee_800C5168(&D_8016FEE0, D_8016FA08, 1, 2);
    *(uint32_t *)(D_8016FA08 + 16) = 0x004DFF7F;
    *(uint32_t *)(D_8016FA08 + 24) = 0x0056FF7F;
    *(uint32_t *)(D_8016FA08 + 32) = 0x004DFFEA;
    *(uint32_t *)(D_8016FA08 + 40) = 0x0056FFEA;
    *(uint32_t *)(D_8016FA08 + 12) = 0x2C404040;
    D_8016FA08[15] |= 2;
    EGSDisplayAddPoly(menuDisplay, D_8016FA08);
    TitleCallee_80064664(21, D_8015EA5C, D_8016EE08, D_8016F1F8, &D_8016FEE0);
    TitleCallee_80064858(D_8016F5E8, 27, 17, -167, 167, -93, 75, 11, 3);
    for (i = 0; i < sizeof(D_8016EE08) / sizeof(D_8016EE08[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016EE08[i]);
    for (i = 0; i < sizeof(D_8016F1F8) / sizeof(D_8016F1F8[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F1F8[i]);
    for (i = 0; i < 44; i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F5E8[i]);
    line = D_8016FA38[0];
    b = 100 << 16;
    for (k = 0; k < 10; line += 24, k += 2) {
        if (k == 0) {
            r = 20;
            g = 60;
        } else {
            d = 8 - k;
            r = d * 30 / (9 - k) + 20;
            g = d * 60 / (9 - k) + 60;
        }
        EGSDisplayBuildLineF(line, b + (g << 8) + r, 0x04000400, 0x04000400);
        *(uint16_t *)(line + 6) = 1;
        line[15] |= 2;
        EGSDisplayAddPoly(menuDisplay, line);
    }
}
/* SF3 unit: init_clear_heap_below | ClearHeapBelow */
#include "sf2/recovered.h"

/* ClearHeapBelow (SF2 SYPHON.MAP order name; INIT +0x4654, 104 bytes): zero-fills the words below `top`, leaving
 * EGSMemAvail()/4 - 2 words minus the INIT overlay's size in words minus 120000 words untouched.
 * sf3_init_overlay_size (guessed name) is a linker-defined constant, 0x00011DB0 = the size of BIN/INIT.OVL; it is
 * declared in the row's absolute_symbols with its evidence. Written by match-ovl (round 4, r4/h2.c). */
extern uint8_t sf3_init_overlay_size[];

void ClearHeapBelow(int32_t *top)
{
    int32_t *p = top - 1;
    int32_t i, n;

    n = ((int32_t)EGSMemAvail() >> 2) - 2;
    n -= (uint32_t)sf3_init_overlay_size >> 2;
    n -= 120000;
    for (i = 0; i < n; i++)
        *p-- = 0;
}
/* SF3 unit: init_setup_multiplayer | SetupMultiplayer */
/* SF3 retail BIN/INIT.OVL +0x46BC. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_b.c (MIT).
 * SF3 player records are 1428 bytes with the interface at +0xF0 and the camera
 * at +0xF8 (SF2: 1372, +0xD8 and +0xE0). */
#include "sf2/recovered.h"

void SetupMultiplayer(void)
{
    typedef struct {
        SfAddress gobj;
        uint8_t unknown_004[236];
        SfAddress interface;
        uint8_t unknown_0f4[4];
        SfAddress camera;
        uint8_t unknown_0fc[1176];
    } SfPlayerInfo1428;
    extern SfPlayerInfo1428 gPlayerInfo[2];
    extern void EGSDisplaySplitScreen(SfAddress first, SfAddress second);
    extern void InterfaceSetClientRegion(SfAddress interface, SfAddress region);
    SfPlayerInfo1428 *first = &gPlayerInfo[0];
    SfPlayerInfo1428 *second = &gPlayerInfo[1];
    if (second->gobj != 0) {
        gMultiPlayerFlag = 1;
    } else {
        gMultiPlayerFlag = 0;
    }
    if (gMultiPlayerFlag) {
        EGSDisplaySplitScreen(*(SfAddress *)(uintptr_t)(gPlayerInfo[0].gobj + 8),
                              *(SfAddress *)(uintptr_t)(gPlayerInfo[1].gobj + 8));
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
        InterfaceSetClientRegion(second->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)second->camera + 12));
    } else {
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
    }
}

/* SF3 unit: init_function_0479c | InitFunction_0479C */
#include "sf3/init_names.h"
#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x479C (2980 bytes): InitFunction_0479C. Placeholder offset name. Master level
 * initialisation: per mode it loads the common or level data, the level overlay, the VRAM page file and the
 * level hog, then initialises the level subsystems, the multiplayer model textures, scripts and the startup
 * text. Ported from SF2 InitFunction_04854 and adapted to the SF3 disassembly. */
typedef uint32_t SfAddress;

void InitLevelSubsystems(int32_t mode)
{
    struct InitRect { int16_t x, y, w, h; };
    struct InitTex { uint8_t unk0[0x10]; int16_t x; int16_t y; uint8_t unk14[8]; int16_t cx; int16_t cy; uint8_t unk20[0x10]; };
    struct InitMpInfo { char name[8]; uint32_t flags; uint8_t unk0C[0x38]; };
    struct InitLevData { uint8_t unk0; uint8_t fogColour; int16_t fogDistance; uint8_t unk4[7]; uint8_t unkB; uint8_t unkC[0x80]; int32_t unk8C; };
    struct InitHog { void *header; };
    extern int16_t gSysInfo[];
    extern void InitResetLevelState_E790();
    extern int32_t rcos();
    extern int32_t rsin();
    extern void EGSLensFlareInitSystem();
    extern int32_t InitAllocateGameCamera();
    extern int32_t D_80121D54;
    extern int32_t D_80121D58;
    extern void TextInitialize();
    extern void func_8016B524();
    extern void InterfaceCreate();
    extern void SpriteInitTemporary();
    extern uint8_t D_80123840[];
    extern void EGSDisplayCameraMalloc();
    extern void SysStatePush();
    extern int32_t gSysMovieDoneCallback;
    extern uint8_t mScriptedCamInUse;
    extern int32_t gGobjArray;
    extern int32_t gScriptedCamEndCallback;
    extern void iLoadCommonDatFile();
    extern void SetupTextures();
    extern uint8_t D_8015EB84[];
    extern uint8_t D_8015EB98[];
    extern void func_8016E4DC();
    extern struct InitHog D_80122300[];
    extern uint8_t D_800C6168[];
    extern struct InitHog *gHanHogFile;
    extern void InitLoadLevelHmd();
    extern void SysSoundStartSystem();
    extern void SysInitMenuSoundBank();
    extern void func_80168638();
    extern SfAddress gLevelStartHeap;
    extern SfAddress EGSMemGetHeap();
    extern void iLevelLoadDatFile();
    extern void SysPlaySong();
    extern void EGSMemSetHeap();
    extern SfAddress gLevelRestartHeap;
    extern void InitStreamRequests();
    extern uint8_t gLevelReady;
    extern int32_t sprintf();
    extern char D_8015EB3C[];
    extern char *gLevelOverlayNames[];
    extern uint8_t sf_sys_alt_flag_80121B78;
    extern uint8_t _SN_OVL_title_org[];
    extern uint8_t _SN_OVL_title2_org[];
    extern void SysLoadOverlay();
    extern void iSndRegisterXA();
    extern SfAddress gLevelPostSoundHeap;
    extern void ClearHeapBelow();
    extern SfAddress D_80121C08;
    extern uint8_t gMultiPlayerFlag;
    extern void InitDefaultCameraLens();
    extern void InitMissionBriefing();
    extern void EGSDeviceCounterSetPeriodicCallback();
    extern void LevelLoadCallback();
    extern void InitTextureSectorMap();
    extern uint8_t D_80121F30;
    extern char D_8015EBB4[];
    extern char *gLevelNames[];
    extern void EGSFileOpen();
    extern void EGSFileGetBufferSize();
    extern void EGSFileRead();
    extern uint32_t gInitHeap;
    extern uint32_t gStaticChunkCurrent;
    extern struct InitRect D_8015EBC4;
    extern struct InitRect D_8015EBCC;
    extern int32_t LoadImage();
    extern int32_t DrawSync();
    extern uint8_t gTexturePageMap[];
    extern void EGSFileClose();
    extern char D_8015EBD4[];
    extern int32_t EGSHogOpen();
    extern int32_t *gLevelLoadHeader;
    extern void EGSMiscMemcpy();
    extern uint32_t gLevelMenuHogHeader;
    extern void InitDisplayCollisionBounds();
    extern struct InitHog D_801222A0[];
    extern SfAddress sf_level_permanent_hog_word;
    extern struct InitHog D_801222D4[];
    extern struct InitHog *gHanLvlHogFile;
    extern void EGSMemFree();
    extern int32_t gContinueLevel[];
    extern void iGameCameraHardModeMessageCB();
    extern struct InitLevData *gLevData;
    extern void EGSDisplaySetTerrainFog();
    extern int16_t D_8016EDC8;
    extern void LevelLoadWorldBin();
    extern uint32_t gWorldBin;
    extern void ParticleInit();
    extern void NPCInit();
    extern void func_8016ADA8();
    extern void SetupTerrain(int32_t sectorsPerBlock, uint8_t preload);
    extern void InitCameraScrim();
    extern void DamageInit();
    extern void FixupTerrain();
    extern int16_t D_80123800;
    extern void CobjInit();
    extern void SysExeTickQueueInit();
    extern struct InitMpInfo gMpGameInfo[];
    extern char D_8015EBE4[];
    extern char D_8015EBF0[];
    extern char D_8015EBF4[];
    extern uint32_t D_8012240C[];
    extern char D_8015EC00[];
    extern char D_8015EC0C[];
    extern SfAddress D_8016EB60;
    extern void LoadHogFile();
    extern void EGSHogGetBlockByName();
    extern void EGSTextureCreate();
    extern void EGSTextureLoad();
    extern void InitResetPlayerRecords();
    extern void AllocateGOBJ();
    extern void LevelSpecificInit();
    extern void InitModelsAndCreateObjects();
    extern void SetupMultiplayer();
    extern void LevelSetupLights();
    extern void CollisionInit();
    extern uint8_t D_801222C8;
    extern uint8_t gInEOLState;
    extern void AnimateInit();
    extern void StringInitMessages();
    extern uint8_t gLevelAlerted;
    extern uint8_t gMissionFailed;
    extern int32_t D_801223E0;
    extern void ScriptInit();
    extern void WeaponInit();
    extern void WeaponSetAmmo();
    extern SfAddress gPlayerInfo;
    extern void SysPostMessage();
    extern void iProgressSetValue();
    extern void EGSDeviceCounterUnsetPeriodicCallback();
    extern void SysStatePop();
    extern void InitCreateRecords_5340();
    extern uint8_t sf_sys_demo_flag_801223D4;
    extern uint8_t D_8012AB73;
    extern void SysStartLevel();
    extern void EGSDisplayQueueInterrupt();
    extern void InterfaceForceOff();
    extern void InterfaceSetMode();
    extern char *D_8013C32C[];
    extern int32_t strlen();
    extern void TextSpriteInitialize();
    extern int32_t TextAddPersistentString();
    extern int32_t D_8016EB74;
    extern void TextSetStringJustification();
    extern int32_t TextStringLength();
    extern void TextSetStringIntensity();
    extern int32_t EGSMemAvail();
    extern void EGSDisplayMalloc();
    extern void EGSDisplayRegisterLevel();
    char name[64];
    char path[80];
    SfAddress counter;
    SfAddress file;
    uint32_t size;
    uint32_t got;
    int32_t c;
    int32_t flag;

    counter = 0;
    if (mode != 1)
        InitResetLevelState_E790();
    c = rcos(0x19D);
    EGSLensFlareInitSystem(c * 192 / rsin(0x19D), 0x180);
    D_80121D54 = InitAllocateGameCamera();
    TextInitialize(1);
    func_8016B524();
    InterfaceCreate(0);
    SpriteInitTemporary();
    EGSDisplayCameraMalloc(D_80123840, 400);
    SysStatePush(1);
    gSysMovieDoneCallback = 0;
    mScriptedCamInUse = 0;
    gGobjArray = 0;
    gScriptedCamEndCallback = 0;
    if (mode == 1) {
        iLoadCommonDatFile();
        SetupTextures(D_8015EB84);
        SetupTextures(D_8015EB98);
        func_8016E4DC();
        D_80122300[0].header = D_800C6168;
        gHanHogFile = D_80122300;
        InitLoadLevelHmd(1);
        SysSoundStartSystem();
        SysInitMenuSoundBank();
        func_80168638();
        gLevelStartHeap = EGSMemGetHeap();
    } else if (mode == 3) {
        iLevelLoadDatFile(1);
        SysPlaySong(3, 0, 0, 0);
        EGSMemSetHeap(gLevelRestartHeap);
        InitStreamRequests();
        gLevelReady = 1;
    } else {
        uint32_t chunk;
        uint32_t mask;
        uint8_t *data;
        int32_t j;
        uint32_t step;
        int32_t *header;

        iLevelLoadDatFile(1);
        sprintf(path, D_8015EB3C, gLevelOverlayNames[gSysInfo[0]]);
        SysLoadOverlay(path, sf_sys_alt_flag_80121B78 ? _SN_OVL_title2_org : _SN_OVL_title_org, 1);
        iSndRegisterXA();
        EGSMemSetHeap(gLevelPostSoundHeap);
        ClearHeapBelow(gLevelPostSoundHeap);
        SysPlaySong(3, 0, 0, 0);
        D_80121C08 = EGSMemGetHeap();
        if (gMultiPlayerFlag) {
            D_80121D58 = InitAllocateGameCamera();
        } else {
            InitDefaultCameraLens();
            D_80121D58 = 0;
        }
        InitMissionBriefing();
        EGSDeviceCounterSetPeriodicCallback((SfAddress)LevelLoadCallback, 3, &counter);
        InitTextureSectorMap();
        D_80121F30 = 0;
        sprintf(name, D_8015EBB4, gLevelNames[gSysInfo[0]]);
        EGSFileOpen(name, &file);
        EGSFileGetBufferSize(file, &size);
        if (gInitHeap >= gStaticChunkCurrent - size)
            chunk = 0x20000;
        else
            chunk = size;
        EGSFileRead(file, gInitHeap, chunk, &got);
        {
        struct InitRect rect;
        struct InitRect last;
        SfAddress hog[1];
        size -= chunk;
        mask = *(uint32_t *)gInitHeap;
        if (!(mask & 0x20000000))
            D_80121F30 = 1;
        data = (uint8_t *)gInitHeap;
        j = 0;
        step = 0x8000;
        for (; j < 32; j++, mask >>= 1) {
            rect = D_8015EBC4;
            if (mask & 1) {
                int32_t slot = j;
                if ((j & 15) < 6)
                    slot = j + 6;
                rect.x = (slot & 15) << 6;
                if (slot >= 16)
                    rect.y = 256;
                else
                    rect.y = 0;
                LoadImage(&rect, data);
                DrawSync(0);
                chunk -= step;
                data += step;
                if (chunk == 0 && size != 0) {
                    EGSFileRead(file, gInitHeap, size, &got);
                    data = (uint8_t *)gInitHeap;
                    size = 0;
                }
                gTexturePageMap[j] = 1;
            }
        }
        last = D_8015EBCC;
        LoadImage(&last, data);
        DrawSync(0);
        EGSFileClose(&file);
        sprintf(name, D_8015EBD4, gLevelNames[gSysInfo[0]]);
        EGSHogOpen(name, 0, hog);
        header = *(int32_t **)hog[0];
        gLevelLoadHeader = (int32_t *)((uint8_t *)header + header[11]);
        EGSMiscMemcpy(gLevelLoadHeader, header, 0x2E);
        gLevelLoadHeader[12] = (int32_t)header;
        gLevelMenuHogHeader = (uint32_t)((uint8_t *)header + gLevelLoadHeader[26]);
        InitDisplayCollisionBounds();
        D_801222A0[0].header = (uint8_t *)header + header[0];
        sf_level_permanent_hog_word = (SfAddress)D_801222A0;
        if (header[1] != header[2]) {
            D_801222D4[0].header = (uint8_t *)header + header[1];
            gHanLvlHogFile = D_801222D4;
            InitLoadLevelHmd(0);
        }
        gLevelRestartHeap = gLevelLoadHeader[12] + gLevelLoadHeader[0];
        EGSMemFree(gLevelRestartHeap);
        if (gContinueLevel[0] == 0)
            gScriptedCamEndCallback = (int32_t)iGameCameraHardModeMessageCB;
        }
    }
    {
        int32_t fog = 0x7FF;
        if (gLevData->fogDistance != 0)
            fog = gLevData->fogDistance;
        EGSDisplaySetTerrainFog(fog, gLevData->fogColour);
    }
    D_8016EDC8 = 0;
    if (mode != 1) {
        if (mode == 3)
            ClearHeapBelow(gLevelRestartHeap);
        flag = mode != 3;
        LevelLoadWorldBin(flag);
        EGSMemFree(gWorldBin);
        ClearHeapBelow(gWorldBin);
        ParticleInit();
        NPCInit();
        func_8016ADA8();
        SetupTerrain(gLevData->unkB, flag);
        InitCameraScrim(D_80121D54);
        InitCameraScrim(D_80121D58);
        DamageInit();
        if (mode == 3)
            FixupTerrain();
        D_80123800 = gLevData->unk8C;
        CobjInit(0);
        SysExeTickQueueInit();
        if (sf_sys_alt_flag_80121B78) {
            int32_t k;
            int32_t n = gMultiPlayerFlag ? 2 : 1;
            for (k = 0; k < n; k++) {
                char mpName[16];
                struct InitTex tex;
                struct InitMpInfo *info = &gMpGameInfo[k];
                if (n == 1)
                    LoadHogFile(D_8015EBE4, info, &D_8012240C[k], 0);
                else {
                    sprintf(mpName, D_8015EBF0, info);
                    LoadHogFile(D_8015EBF4, mpName, &D_8012240C[k], 0);
                }
                EGSHogGetBlockByName(D_8012240C[k], D_8015EC00, &tex);
                EGSHogGetBlockByName(D_8012240C[k], D_8015EC0C, &D_8016EB60);
                EGSTextureCreate(&tex);
                tex.cx = 0x300;
                tex.y = 0;
                if (n == 2) {
                    tex.x = k ? 0x3C0 : 0x380;
                    if (k == 0)
                        tex.cy = 0x1EA;
                    else
                        tex.cy = 0x1FE;
                } else {
                    tex.x = 0x3C0;
                    tex.cy = 0x1FE;
                }
                EGSTextureLoad(&tex);
                if (!gMultiPlayerFlag)
                    EGSMemSetHeap(D_8016EB60);
                info->flags &= ~0x1000;
                if (gMultiPlayerFlag) {
                    uint8_t t = *(uint8_t *)&info->flags;
                    if (t == 1 || t == 3 || t == 7 || t == 13 || t == 24 || t == 25)
                        info->flags |= 0x1000;
                } else {
                    uint8_t t = *(uint8_t *)&info->flags;
                    if (t == 1 || t == 3 || t == 7 || t == 9 || t == 10)
                        info->flags |= 0x1000;
                }
            }
        }
        InitResetPlayerRecords();
        AllocateGOBJ();
        LevelSpecificInit(8);
        InitModelsAndCreateObjects();
        SetupMultiplayer();
        LevelSetupLights();
        CollisionInit();
        D_801222C8 = 0;
        gInEOLState = 0;
        AnimateInit();
        StringInitMessages();
        gLevelAlerted = 0;
        gMissionFailed = 0;
        D_801223E0 = -1;
        ScriptInit(gContinueLevel[0]);
        WeaponInit();
        WeaponSetAmmo(gPlayerInfo, 0x22, 0);
        LevelSpecificInit(mode);
        SysPostMessage(1, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    }
    if (counter != 0) {
        iProgressSetValue(100);
        EGSDeviceCounterUnsetPeriodicCallback(counter);
        counter = 0;
    }
    SysStatePop();
    if (mode != 1) {
        InitCreateRecords_5340();
        if (mode != 3 && !sf_sys_demo_flag_801223D4) {
            D_8012AB73 = 0;
            EGSDisplayQueueInterrupt((SfAddress)SysStartLevel, 2, 0);
        } else {
            if (sf_sys_demo_flag_801223D4)
                gLevelReady = 1;
            InterfaceForceOff(0, 1);
            InterfaceSetMode(0, 1);
        }
    }
    if (mode != 1 && mode != 3) {
        uint32_t heap = gInitHeap;
        TextSpriteInitialize((uint8_t *)heap, strlen(D_8013C32C[0]));
        D_8016EB74 = TextAddPersistentString(D_8013C32C[0], heap, 0xAA, 0x55);
        TextSetStringJustification(D_8016EB74, 1);
        heap += TextStringLength(D_8016EB74, 1) << 4;
        gInitHeap = heap;
        TextSetStringIntensity(D_8016EB74, 0, 0, 0);
        SysStatePush(8);
    } else {
        EGSDisplayMalloc(EGSMemAvail(), mode == 1);
        D_8016EB74 = -1;
    }
    if (mode == 3)
        InterfaceSetMode(0, 1);
    else
        InterfaceSetMode(0, 0);
    EGSDisplayRegisterLevel(gSysInfo[0]);
}

/* SF3 unit: init_init_create_records_5340 | InitCreateRecords_5340 */
/* SF3 retail BIN/INIT.OVL +0x5340. Name is a guess: creates up to eight objects from the
 * 92-byte records at 0x8012B1E0, stopping at the first record with no count. */
#include "sf2/recovered.h"

typedef struct InitRecord92View {
    int32_t unknown_00;
    int32_t count;
    uint8_t data[64];
    uint8_t unknown_48[16];
    uint8_t byte_58;
    uint8_t byte_59;
    uint8_t unknown_5a[2];
} InitRecord92View;

extern InitRecord92View initRecords_8012B1E0[8];
extern uint8_t *InitNative_80016E68(void *textures, void *target, int32_t type, int32_t user, int32_t frame);

void InitCreateRecords_5340(void)
{
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t *object;
        if (initRecords_8012B1E0[i].count <= 0) {
            break;
        }
        object = InitNative_80016E68(&initRecords_8012B1E0[i], initRecords_8012B1E0[i].data,
                                     initRecords_8012B1E0[i].count, (int32_t)initRecords_8012B1E0[i].unknown_48, 0);
        object[6] = initRecords_8012B1E0[i].byte_59;
        object[5] = initRecords_8012B1E0[i].byte_58;
    }
}

/* SF3 unit: init_i_level_sound_start_ambients | iLevelSoundStartAmbients */
/* SF3 retail BIN/INIT.OVL +0x5400. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla.c (MIT). */
#include "sf2/recovered.h"

void iLevelSoundStartAmbients(void)
{
    typedef struct {
        int32_t count;
        int16_t song[8];
        uint8_t channel[8];
        uint8_t periodic[8];
    } SfLevelInitSounds;
    extern SfLevelInitSounds mLevelInitSounds;
    extern void SysPlaySong(int32_t channel, int32_t song, int32_t a, int32_t b);
    extern void SysSoundPlayPeriodicSong(int32_t channel, int32_t song, int32_t a, int32_t b);
    int32_t count = mLevelInitSounds.count;
    int32_t i;
    for (i = 0; i < count; i++) {
        if (mLevelInitSounds.periodic[i] == 0) {
            SysPlaySong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        }
    }
}

/* SF3 unit: init_function_054ac | InitFunction_054AC */
#include "sf3/init_names.h"
#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x54AC (652 bytes): InitFunction_054AC. Placeholder offset name; no SF1/SF2
 * name is attested. Interact-objective counter setup: for each level objective object, counts how many of the
 * objective's interact targets are already done (destroyed with no health left, or flagged 0x20 while alive),
 * then formats the "objects remaining" string for each of the two objective slots. Fresh C from the disassembly.
 */

typedef struct SfLevelObjectives {
    int32_t numInteract;
    uint8_t pad04[0x2C];
    int16_t type[11];
    int16_t gobjType[11];
    uint8_t destroyed[11];
    uint8_t pad67[0x7D];
    int32_t interactObj[2];
    int32_t total[2];
    int32_t count[2];
    int16_t list[2][11];
    uint8_t pad128[4];
    char *msg[2];
} SfLevelObjectives;

typedef struct SfObjectiveText {
    uint8_t pad00[0x110];
    int32_t a110[2];
    int32_t a118[2];
    uint8_t pad120[0x30];
    int32_t a150[2];
    int32_t a158[2];
    int32_t a160[2];
    uint8_t pad168[0x10];
    char buf[2][256];
} SfObjectiveText;

typedef struct SfGobjInfo {
    uint8_t pad00[0x2A];
    uint8_t kind;
    uint8_t pad2b[0x1F];
    int16_t type;
} SfGobjInfo;

typedef struct SfGobjAnim {
    uint8_t pad00[8];
    int16_t health;
} SfGobjAnim;

typedef struct SfGobj {
    uint8_t flags;
    uint8_t pad01[0x17];
    SfGobjAnim *anim;
} SfGobj;

extern SfLevelObjectives mLevelObjectives __asm__("levelInteractObjectives");
extern SfObjectiveText *gObjectives;
extern int32_t gLevelGameObjCount;
extern SfGobjInfo *gameObjectsInfo;
extern SfGobj **gGobjArray;
extern void StringObjectiveObjectsRemaining(char *buffer, int32_t format, int32_t plural, int32_t single, int32_t done, int32_t total);

void InitObjectiveCounts(void)
{
    SfGobj *gobj;
    int32_t k, i, n, obj, kind, gtype;

    if (mLevelObjectives.numInteract <= 0) {
        return;
    }
    n = mLevelObjectives.numInteract;
    for (k = 0; k < gLevelGameObjCount; k++) {
        gobj = gGobjArray[k];
        if (gobj == 0) {
            continue;
        }
        kind = gameObjectsInfo[k].kind;
        gtype = gameObjectsInfo[k].type;
        for (i = 0; i < n; i++) {
            obj = mLevelObjectives.interactObj[i];
            if (mLevelObjectives.type[obj] != kind) {
                continue;
            }
            if (mLevelObjectives.gobjType[obj] != gtype && mLevelObjectives.gobjType[obj] != -1) {
                continue;
            }
            if (mLevelObjectives.total[i] >= 11) {
                break;
            }
            mLevelObjectives.list[i][mLevelObjectives.total[i]] = k;
            mLevelObjectives.total[i]++;
            if ((!mLevelObjectives.destroyed[obj] && (gobj->flags & 0x20)) || (mLevelObjectives.destroyed[obj] && gobj->anim->health <= 0)) {
                mLevelObjectives.count[i]++;
            }
        }
    }
    for (i = 0; i < mLevelObjectives.numInteract; i++) {
        obj = mLevelObjectives.interactObj[i];
        if (mLevelObjectives.type[obj] != -1) {
            if (mLevelObjectives.msg[i][0] != '.' || mLevelObjectives.msg[i][1] != 0) {
                StringObjectiveObjectsRemaining(gObjectives->buf[i], gObjectives->a150[i], gObjectives->a158[i],
                    gObjectives->a160[i], gObjectives->a118[i], gObjectives->a110[i]);
            }
        }
    }
}

/* SF3 unit: init_finish_setting_up_game_objects | FinishSettingUpGameObjects */
/* SF3 retail BIN/INIT.OVL +0x5738..+0x5894: FinishSettingUpGameObjects (348 bytes); the assembler pads its .text to 352 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* FinishSettingUpGameObjects (SF2 twin): per-GOBJ finish callbacks and object-string flags; SF3 object-string table has 20 entries. Renamed labels: func_801621D4->func_8016829C. */
/* FinishSettingUpGameObjects: Finishes every created GOBJ: runs the level-specific finish callback and iFinishGobjInit (0x801621D4) with the object type, then flags (+0x27 |= 0x40) objects whose type and subtype appear in the object-string table. */
void FinishSettingUpGameObjects(void)
{
    extern void func_8016829C();
    struct StrTable { int32_t count; int16_t ids[20]; int16_t ids2[20]; char *str[20]; };
    struct Rt { char pad[0x27]; uint8_t f27; };
    struct GOI { char pad[0x2a]; uint8_t f2a; char pad2[0x4a - 0x2b]; int16_t f4a; };
    extern struct StrTable gObjectStringTable;
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Rt **gRtArray __asm__("gGobjArray");
    extern int32_t gLevelGameObjCount;
    extern void (*gLevelSpecificFinishGobjInitCallback)(struct Rt *rt, int32_t type);
    int32_t n;
    int32_t i;
    int32_t j;
    struct Rt *rt;
    int32_t type;
    int32_t sub;

    n = gObjectStringTable.count;
    for (i = 0; i < gLevelGameObjCount; i++) {
        rt = gRtArray[i];
        if (rt) {
            type = gGOI[i].f2a;
            sub = gGOI[i].f4a;
            if (gLevelSpecificFinishGobjInitCallback)
                gLevelSpecificFinishGobjInitCallback(rt, type);
            func_8016829C(rt, type);
            for (j = 0; j < n; j++) {
                if (gObjectStringTable.ids[j] == type && (gObjectStringTable.ids2[j] == sub || gObjectStringTable.ids2[j] == -1))
                    rt->f27 |= 0x40;
            }
        }
    }
}

/* SF3 unit: init_animate_loading_screen | AnimateLoadingScreen LevelSpecificInit */
/* SF3 retail BIN/INIT.OVL +0x5894..+0x5B34: LevelSpecificInit (420 bytes) and AnimateLoadingScreen (252), linked as one 672-byte .text that is exactly the retail allocation. Both rows assemble with --dont-force-G0 and the union of their absolute externs (AnimateLoadingScreen's data labels are listed so its lui/addiu addressing is unchanged). */
#include "sf2/recovered.h"
#include "sf3/level_entry.h"

/* LevelSpecificInit (offset placeholder): interface mode-change callback. Renamed labels: func_80163D78->iLevelSoundStartAmbients, func_8016498C->iObjectInitCleanupAssociatedFireData. */
/* LevelSpecificInit: interface mode-change callback (mode 8 resets the level-start state and, when the
 * player record has a start sound, queues it; other modes run the mode's leave work and dispatch the
 * level-type mode table). The player-state pointer is read through a struct type: with gcc 2.7.2's
 * struct/scalar alias rule the short argument load may then be scheduled before the store of the
 * fixed-address callback variable, as in retail. */
typedef struct {
    uint8_t unknown0[0x29];
    uint8_t startFlag;
    uint16_t startSound;
    uint8_t leaveFlag;
} InitPlayerState2414;

void LevelSpecificInit(int32_t mode)
{
    extern int32_t func_8008B8D4(int32_t);
    extern int32_t func_8008B8E4(int32_t);
    extern int32_t func_8005E1E4(int32_t, int32_t, int32_t, int32_t *);
    extern int32_t func_8007D5FC(void);
    extern int32_t func_80091370(void);
    extern int32_t iLevelSoundStartAmbients(void);
    extern int32_t func_801640B0(void);
    extern int32_t iObjectInitCleanupAssociatedFireData(void);
    extern int32_t D_8002E7E4;
    extern int32_t D_80091370;
    extern int32_t *D_80121B90;
    extern int8_t D_80121BF8;
    extern int8_t D_80121BF9;
    extern int8_t D_80121BFA;
    extern int32_t D_801222A8;
    extern int32_t *D_801222AC;
    extern int8_t D_80122314;
    extern int32_t D_80122360;
    extern int16_t D_8012237C;
    extern int16_t D_80122398;
    extern int8_t D_801223AC;
    extern uint8_t D_801223D4;
    extern int16_t D_80122400;
    extern InitPlayerState2414 *D_80122414;
    extern int8_t D_80122434;
    extern int8_t D_80122438;
    extern int16_t D_8012E2C4;
    Sf3LevelEntry *handler;

    if (mode == 8) {
        func_8008B8D4(0);
        func_8008B8E4(0);
        D_801223AC = 1;
        D_80122314 = 0;
        D_80122360 = 0;
        D_801222A8 = 0;
        D_801222AC = 0;
        D_80122438 = 0;
        D_80122398 = -1;
        D_8012237C = -1;
        D_80122400 = -1;
        D_80122434 = 0;
        D_80121BF8 = 0;
        D_80121BF9 = 0;
        D_80121BFA = 0;
        if (D_80122414->startFlag != 0 && D_80122414->startSound != 0) {
            D_801222AC = &D_8002E7E4;
            func_8005E1E4(0, (int16_t)D_80122414->startSound, 0, &D_8002E7E4);
        }
    } else {
        if (D_80122414->leaveFlag != 0)
            func_8007D5FC();
        iLevelSoundStartAmbients();
        if (mode == 3 || D_801223D4 != 0)
            func_80091370();
        else
            D_80121B90 = &D_80091370;
        handler = D_8015E9C0[D_8012E2C4];
        if (handler != 0)
            handler(mode);
        func_801640B0();
        iObjectInitCleanupAssociatedFireData();
    }
}

/* SF3 retail BIN/INIT.OVL +0x5A38: AnimateLoadingScreen. Ported from the SF2 recovered
 * src/recovered/overlay_init_round130.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */

int32_t AnimateLoadingScreen(uint8_t flag, void *screen)
{
    extern uint8_t InitGlobal_8016EE08;
    extern uint8_t InitGlobal_8016F1F8;
    extern uint8_t InitGlobal_8016F5E8;
    extern int32_t InitGlobal_80117478[];
    extern uint32_t InitGlobal_8016FA08[];
    extern uint8_t InitGlobal_8016FA38[];
    extern SfAddress InitGlobal_80122720;
    extern void InitCallee_8006496C(void *screen, int32_t kind, void *a, void *b);
    extern void InitCallee_80064B4C(void *screen, int32_t kind, int32_t value, void *b);
    extern void InitCallee_800A8984(int32_t value);
    extern void InitCallee_800129C8(SfAddress global, void *item);
    uint8_t *item;
    int32_t index;
    InitCallee_8006496C(screen, 0x15, &InitGlobal_8016EE08, &InitGlobal_8016F1F8);
    InitCallee_80064B4C(screen, 0x1B, 0x11, &InitGlobal_8016F5E8);
    if (flag != 0) return 1;
    {
        int32_t *status = InitGlobal_80117478;
        if (*status != -1) {
            InitCallee_800A8984(*status);
            *status = -1;
        }
    }
    {
        uint32_t *slot = InitGlobal_8016FA08;
        if (*slot != 0) InitCallee_800129C8(InitGlobal_80122720, slot);
    }
    item = InitGlobal_8016FA38;
    index = 0;
    do {
        if (*(uint32_t *)item != 0) {
            InitCallee_800129C8(InitGlobal_80122720, item);
        }
        index++;
        item += 0x18;
    } while (index < 5);
    return 1;
}

/* SF3 unit: init_function_05cac | InitFunction_05CAC */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x5CAC (512 bytes). Placeholder offset name; no SF1/SF2 name
 * is attested. Grows a model's local bounding box to at least `size` along the box axis
 * that is most closely aligned with world Y: the model matrix is copied with its
 * off-diagonal signs flipped (a transpose-style inverse), its columns are spread into
 * three VECTORs, and the axis whose Y component has the largest magnitude is widened by
 * the shortfall, on the side chosen by the sign of that component.
 * Fresh C from the SF3 disassembly. Keys: abs() is gcc's ABS_EXPR (bgez/negu); the
 * branchless max(shortfall, 0) (slt/negu/and) is jump.c's store-flag conversion of
 * `d = 0; if (size - extent > 0) d = size - extent;`, with the extent in a named local. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } InitVector5CAC;
typedef struct { int16_t m[3][3]; int32_t t[3]; } InitMatrix5CAC;
typedef struct { InitVector5CAC min; InitVector5CAC max; } InitBox5CAC;
typedef struct { uint8_t unk0[0xC]; InitMatrix5CAC *matrix; InitBox5CAC *box; } InitModel5CAC;
typedef struct InitObject5CAC { uint8_t unk0[8]; InitModel5CAC *model; } InitObject5CAC;

int abs(int);

void InitExpandVerticalBounds(InitObject5CAC *object, int32_t size)
{
    InitModel5CAC *model = object->model;
    InitMatrix5CAC m;
    InitMatrix5CAC *src;
    InitVector5CAC axis[3];
    InitBox5CAC *box;
    int32_t ax, ay, az, big, grow, yz, extent;

    if (model == 0)
        return;
    src = model->matrix;
    box = model->box;
    m.m[0][0] = src->m[0][0];
    m.m[0][1] = -src->m[0][1];
    m.m[0][2] = src->m[0][2];
    m.m[1][0] = -src->m[1][0];
    m.m[1][1] = src->m[1][1];
    m.m[1][2] = -src->m[1][2];
    m.m[2][0] = src->m[2][0];
    m.m[2][1] = -src->m[2][1];
    m.m[2][2] = src->m[2][2];
    axis[0].vx = m.m[0][0]; axis[0].vy = m.m[1][0]; axis[0].vz = m.m[2][0];
    axis[1].vx = m.m[0][1]; axis[1].vy = m.m[1][1]; axis[1].vz = m.m[2][1];
    axis[2].vx = m.m[0][2]; axis[2].vy = m.m[1][2]; axis[2].vz = m.m[2][2];
    ay = abs(axis[1].vy);
    yz = ay;
    ax = abs(axis[0].vy);
    az = abs(axis[2].vy);
    if (ay < az)
        yz = az;
    big = ax;
    if (big < yz)
        big = yz;
    if (big == ax) {
        extent = box->max.vx - box->min.vx;
        grow = 0;
        if (size - extent > 0)
            grow = size - extent;
        if (axis[0].vy >= 0)
            box->max.vx += grow;
        else
            box->min.vx -= grow;
    } else if (big == ay) {
        extent = box->max.vy - box->min.vy;
        grow = 0;
        if (size - extent > 0)
            grow = size - extent;
        if (axis[1].vy >= 0)
            box->min.vy -= grow;
        else
            box->max.vy += grow;
    } else if (big == az) {
        extent = box->max.vz - box->min.vz;
        grow = 0;
        if (size - extent > 0)
            grow = size - extent;
        if (axis[2].vy >= 0)
            box->max.vz += grow;
        else
            box->min.vz -= grow;
    }
}

/* SF3 unit: init_i_obj_multi_state_init | iObjMultiStateInit */
/* SF3 retail BIN/INIT.OVL +0x5EF4: iObjMultiStateInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round51.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iObjMultiStateInit(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    extern void InitCallee_8004780C(uint8_t *object, int32_t mode);
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    if (*(int32_t *)(entry + 0x30) != -1) {
        InitCallee_8004780C(object, 0);
    } else {
        SfAddress linked = *(SfAddress *)(object + 0x18);
        *(int16_t *)(uintptr_t)(linked + 8) = -1;
        object[0x27] |= 2;
    }
}

/* SF3 unit: init_use_object_teleport_camera_setup | UseObjectTeleportCameraSetup */
/* SF3 retail BIN/INIT.OVL +0x5F70: UseObjectTeleportCameraSetup. Ported from the SF2 recovered
 * src/recovered/overlay_init_round58.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void UseObjectTeleportCameraSetup(uint8_t *object)
{
    extern int32_t InitCallee_80046A18(int16_t id, int32_t mode);
    extern SfAddress initTable_80121BFC;
    int16_t candidate = InitCallee_80046A18(*(int16_t *)(object + 2), 0x1E);
    int16_t next;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(object + 2) == candidate || object[0x26] == 2) {
        return;
    }
    next = InitCallee_80046A18(candidate, 0x5B);
    if (next == candidate) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    *(int16_t *)(entry + 0x48) = next;
}

/* SF3 unit: i_object_init_cleanup_associated_fire_data | iObjectInitCleanupAssociatedFireData */
/* iObjectInitCleanupAssociatedFireData: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT +0x5FD8,
 * 368 bytes; SF2 main 7e9def8) onto its SF3 INIT +0x6014 twin; body unchanged. */
#include "sf2/recovered.h"

/* iObjectInitCleanupAssociatedFireData: January SYPHON.MAP name. Empties up to seven associated-fire lists, then
 * resets every path-driven type-7 object to its first point and its vehicle animation state. */
void iObjectInitCleanupAssociatedFireData(void) {
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern int32_t gLevelGameObjCount;
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    int32_t i, n; SfListNode *node, *next; uint8_t *o;
    { int32_t m = 7; n = D_80168AA8.count; if (n > m) n = m; }
    for (i = 0; i < n; i++) {
        node = (SfListNode *)D_80168AA8.lists[i];
        while (node != 0) {
            next = (SfListNode *)node->next;
            EGSListRemove(&D_80168AA8.lists[i], node);
            node = next;
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] == 7 && (o[1] & 0x80)) {
            PathSetPositionToPoint(o, 0);
            if (*(uint16_t *)(gameObjectsInfo + *(int16_t *)(o + 2) * 0x4C + 0x4A) & 4) {
                ObjectVehicleAnimDisplayState(o, 0);
            }
        }
    }
}

/* SF3 unit: init_i_calc_offset_of_fire_from_object | iCalcOffsetOfFireFromObject */
/* SF3 retail BIN/INIT.OVL +0x6184: iCalcOffsetOfFireFromObject. Ported from the SF2 recovered
 * src/recovered/overlay_init_round59.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iCalcOffsetOfFireFromObject(uint8_t *object, uint8_t *other)
{
    extern SfAddress initTable_80121BFC;
    uint32_t position[3];
    int32_t index;
    uint8_t *entry;
    EGSFrameGetPosition((SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        (SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(other + 8) + 0xC),
                        position);
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    *(uint16_t *)(entry + 0x4A) = position[0];
    *(uint32_t *)(object + 4) = (*(uint32_t *)(object + 4) & 0xFFFF0000u) | (position[1] & 0xFFFFu);
    *(uint32_t *)(object + 4) = (*(uint32_t *)(object + 4) & 0xFFFFu) | ((position[2] << 16) & 0xFFFF0000u);
}

/* SF3 unit: i_associate_fire_with_object | iAssociateFireWithObject */
/* iAssociateFireWithObject: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT +0x61E0, 352 bytes;
 * SF2 main 7e9def8) onto SF3 INIT +0x621C; body unchanged. */
#include "sf2/recovered.h"

/* iAssociateFireWithObject: January SYPHON.MAP name. Raises the fire level of every object on the source fire list and
 * links them to the object, then walks the fire chain and computes each object fire offset once. */
void iAssociateFireWithObject(int32_t level, uint8_t *obj, uint8_t *src) {
    typedef struct { int32_t model; uint8_t pad04[0x44]; int16_t fireLink; int16_t pad4A; } GOInfoT;
    typedef struct { uint8_t f0; uint8_t f1; int16_t id; uint32_t w4; } GobjHdrT;
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern void iCalcOffsetOfFireFromObject(uint8_t *, uint8_t *);
    SfListNode *node;
    uint8_t *o;
    int32_t id;
    uint32_t w = *(uint32_t *)(src + 4);
    if (((w & 0xF000) >> 12) < level) {
        w &= 0xFF;
        if (level >= 8) {
            level = 7;
        }
        for (node = (SfListNode *)D_80168AA8.lists[w]; node != 0; node = (SfListNode *)node->next) {
            o = (uint8_t *)node->value;
            ((GOInfoT *)gameObjectsInfo)[((GobjHdrT *)o)->id].fireLink = ((GobjHdrT *)obj)->id;
            ((GobjHdrT *)o)->w4 = (((GobjHdrT *)o)->w4 & 0xFFFF0FFF) | ((level << 12) & 0xF000);
        }
        id = *(int16_t *)(obj + 2);
        do {
            obj = (uint8_t *)gGobjArray[id];
            if (!(obj[0x27] & 2)) {
                obj[0x27] |= 2;
                iCalcOffsetOfFireFromObject(obj, src);
            }
            id = *(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x48);
        } while (id != -1);
    }
}

/* SF3 unit: init_i_finish_associated_fire_init | iFinishAssociatedFireInit */
/* SF3 retail BIN/INIT.OVL +0x637C..+0x6484: iFinishAssociatedFireInit (264 bytes); the assembler pads its .text to 272 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iFinishAssociatedFireInit (SF2 twin): walks the linked fire-object chain and calls iAssociateFireWithObject. Renamed labels: func_8015EA58->iAssociateFireWithObject. */
/* iFinishAssociatedFireInit: Fire association finish: walks the chain of linked fire objects (type 5) from the object, giving each its predecessor's id at +0x48, and when the chain ends at a real object calls 0x8015EA58 with the chain length and the last fire object. */
void iFinishAssociatedFireInit(struct Gobj { int16_t f0; int16_t f2; uint8_t pad04[0x22]; uint8_t f26; uint8_t f27; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Gobj **gGobjs __asm__("gGobjArray");
    extern void iAssociateFireWithObject(int32_t count, struct Gobj *last);
    int32_t id;
    int32_t count;
    struct Gobj *prev;
    struct Gobj *g;

    id = gGOI[obj->f2].f30;
    if (id != -1 && !(obj->f27 & 2)) {
        prev = obj;
        count = 1;
        g = gGobjs[id];
        while (id != -1) {
            if (g->f26 != 5)
                break;
            gGOI[id].f48 = prev->f2;
            id = gGOI[g->f2].f30;
            prev = g;
            g = gGobjs[id];
            count++;
        }
        if (id != -1)
            iAssociateFireWithObject(count, prev);
    }
}

/* SF3 unit: init_i_object_associated_fire_object_model_check | iObjectAssociatedFireObjectModelCheck */
/* SF3 retail BIN/INIT.OVL +0x6484..+0x65E4: iObjectAssociatedFireObjectModelCheck (352 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iObjectAssociatedFireObjectModelCheck (SF2 twin): adds the object to its model key's fire list. Renamed labels: D_80168AA8->D_8016EDC8. */
/* iObjectAssociatedFireObjectModelCheck: Associated-fire model check: clears the object's fire index bits, finds the object's model key among the first (up to 7) keys of the fire table at 0x80168AA8 and adds the object to that key's list, else appends a new key and list (when fewer than 7) and bumps the count. */
void iObjectAssociatedFireObjectModelCheck(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Model { uint8_t pad00[0x10]; int32_t key; } *f8; } *obj)
{
    struct FireTab { int16_t count; int16_t pad; int32_t keys[7]; SfAddress lists[8]; };
    extern struct FireTab D_8016EDC8;
    int32_t n, i, c, lim;
    uint8_t add;

    obj->f1 &= 0x80;
    obj->f4 &= ~0xFF;
    obj->f4 &= 0xFFFF0FFF;
    lim = 7;
    c = D_8016EDC8.count;
    add = 1;
    if (c > lim)
        c = lim;
    n = c;
    for (i = 0; i < n; i++) {
        if (D_8016EDC8.keys[i] == obj->f8->key) {
            add = 0;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            EGSListAdd(&D_8016EDC8.lists[i], (uint32_t)obj);
            break;
        }
    }
    if (add) {
        if (D_8016EDC8.count < 7) {
            i = D_8016EDC8.count;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            D_8016EDC8.keys[i] = obj->f8->key;
            D_8016EDC8.lists[i] = 0;
            EGSListAdd(&D_8016EDC8.lists[i], (uint32_t)obj);
        }
        D_8016EDC8.count++;
    }
}

/* SF3 unit: init_i_object_beam_attach_flashlight_vehicle | iObjectBeamAttachFlashlightVehicle */
/* SF3 retail BIN/INIT.OVL +0x65E4: iObjectBeamAttachFlashlightVehicle. Ported from the SF2 recovered
 * src/recovered/overlay_init_round132.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iObjectBeamAttachFlashlightVehicle(uint8_t *object, uint8_t *source)
{
    typedef struct ObjectRecord {
        uint8_t before[0x24];
        SfAddress handle;
        uint8_t after[76 - 0x28];
    } ObjectRecord;
    extern uint8_t *InitCallee_80026274(int32_t size);
    extern void InitCallee_80017A80(uint8_t *beam);
    extern void InitCallee_80047984(uint8_t *object, int32_t kind);
    extern void InitCallee_800247A4(uint8_t *value);
    extern void InitCallee_8002497C(SfAddress a, SfAddress b);
    extern SfAddress InitGlobal_80121BFC;
    uint8_t *handle = InitCallee_80026274(8);
    uint8_t *beam = InitCallee_80026274(0x50);
    *(SfAddress *)handle = (SfAddress)(uintptr_t)beam;
    InitCallee_80017A80(beam);
    *(uint32_t *)(*(SfAddress *)handle + 4) |= 2;
    ((ObjectRecord *)(uintptr_t)InitGlobal_80121BFC)[*(int16_t *)(object + 2)].handle =
        (SfAddress)(uintptr_t)handle;
    object[0] |= 2;
    InitCallee_80047984(object, 2);
    InitCallee_800247A4((uint8_t *)(uintptr_t)(*(SfAddress *)handle + 8));
    {
        SfAddress beamAddress = *(SfAddress *)handle;
        SfAddress sourceAddress = *(SfAddress *)(source + 8);
        InitCallee_8002497C(*(SfAddress *)(beamAddress + 8),
                             *(SfAddress *)(sourceAddress + 0xC));
    }
    *(uint32_t *)(handle + 4) &= 0xFFFEFFFF;
    source[0] |= 2;
    *(uint16_t *)(handle + 4) = *(uint16_t *)(source + 2);
}

/* SF3 unit: i_finish_beam_init | iFinishBeamInit */
/* iFinishBeamInit: ported from SF2 src/recovered/overlay_init_sweep.c (iFinishBeamInit, SF2 0x8015EF1C, 872 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 INIT twin. */
#include "sf2/recovered.h"

/* INIT.OVL 0x66A4, after iObjectBeamAttachFlashlightVehicle, as iFinishBeamInit
 * follows it in the January 17 prototype map. Links a beam to its flashlight
 * vehicle and copies the vehicle frame onto the beam and its partner. */
void iFinishBeamInit(uint8_t *arg0) {
    struct BeamGobjHdr_ { uint8_t b0; uint8_t b1; int16_t id; };
#define INFO(i) (gameObjectsInfo + (i) * 0x4C)
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void iObjectBeamAttachFlashlightVehicle(uint8_t *, uint8_t *);
    extern int32_t ObjectMatchTwoToRefID(int32_t, int32_t, int32_t *, int32_t *, int32_t);
    extern uint8_t *ObjectMatchToRefID(int32_t, int32_t);
    uint8_t *s0;
    uint8_t *s2;
    uint8_t *s1p;
    uint8_t *m;
    int32_t idx;
    int32_t s1;
    int16_t id;
    uint8_t s4;
    int32_t sp18;
    int32_t sp1C;

    id = *(int16_t *)(arg0 + 2);
    idx = *(int32_t *)(INFO(id) + 0x30);
    if (idx != -1) {
        s0 = (uint8_t *)gGobjArray[idx];
        *(int16_t *)(INFO(idx) + 0x48) = id;
        if (s0[0x26] == 14) {
            if (*(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) != -1) {
                return;
            }
            s1 = *(int32_t *)(INFO(*(int16_t *)(s0 + 2)) + 0x30);
            if (s1 == -1) {
                return;
            }
            s2 = (uint8_t *)gGobjArray[s1];
            s4 = s2[0x26];
            if (s4 != 7) {
                return;
            }
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
            if (s2[1] & 0x80) {
                iObjectBeamAttachFlashlightVehicle(arg0, s2);
                {
                int32_t val = **(int32_t **)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                *(int32_t *)(INFO(*(int16_t *)(s2 + 2)) + 0x30) = val;
                }
            }
            sp18 = *(int16_t *)(s0 + 2);
            if (ObjectMatchTwoToRefID(s1, *(uint8_t *)(INFO(((struct BeamGobjHdr_ *)s0)->id) + 0x2A), &sp18, &sp1C, 0) & 0xFF) {
                s1p = (uint8_t *)gGobjArray[sp1C];
                m = ObjectMatchToRefID(*(int16_t *)(s1p + 2), 9);
                if (*(int16_t *)(m + 2) != *(int16_t *)(s1p + 2)) {
                    *(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) = *(int16_t *)(m + 2);
                    *(int16_t *)(INFO(*(int16_t *)(m + 2)) + 0x48) = *(int16_t *)(arg0 + 2);
                    *(int16_t *)(INFO(*(int16_t *)(s1p + 2)) + 0x48) = *(int16_t *)(m + 2);
                    if (s2[0x26] == s4) {
                        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(m + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
                        if (s2[1] & 0x80) {
                            {
                            int32_t val = *(int32_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                            *(int32_t *)(INFO(*(int16_t *)(m + 2)) + 0x24) = val;
                            }
                            m[0] |= 2;
                        }
                    }
                }
            }
        } else if (s0[0x26] == 11) {
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s0 + 8) + 0xC)));
        }
    }
#undef INFO
}

/* SF3 unit: init_i_finish_door_init | iFinishDoorInit */
/* SF3 retail BIN/INIT.OVL +0x6AD8. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void iFinishDoorInit(uint8_t *object)
{
    uint8_t *info;
    int16_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    int32_t count = 1;
    if (link != -1) {
        SfAddress *gobjs = gGobjArray;
        info = gameObjectsInfo;
        do {
            uint8_t *gobj = (uint8_t *)(uintptr_t)gobjs[link];
            uint8_t *entry = (uint8_t *)(link * 76 + (uintptr_t)info);
            if (entry[42] == 91) {
                *(int16_t *)(info + *(int16_t *)(object + 2) * 76 + 72) = link;
                return;
            }
            if (gobj != 0 && gobj[38] != 8) {
                return;
            }
            if (++count >= 3) {
                return;
            }
            link = *(int32_t *)(entry + 48);
        } while (link != -1);
    }
}

/* SF3 unit: init_function_06d28 | InitFunction_06D28 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x6D28. Recovered from an m2c draft (bulk sweep near-miss refinement); the name is a
 * placeholder. Object state setup: mode byte 0x10, init callee, set flag bit 3 of the attached record, then for
 * action 0x4E copy the object's gameObjectsInfo half (+0x4A, default 1) into byte +1, or for 0x4F run the
 * 0x80169448 init step. */
#include "sf2/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_80169448(uint8_t *object, int32_t one);

void InitObjectActionState(uint8_t *object, int32_t action)
{
    int16_t value;
    int8_t count;

    object[0x26] = 0x10;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    (*(uint8_t **)(object + 8))[8] |= 8;
    if (action == 0x4E) {
        value = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x4A);
        count = 1;
        if (value)
            count = value;
        object[1] = count;
    } else if (action == 0x4F) {
        InitCallee_80169448(object, 1);
    }
}

/* SF3 unit: init_elevator_obj_init | ELEVATORObjInit iFinishElevatorDoorsInit */
/* iFinishElevatorDoorsInit and ELEVATORObjInit: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT
 * +0x6E74/+0x6F4C, 216 + 368 bytes; SF2 main 7e9def8) onto SF3 INIT +0x6EB0/+0x6F88; bodies unchanged. They share
 * one .text, since the 216-byte routine is followed directly by ELEVATORObjInit. */
#include "sf2/recovered.h"

/* iFinishElevatorDoorsInit: January SYPHON.MAP name. Walks the chained door objects of an elevator and marks each
 * linked door as closed and hidden. */
void iFinishElevatorDoorsInit(uint8_t *obj) {
    typedef struct { uint8_t b0 : 1; uint8_t r0 : 7; uint8_t count : 7; uint8_t flag : 1; } ElevatorDoorBits;
    int32_t i;
    uint8_t *o, *p;
    i = *(int16_t *)(obj + 2);
    for (i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30); i != -1; i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30)) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] != 8 || !(o[1] & 0x80)) break;
        ((ElevatorDoorBits *)o)->b0 = 1;
        ((ElevatorDoorBits *)o)->count = 0;
        (*(uint8_t **)(o + 8))[0xA] |= 0x40;
    }
}

/* ELEVATORObjInit: January SYPHON.MAP name. Sets object type 0xC, initialises the model and path when present, and
 * records the path point count in byte +1. */
void ELEVATORObjInit(uint8_t *obj) {
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(uint8_t *, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern int32_t PathGetNumPoints(uint8_t *);
    
    obj[0x26] = 0xC;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        (*(uint8_t **)(obj + 8))[0xB] &= 0xFE;
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10) + 0x14) = 0xA6;
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(uint8_t **)(obj + 8) + 0xC, 0);
        PathSetupEX(obj, 1);
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
            PathSetPositionToPoint(obj, 0);
            obj[1] &= 0x80;
            obj[1] |= (obj[1] & 0x80) ? (PathGetNumPoints(obj) & 0x7F) : 1;
            goto store;
        }
    }
    obj[1] &= 0x7F;
store:
    *(int32_t *)(obj + 4) = 0;
    obj[0] &= 0x45;
    obj[0x27] |= 4;
}

/* SF3 unit: init_fireobj_init | FIREObjInit */
/* SF3 retail BIN/INIT.OVL +0x70F8: FIREObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round119.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void FIREObjInit(uint8_t *object)
{
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    extern void InitCallee_80169448(uint8_t *object, int32_t mode);
    extern void InitCallee_800F95CC(SfAddress first, SfAddress second);
    extern SfAddress InitGlobal_80121BFC;
    extern SfAddress InitGlobal_80121C00;
    uint8_t *inner;
    int32_t next;
    SfAddress partner;
    uint8_t second_flags;
    uint8_t first_flags;
    int32_t id;
    object[0x26] = 5;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[0x0B] |= 0x10;
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[0x0B] |= 0x80;
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[8] |= 8;
    second_flags = *(volatile uint8_t *)(object + 1);
    first_flags = *(volatile uint8_t *)object;
    id = *(int16_t *)(object + 2);
    *(SfAddress *)(object + 4) = 0;
    second_flags &= 0x80;
    first_flags &= 0xBF;
    object[0] = first_flags;
    object[1] = second_flags;
    next = *(int32_t *)(uintptr_t)(InitGlobal_80121BFC + id * 76 + 0x30);
    if (next != -1)
        partner = *(SfAddress *)(uintptr_t)(InitGlobal_80121C00 + next * 4);
    else
        partner = 0;
    if (partner && *(uint8_t *)(uintptr_t)(partner + 0x26) == 7) {
        *(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) = -1;
        object[0x27] |= 2;
    } else {
        object[0x27] &= 0xFD;
    }
    InitCallee_80169448(object, 1);
    {
        SfAddress outer = *(SfAddress *)(object + 8);
        SfAddress child = *(SfAddress *)(uintptr_t)(outer + 0x0C);
        InitCallee_800F95CC(child, child);
    }
}

/* SF3 unit: init_glassobj_init | GLASSObjInit */
/* SF3 retail BIN/INIT.OVL +0x7418: GLASSObjInit (616 bytes). The name follows the SF2
 * prototype SYPHON.MAP order (GENObjInit, GLASSObjInit, iObjectHelicopterAttachRotor),
 * which matches the SF3 layout; the body was recovered from an m2c draft for SF3.
 * Retail places iObjectHelicopterAttachRotor directly after it with no padding; compiled
 * together with helicopter_attach_rotor.c, finish_helicopter_init.c and
 * init_helicopterobj_init.c, the whole 0x7418-0x7868 allocation (1104 bytes) is exact. */
#include "sf3/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_8009B464(uint8_t *box);
extern uint8_t InitCallee_8016946C(SfAddress object, uint8_t value);
extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t mode);
extern void InitCallee_801644AC(uint8_t *object, int32_t x, int32_t y, int32_t z);
extern uint8_t InitGlobal_8012FB0C[];

void GLASSObjInit(uint8_t *object, int32_t mode)
{
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    object[0x26] = (mode == 0x61) ? 3 : (mode == 0x29) ? 0xF : 0xE;
    *(int32_t *)(object + 0x10) = 0;
    object[0] &= 0x35;
    object[1] &= 0x7F;
    if ((uint32_t)(mode - 0x26) >= 2 && mode != 0x28) {
        if (mode != 0x24) {
            object[0] &= 0xFE;
            if ((uint32_t)(mode - 0x2B) < 2 || mode == 0x25) {
                InitCallee_8009B464(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3A) = 0x180;
                if (mode != 0x2B) {
                    InitCallee_8016946C((SfAddress)object, 0);
                }
            } else if (mode == 0x29) {
                InitCallee_8009B464(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3A) = 0x180;
            } else if (mode == 0x61) {
                (*(uint8_t **)(object + 8))[9] = 0x40;
                object[1] |= 0x80;
            }
        } else {
            object[0] |= 1;
            *(int32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
            (*(uint8_t **)(object + 8))[9] = 0x17;
        }
    } else {
        object[0] |= 1;
        *(int32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
        (*(uint8_t **)(object + 8))[9] = 0x15;
        object[0x24] |= 0x20;
    }
    if (((*(uint8_t **)(object + 8))[0xA] & 8) || object[0x26] == 0xF) {
        object[0x24] |= 0x80;
    } else {
        object[0x24] &= 0x7F;
    }
    InitCallee_8004E24C(object, InitGlobal_8012FB0C, 0);
    if (mode == 0x61 && !((*(uint8_t **)(object + 8))[0xA] & 8)) {
        object[0] |= 1;
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    }
    InitCallee_801644AC(object, 0x20, 0x10, 0x20);
}

/* SF3 unit: init_helicopterobj_init | HELICOPTERObjInit */
/* SF3 retail BIN/INIT.OVL +0x7750: HELICOPTERObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round129.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void HELICOPTERObjInit(uint8_t *object, int32_t mode)
{
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t mode);
    extern int32_t InitCallee_80164824(uint8_t *object);
    extern void InitCallee_8002DA48(uint8_t *value, int32_t zero);
    extern void InitCallee_80068D78(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_8003A5F4(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_800923E8(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t extra);
    extern void InitCallee_80164DFC(uint8_t *object);
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    object[0x26] = 0x11;
    *(SfAddress *)(object + 0x10) = 0;
    InitCallee_8004E24C(object, (void *)(uintptr_t)*(SfAddress *)(object + 0x14), 3);
    object[0x24] = (object[0x24] | 0x10) & 0x7F;
    object[0] &= 0x17;
    if ((uint8_t)InitCallee_80164824(object) != 0) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
    }
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
    InitCallee_80068D78(object, 0, 0, 0, 0);
    InitCallee_8003A5F4(object, 0xA000, 1);
    InitCallee_800923E8(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         -1, 0x800, -1, 0xC00);
    if (mode == 0x2D) InitCallee_80164DFC(object);
}

/* SF3 unit: init_imageobj_init | IMAGEObjInit */
/* SF3 retail BIN/INIT.OVL +0x7868: IMAGEObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round120.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void IMAGEObjInit(uint8_t *object, int32_t mode, int32_t option)
{
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t zero);
    extern uint8_t InitGlobal_8012FB0C;
    SfAddress inner;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    object[0x26] = 0;
    InitCallee_8004E24C(object, &InitGlobal_8012FB0C, 0);
    *(SfAddress *)(object + 0x10) = 0;
    object[0] &= 0x7F;
    if (mode != 0x2F || option != 1) {
        *(uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 8) &= 0xF7;
        object[0x24] |= 0x80;
    } else {
        inner = *(SfAddress *)(object + 8);
        *(uint8_t *)(uintptr_t)(inner + 8) |= 8;
    }
}

/* SF3 unit: init_interact_obj_init | INTERACTObjInit */
/* SF3 retail BIN/INIT.OVL +0x7930..+0x7BB0: INTERACTObjInit (640 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* INTERACTObjInit (SF2 twin, size differs): INTERACT object init per interact type. */
void INTERACTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t f0[8]; uint8_t f8; uint8_t f9; } *anim; uint8_t pad0c[0xc]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; } *obj, int32_t type)
{
    struct GOI { int32_t def; uint8_t pad04[0x48]; };
    struct GMI { int32_t f0; uint8_t *name; uint8_t pad08[0xc]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int16_t D_80121D5C;
    extern int16_t D_80121D68;
    extern uint8_t D_8012FB0C[];
    extern void func_80161B70(int16_t id, int32_t a);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);

    if (*gGMI[gGOI[obj->f2].def].name != 0)
        func_80161B70(obj->f2, 0);
    obj->f26 = 0x12;
    obj->f1 = 0;
    obj->f0 &= 0xC3;
    if (type == 0xB) {
        obj->anim->f9 = 0x40;
        obj->f1 = 0x21;
        if (D_80121D5C == -1)
            D_80121D5C = obj->f2;
        TargetInitGobj(obj, D_8012FB0C, 0);
        obj->f27 |= 2;
    } else if (type == 0x6B) {
        obj->anim->f9 = 0x40;
        obj->f0 = 0xFF;
        obj->f1 = 0x24;
        if (D_80121D68 == -1) {
            D_80121D68 = obj->f2;
            SysPostMessage(27, 3, obj->f2, obj->f2, 0, 0, 0, 0);
        }
        TargetInitGobj(obj, D_8012FB0C, 0);
        obj->f27 |= 2;
    } else if (type == 0xC) {
        TargetInitGobj(obj, D_8012FB0C, 0);
        obj->f24 |= 0x80;
    } else if (type == 0x6B) {
        obj->f1 = 0x24;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x77) {
        obj->f1 = 0x22;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x67) {
        obj->f1 = 0x19;
        obj->target->f8 = 0x7FFF;
    } else {
        if (*gGMI[gGOI[obj->f2].def].name != 0)
            obj->anim->f9 = 0x40;
        obj->target->f8 = 0x7FFF;
    }
}

/* SF3 unit: init_i_finish_beacon_light_init | iFinishBeaconLightInit */
/* SF3 retail BIN/INIT.OVL +0x7BB0: iFinishBeaconLightInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round77.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iFinishBeaconLightInit(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    extern SfAddress initObjects_80121C00;
    extern void InitCallee_8002DA48(uint8_t *frame, SfAddress other);
    int32_t id = *(int16_t *)(object + 2);
    uint8_t *table = (uint8_t *)(uintptr_t)initTable_80121BFC;
    int16_t linkedId = *(int16_t *)(table + id * 76 + 0x48);
    uint8_t *linked;
    uint8_t *entry;
    SfAddress frame;
    if (linkedId == -1) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(linkedId * 76 + (SfAddress)(uintptr_t)table);
    if (entry[0x2A] != 0x72) {
        return;
    }
    linked = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(initObjects_80121C00 + linkedId * 4);
    frame = *(SfAddress *)(linked + 8);
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(frame + 0xC), 0);
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        *(SfAddress *)(uintptr_t)(*(SfAddress *)(linked + 8) + 0xC));
}

/* SF3 unit: init_init_function_07d24 | InitFunction_07D24 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x7C6C: InitFunction_07D24. Ported from the SF2 recovered
 * src/recovered/overlay_init_round26.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitLightBlink(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry;
    int32_t value;
    object[0] |= 0x21;
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    value = *(int16_t *)(entry + 0x4A);
    if (value != 0) {
        object[1] = (object[1] & 0x80) | (value & 0x7F);
    } else {
        *(int16_t *)(entry + 0x4A) = 0x14;
        object[1] = (object[1] & 0x80) | 0x14;
    }
}

/* SF3 unit: init_light_obj_init | LIGHTObjInit */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x7CE0..+0x7ED4: LIGHTObjInit (500 bytes); the assembler pads its .text to 512 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* LIGHTObjInit (SF2 twin): LIGHT object init (GOBJ type 4, path setup, boxes, blink setup). Renamed labels: D_8012C7D8->D_8012FB0C, func_8015BB50->func_80161B70. */
/* LIGHTObjInit: LIGHT object init: creates the GOBJ (type 4), flags the model master and animation, runs PathSetupEX, then per light type makes the maximum box and/or runs the blink setup (InitFunction_07D24) or marks the object, sets the target state, and makes the minimum box. */
void LIGHTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t pad00[8]; uint8_t f8; uint8_t f9; uint8_t fa; uint8_t fb; uint8_t pad0c[4]; struct Master { uint8_t pad00[0x28]; int32_t f28; } *master; uint8_t pad14[4]; int32_t f18; } *anim; uint8_t pad0c[4]; int32_t f10; uint8_t pad14[4]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; } *obj, int32_t type)
{
    extern uint8_t D_8012FB0C[];
    extern void func_80161B70(int16_t id, int32_t a);
    extern void PathSetupEX(struct Gobj *obj, int32_t a);
    extern void ObjectMakeMaximumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void ObjectMakeMinimumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void InitLightBlink(struct Gobj *obj);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);

    func_80161B70(obj->f2, 0);
    obj->f26 = 4;
    obj->f10 = 0;
    obj->anim->master->f28 |= 0x100000;
    obj->anim->f18 = 0;
    obj->anim->f9 = 0x17;
    obj->anim->fb |= 0x80;
    obj->f0 |= 0x12;
    obj->f0 &= 0x1E;
    obj->f1 &= 0x7F;
    PathSetupEX(obj, 0);
    obj->f24 &= 0x7F;
    if (type == 0x3F || type == 0x62 || type == 0x63 || type == 0x38 || type == 0x36 || type == 0x39) {
        obj->f24 |= 8;
        ObjectMakeMaximumBox(obj, 0x40, 0x40, 0x20);
        if (type == 0x38 || type == 0x39)
            InitLightBlink(obj);
    } else if (type == 0x37 || type == 0x80) {
        InitLightBlink(obj);
    } else if (type == 0x3B || type == 0x3C || type == 0x35) {
        obj->f24 |= 0x80;
    }
    if (type != 0x63 && type != 0x39 && type != 0x3E) {
        TargetInitGobj(obj, D_8012FB0C, 0);
    } else {
        obj->target->f8 = 0x7FFF;
        if (type == 0x3E) {
            obj->anim->f8 |= 8;
            obj->f0 &= 0xEF;
        }
    }
    ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x20);
}

/* SF3 unit: init_function_07f8c | InitFunction_07F8C */
#include "sf3/init_names.h"
/* SF3 INIT +0x7ED4: ported from SF2 src/recovered/overlay_init_sweep.c (InitFunction_07F8C) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: InitCallee_8015BB50->InitCallee_80161B70. */
#include "sf2/recovered.h"

/* INIT offset 0x7F8C (no map name). Clears the object's type and state
 * words, sets its health word to 0x7FFF and negates five of its
 * gameObjectsInfo fields. */
void InitResetAndMirrorObject(uint8_t *gobj)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    int16_t index;

    index = *(int16_t *)(gobj + 2);
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + index * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_80161B70(index, 0);
        *(*(uint8_t **)(gobj + 8) + 8) |= 8;
    }
    gobj[0x26] = 0;
    *(int32_t *)(gobj + 0x10) = 0;
    gobj[0] &= 0xED;
    *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12);
    *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C) = -*(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C);
}

/* SF3 unit: init_function_08140 | InitFunction_08140 */
#include "sf3/init_names.h"
/* SF3 INIT +0x8088: ported from SF2 src/recovered/overlay_init_sweep.c (InitFunction_08140) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* INIT.OVL 0x8140: attaches a flashlight gobj to its holder, copying the
 * holder frame into both objects and refreshing the flashlight frame. */
void InitAttachFlashlight(uint8_t *gobj)
{
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(uint8_t *gobj, SfAddress src);
    int16_t index;
    int32_t link;
    int32_t parent;
    uint8_t *other;
    uint8_t *owner;
    uint32_t *light;

    index = *(int16_t *)(gobj + 2);
    link = *(int32_t *)(gameObjectsInfo + index * 0x4C + 0x30);
    if (link == -1) {
        return;
    }
    other = (uint8_t *)gGobjArray[link];
    if (other[0x26] != 0xE) {
        return;
    }
    
    *(int16_t *)(gameObjectsInfo + link * 0x4C + 0x48) = index;
    parent = *(int32_t *)(gameObjectsInfo + link * 0x4C + 0x30);
    if (parent != -1) {
        owner = (uint8_t *)gGobjArray[parent];
        if (owner[0x26] != 7) {
            return;
        }
        *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x48) = *(uint16_t *)(owner + 2);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(other, *(SfAddress *)(*(uint8_t **)(owner + 8) + 0xC));
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(gobj, *(SfAddress *)(*(uint8_t **)(owner + 8) + 0xC));
        light = *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24);
        EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
        if (owner[1] & 0x80) {
            return;
        }
    } else {
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(other + 8) + 0xC), 0);
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(uint8_t **)(gobj + 8) + 0xC), *(SfAddress *)(*(uint8_t **)(other + 8) + 0xC));
        light = *(uint32_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24);
        EGSDisplayFlashlightFrame(light, *(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xC), 0);
    }
    light[1] |= 2;
}

/* SF3 unit: init_nightvisionobj_init | InitFunction_082C4 NIGHTVISIONObjInit */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x82C4 and +0x8478: one 464-byte .text.
 * +0x8478 NIGHTVISIONObjInit is ported from the SF2 recovered src/recovered/overlay_init.c
 * (zm2283145/Syphon-Filter-2-Decomp-Project, MIT); name from SF2 (prototype SYPHON.MAP).
 * +0x82C4 was recovered from an m2c draft; its name is a placeholder. */
#include "sf2/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t zero);
extern void InitCallee_8002DA48(SfAddress frame, int32_t zero);
extern void InitCallee_80068D78(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
extern void InitCallee_8003A5F4(uint8_t *object, int32_t a, int32_t b);
extern void InitCallee_800923E8(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
extern void InitCallee_80166BEC(SfAddress unused, uint8_t *light, uint32_t value);
extern void InitCallee_80017AD4(uint32_t *light, SfAddress frame, uint8_t enabled);
extern uint8_t InitGlobal_8012FB0C;

void InitFlashlightObject(uint8_t *object, int32_t mode)
{
    uint8_t *light;
    uint8_t *inner;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    object[0x26] = 0xB;
    InitCallee_8004E24C(object, &InitGlobal_8012FB0C, 0);
    *(SfAddress *)(object + 0x10) = 0;
    if (mode != 0x40) {
        *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0x18) = 0;
        *(int8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x17;
        object[0] &= 0xDF;
        InitCallee_8002DA48(*(SfAddress *)(object + 8) + 0xC, 0);
    } else {
        inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
        inner[8] |= 8;
        object[0] |= 0x20;
        *(int32_t *)(object + 4) = (*(int32_t *)(object + 4) & ~0xFF) | 0x12;
    }
    object[1] = 0;
    object[0] = (object[0] | 3) & 0xB7;
    InitCallee_80068D78(object, 0, 0, 0, 0);
    InitCallee_8003A5F4(object, 0x800, 1);
    InitCallee_800923E8(object, *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0xC) + 4), 0x666, 0x1000, 0x800, 0);
    light = (uint8_t *)(uintptr_t)EGSMemMalloc(0x50);
    *(uint8_t **)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x24) = light;
    InitCallee_80166BEC((SfAddress)object, light, 0xFF);
    InitCallee_80017AD4((uint32_t *)light, *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
    if (mode != 0x40)
        *(int32_t *)(light + 4) |= 2;
}

void NIGHTVISIONObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNightVisionGobjID;
    gNightVisionGobjID = id;
    gobj[0x27] = 0;
    gobj[0x24] &= 0xFD;
}

/* SF3 unit: init_nightvisionstringsobj_init | NIGHTVISIONSTRINGSObjInit */
/* SF3 retail BIN/INIT.OVL +0x8494: NIGHTVISIONSTRINGSObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void NIGHTVISIONSTRINGSObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNPCNightVisionStringsGobjID;
    gNPCNightVisionStringsGobjID = id;
    gobj[0x27] = 0;
}

/* SF3 unit: init_function_08534 | InitFunction_08534 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x8534 (runtime 0x80166EAC). Offset placeholder
 * name; no SF1/SF2 name is attested. Sets gobj byte +1 from the record
 * table's low 6 bits, or from model data +0xE4 for the two player gobjs, then
 * ORs in 0x40 when the inlined predicate holds. Rebuilt from SF3 retail. */
typedef struct Rec { char pad0[0x24]; unsigned short lo6:6; unsigned short b6:8; unsigned short b14:1; unsigned short b15:1; char pad26[4]; unsigned char kind; char pad2b[0x21]; } Rec;
typedef struct Gobj { char pad0; unsigned char f1; short id; char pad4[0x1C]; char *p20; } Gobj;
extern Gobj *D_8012D79C;
extern Gobj *D_8012DD30;
extern Rec *D_80121BFC;
static inline unsigned char is_special(Gobj *g) {
    int r = 0;
    if (g == D_8012D79C || g == D_8012DD30 || (D_80121BFC[g->id].kind != 0x41 && D_80121BFC[g->id].b14))
        r = 1;
    return r;
}
void InitObjectTypeBits(Gobj *g) {
    if (g == D_8012D79C || g == D_8012DD30)
        g->f1 = *(int *)(g->p20 + 0xE4);
    else
        g->f1 = D_80121BFC[g->id].lo6;
    if (is_special(g))
        g->f1 |= 0x40;
}



/* SF3 unit: init_sf_func_80160f74 | sf_func_80160F74 */
/* SF3 INIT +0x8644: ported from SF2 src/recovered/overlay_sweep_round8.c (sf_func_80160F74) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* Creates the animated model for a gobj from a level model name and its X-prefixed variant, places it at the object
 * start position and matrix, and attaches the secondary model when present. */
void sf_func_80160F74(int16_t id, char *name) {
    extern void EGSFrameSetRotationMatrix(void *, int32_t, void *);
    extern void EGSFrameUpdateHierarchy(void *);
    extern void EGSAnimSimpleCreate(int32_t, uint8_t *, int32_t, uint8_t **);
    extern void LevelGetGameObjectStartPosition(int32_t, SfVector3Words12 *);
    extern void LevelGetGameObjectMatrix(int32_t, void *);
    uint8_t *obj = (uint8_t *)gGobjArray[id];
    char buf[0x10];
    int32_t m[8];
    SfOffset4 pos;
    uint32_t model, model2;
    uint8_t *anim;
    strcpy(buf, name);
    buf[0] = 'X';
    LevelGetModel((uint32_t)name, &model);
    LevelGetModel((uint32_t)buf, &model2);
    if (model != 0) {
        uint8_t *info = gameObjectsInfo + id * 0x4C;
        *(int32_t *)(info + 0x24) = 0;
        EGSAnimSimpleCreate(model, info + 4, 0x4010000, &anim);
        if (anim != 0) {
            uint8_t *frame;
            *(int32_t *)(anim + 0x18) = 0;
            anim[9] = 0x11;
            frame = *(uint8_t **)(anim + 0xC);
            *(int16_t *)(anim + 0x14) = id + 0x2000;
            LevelGetGameObjectStartPosition(id, (void *)&pos);
            EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
            LevelGetGameObjectMatrix(id, m);
            EGSFrameSetRotationMatrix((void *)frame, 0, (void *)m);
            EGSFrameUpdateHierarchy((void *)frame);
        }
    } else {
        anim = 0;
    }
    *(uint8_t **)(obj + 8) = anim;
    if (anim != 0 && model2 != 0) {
        *(int32_t *)(*(uint8_t **)(anim + 0x10) + 0x24) = model2;
        (*(uint8_t **)(obj + 8))[0xA] |= 8;
    }
    *(uint8_t **)(obj + 0x18) = gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x38;
}

/* SF3 unit: init_i_finish_weapon_crate_init | iFinishWeaponCrateInit */
/* SF3 retail BIN/INIT.OVL +0x87FC. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void iFinishWeaponCrateInit(uint8_t *object, int32_t kind)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void UseObjectTeleportCameraSetup(uint8_t *object);
    extern void EGSAnimShowDetailDef(SfAddress anim);
    int16_t first;
    int16_t second;
    int32_t model;
    if (kind != 71) {
        UseObjectTeleportCameraSetup(object);
    } else {
        *(int32_t *)(object + 4) = -1;
    }
    PickupSetDataIDs(object[1], (uint16_t *)&first, (uint16_t *)&second);
    if (second == 0) {
        if (first != 0) {
            return;
        }
        object[0] |= 0x20;
        model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76);
        if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0
            && (((uint8_t *)(uintptr_t)*(SfAddress *)(object + 8))[10] & 8)) {
            EGSAnimShowDetailDef(*(SfAddress *)(object + 8));
        }
    } else if (first != 0) {
        object[1] &= ~0x40;
    }
}

/* SF3 unit: init_function_08924 | InitFunction_08924 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x8924..+0x89C4: InitFunction_08924 (160 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* InitFunction_08924 (offset placeholder; SF2 InitFunction_089DC): finish-init helper after iFinishWeaponCrateInit (linked type-10 chain). */
/* InitFunction_08924: Finish-init helper after iFinishWeaponCrateInit: follows the object's linked-object chain through gameObjectsInfo while each linked GOBJ exists and has type 10, giving each one the object's id at +0x48. Register hint (documented in source): more in $6. */
void InitLinkType10Chain(struct Obj { int16_t f0; int16_t f2; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    register uint8_t more __asm__("$6") = 1; /* register hint: retail keeps the continue flag in a2 (gameObjectsInfo in a3); emits no code */
    int32_t id = obj->f2;

    do {
        id = gGOI[id].f30;
        if (id != -1 && gGobjArray[id] != 0 && ((uint8_t *)gGobjArray[id])[0x26] == 10)
            gGOI[id].f48 = obj->f2;
        else
            more = 0;
    } while (more);
}

/* SF3 unit: init_pickup_obj_init | PICKUPObjInit */
/* SF3 INIT +0x89C4: ported from SF2 src/recovered/overlay_sweep_round8.c (PICKUPObjInit) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8012F624->D_80132B70, D_80158BA4->D_8015EC18, InitCallee_8015BB50->InitCallee_80161B70, func_8015E4E8->func_80164624, func_80160E64->func_80166EAC, func_80160F74->sf_func_80160F74. */
#include "sf2/recovered.h"

/* PICKUPObjInit: January SYPHON.MAP name. Sets object type 0xA, resolves the pickup data ids, and either initialises
 * the model or creates the weapon crate model by name. */
void PICKUPObjInit(uint8_t *obj, int32_t kind, int32_t subtype) {
    extern uint8_t *gameObjectsModelInfo;
    struct Gobj;
    struct InitObject5CAC;
    extern void func_80166EAC(struct Gobj *);
    extern void InitCallee_80161B70(int16_t, uint32_t);
    extern void func_80164624(struct InitObject5CAC *, int32_t);
    extern void sf_func_80160F74(int16_t id, char *name);
    extern uint8_t D_80132B70[][0x24];
    extern char D_8015EC18[];
    int16_t bit6;
    int16_t dataId;
    (void)subtype;
    bit6 = 0;
    dataId = 0;
    obj[0x26] = 0xA;
    if (*(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) != 0) {
        if (kind != 0x49) {
            func_80166EAC((struct Gobj *)obj);
            PickupSetDataIDs(obj[1], (uint16_t *)&bit6, (uint16_t *)&dataId);
        }
        *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) = 0;
    }
    if (kind != 0x47) {
        if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
            InitCallee_80161B70(*(int16_t *)(obj + 2), 0);
            (*(uint8_t **)(obj + 8))[9] = 0x40;
            func_80164624((struct InitObject5CAC *)obj, 0x60);
            if (kind == 0x49) {
                (*(uint8_t **)(obj + 8))[0xB] |= 0x40;
            }
        }
    } else {
        sf_func_80160F74(*(int16_t *)(obj + 2), dataId != 0 ? *(char **)D_80132B70[dataId] : D_8015EC18);
        if (bit6 == 1) {
            *(int16_t *)(*(uint8_t **)(obj + 8) + 0x16) = 0x40;
        }
    }
    obj[0] &= 0xDB;
    *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
}

/* SF3 unit: init_rotatingobj_init | ROTATINGObjInit */
/* SF3 retail BIN/INIT.OVL +0x8BA4: ROTATINGObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round128.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void ROTATINGObjInit(uint8_t *object)
{
    typedef struct EffectRecord {
        uint8_t pad[0x4A];
        int16_t effect;
        uint8_t tail[76 - 0x4C];
    } EffectRecord;
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t zero);
    extern void InitCallee_801644AC(uint8_t *object, int32_t a, int32_t b, int32_t c);
    extern void InitCallee_80068D78(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_8003A5F4(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_800923E8(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t zero);
    extern SfAddress InitGlobal_80121BFC;
    extern uint8_t InitGlobal_8012FB0C;
    int32_t effect = ((EffectRecord *)(uintptr_t)InitGlobal_80121BFC)[*(int16_t *)(object + 2)].effect;
    object[0x26] = 0;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    InitCallee_8004E24C(object, &InitGlobal_8012FB0C, 0);
    *(int16_t *)(*(SfAddress *)(object + 0x18) + 8) = 0x7FFF;
    object[0] &= 0x3F;
    if (effect == 0) {
        object[0] &= 0xFE;
    } else {
        object[0] |= 1;
    }
    *(uint8_t *)(*(SfAddress *)(object + 8) + 9) = 0x40;
    InitCallee_801644AC(object, 0x20, 0x20, 0x20);
    InitCallee_80068D78(object, 0, 0, 0, 0);
    InitCallee_8003A5F4(object, 0x800, 1);
    InitCallee_800923E8(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         0x666, 0x1000, 0x800, 0);
}

/* SF3 unit: init_function_08cb8 | InitFunction_08CB8 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x8CB8. Recovered from an m2c draft; the name is a placeholder.
 * Path-following object init: path setup and initial point, then either an attached
 * flashlight (mode 0x41), a hidden object (other modes) or the 0x72 variant. */
#include "sf2/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_80169448(uint8_t *object, int32_t one);
extern void InitCallee_8003AB20(uint8_t *object, int32_t point, int32_t *position);
extern void InitCallee_8002DA48(SfAddress frame, int32_t zero);
extern void InitCallee_80017A80(uint8_t *light);
extern void InitCallee_80017AD4(uint32_t *light, SfAddress frame, uint8_t enabled);
extern void InitCallee_80017AE8(uint32_t *light, uint32_t red, uint32_t green, uint32_t blue);
extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t zero);
extern uint8_t InitGlobal_8012FB0C;

void InitPathFollowingObject(uint8_t *object, int32_t mode)
{
    uint8_t *light;
    SfAddress path;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0x18) = 0;
    *(int8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x1C;
    object[0] = (object[0] | 2) & 0x3F;
    InitCallee_80169448(object, 1);
    path = *(SfAddress *)(object + 0xC);
    if (path != 0) {
        InitCallee_8003AB20(object, 0, (int32_t *)path);
        *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0xC) + 4) = -*(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0xC) + 4);
    }
    InitCallee_8002DA48(*(SfAddress *)(object + 8) + 0xC, 0);
    if (mode != 0x72) {
        if (mode == 0x41) {
            object[0x26] = 0xB;
            light = (uint8_t *)(uintptr_t)EGSMemMalloc(0x50);
            *(uint8_t **)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x24) = light;
            InitCallee_80017A80(light);
            InitCallee_80017AD4((uint32_t *)light, *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
            InitCallee_80017AE8((uint32_t *)light, 0x96, 0xC, 6);
            *(int32_t *)(light + 4) |= 2;
        } else {
            object[0x26] = 0;
            object[0x24] |= 0x80;
        }
        object[1] = (object[1] & 0x80) | 0xC;
    } else {
        object[0x26] = 0x12;
        object[0] = (object[0] & 0x5F) | 0x10;
        object[0x24] |= 0x80;
        object[0x27] |= 0x30;
    }
    InitCallee_8004E24C(object, &InitGlobal_8012FB0C, 0);
    *(SfAddress *)(object + 0x10) = 0;
}

/* SF3 unit: init_sneakfailobj_init | SNEAKFAILObjInit */
/* SF3 retail BIN/INIT.OVL +0x8E68: SNEAKFAILObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round106.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void SNEAKFAILObjInit(uint8_t *object, int32_t id)
{
    extern SfAddress InitGlobal_80121BFC;
    extern int16_t InitGlobal_8012237C;
    extern SfAddress InitGlobal_801222C0;
    extern int8_t InitGlobal_801222F0;
    extern void InitCallee_8002B608(int32_t a0, int32_t a1, int32_t a2, int32_t a3,
                                    int32_t a4, int32_t a5, int32_t a6, int32_t a7);
    int32_t value = *(int16_t *)(uintptr_t)(InitGlobal_80121BFC + id * 76 + 0x4A);
    int32_t selected = -1;
    InitGlobal_8012237C = id;
    if (value >= 0 && value < *(int32_t *)(uintptr_t)(InitGlobal_801222C0 + 0x18)) {
        selected = value;
    }
    InitGlobal_801222F0 = selected;
    object[0x27] = 0;
    object[0x24] &= 0xFD;
    InitCallee_8002B608(0x10, 5, InitGlobal_8012237C, InitGlobal_8012237C, 0, 0, 0, 0);
}

/* SF3 unit: init_sound_obj_init | SOUNDObjInit */
/* SF3 retail BIN/INIT.OVL +0x8F18..+0x9068: SOUNDObjInit (336 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SOUNDObjInit (SF2 twin): SOUND object init from the ambient-object sound table; type-20 default sound id 0x23 (SF2 0x29). Renamed labels: D_8016A3D0->D_801706F0. */
/* SOUNDObjInit: SOUND object init: clears +0x27, marks the object (+0x24 bit 2 set, bit 1 clear), looks its sound key up in the ambient-object sound table (0x8016A3D0) and copies the sound id and two bytes (or defaults for type 20), posts message 16/5 for type 127, and clears the mark when the key is not found. */
void SOUNDObjInit(struct Gobj { uint8_t pad00[0x24]; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; uint16_t f28; } *obj, int32_t id, int32_t type)
{
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    struct GOI { uint8_t pad00[0x4a]; int16_t f4a; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern LevelSoundSet D_801706F0;
    int32_t key;
    uint8_t found;
    int32_t i, n;

    key = gGOI[id].f4a;
    found = 0;
    obj->f27 = 0;
    obj->f24 = (obj->f24 & ~2) | 4;
    n = D_801706F0.count;
    for (i = 0; i < n; i++) {
        if (D_801706F0.info.ids[i] == key) {
            found = 1;
            if (type != 20) {
                obj->f28 = D_801706F0.info.ids2[i];
                obj->f26 = D_801706F0.info.a[i];
                obj->f25 = D_801706F0.info.b[i];
            } else {
                obj->f28 = 0x23;
                obj->f26 = 0;
                obj->f25 = 0;
            }
            if (type == 127)
                SysPostMessage(16, 5, id, id, 0, 0, 0, 0);
            break;
        }
    }
    if (!found)
        obj->f24 &= ~4;
}

/* SF3 unit: init_i_finish_elevator_switch_init | iFinishElevatorSwitchInit */
/* SF3 retail BIN/INIT.OVL +0x9068. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_b.c (MIT). */
#include "sf2/recovered.h"

void iFinishElevatorSwitchInit(uint8_t *object)
{
    extern SfAddress *gGobjArray;
    extern uint8_t *gameObjectsModelInfo;
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress target, SfAddress source);
    int32_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    if (link != -1) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[link];
        if (gobj[38] == 12) {
            int32_t model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76);
            if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0) {
                GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(SfAddress *)(object + 8) + 12,
                    *(SfAddress *)(uintptr_t)(*(SfAddress *)(gobj + 8) + 12));
            }
        }
    }
}

/* SF3 unit: init_switch_tgt_obj_init | SWITCHObjInit TGTObjInit */
/* SWITCHObjInit and TGTObjInit: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT +0x9208/+0x93C8,
 * 448 + 488 bytes; SF2 main 7e9def8) onto SF3 INIT +0x9148/+0x9308; bodies unchanged. They share one .text. */
#include "sf2/recovered.h"

/* SWITCHObjInit: January SYPHON.MAP name. Sets object type 0xD and the switch mode bits by kind, then registers switch
 * targets and the minimum collision box when a model exists. */
void SWITCHObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t *gameObjectsModelInfo;
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
#define HASMODEL(o) (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)((o) + 2) * 0x4C) * 0x14 + 4) != 0)
    if (HASMODEL(obj)) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
    }
    obj[0x26] = 0xD;
    obj[0] &= 0x5B;
    obj[1] &= 0xF8;
    if (type == 0x56 || type == 0x57 || type == 0x59) {
        obj[1] |= 2;
    } else {
        obj[1] |= 3;
    }
    obj[0] &= 0xEF;
    if (HASMODEL(obj)) {
        if (type == 0x5A) {
            TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
        } else {
            if (type == 0x55 || type == 0x58 || type == 0x59) {
                TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
            }
            obj[0x24] |= 0x80;
            *(int16_t *)(*(uint8_t **)(obj + 0x18) + 6) = *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
        }
        ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x10);
    }
#undef HASMODEL
}

/* TGTObjInit: January SYPHON.MAP name. Sets object type 3, registers the target, and applies per-kind movement,
 * physics, collision and display flags. */
void TGTObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
    obj[0x26] = 3;
    TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
    *(int32_t *)(obj + 0x10) = 0;
    obj[0] &= 0x37;
    ObjectMakeMinimumBox(obj, 0x10, 0x10, 0x10);
    PathSetupEX(obj, 0);
    if (type == 0x7B) {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7C) {
        MovementGobjInit(obj, 0, 0, 0, 0);
        PhysicsGobjBasicInit(obj, 0xAAA, 1);
        CollisionGobjBasicInit(obj, *(int32_t *)(*(uint8_t **)(obj + 0xC) + 4), 0x666, 0x1000, 0x800, 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x20 || type == 0x21) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x4A) == 1) {
            (*(uint8_t **)(obj + 8))[8] |= 8;
        } else {
            (*(uint8_t **)(obj + 8))[9] = 0x40;
        }
        obj[0x24] |= 0x80;
    } else if (type == 0x1F) {
        obj[0] &= 0xFD;
        obj[1] &= 0x80;
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7D) {
        obj[1] |= 0x80;
    } else if (type == 0x5D) {
        (*(uint8_t **)(obj + 8))[8] |= 8;
        obj[1] &= 0x80;
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
        }
    } else {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    }
}

/* SF3 unit: init_i_finish_vehicle_sub_part_init | iFinishVehicleSubPartInit */
/* SF3 retail BIN/INIT.OVL +0x94F0: iFinishVehicleSubPartInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round78.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iFinishVehicleSubPartInit(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    extern SfAddress initObjects_80121C00;
    extern void InitCallee_8002DA48(uint8_t *frame, SfAddress other);
    int32_t id = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(id * 76 + initTable_80121BFC);
    int32_t parentIndex = *(int32_t *)(entry + 0x30);
    uint8_t kind = entry[0x2A];
    uint8_t *parent;
    if (parentIndex == -1) {
        return;
    }
    parent = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(initObjects_80121C00 + parentIndex * 4);
    if (parent[0x26] != 7) {
        return;
    }
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        *(SfAddress *)(uintptr_t)(*(SfAddress *)(parent + 8) + 0xC));
    if (kind == 0x24) {
        SfAddress frame = *(SfAddress *)(object + 8);
        SfAddress linked = *(SfAddress *)(uintptr_t)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(linked + 0x28) |= 0x100000;
    }
}

/* SF3 unit: init_i_finish_vehicle_init | iFinishVehicleInit */
/* SF3 retail BIN/INIT.OVL +0x95C0: iFinishVehicleInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round60.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iFinishVehicleInit(uint8_t *object)
{
    extern uint8_t *InitCallee_80046BCC(int16_t id, int16_t category);
    extern void InitCallee_80167E68(uint8_t *other);
    extern SfAddress initTable_80121BFC;
    uint8_t *other;
    int16_t otherId;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) == 0x7FFF) {
        return;
    }
    other = InitCallee_80046BCC(*(int16_t *)(object + 2), 5);
    otherId = *(int16_t *)(other + 2);
    if (otherId == *(int16_t *)(object + 2)) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    *(int16_t *)(entry + 0x48) = otherId;
    InitCallee_80167E68(other);
}

/* SF3 unit: init_function_09648 | InitFunction_09648 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0x9648..+0x96BC: InitFunction_09648 (116 bytes); the assembler pads its .text to 128 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* InitFunction_09648 (offset placeholder): generic object init prologue (target, alert and flag setup). */
typedef struct {
    uint8_t flags;
    uint8_t pad01;
    int16_t id;
    uint32_t state;
    uint8_t pad08[8];
    int32_t f10;
    void *target;
    uint8_t pad18[12];
    uint8_t flags24;
    uint8_t alert;
} InitGobj;

void InitGenericObjectFlags(InitGobj *rt)
{
    extern void InitFunction_031F8();
    extern void TargetInitGobj();

    InitFunction_031F8(rt->id, 0);
    rt->alert = 170;
    TargetInitGobj(rt, rt->target, 3);
    rt->f10 = 0;
    rt->flags &= 0x95;
    rt->state &= ~0xF00;
    rt->flags24 |= 0x80;
}

/* SF3 unit: init_vehicle_object | VEHICLEObjInit */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/overlay_vehicle_init.c
 * (VEHICLEObjInit), blob ae9f7e63e000b0a45902f5ee846827d17b4a0d21.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

extern int16_t sf_level_index_8012E2C4;

void VEHICLEObjInit(uint8_t *object, int32_t unused, uint32_t options)
{
    extern void InitCallee_8015BB50(int32_t id, int32_t value);
    extern void TargetInitGobj(uint8_t *, void *, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, uint32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, uint32_t, int32_t, int32_t, int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(void *, int32_t);

    (void)unused;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    object[0x26] = 7;
    object[0x25] = 0xaa;
    TargetInitGobj(object, *(void **)(object + 0x14), 3);
    if (options & 1)
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;

    {
        register uint32_t keepMotion __asm__("$8") = 0xff00ffff;
        register uint8_t *pathObject __asm__("$4") = object;
        register int32_t pathMode __asm__("$5") = 1;
        register uint32_t state1 __asm__("$6");
        register uint32_t state0 __asm__("$2");
        register uint32_t state24 __asm__("$3");
        register uint32_t flagsMask __asm__("$7");
        register uint32_t flags __asm__("$2");
        register uint32_t toggle __asm__("$6");
        register uint32_t motionMode __asm__("$2");
        register uint32_t combined __asm__("$3");

        __asm__ ("" : "=r"(keepMotion), "=r"(pathObject), "=r"(pathMode)
                    : "0"(keepMotion), "1"(pathObject), "2"(pathMode) : "memory");
        state1 = object[1];
        state0 = object[0];
        state24 = object[0x24];
        __asm__ volatile ("" : "=r"(state1), "=r"(state0), "=r"(state24)
                             : "0"(state1), "1"(state0), "2"(state24));
        flagsMask = 0xfffff0ff;
        __asm__ volatile ("" : "=r"(flagsMask) : "0"(flagsMask) : "memory");
        *(uint32_t *)(object + 0x10) = 0;
        __asm__ ("" : "=r"(state0) : "0"(state0) : "memory");
        state0 &= 0x95;
        __asm__ ("" : "=r"(state0) : "0"(state0));
        object[0] = state0;
        flags = *(uint32_t *)(object + 4);
        __asm__ ("" : "=r"(flags), "=r"(state1) : "0"(flags), "1"(state1));
        state1 &= 0x80;
        __asm__ ("" : "=r"(state1) : "0"(state1));
        object[1] = state1;
        toggle = object[0];
        __asm__ ("" : "=r"(toggle), "=r"(state24) : "0"(toggle), "1"(state24));
        state24 |= 0x80;
        __asm__ ("" : "=r"(state24) : "0"(state24));
        object[0x24] = state24;
        __asm__ ("" : "=r"(flags) : "0"(flags) : "memory");
        flags &= flagsMask;
        __asm__ ("" : "=r"(flags) : "0"(flags));
        *(uint32_t *)(object + 4) = flags;
        motionMode = options & 4 ? 3 : 0;
        __asm__ ("" : "=r"(motionMode), "=r"(toggle) : "0"(motionMode), "1"(toggle) : "memory");
        motionMode <<= 16;
        combined = *(uint32_t *)(object + 4);
        object[0] = toggle & 0xef;
        combined &= keepMotion;
        combined |= motionMode;
        __asm__ ("" : "=r"(combined) : "0"(combined));
        *(uint32_t *)(object + 4) = combined;
        PathSetupEX(pathObject, pathMode);
    }
    if (*(uint32_t *)(object + 0xc) != 0) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7f;
        MovementGobjInit(object, 0, 0, 0, 0);
    }
    PhysicsGobjBasicInit(object, 0xa000, 1);
    CollisionGobjBasicInit(object, *(uint32_t *)(*(uint8_t **)(object + 0xc) + 4),
                           0x406, 0x800, -1, 0xc00);
    if ((object[1] & 0x80) ||
        !(*(uint16_t *)(gameObjectsInfo + (int32_t)*(int16_t *)(object + 2) * 76 + 74) & 2)) {
        (*(uint8_t **)(object + 8))[0xb] |= 0x40;
    } else {
        (*(uint8_t **)(object + 8))[8] |= 8;
    }
    if (sf_level_index_8012E2C4 != 11)
        *(uint32_t *)(gameObjectsInfo + (int32_t)*(int16_t *)(object + 2) * 76 + 48) = 0;
    GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(uint8_t **)(object + 8) + 12, 0);
    *(uint32_t *)(object + 4) &= 0xffff0fff;
}

/* SF3 unit: init_function_09924 | iFinishGobjInit */
#include "sf3/init_names.h"
#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x9924 (924 bytes): iFinishGobjInit, the SF2 name (January SYPHON.MAP) of the
 * counterpart called from FinishSettingUpGameObjects: dispatches the second-stage init for a gobj by object type (+0x26) and kind.
 * SF3 adds a kind 0x84 sub-part case and a kind 0x60 block that, in level 0xB, links the object's partner
 * gobj chain, flags both partners and registers their collision boxes.
 * The US level-11 chain is 26 -> 28 -> 27. The retail calls depend on the second link being present.
 * See verify_init_objects.py for the placement and constructor checks.
 * Fresh C from the SF3 disassembly, following the SF2 control flow. */
typedef struct SfGobjInfo {
    uint8_t opaque00[0x30];
    int32_t link_30;
    uint8_t opaque34[0x16];
    int16_t mode_4a;
} SfGobjInfo;

extern SfGobjInfo *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern int16_t D_8012E2C4;
extern uint16_t D_80122042;
extern uint16_t D_80122044;
extern void InitLinkType10Chain(uint8_t *obj);
extern void UseObjectTeleportCameraSetup(uint8_t *obj);
extern void iFinishWeaponCrateInit(uint8_t *obj, int32_t kind);
extern void iFinishDoorInit(uint8_t *obj);
extern void iFinishVehicleSubPartInit(uint8_t *obj);
extern void iFinishAssociatedFireInit(uint8_t *obj);
extern void iFinishBeamInit(uint8_t *obj);
extern void iFinishVehicleInit(uint8_t *obj);
extern void InitAttachFlashlight(uint8_t *obj);
extern void iFinishElevatorSwitchInit(uint8_t *obj);
extern void iObjMultiStateInit(uint8_t *obj);
extern void iFinishBeaconLightInit(uint8_t *obj);
extern void iFinishHelicopterInit(uint8_t *obj);
extern void iFinishElevatorDoorsInit(uint8_t *obj);
extern void func_8002DA48(uint32_t *frame, uint32_t parent);
extern int32_t func_80099D14(uint32_t gobj, uint8_t box, uint32_t data, uint8_t window);
struct SfCollisionBoxOwner12;
extern int32_t func_80099DC4(struct SfCollisionBoxOwner12 *obj, uint32_t a, uint32_t b, uint8_t c, uint8_t d);

void iFinishGobjInit(uint8_t *obj, int32_t kind)
{
    uint8_t *src;
    uint8_t *dst;
    int32_t link;

    if (kind == 0x49) {
        InitLinkType10Chain(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xA) {
        iFinishWeaponCrateInit(obj, kind);
    } else if (obj[0x26] == 8 && kind != 0xF) {
        iFinishDoorInit(obj);
    } else if (obj[0x26] == 0xE || kind == 0x20 || kind == 0x21) {
        iFinishVehicleSubPartInit(obj);
    } else if (obj[0x26] == 5) {
        iFinishAssociatedFireInit(obj);
    } else if (kind == 9) {
        iFinishBeamInit(obj);
    } else if (kind == 0x60 && gameObjectsInfo[*(int16_t *)(obj + 2)].mode_4a == 1 && D_8012E2C4 == 0xB) {
        link = gameObjectsInfo[*(int16_t *)(obj + 2)].link_30;
        src = gGobjArray[link];
        src[0x27] |= 1;
        func_8002DA48((uint32_t *)(*(uint8_t **)(src + 8) + 0xC), *(uint32_t *)(*(uint8_t **)(obj + 8) + 0xC));
        link = gameObjectsInfo[link].link_30;
        if (link != -1) {
            D_80122044 = link;
            dst = gGobjArray[link];
            func_8002DA48((uint32_t *)(*(uint8_t **)(dst + 8) + 0xC), *(uint32_t *)(*(uint8_t **)(src + 8) + 0xC));
            dst[0x27] |= 1;
        }
        gameObjectsInfo[*(int16_t *)(obj + 2)].link_30 = 0;
        D_80122042 = *(int16_t *)(src + 2);
        func_80099D14((uint32_t)(uintptr_t)dst, 1, 0, 0);
        func_80099DC4((struct SfCollisionBoxOwner12 *)dst, 1, 0, 1, 0);
        func_80099D14((uint32_t)(uintptr_t)src, 1, 0, 0);
        func_80099DC4((struct SfCollisionBoxOwner12 *)src, 1, 0, 1, 0);
    } else if (obj[0x26] == 7) {
        iFinishVehicleInit(obj);
    } else if (kind == 0x84) {
        iFinishVehicleSubPartInit(obj);
    } else if (kind == 0x40) {
        InitAttachFlashlight(obj);
    } else if (kind == 0x55) {
        iFinishElevatorSwitchInit(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xD || obj[0x26] == 0x12) {
        if (kind != 0x56 && kind != 0x5A) {
            UseObjectTeleportCameraSetup(obj);
        } else {
            *(int32_t *)(obj + 4) = -1;
        }
    } else if (kind == 0x29) {
        iObjMultiStateInit(obj);
    }
    if (kind == 0x63 || kind == 0x39) {
        iFinishBeaconLightInit(obj);
    } else if (kind == 0x2D || kind == 0x6A) {
        iFinishHelicopterInit(obj);
    } else if (obj[0x26] == 0xC) {
        iFinishElevatorDoorsInit(obj);
    }
}

/* SF3 unit: init_cas_retail_tables | InitCasRetailTables */
#include <stdint.h>

typedef struct {
    int16_t index;
    uint8_t reserved[30];
} CasAnimEntry;

typedef struct {
    int16_t key;
    uint8_t reserved[18];
} CasSequenceEntry;

typedef struct {
    int16_t index, sequence;
    uint8_t reserved04[5], count;
    uint8_t reserved0a[38];
} CasActionEntry;

extern CasActionEntry casRetailActions[];
extern CasAnimEntry casRetailAnimations[];
extern CasActionEntry *volatile gCASActionData;
extern CasAnimEntry *volatile gCASAnimData;
extern CasActionEntry *gCASActionList[149];
extern CasAnimEntry *gCASAnimDataList[185];
extern CasSequenceEntry *gCASAnimSeqList[];

/* Preserve the retail GCC register lifetimes without emitting instructions. */
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))

void InitCasRetailTables(void)
{
    uint8_t frame[32];
    register int32_t i __asm__("$6") = 184;
    register CasAnimEntry **slot __asm__("$3") = gCASAnimDataList + 184;
    register CasAnimEntry *anim __asm__("$5");
    register int32_t firstAnimIndex __asm__("$3");
    register int32_t initialEndMarker __asm__("$2");
    register int32_t terminator __asm__("$6");
    register int32_t offset __asm__("$4");
    register CasAnimEntry **anims __asm__("$7");
    register int32_t actionOffset __asm__("$7");
    register CasActionEntry **actions __asm__("$10");
    register int32_t noSequence __asm__("$9");
    register CasSequenceEntry **sequences __asm__("$8");

    __asm__("" : "=m"(frame), "=r"(i), "=r"(slot) : "1"(i), "2"(slot));
    gCASActionData = casRetailActions;
    gCASAnimData = casRetailAnimations;
    do {
        *slot = 0;
        --i;
        --slot;
    } while (i >= 0);

    anim = gCASAnimData;
    KEEP(anim);
    firstAnimIndex = anim->index;
    KEEP(firstAnimIndex);
    initialEndMarker = -1;
    KEEP(initialEndMarker);
    if (firstAnimIndex != initialEndMarker) {
        terminator = -1;
        KEEP(terminator);
        anims = gCASAnimDataList;
        KEEP(anims);
        offset = 0;
        do {
            register CasAnimEntry *entry __asm__("$3") = (CasAnimEntry *)(offset + (uintptr_t)anim);
            KEEP(entry);
            offset += sizeof(*entry);
            anims[entry->index] = entry;
        } while (((CasAnimEntry *)(offset + (uintptr_t)anim))->index != terminator);
    }

    i = 0;
    KEEP(i);
    actions = gCASActionList;
    KEEP(actions);
    noSequence = -1;
    KEEP(noSequence);
    sequences = gCASAnimSeqList;
    KEEP(sequences);
    actionOffset = 0;
    KEEP(actionOffset);
    do {
        register CasActionEntry *action __asm__("$5");
        register CasActionEntry *entry __asm__("$3") = gCASActionData;
        register int32_t actionIndex __asm__("$2");
        register int32_t count __asm__("$4");
        register int32_t sequence __asm__("$2");
        KEEP(entry);
        entry = (CasActionEntry *)(actionOffset + (uintptr_t)entry);
        KEEP(entry);
        actionIndex = entry->index;
        KEEP(actionIndex);
        action = entry;
        KEEP(action);
        actions[actionIndex] = entry;
        sequence = action->sequence;
        action->count = 0;
        if (sequence == noSequence)
            goto nextAction;
        sequence = sequences[sequence][0].key;
        __asm__("" : "=r"(sequence) : "0"(sequence) : "$4");
        count = 0;
        if (sequence < 0) {
            KEEP(i);
            ++i;
            goto advanceCounter;
        }
        KEEP(count);
        ++count;
        KEEP(count);
        do {
            register int32_t index __asm__("$2") = count << 2;
            register int32_t seqIndex __asm__("$3");
            KEEP(index);
            seqIndex = action->sequence;
            KEEP(seqIndex);
            index += count;
            seqIndex <<= 2;
            seqIndex += (uintptr_t)sequences;
            KEEP(seqIndex);
            seqIndex = *(uintptr_t *)seqIndex;
            index <<= 2;
            seqIndex += index;
            KEEP(seqIndex);
            sequence = *(int16_t *)seqIndex;
            ++count;
        } while (sequence >= 0);
        action->count = count - 1;
nextAction:
        ++i;
advanceCounter:
        __asm__("" : : "r"(i) : "$2");
        actionOffset += sizeof(*action);
    } while (i < 149);
}

#undef KEEP

/* SF3 unit: init_ack_vram | AckVram */
/* SF3 retail BIN/INIT.OVL +0x9E24: AckVram. Ported from the SF2 recovered
 * src/recovered/overlay_init_round2.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void AckVram(void)
{
    extern uint8_t vramLoaded;
    vramLoaded = 1;
}

/* SF3 unit: init_function_09e38 | InitFunction_09E38 */
#include "sf3/init_names.h"
/* SF3 INIT +0x9E38: ported from SF2 src/recovered/overlay_sweep_round11.c (init_09CB0) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8011F1E0->D_80121F14, D_80136BB4->D_8013A748, D_80158BB0->D_8015EC24, D_80158BC4->D_8015EC38, D_80158BC8->D_8015EC3C, sf_func_800A3B90->InitStreamRequests. */
#include "sf2/recovered.h"

/* InitFunction_09E38: Clears the texture page map and, for each of the two level texture files found on CD, fills the VRAM map with their sector positions. */
#ifdef SF_PS1_MATCHING
#define initTextureFileCount D_80121F14
#define initTexturePath D_8013A748
#define initTexturePathFormat D_8015EC24
#endif

void InitTextureSectorMap(void)
{
    enum { TEXTURE_FILE_COUNT = 2, TEXTURE_PAGES = 32, SECTORS_PER_PAGE = 16 };
    typedef struct {
        int32_t state;
        uint8_t cdPosition[4];
        uint8_t unknown08;
        uint8_t page09, page0A;
        uint8_t unknown0B[5];
    } TexturePage;
    extern int16_t initTextureFileCount;
    extern void InitStreamRequests(void);
    extern int sprintf(char *, const char *, ...);
    extern SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name);
    extern int32_t CdPosToInt(const uint8_t *position);
    extern uint8_t *CdIntToPos(int32_t sector, uint8_t *position);
    extern char *gLevelNames[];
    extern int16_t gSysInfo;
    extern uint8_t gTexturePageMap[TEXTURE_FILE_COUNT][TEXTURE_PAGES];
    extern TexturePage gVRAMMap[TEXTURE_FILE_COUNT][TEXTURE_PAGES + 1];
    extern char initTexturePath[];
    extern char initTexturePathFormat[];
    extern char D_8015EC38[];
    extern char D_8015EC3C[];
    SfCdFileInfo file;
    int32_t row, i, sector;
    SfCdFileInfo *found;

    initTextureFileCount = 0;
    InitStreamRequests();
    for (row = 0; row < TEXTURE_FILE_COUNT; row++) {
        for (i = TEXTURE_PAGES - 1; i >= 0; i--)
            gTexturePageMap[row][i] = 0;
        sprintf(initTexturePath, initTexturePathFormat, gLevelNames[gSysInfo], row ? D_8015EC38 : D_8015EC3C);
        found = EGSFileSearchCD(&file, initTexturePath);
        if (found) {
            initTextureFileCount++;
            /* Skip the file header. Retail records one more sector position
             * than there are entries in the resident page map. */
            sector = CdPosToInt((const uint8_t *)found) + 1;
            for (i = 0; i < TEXTURE_PAGES + 1; i++) {
                int32_t pageSector = sector + i * SECTORS_PER_PAGE;
                TexturePage *page = &gVRAMMap[row][i];
                page->state = 0;
                CdIntToPos(pageSector, page->cdPosition);
                page->page09 = i;
                page->page0A = i;
            }
        }
    }
}

/* SF3 unit: init_fixup_terrain | FixupTerrain */
/* SF3 retail BIN/INIT.OVL +0x9F98. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void FixupTerrain(void)
{
    extern int32_t gTerrSectorCount;
    extern uint8_t gCameraArray[];
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern uint8_t *gTerrSector;
    extern void SectorActivated(int32_t index);
    extern void DeactivateCurrentTerrain(void);
    uint8_t *cameras = gCameraArray;
    int32_t i;
    for (i = 0; i < gTerrSectorCount; i++) {
        (cameras + i)[317] = 0;
    }
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        uint8_t *block = gTerrainCache + i * 20;
        uint8_t *sector = (uint8_t *)(uintptr_t)*(SfAddress *)(block + 4);
        int32_t mode = *(int32_t *)(block + 16);
        int32_t index = *(int32_t *)(block + 12);
        if (mode == 0 && *(SfAddress *)(uintptr_t)(*(SfAddress *)(sector + 16) + 32) == 0) {
            SectorActivated(index);
        }
        if (mode >= 2) {
            uint8_t *data = (uint8_t *)(uintptr_t)*(SfAddress *)(sector + 16);
            if (*(SfAddress *)(data + 32) == 0) {
                *(SfAddress *)(data + 32) = *(SfAddress *)(gTerrSector + index * 64 + 4) & 0x7FFFFFFF;
            }
        }
    }
    DeactivateCurrentTerrain();
}

/* SF3 unit: init_setup_terrain | SetupTerrain */
/* Adapted from SF2 src/recovered/sf2_setup_terrain.c (a285b07e).
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf2/recovered.h"
typedef struct {
    uint8_t *model_00;
    uint32_t *blocks_04[4];
    uint8_t pad_14[44];
} SfTerrSectorEntry;

/* BIN/INIT.OVL +0xA0D0, between FixupTerrain and WeaponInit.
 * The PS1 compiler needs fixed registers and empty constraints to preserve
 * load scheduling. The arithmetic and memory operations are C. */
#ifdef SF_PS1_MATCHING
#define TERRAIN_REG(name) __asm__(name)
#define TERRAIN_KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#else
#define TERRAIN_REG(name)
#define TERRAIN_KEEP(x) ((void)0)
#endif

void SetupTerrain(int32_t sectorsPerBlock, uint8_t preload)
{
    typedef struct {
        uint32_t pad_00;
        int32_t count;
        uint32_t range_offset, names_offset, data_offset;
    } TerrainHeader;
    typedef struct {
        char *name;
        uint8_t cd[4];
        uint8_t blocks, sector, source_sector, pad_0b;
        uint16_t data_size;
        uint16_t pad_0e;
    } SectorInfo;
    typedef struct {
        uint32_t address;
        uint8_t *model;
        SectorInfo *info;
        int32_t sector, state;
    } CacheBlock;
    extern int32_t gSectorsPerBlock, gTerrSectorCount, gNumTerrainDataBlocks;
    extern int32_t terrainLoadMode, gTerrainCacheFreeBlocks, gTerrainCacheInactiveBlocks;
    extern SectorInfo *gSectorMap;
    extern SfTerrSectorEntry *gTerrSector;
    extern TerrainHeader *terrainHeader;
    extern CacheBlock *gTerrainCache;
    extern uint32_t terrainCacheBase;
    extern uint8_t *gLevData, *gLevelLoadHeader;
    extern uint8_t gCameraArray[], gEGSIdentityMatrix[];
    extern char terrainHogPath[], terrainHogFormat[];
    extern int16_t sf_level_index_8012E2C4;
    extern char *gLevelNames[];
    extern int32_t sprintf(char *, const char *, ...);
    extern uint32_t strlen(const char *);
    extern char *strchr(const char *, int32_t);
    extern uint32_t EGSAnimSimpleCreate(SfAddress, SfAddress, uint32_t, SfAddress *);
    extern void TerrainStreamCallback(SfStreamRequestView *);
    extern void DeactivateSector(int32_t);
    struct {
        SfCdFileInfo found;
        SfAddress handle;
        uint32_t pad_1c;
        SfStreamRequestView request;
        uint32_t pad_40[2];
        volatile int32_t savedBlockSize;
        uint32_t pad_4c;
        volatile uint8_t savedPreload;
        uint32_t pad_54;
        uint32_t cdStart;
        uint32_t pad_5c;
        SfCdFileInfo *volatile location;
        uint32_t pad_64;
        uint8_t *residentSectors;
        uint32_t pad_6c;
        uint8_t resident;
        uint8_t pad_71[47];
    } scratch;
    TerrainHeader *header;
    register uint32_t *ranges TERRAIN_REG("$18");
    register uint32_t *range TERRAIN_REG("$20");
    char *name;
    register int32_t count TERRAIN_REG("$23");
    register int32_t i TERRAIN_REG("$17");
    int32_t largest;

    {
        register const char *path TERRAIN_REG("$16") = terrainHogPath;
        register int32_t blockSize TERRAIN_REG("$15");
        int32_t index;
        register uint8_t *levelData TERRAIN_REG("$2");
        uint8_t *residents;
        register char *destination TERRAIN_REG("$4");
        const char *format;
        register uint8_t savedPreload TERRAIN_REG("$5") = preload;
        register int32_t loadMode TERRAIN_REG("$2");
        scratch.savedBlockSize = sectorsPerBlock;
        blockSize = scratch.savedBlockSize;
        index = sf_level_index_8012E2C4;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(blockSize), "=r"(index) : "0"(blockSize), "1"(index));
#endif
        loadMode = 5;
        terrainLoadMode = loadMode;
        levelData = gLevData;
        TERRAIN_KEEP(levelData);
        destination = (char *)path;
        scratch.savedPreload = savedPreload;
        format = terrainHogFormat;
        scratch.handle = 0;
        {
            const char *argument;
#ifdef SF_PS1_MATCHING
            __asm__ volatile("" : "=m"(scratch.handle) : "m"(scratch.handle));
#endif
            argument = gLevelNames[index];
            residents = levelData + 0x78;
            gSectorsPerBlock = blockSize;
            scratch.residentSectors = residents;
            sprintf(destination, format, argument);
        }
        scratch.location = EGSFileSearchCD(&scratch.found, path);
        {
            uint32_t cdStart = CdPosToInt(scratch.location->location.byte);
            const char *hogName = path;
            uint32_t mode = 0;
            SfAddress *handle = &scratch.handle;
            scratch.cdStart = cdStart;
            EGSHogOpenDirectoryOnly(hogName, mode, handle);
        }
    }
    /* The directory stores offsets relative to the start of the HOG. */
    largest = 0;
    {
        register SfAddress handle TERRAIN_REG("$2") = scratch.handle;
        TERRAIN_KEEP(handle);
        header = (TerrainHeader *)(uintptr_t)handle;
    }
    {
        register uint32_t namesOffset TERRAIN_REG("$2") = header->names_offset;
        count = header->count;
        i = 0;
        terrainHeader = header;
#ifdef SF_PS1_MATCHING
        __asm__ volatile("" : : "m"(terrainHeader));
#endif
        name = (char *)header + namesOffset;
    }
    {
        register uint32_t rangesOffset TERRAIN_REG("$2") = header->range_offset;
        int32_t infoBytes;
        infoBytes = count * 16;
        ranges = (uint32_t *)((uint8_t *)header + rangesOffset);
        gSectorMap = (SectorInfo *)(uintptr_t)EGSMemMalloc(infoBytes);
    }
    {
        int32_t sectorBytes;
        TERRAIN_KEEP(count);
        sectorBytes = count * sizeof(*gTerrSector);
        gTerrSector = (SfTerrSectorEntry *)(uintptr_t)EGSMemMalloc(sectorBytes);
    }

    {
        register uint8_t *state TERRAIN_REG("$16") = gCameraArray;
        gTerrSectorCount = count;
        if (count > 0) {
            do {
                ((uint8_t *)((uintptr_t)state + (uintptr_t)i))[0x13d] = 0;
            } while (++i < gTerrSectorCount);
        }
    }

    /* Convert byte ranges to CD positions and mark resident models. */
    i = 0;
    if (count > 0) {
        range = ranges;
        do {
            SectorInfo *info;
            register SectorInfo *base TERRAIN_REG("$2") = gSectorMap;
            register uint32_t infoOffset TERRAIN_REG("$3");
            register uint32_t first TERRAIN_REG("$19");
            uint32_t limit;
            register uint32_t bytes TERRAIN_REG("$4");
            register int32_t stride TERRAIN_REG("$5");
            uint8_t *scan;
            register uint32_t material TERRAIN_REG("$18");
            char *extension;
            uint32_t *flags;

            infoOffset = (uint32_t)i << 4;

            scratch.resident = 0;
            first = range[0];
            TERRAIN_KEEP(first);
            info = (SectorInfo *)((uint8_t *)base + infoOffset);
            if (i == count - 1) {
                register SfCdFileInfo *location TERRAIN_REG("$15") = scratch.location;
                register uint32_t fileBytes TERRAIN_REG("$3");
                TERRAIN_KEEP(location);
                fileBytes = location->size;
                {
                    register uint32_t dataOffset TERRAIN_REG("$2") = header->data_offset;
                    limit = fileBytes - dataOffset;
                }
                goto have_limit;
            }
            goto next_range;
    mark_resident:
            {
                register int32_t resident TERRAIN_REG("$15") = 1;
                scratch.resident = resident;
                goto scanned_residents;
            }
    next_range:
            limit = range[1];
    have_limit:
            {
                register uint32_t dataOffset TERRAIN_REG("$4");
                register uint32_t cdStart TERRAIN_REG("$15");
                uint8_t *position = info->cd;

                dataOffset = header->data_offset;
                cdStart = scratch.cdStart;
                dataOffset = (first + dataOffset) >> 11;
                dataOffset = cdStart + dataOffset;
                CdIntToPos(dataOffset, position);
            }
            bytes = first + 1;
            stride = gSectorsPerBlock;
            bytes = limit - bytes;
            {
                register uint32_t blocks TERRAIN_REG("$2") = bytes / ((uint32_t)stride << 11) + 1;
                register int32_t blockCount TERRAIN_REG("$15") = blocks * stride;
                register uint8_t *end TERRAIN_REG("$5");
                uint32_t sectorIndex;
                register int32_t sentinel TERRAIN_REG("$15");
                scan = scratch.residentSectors;
                info->name = name;
                info->data_size = bytes;
                info->sector = i;
                info->source_sector = i;
                end = scan + 16;
                info->blocks = blockCount;
                material = *(uint8_t *)name;
                do {

                    sectorIndex = *scan;
                    sentinel = 255;
                    if (sectorIndex == (uint32_t)sentinel)
                        goto scanned_residents;
                    scan++;
                    if (sectorIndex == (uint32_t)i)
                        goto mark_resident;
                } while ((int32_t)(uintptr_t)scan < (int32_t)(uintptr_t)end);
            }
    scanned_residents:
            name += strlen(name) + 1;
            extension = strchr(info->name, '.');
            if (extension)
                *extension = '\0';
            EGSAnimSimpleCreate((SfAddress)-1, (SfAddress)(uintptr_t)gEGSIdentityMatrix,
                                0x01000000, (SfAddress *)&gTerrSector[i].model_00);
            {
                uint8_t *currentModel = gTerrSector[i].model_00;
                currentModel[11] |= 0x40;
            }
            {
                register uint32_t mask TERRAIN_REG("$3");
                uint32_t resident;
                resident = scratch.resident;
                mask = 0x20000;
                if (resident) {
                    uint8_t *currentModel = gTerrSector[i].model_00;
                    uint8_t *metadata;
                    metadata = *(uint8_t **)(currentModel + 16);
                    flags = (uint32_t *)(metadata + 40);
                    *flags |= mask;
                }
            }
            {
                register uint32_t materialByte TERRAIN_REG("$4");
                {
                    uint32_t check = material - 56;
                    if (check >= 2)
                        continue;
                }
                materialByte = (uint8_t)material;
                {
                    uint8_t *currentModel;
                    uint8_t *metadata;
                    uint32_t glow;
                    register uint32_t attr TERRAIN_REG("$2");
                    register int32_t bright TERRAIN_REG("$3");

                    currentModel = gTerrSector[i].model_00;
                    bright = 57;

                    metadata = *(uint8_t **)(currentModel + 16);
                    if (materialByte == bright) {
                        attr = *(uint32_t *)(metadata + 40);
                        glow = 0x200000;
                    } else {
                        glow = 0x100000;
                        attr = *(uint32_t *)(metadata + 40);
                    }
                    *(uint32_t *)(metadata + 40) = attr | glow;
                }
            }
        } while (++i, ++range, i < count);
    }

#ifdef SF_PS1_MATCHING
    __asm__ volatile("" : "=r"(count) : "0"(count));
#endif
    /* Reserve enough cache blocks for the largest sector and neighbor set. */
    i = 0;
    if (count > 0) {
        int32_t listEnd = 255;
        int32_t skip = 254;
        uint32_t listOffset = 0x90;
        uint8_t *neighborLists;
        SectorInfo *sectorInfo;
        int32_t stride;
        SectorInfo *info;
        neighborLists = gLevData;
        sectorInfo = gSectorMap;
        stride = gSectorsPerBlock;
        info = sectorInfo;
        do {
            int32_t needed;
            register int32_t currentBlocks TERRAIN_REG("$2") = info->blocks / stride;
            uint8_t *neighbors;
            int32_t j;
            uint32_t neighbor;

            neighbors = neighborLists + listOffset;
            j = 0;
            neighbor = *neighbors;
            needed = currentBlocks;
            if (neighbor != (uint32_t)listEnd) {
                int32_t end = 255;
                do {
                    int32_t belowLimit = j < 14;
                    uint32_t sector;
                    if (!belowLimit)
                        break;
                    sector = (uint8_t)neighbor;
                    if (sector != (uint32_t)skip) {
                        SectorInfo *indexed;

                        indexed = sectorInfo + sector;
                        needed += indexed->blocks / stride;
                    }
                    neighbors++;
                    neighbor = *neighbors;
                    j++;
                } while (neighbor != (uint32_t)end);
            }
            {
                register int32_t shifted TERRAIN_REG("$2") = (uint32_t)needed << 16;
                int32_t narrowed;

                narrowed = shifted >> 16;
                if (narrowed > largest)
                    largest = narrowed;
            }
            info++;
            listOffset += 16;
        } while (++i < count);
    }

    gNumTerrainDataBlocks = largest;
    gTerrainCacheFreeBlocks = largest;
    gTerrainCacheInactiveBlocks = largest;
    {
        CacheBlock *blocks =
            (CacheBlock *)(uintptr_t)EGSMemMalloc(largest * sizeof(*blocks));
        uint8_t *resource = gLevelLoadHeader;
        register uint32_t addr TERRAIN_REG("$3");
        uint32_t base;
        addr = *(uint32_t *)(resource + 0x30);
        base = *(uint32_t *)(resource + 8);
        *(CacheBlock *volatile *)&gTerrainCache = blocks;

#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(addr) : "0"(addr), "m"(gTerrainCache) : "$17");
#endif
        addr += base;

        terrainCacheBase = addr;
        i = 0;
        if (largest > 0) {
            int32_t unused = -1;
            int32_t free = 1;
            register int32_t sectors TERRAIN_REG("$15");
            register CacheBlock *block TERRAIN_REG("$5");
            register uint32_t blockSize TERRAIN_REG("$4");
            sectors = scratch.savedBlockSize;
            block = blocks;
            blockSize = (uint32_t)sectors << 11;
            do {
                block->address = addr;
                addr += blockSize;
                block->model = 0;
                block->info = 0;
                block->sector = unused;
                block->state = free;
#ifdef SF_PS1_MATCHING
                __asm__ volatile("" : "=r"(i) : "0"(i), "m"(block->state));
#endif
                i++;
                block++;
            } while (i < largest);
        }
    }

    /* Consecutive copies of a sector id supply its successive blocks.
     * Finalize each model once, including the last run in the list. */
    if (scratch.savedPreload) {
        uint32_t previous = 254;
        int32_t slot = 0;
        uint8_t *resource = gLevelLoadHeader;
        register uint32_t index TERRAIN_REG("$17") = 0;
        uint32_t entries = *(uint32_t *)(resource + 0x34);
        register uint32_t previousIndex TERRAIN_REG("$16");
        uint8_t *listBase;
        listBase = resource + 0x38;
        if (entries) {
            uint8_t *list = listBase;
            uint32_t cacheOffset = 0;
            do {
                uint32_t sector;
                register uint32_t sectorIndex TERRAIN_REG("$5");
                CacheBlock *block;
                register CacheBlock *cache TERRAIN_REG("$2");
                register int32_t free TERRAIN_REG("$3");
                register uint32_t sectorOffset TERRAIN_REG("$19");
                register uint32_t infoOffset TERRAIN_REG("$4");
                register int32_t loading TERRAIN_REG("$2");
                SfTerrSectorEntry *entry;
                previousIndex = (uint8_t)previous;
                cache = gTerrainCache;
                TERRAIN_KEEP(cache);
                sector = *list;
                TERRAIN_KEEP(sector);
                free = gTerrainCacheFreeBlocks;

                TERRAIN_KEEP(free);
                block = (CacheBlock *)((uint8_t *)cache + cacheOffset);
                TERRAIN_KEEP(block);
                sectorIndex = (uint8_t)sector;

                loading = -1;
                infoOffset = sectorIndex << 4;
                *(volatile int32_t *)&block->state = loading;
                {
                    SectorInfo *infoBase;
                    register SfTerrSectorEntry *sectorBase TERRAIN_REG("$3");
                    infoBase = gSectorMap;
                    free--;
                    gTerrainCacheFreeBlocks = free;
                    sectorBase = gTerrSector;
                    sectorOffset = sectorIndex << 6;
                    block->sector = sectorIndex;
#ifdef SF_PS1_MATCHING
                    __asm__("" : "=r"(infoBase), "=r"(sectorBase) : "0"(infoBase), "1"(sectorBase), "m"(block->sector));
#endif
                    infoBase = (SectorInfo *)((uint8_t *)infoBase + infoOffset);
                    sectorBase = (SfTerrSectorEntry *)(sectorOffset + (uintptr_t)sectorBase);
                    *(SectorInfo *volatile *)&block->info = infoBase;
                    entry = sectorBase;
                }
                gTerrainCacheInactiveBlocks--;
                block->model = entry->model_00;
                if (sectorIndex != previousIndex) {
                    if (previousIndex != 254) {
                        scratch.request.context = previousIndex;
                        TerrainStreamCallback(&scratch.request);
                        DeactivateSector(previousIndex);
                    }
                    slot = 0;
                    {
                        register uint32_t mask TERRAIN_REG("$4") = 0x7fffffff;
                        register SfTerrSectorEntry *base TERRAIN_REG("$2");
                        base = gTerrSector;
                        {
                            uint8_t *model;
                            uint32_t address;
                            uint8_t *metadata;

                            previous = sector;
                            base = (SfTerrSectorEntry *)(sectorOffset + (uintptr_t)base);

                            model = base->model_00;
                            address = block->address;
                            metadata = *(uint8_t **)(model + 16);
                            *(uint32_t *)(metadata + 32) = address & mask;
                        }
                    }
                } else {
                    slot++;
                }
                list++;
                {
                    register uintptr_t offset TERRAIN_REG("$3") = sector * sizeof(*entry);
                    SfTerrSectorEntry *base;
                    uint32_t address;
                    TERRAIN_KEEP(offset);
                    base = gTerrSector;
                    address = block->address;

                    offset += (uintptr_t)base;
                    ((SfTerrSectorEntry *)(uintptr_t)offset)->blocks_04[slot] =
                        (uint32_t *)(uintptr_t)address;
                }
                entries = *(uint32_t *)(resource + 0x34);
                index++;
                if (index >= entries)
                    break;
                cacheOffset += sizeof(CacheBlock);
            } while (1);
        }
        previousIndex = (uint8_t)previous;
        scratch.request.context = previousIndex;
        TerrainStreamCallback(&scratch.request);
        DeactivateSector(previousIndex);
    }
    SysLoadTextureCacheOverlay(0, 0);
}

/* SF3 unit: init_weapon_init | WeaponInit */
/* SF3 retail BIN/INIT.OVL +0xA754..+0xA918: WeaponInit (452 bytes); the assembler pads its .text to 464 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* WeaponInit (SF2 twin): weapon model masters (40 entries; SF2 34), vest master and the 30-entry weapon animation pool. Renamed labels: D_8011F724->D_80122474, D_8012F624->D_80132B70, D_80158BA4->D_8015EC18, D_80158BE0->D_8015EC54. */
/* WeaponInit: Weapon model init: for the 34 weapon model entries loads the model from the permanent hog, creates its master animation and attaches the 'X'-prefixed companion model, loads the vest model and its companion, creates the 30 weapon animation pool entries, and resets mWeaponUsed, gTaserGobjID and the weapon-ready flag. */
void WeaponInit(void)
{
    struct Master { uint8_t pad00[0x24]; uint32_t f24; };
    struct Anim { uint8_t pad00[9]; uint8_t f9; uint8_t pad0a[0xe]; int32_t f18; };
    struct WeaponModel { char *name; struct Master *master; uint8_t pad08[0x1c]; };
    extern struct WeaponModel D_80132B70[];
    extern uint8_t D_8015EC18[];
    extern uint8_t D_8015EC54[];
    extern struct Master *mVestMasterAnim;
    extern int32_t mWeaponUsed[];
    extern struct Anim *mWeaponAnimPool[];
    extern int16_t gTaserGobjID;
    extern uint8_t D_80122474;
    extern int32_t EGSHogGetBlockByName(SfAddress hog, char *name, uint32_t *out);
    extern struct Master *EGSAnimCreateMasterAnim(uint32_t model, int32_t flags);
    extern void EGSAnimSimpleCreate(uint32_t model, int32_t a, int32_t flags, struct Anim **out);
    char buf[16];
    uint32_t model;
    int32_t i;

    model = 0;
    for (i = 0; i < 40; i++) {
        if (D_80132B70[i].name != 0 && D_80132B70[i].name[0] != 0
            && EGSHogGetBlockByName(sf_level_permanent_hog_word, D_80132B70[i].name, &model) == 0) {
            D_80132B70[i].master = EGSAnimCreateMasterAnim(model, 0x4010000);
            strcpy(buf, D_80132B70[i].name);
            buf[0] = 'X';
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, buf, &model) == 0)
                D_80132B70[i].master->f24 = model;
        } else {
            D_80132B70[i].master = 0;
        }
    }
    LevelGetModel((uint32_t)D_8015EC18, &model);
    mVestMasterAnim = EGSAnimCreateMasterAnim(model, 0x4010000);
    LevelGetModel((uint32_t)D_8015EC54, &model);
    mVestMasterAnim->f24 = model;
    for (i = 0; i < 30; i++) {
        if (model != 0) {
            EGSAnimSimpleCreate(model, 0, 0x4010000, &mWeaponAnimPool[i]);
            mWeaponAnimPool[i]->f18 = 0;
            mWeaponAnimPool[i]->f9 = 0x11;
        }
        mWeaponUsed[i] = -1;
    }
    gTaserGobjID = -1;
    D_80122474 = 1;
}

/* SF3 unit: init_function_0a790 | InitFunction_0A790 */
#include "sf3/init_names.h"
/* SF3 INIT +0xA918: ported from SF2 src/recovered/overlay_init_sweep.c (InitFunction_0A790) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: func_80040CBC->func_80041DA0, func_800AD9F4->SaveRestoreContinue, func_8015DCE8->func_80163E24. */
#include "sf2/recovered.h"

/* INIT.OVL +0xA918. MAIN gameSysTable[1] calls this entry at 0x80169290.
 * End-of-level save handling: re-arm the players for a fresh or multiplayer
 * game, otherwise continue or restore the saved player, then post message 0xF. */
void InitPlayerFromSave(void)
{
    extern int32_t mSaveEOLLock;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t SaveIsPlayerVirginal(void);
    extern void func_80041DA0(uint8_t *gobj);
    extern int32_t SaveRestoreContinue(void);
    extern void SaveReturnToSOL(void);
    extern void SavePlayerRestore(void);
    extern void func_80163E24(void);

    if ((SaveIsPlayerVirginal() & 0xFF) || gMultiPlayerFlag != 0) {
        func_80041DA0(gPlayerInfo);
        if (gMultiPlayerFlag != 0) {
            func_80041DA0(sf_gPlayer2Info);
        }
    } else if (gContinueLevel[0] != 0) {
        SaveRestoreContinue();
    } else {
        SaveReturnToSOL();
        SavePlayerRestore();
    }
    mSaveEOLLock = 0;
    func_80163E24();
    SysPostMessage(0xF, 0, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

/* SF3 unit: init_init_function_ab18 | InitFunction_AB18 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0xAB18. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void InitNative_80027AB8(int32_t first, int32_t second, int32_t *out_a, int32_t *out_b);
extern void InitNative_800277AC(int32_t *object, int32_t second, int32_t third);

void InitLookupHogBlock(int32_t *archive, int32_t name, int32_t output)
{
    int32_t blockInfoA;
    int32_t blockInfoB;
    InitNative_80027AB8(*archive, name, &blockInfoA, &blockInfoB);
    InitNative_800277AC(archive, name, output);
}

/* SF3 unit: init_init_function_0a9b0 | InitFunction_0A9B0 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0xAB74: InitFunction_0A9B0. Ported from the SF2 recovered
 * src/recovered/overlay_init_round18.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitLoadLevelHmd(uint8_t use_alternate)
{
    extern uint8_t initBuffer_80115FD8;
    extern uint8_t initBuffer_80116270;
    extern uint8_t initBuffer_8012D3C8;
    extern void InitCallee_8002DF84(void *dest, void *src, int32_t count);
    if (use_alternate) {
        InitCallee_8002DF84(&initBuffer_80115FD8, &initBuffer_8012D3C8, 0);
    } else {
        InitCallee_8002DF84(&initBuffer_80116270, &initBuffer_8012D3C8, 0xA5);
    }
}

/* SF3 unit: init_collision_gobj_init | CollisionGobjInit */
#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xABC8: CollisionGobjInit, 352 bytes. Ported unchanged from SF2
 * src/recovered/overlay_init_sweep.c (SF2 INIT +0xAA04). Allocates the 0x1A8-byte collision block for a gobj,
 * clears its state and enters the requested collision mode. */
int32_t CollisionGobjInit(uint8_t *gobj, uint8_t *mode)
{
    extern void CollisionGobjBasicInit(uint8_t *gobj, int32_t flags, int32_t a,
                                       int32_t b, int32_t c, int32_t d);
    extern void CollisionGobjSetFaceDepthInfo(uint8_t *gobj, int32_t info);
    uint8_t *info;
    uint8_t *collision;

    if (gobj == 0 || *(uint8_t **)(gobj + 0xC) == 0) {
        return 0;
    }
    CollisionGobjBasicInit(gobj, -0x7FFF, -1, -1, -1, -1);
    info = *(uint8_t **)(gobj + 0xC);
    collision = (uint8_t *)EGSMemMalloc(0x1A8);
    *(uint8_t **)(info + 0x160) = collision;
    if (collision == 0) {
        return 0;
    }
    *(int32_t *)(collision + 0x118) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x8) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0xC) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x10) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) |= 4;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11C) = 0;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11D) = 0;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11E) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x120) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x124) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x128) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x130) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x134) = 0;
    CollisionGobjSetFaceDepthInfo(gobj, 0);
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) &= ~1;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) |= 2;
    CollisionGobjSetMode((const SfCollisionGobj *)gobj, mode);
    return 1;
}

/* SF3 unit: init_collision_detector_init_params | CollisionDetectorInitParams */
#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xAD28: CollisionDetectorInitParams, 416 bytes. Ported from SF2
 * src/recovered/overlay_sweep_round9.c (SF2 INIT +0xAB64) with a local MovementGobjGetPosition prototype. Copies the
 * detector parameters, transforms the offset into the frame, makes it gobj-relative and resets the movement and
 * rotation infos. The 16-byte zero initializer is the retail INIT .rodata at 0x8015EC60 (file +0x2E8). */
int32_t CollisionDetectorInitParams(void *detector_view, const void *params_view, void *gobj)
{
    typedef struct { int32_t word[4]; } SfCdiQuad;
    typedef struct {
        SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t pad_16; int16_t h_18[4]; int32_t w_20[4];
        uint32_t move_30[32]; uint32_t rot_b0[32];
        int32_t z_130[3]; int32_t pad_13c; int32_t z_140[3]; int32_t pad_14c; int32_t z_150[3]; int32_t pad_15c;
        int32_t w_160; int32_t w_164; int32_t pad_168; int32_t w_16c;
    } SfCdiDetector;
    typedef struct { SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t h_16[4]; int16_t pad_1e; int32_t w_20[4]; } SfCdiParams;
    extern int MovementGobjGetPosition(char *gobj, int *position);
    SfOffset4 offset;
    SfCdiQuad position;
    SfOffset4 zero = { { 0, 0, 0, 0 } };
    SfCdiDetector *det = (SfCdiDetector *)detector_view;
    SfCdiParams *params = (SfCdiParams *)params_view;

    if (det == 0)
        return 0;
    det->frame_00 = params->frame_00;
    det->offset_04 = params->offset_04;
    det->h_14 = params->h_14;
    det->h_18[0] = params->h_16[0];
    det->h_18[1] = params->h_16[1];
    det->h_18[2] = params->h_16[2];
    det->h_18[3] = params->h_16[3];
    det->w_20[0] = params->w_20[0];
    det->w_20[1] = params->w_20[1];
    det->w_20[2] = params->w_20[2];
    det->w_20[3] = params->w_20[3];
    EGSFrameTransformPoint((void *)&det->offset_04, (void *)det->frame_00, 0, (void *)&offset);
    if (gobj != 0) {
        MovementGobjGetPosition(gobj, (int32_t *)position.word);
        offset.word[0] -= position.word[0];
        offset.word[1] -= position.word[1];
        offset.word[2] -= position.word[2];
    }
    MovementBasicInfoReset(det->move_30, &offset);
    MovementBasicInfoReset(det->rot_b0, &zero);
    det->z_130[0] = 0; det->z_130[1] = 0; det->z_130[2] = 0;
    det->z_140[0] = 0; det->z_140[1] = 0; det->z_140[2] = 0;
    det->z_150[0] = 0; det->z_150[1] = 0; det->z_150[2] = 0;
    det->w_160 = 0;
    det->w_164 = 0;
    det->w_16c = 0;
    return 1;
}

/* SF3 unit: init_collision_detector_create | CollisionDetectorCreate */
/* SF3 retail BIN/INIT.OVL +0xAEC8. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

int32_t CollisionDetectorCreate(SfAddress *detector, const void *params, void *gobj, uint8_t *buffer)
{
    extern int32_t CollisionDetectorInitParams(void *detector, const void *params, void *gobj);
    int32_t i;
    if (detector == 0 || (*detector = EGSMemMalloc(368)) == 0) {
        return 0;
    }
    *(SfAddress *)(uintptr_t)(*detector + 360) = EGSMemMalloc(72);
    for (i = 0; i < 18; i++) {
        if (buffer == 0) {
            ((SfAddress *)(uintptr_t)*(SfAddress *)(uintptr_t)(*detector + 360))[i] = EGSMemMalloc(168);
        } else {
            ((SfAddress *)(uintptr_t)*(SfAddress *)(uintptr_t)(*detector + 360))[i] =
                (SfAddress)(uintptr_t)(buffer + i * 168);
        }
    }
    CollisionDetectorInitParams((void *)(uintptr_t)*detector, params, gobj);
    return 1;
}

/* SF3 unit: init_i_player_collision_init | iPlayerCollisionInit */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0xB078..+0xB35C: iPlayerCollisionInit (740 bytes); the assembler pads its .text to 752 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iPlayerCollisionInit (SF2 twin): player collision detectors; character-info collision block at +0x120 (SF2 +0x108). Renamed labels: InitFunction_0AE08->InitFunction_0AFCC, func_8016327C->CollisionGobjInit, func_8016648C->FaceListGobjInit. */
struct DetParams { int32_t f0, f4, f8, fc, f10; int16_t s14, s16, s18, s1a, s1c, s1e; int32_t f20, f24, f28, f2c; };
struct ColBlock { SfAddress det[4]; uint8_t buffer[0x45E8 - 0x10]; };
struct Ext160 { uint8_t f0; char pad[0x127]; int32_t f128; int32_t f12c; int32_t f130; };
struct Ext158 { int32_t f0; int32_t f4; };
struct Coll { char pad[0x102]; uint8_t f102; char pad2[0x158 - 0x103]; struct Ext158 *f158; char pad3[4]; struct Ext160 *f160; };
struct Hier { int32_t f0; int32_t f4; char pad[0x14]; int32_t f1c; char pad2[0x18]; int32_t f38; };
struct Anim { char pad[0xc]; int32_t fc; char pad2[8]; struct Hier *f18; };
struct Info { char pad[0x120]; struct ColBlock *f120; };
struct Gobj { char pad[8]; struct Anim *anim; struct Coll *coll; char pad2[0x10]; struct Info *info; };
struct Init { uint8_t f0; };

/* iPlayerCollisionInit: Player collision setup: allocates the 0x45E8-byte collision block, runs the edge and pre-init helpers, creates the four player collision detectors (body, head and the two limb detectors) from one parameter block, links three of them into the push list and sets the push detector state. Returns 1. */
int32_t iPlayerCollisionInit(void *object)
{
    struct Gobj *gobj = object;
    extern void EdgeGobjInit();
    extern void FaceListGobjInit();
    extern void CollisionGobjInit();
    extern int32_t CollisionDetectorCreate(SfAddress *, const void *, void *, uint8_t *);
    extern int32_t CollisionDetectorAddToList();
    extern void InitSetPlayerCollisionList();
    extern void CollisionGobjSetPushDetector();
    struct DetParams p;
    struct Init x;
    struct ColBlock *cb;
    int32_t list;

    x.f0 = 3;
    cb = (struct ColBlock *)EGSMemMalloc(0x45E8);
    gobj->info->f120 = cb;
    EdgeGobjInit(gobj);
    FaceListGobjInit(gobj);
    CollisionGobjInit(gobj, &x);
    gobj->coll->f102 = 1;
    p.f0 = gobj->anim->fc;
    p.f4 = 0;
    p.f8 = -0x39;
    p.fc = 0;
    p.s14 = 0x30;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[0], &p, gobj, cb->buffer);
    p.f0 = gobj->anim->f18->f38;
    p.f4 = 0;
    p.f8 = -4;
    p.fc = 0;
    p.s14 = 0x14;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[3], &p, gobj, cb->buffer);
    p.f0 = gobj->anim->f18->f1c;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[1], &p, gobj, cb->buffer);
    p.f0 = gobj->anim->f18->f4;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[2], &p, gobj, cb->buffer);
    gobj->coll->f160->f130 = 0;
    gobj->coll->f160->f128 = cb->det[0];
    gobj->coll->f160->f12c = cb->det[0];
    list = 0;
    CollisionDetectorAddToList(cb->det[1], 0, &list);
    CollisionDetectorAddToList(cb->det[2], 1, &list);
    CollisionDetectorAddToList(cb->det[3], 2, &list);
    InitSetPlayerCollisionList(gobj, list);
    CollisionGobjSetPushDetector(gobj, -1);
    gobj->coll->f160->f0 = 3;
    gobj->coll->f158->f4 = 0x599;
    return 1;
}

/* SF3 unit: init_function_0b35c | InitFunction_0B35C */
#include "sf3/init_names.h"
#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xB35C (816 bytes): InitFunction_0B35C. Placeholder offset name; no SF1/SF2
 * name is attested. Per-player reset of the two gPlayerInfo records (0x594 bytes each): clears the record and
 * reinitialises its flag words and per-slot tables. Fresh C from the SF3 disassembly. */
typedef struct {
    uint8_t pad000[0x10];
    uint32_t flags10;
    int32_t f014;
    uint8_t pad018[0x1C];
    uint32_t flags34;
    uint8_t pad038[0xAC];
    int32_t f0E4;
    uint8_t pad0E8[0x130];
    uint8_t f218;
    uint8_t pad219[3];
    int32_t f21C;
    int32_t f220;
    int32_t f224;
    int16_t f228[4];
    int16_t f230;
    int16_t f232;
    uint8_t pad234[0x48];
    uint8_t f27C;
    uint8_t pad27D[0x12F];
    int32_t f3AC;
    uint8_t f3B0;
    uint8_t f3B1;
    uint8_t pad3B2[2];
    int32_t f3B4;
    int16_t f3B8[8];
    int16_t f3C8[8];
    int32_t f3D8;
    int32_t f3DC[8];
    int16_t f3FC[8];
    int16_t f40C[8];
    int16_t f41C[8];
    int16_t f42C[8];
    int32_t f43C;
    int16_t f440[10];
    int16_t f454[10];
    uint8_t f468[10];
    uint8_t f472[10];
    uint8_t f47C[10];
    uint8_t pad486[2];
    int32_t f488[41];
    uint8_t f52C[41];
    uint8_t pad555[3];
    int32_t f558;
    uint8_t f55C;
    uint8_t pad55D[3];
    int16_t f560;
    int16_t f562;
    uint8_t pad564[4];
    int32_t f568;
    int32_t f56C;
    int32_t f570;
    uint8_t pad574[0x10];
    int32_t f584;
    int32_t f588;
    int32_t f58C;
    int32_t f590;
} SfPlayerInfoInit;

void InitResetPlayerRecords(void)
{
    extern SfPlayerInfoInit gPlayerInfo[2];
    extern void *memset();
    int32_t i, j;

    for (i = 0; i < 2; i++) {
        memset(&gPlayerInfo[i], 0, sizeof(SfPlayerInfoInit));
        gPlayerInfo[i].f014 = -1;
        gPlayerInfo[i].f0E4 = 0;
        gPlayerInfo[i].f218 = 1;
        gPlayerInfo[i].f21C = 0;
        gPlayerInfo[i].f220 = 0;
        gPlayerInfo[i].f224 = 0;
        gPlayerInfo[i].f230 = -1;
        gPlayerInfo[i].f232 = -1;
        gPlayerInfo[i].f27C = 0;
        gPlayerInfo[i].f3AC = 0;
        gPlayerInfo[i].f3B0 = 1;
        gPlayerInfo[i].f3B1 = 1;
        gPlayerInfo[i].f568 = -1;
        gPlayerInfo[i].f56C = -1;
        gPlayerInfo[i].f570 = -1;
        gPlayerInfo[i].f584 = -1;
        gPlayerInfo[i].f588 = -1;
        gPlayerInfo[i].f58C = -1;
        gPlayerInfo[i].f590 = -1;
        gPlayerInfo[i].flags10 |= 4;
        gPlayerInfo[i].flags34 &= ~0x10000;
        for (j = 3; j >= 0; j--)
            gPlayerInfo[i].f228[j] = -1;
        gPlayerInfo[i].f3B4 = 0;
        gPlayerInfo[i].f3D8 = 0;
        for (j = 0; j < 8; j++) {
            gPlayerInfo[i].f3C8[j] = 0;
            gPlayerInfo[i].f3B8[j] = -1;
            gPlayerInfo[i].f3DC[j] = -1;
            gPlayerInfo[i].f42C[j] = -1;
            gPlayerInfo[i].f3FC[j] = -1;
            gPlayerInfo[i].f40C[j] = -1;
            gPlayerInfo[i].f41C[j] = -1;
        }
        gPlayerInfo[i].f43C = 0;
        for (j = 0; j < 10; j++) {
            gPlayerInfo[i].f440[j] = -1;
            gPlayerInfo[i].f472[j] = 0;
            gPlayerInfo[i].f468[j] = 0;
            gPlayerInfo[i].f454[j] = 0;
            gPlayerInfo[i].f47C[j] = 0;
        }
        for (j = 0; j < 41; j++) {
            gPlayerInfo[i].f488[j] = -1;
            gPlayerInfo[i].f52C[j] = 0;
        }
        gPlayerInfo[i].f558 = -1;
        gPlayerInfo[i].f55C = 0;
        gPlayerInfo[i].f560 = -1;
        gPlayerInfo[i].f562 = -1;
    }
}

/* SF3 unit: init_function_0b6e4 | InitFunction_0B6E4 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0xB6E4: InitFunction_0B6E4 (2,004 bytes), the SF3 counterpart of SF2 PlayerInit (normalized shape 0.904;
 * SF2 main src/recovered/sf2_player_init.c, used only as a structural guide - its body is register/asm forced). Written for SF3 from
 * the retail disassembly. The assembler pads its .text to 2,016 (12 unowned alignment bytes before NPCInit, flagged on the row). */#include <stdint.h>

typedef struct SfPiBounds {
    uint8_t unknown00[0x18];
    int32_t extent;
    uint8_t unknown1C[8];
    uint32_t model;
} SfPiBounds;

typedef struct SfPiAnim {
    uint8_t unknown00[9];
    uint8_t mode;
    uint8_t flags;
    uint8_t unknown0B;
    uint32_t frame;
    SfPiBounds *bounds;
    uint16_t id;
    int8_t b16;
    uint8_t unknown17;
    int32_t f18;
} SfPiAnim;

typedef struct SfPiCollision {
    uint8_t unknown000[0x102];
    uint8_t type;
} SfPiCollision;

typedef struct SfPiGobj {
    uint8_t active;
    uint8_t unknown01;
    int16_t id;
    int32_t kind;
    SfPiAnim *anim;
    SfPiCollision *collision;
    int32_t f10;
    uint8_t unknown14[4];
    struct SfPiState *info;
    uint8_t unknown1C[4];
    struct SfPiPlayer *player;
    uint8_t unknown24;
    int8_t link;
    uint8_t b26;
    uint8_t b27;
} SfPiGobj;

typedef struct SfPiOptions {
    uint8_t unknown00[8];
    uint32_t flags;
    int32_t f0C;
    uint32_t tick;
    int32_t f14;
    int32_t f18;
    int32_t f1C;
    int32_t f20;
    int32_t f24;
    uint8_t unknown28[0x44 - 0x28];
} SfPiOptions;

typedef struct SfPiCamera {
    uint8_t *camera;
} SfPiCamera;

typedef struct SfPiPlayer {
    SfPiGobj *actor;
    uint8_t attach[0x34];
    uint32_t hmd;
    uint8_t unknown03C[0xF0 - 0x3C];
    uint32_t inter;
    uint8_t unknown0F4[4];
    SfPiCamera *view;
    uint8_t unknown0FC[0x124 - 0xFC];
    uint8_t b124;
    uint8_t unknown125[0x3B1 - 0x125];
    uint8_t flight;
    uint8_t unknown3B2[0x564 - 0x3B2];
    SfPiOptions *options;
    uint8_t unknown568[0x594 - 0x568];
} SfPiPlayer;

typedef struct SfPiMatrix {
    int16_t m[10];
    int32_t x, y, z;
} SfPiMatrix;

typedef struct SfPiVec {
    int32_t x, y, z, pad;
} SfPiVec;

typedef struct SfPiState {
    uint8_t unknown00[0xE];
    int16_t hE;
    uint8_t unknown10[76 - 0x38 - 0x10];
} SfPiState;

typedef struct SfPiObjectInfo {
    uint8_t unknown00[0x38];
    SfPiState state;
} SfPiObjectInfo;

typedef struct SfPiCameraArray {
    uint8_t unknown000[0x9C];
    SfPiAnim *anim;
    uint8_t unknown0A0[0x1A2 - 0xA0];
    int16_t h1A2;
} SfPiCameraArray;

void InitPlayerObject(SfPiGobj *gobj, uint32_t *frame, uint8_t *move)
{
    /* FORCED: one empty asm statement (scheduling barrier) between the gobj->info store and the gobj->b26 = 1 store.
     * Natural C reaches 5 differing words (r10 sched1 dump: both stores use the same base register, so gcc 2.7.2 sees no
     * dependence and launches li/sb b26 above the info chain; retail keeps it after the info store). ~30 natural variants tried
     * (statement order, pointer/slot forms, inline helpers, bitfield, global struct, -fno-schedule-insns). */
    extern SfPiPlayer gPlayerInfo[2];
    extern uint8_t D_80121B78, gMultiPlayerFlag;
    extern uint32_t D_8012240C[2];
    extern char D_8015EC0C[], D_8015EC70[], D_8015EC7C[], D_8015EC88[], D_8015EC94[];
    extern uint32_t D_8016EB60;
    extern uint8_t initBuffer_8012D3C8[];
    extern SfPiOptions gMpInfo[3];
    extern uint32_t gSystemTick;
    extern uint32_t sf3_level_permanent_hog_word;
    extern SfPiCamera *D_80121D54[2];
    extern uint32_t D_801173F0;
    extern SfPiCameraArray gCameraArray;
    extern SfPiGobj *D_8012E2CC[];
    extern uint32_t D_8012E348[];
    extern SfPiGobj *gInEOLState;
    extern SfPiObjectInfo *gameObjectsInfo;
    extern uint8_t D_8012241C, D_80122420, D_801223DC, sf3_player_no_fall_flag;
    extern int32_t playerWeaponActionPending;
    extern uint32_t InterfaceCreate(SfPiPlayer *player);
    extern void InitLookupHogBlock(uint32_t hog, const char *name, uint32_t *out);
    extern void EGSDisplayFixupMPC(uint32_t hmd, int32_t a, int32_t b);
    extern void EGSAnimHMDCreate(uint32_t hmd, uint8_t *buffer, int32_t a, int32_t b, SfPiAnim **out, int32_t c);
    extern void InitBxv(SfPiBounds *bounds);
    extern void GameCameraActivateAndDisplay(SfPiCamera *view, int32_t on, SfPiGobj *gobj);
    extern void EGSCameraSetReferenceAnim(uint8_t *camera, SfPiAnim *anim);
    extern void EGSLensFlareInitCamera(uint8_t *camera, int32_t count, uint32_t textures);
    extern void JoystickInit(int32_t port);
    extern void EGSDeviceControllerVibrate(int32_t mode, int32_t port, int32_t a, int32_t b);
    extern void JoystickSetFlightControls(SfPiGobj *gobj, uint32_t on);
    extern void EGSDisplayAddAnim(SfPiCameraArray *camera, SfPiAnim *anim);
    extern void CobjAddBulletCollisionBoxGobj(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c);
    extern void CobjAddCollisionBoxGobj(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void LevelGetGameObjectMatrix(int32_t id, SfPiMatrix *matrix);
    extern void MovementGobjInit(SfPiGobj *gobj, SfPiMatrix *matrix, int32_t a, int32_t b, int32_t c);
    extern void MovementGobjInitCAS(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f);
    extern void PhysicsGobjBasicInit(SfPiGobj *gobj, int32_t a, int32_t b);
    extern int32_t iPlayerCollisionInit(void *object);
    extern void JoystickCameraRequestCutToBehind(SfPiGobj *gobj);
    extern void LevelGetModel(const char *name, uint32_t *model);
    extern void *EGSMemMalloc(int32_t size);
    extern void EGSFrameCreate(uint32_t *frame);
    extern void EGSAnimSimpleCreate(uint32_t model, uint32_t frame, uint32_t flags, SfPiAnim **out);
    extern void CollisionGobjBasicInit(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern void InitPlayerAttachment(uint8_t *attach, SfPiGobj *gobj, uint32_t frame);
    extern void SysSoundClearCBINFO(void);
    extern void InitPlayerHotboxBitsets(SfPiGobj *gobj);
    extern void InitFunction_0DEC0(SfPiGobj *gobj);
    SfPiMatrix matrix;
    uint32_t hmd[2];
    SfPiVec pos;
    uint32_t model;
    uint32_t objFrame;
    SfPiPlayer *player;
    SfPiOptions *options;
    SfPiBounds *bounds;
    SfPiGobj *obj;
    int32_t index;
    int32_t extent;
    int32_t count;
    int32_t i;

    (void)move;
    for (i = 0; i < 2; i++) {
        if (gPlayerInfo[i].actor == 0) {
            gPlayerInfo[i].actor = gobj;
            gobj->player = &gPlayerInfo[i];
            break;
        }
    }
    player = gobj->player;
    player->inter = InterfaceCreate(player);
    index = player != &gPlayerInfo[0];
    if (D_80121B78) {
        if (index == 0 || gMultiPlayerFlag) {
            if (gMultiPlayerFlag) {
                InitLookupHogBlock(D_8012240C[index], D_8015EC0C, &hmd[0]);
                EGSDisplayFixupMPC(hmd[0], index ? 15 : 14, index ? 510 : 490);
            } else {
                hmd[0] = D_8016EB60;
                EGSDisplayFixupMPC(hmd[0], 15, 510);
            }
            EGSAnimHMDCreate(hmd[0], initBuffer_8012D3C8, 0, 30, &gobj->anim, 0);
            if (gMultiPlayerFlag) {
                InitLookupHogBlock(D_8012240C[index], D_8015EC70, &hmd[1]);
                EGSDisplayFixupMPC(hmd[1], index ? 15 : 14, index ? 510 : 490);
                gobj->anim->bounds->model = hmd[1];
                gobj->anim->flags |= 8;
                gobj->player->options = gobj == gPlayerInfo[0].actor ? &gMpInfo[1]
                                      : gobj == gPlayerInfo[1].actor ? &gMpInfo[2] : &gMpInfo[0];
                gobj->player->options->f0C = 0;
                gobj->player->options->tick = gSystemTick;
                gobj->player->options->f14 = 0;
                gobj->player->options->f20 = 0;
                gobj->player->options->f24 = 0;
                gobj->player->options->f1C = 0;
                gobj->player->options->f18 = 0;
                gobj->info->hE = 0;
            }
        }
    } else {
        InitLookupHogBlock(sf3_level_permanent_hog_word, D_8015EC7C, &gobj->player->hmd);
        EGSAnimHMDCreate(gobj->player->hmd, initBuffer_8012D3C8, 0, 30, &gobj->anim, 0);
    }
    gobj->anim->id = gobj->id + 0x2000;
    bounds = gobj->anim->bounds;
    extent = bounds->extent;
    bounds->extent = 32;
    InitBxv(gobj->anim->bounds);
    bounds->extent = (int16_t)extent;
    gobj->player->view = D_80121D54[index];
    GameCameraActivateAndDisplay(gobj->player->view, 1, gobj);
    EGSCameraSetReferenceAnim(gobj->player->view->camera, gobj->anim);
    EGSLensFlareInitCamera(gobj->player->view->camera, 4, D_801173F0);
    JoystickInit(index);
    options = &gMpInfo[index + 1];
    EGSDeviceControllerVibrate(options->flags & 0x400 ? 3 : 4, index ? 4 : 0, 0, 0);
    JoystickSetFlightControls(gobj, (options->flags >> 9) & 1);
    gPlayerInfo[index].flight = (options->flags >> 11) & 1;
    EGSDisplayAddAnim(&gCameraArray, gobj->anim);
    if (gobj->anim == gCameraArray.anim)
        gCameraArray.h1A2 = -1;
    else
        gobj->anim->b16 = -1;
    CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
    CobjAddCollisionBoxGobj(gobj, 1, 0, 1, 0);
    *frame = gobj->anim->frame;
    LevelGetGameObjectMatrix(gobj->id, &matrix);
    pos.x = matrix.x;
    pos.y = matrix.y;
    pos.z = matrix.z;
    pos.y += 0x69;
    matrix.x = pos.x;
    matrix.y = pos.y;
    matrix.z = pos.z;
    MovementGobjInit(gobj, &matrix, 0, 0, 1);
    MovementGobjInitCAS(gobj, 0x75C0, 0x18500, 0x1000, 0xE66, 0x599, 1);
    PhysicsGobjBasicInit(gobj, 0x1000, 1);
    iPlayerCollisionInit(gobj);
    JoystickCameraRequestCutToBehind(gobj);
    LevelGetModel(D_8015EC88, &model);
    count = gobj == gPlayerInfo[0].actor ? 4 : 1;
    for (i = 0; i < count; i++) {
        obj = EGSMemMalloc(0x28);
        EGSFrameCreate(&objFrame);
        EGSAnimSimpleCreate(model, objFrame, 0x4010000, &obj->anim);
        obj->anim->f18 = 0;
        obj->anim->mode = 0x11;
        obj->anim->f18 = 0;
        obj->collision = 0;
        MovementGobjInit(obj, &matrix, 0, 0, 0);
        PhysicsGobjBasicInit(obj, 0x1000, 1);
        CollisionGobjBasicInit(obj, -0x7FFF, 0x199, 0xF99, -1, -1);
        obj->collision->type = 5;
        obj->id = 0x29A;
        obj->b26 = 9;
        obj->active = 1;
        obj->f10 = 0;
        obj->kind = 0x1F;
        if (i == 0) {
            InitPlayerAttachment(gobj->player->attach, obj, objFrame);
        } else {
            D_8012E2CC[i] = obj;
            D_8012E348[i] = objFrame;
            obj->link = i - 1;
        }
    }
    LevelGetModel(D_8015EC94, &model);
    if (model) {
        gInEOLState = EGSMemMalloc(0x28);
        EGSAnimSimpleCreate(model, gobj->anim->frame, 0x4010000, &gInEOLState->anim);
        gInEOLState->anim->f18 = 0;
        gInEOLState->anim->mode = 0x11;
        gInEOLState->anim->f18 = 0;
    }
    gobj->b27 = 0;
    gobj->info = &gameObjectsInfo[gobj->id].state;
    __asm__("");
    gobj->b26 = 1;
    D_8012241C = 0;
    D_80122420 = 0;
    playerWeaponActionPending = 0;
    D_801223DC = 0;
    SysSoundClearCBINFO();
    sf3_player_no_fall_flag = 0;
    InitPlayerHotboxBitsets(gobj);
    player->b124 = 0;
    InitFunction_0DEC0(gobj);
}



/* SF3 unit: init_npc_init | NPCInit */
/* SF3 INIT +0xBEB8: ported from SF2 src/recovered/overlay_sweep_round8.c (NPCInit) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8011F860->D_801225B0, D_8011F870->D_801225C0, D_8011F874->D_801225C4, D_8011F880->D_801225D0, D_8011F898->D_801225E8, D_8011F89C->D_801225EC, D_8011F8C8->D_80122618, D_8011F8D8->D_80122628, D_801340E8->D_80137C6C, D_801348DC->D_80138460. */
#include "sf2/recovered.h"

/* NPCInit: January SYPHON.MAP name. Resets the NPC activation, generator, pop and visibility globals and initialises
 * the five movement info records. */
void NPCInit(void) {
    extern int16_t D_801225B0;
    extern int16_t D_801225C0;
    extern int16_t D_801225C4;
    extern int8_t D_801225D0;
    extern int32_t D_801225E8;
    extern uint8_t D_801225EC;
    extern int16_t D_80122618[3];
    extern int16_t D_80122628;
    extern int32_t D_80138460[11];
    extern uint8_t D_80137C6C[5][0x190];
    extern int8_t NPCEndActivationFlag;
    extern int8_t NPCNumActive;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int16_t aimID;
    extern int16_t bossSafeThreshold;
    extern int16_t generatedID;
    extern int16_t generatorSlotID;
    extern int32_t npcCluelessVisibilityOverride;
    extern int32_t npcCombatVisibilityOverride;
    extern int8_t npcDeathfallScreamFlag;
    extern void LOSOverride(int32_t a, int32_t b);
    extern void MovementInfoInit(void *m);
    int32_t i;
    { int32_t v = -1; for (i = 10; i >= 0; i--) { D_80138460[i] = v; } }
    { int16_t v = -1; for (i = 2; i >= 0; i--) { D_80122618[i] = v; } }

    NPCNumActive = 0;
    NPCEndActivationFlag = 0;
    aimID = -1;
    generatedID = -1;
    D_801225E8 = -0x28;
    generatorSlotID = -1;
    D_801225C0 = -1;
    D_801225C4 = -1;
    npcDeathfallScreamFlag = 0;
    D_801225D0 = 0;
    LOSOverride(0, -1);
    D_801225EC = 0x8C;
    NPCPopRemoveID = -1;
    NPCPopAddID = -1;
    D_801225B0 = -1;
    bossSafeThreshold = 0x800;
    D_80122628 = -1;
    for (i = 0; i < 5; i++) {
        MovementInfoInit(D_80137C6C[i]);
    }
    npcCluelessVisibilityOverride = -1;
    npcCombatVisibilityOverride = -1;
}

/* SF3 unit: init_npcinit_data | NPCInitData */
/* SF3 retail BIN/INIT.OVL +0xBFFC: NPCInitData. Ported from the SF2 recovered
 * src/recovered/overlay_init_round62.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void NPCInitData(void)
{
    extern uint8_t npcData_80138490[];
    extern uint32_t npcSlots_80137C58[];
    extern uint8_t npcFlag_80122620;
    extern int16_t npcIndex_801225FC;
    extern SfAddress InitCallee_80089C54(SfAddress callback);
    extern SfAddress InitCallee_80089C64(SfAddress callback);
    int16_t *first;
    int16_t *second;
    uint32_t *third;
    uint8_t *base;
    int32_t i;
    int16_t sentinel;
    uint8_t active;
    int32_t slotSentinel;
    i = 0;
    sentinel = -1;
    active = 2;
    base = npcData_80138490;
    third = (uint32_t *)(base + 0x20);
    second = (int16_t *)(base + 0xC);
    first = (int16_t *)base;
    for (; i < 6; i++) {
        *first = sentinel;
        *second = 0;
        npcData_80138490[0x18 + i] = active;
        *third = 0;
        ++third;
        ++second;
        ++first;
    }
    InitCallee_80089C54(0);
    InitCallee_80089C64(0);
    npcFlag_80122620 = 0;
    npcIndex_801225FC = -1;
    slotSentinel = -1;
    for (i = 4; i >= 0; --i) {
        npcSlots_80137C58[i] = slotSentinel;
    }
}

/* SF3 unit: init_particle_init | ParticleInit */
/* SF3 retail BIN/INIT.OVL +0xC13C..+0xC430: ParticleInit (756 bytes); the assembler pads its .text to 768 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* ParticleInit (SF2 twin): particle groups, pools, point-source lights and the cosine table. Renamed labels: D_8011F7C0->D_80122510, D_8011F7D0->D_80122520, D_8011F7D4->D_80122524, D_8011F7E0->D_80122530, D_8011F7E4->D_80122534, D_8011F800->D_80122550, D_8011F804->D_80122554, D_8011F828->D_80122578, D_8011F82C->D_8012257C, D_8011F83C->D_8012258C, D_8012FCBC->D_801332E0, D_80133300->D_80136924, D_80133304->D_80136928, D_80133350->D_80136974, sf_particle_find_floor_override_8011f7c8->sf_particle_find_floor_override_80122518. */
/* ParticleInit: Particle system init: 40 particle groups (pool and update list), the second-camera particle buffer in multiplayer, resets the group pool, the 120 particles and all particle state words, creates the two point-source lights with their frames, posts the particle-ready message, fills the 32-entry cosine table and runs ParticleUpdateGlass. */
void ParticleInit(void)
{
    struct PGroup { int32_t f0; uint8_t pad04[0x1c]; int16_t f20; uint8_t pad22[6]; int16_t f28; uint8_t pad2a[2]; uint8_t f2c; uint8_t f2d; uint8_t f2e; uint8_t f2f; uint8_t f30; uint8_t pad31[11]; };
    struct PPart { uint32_t f0; uint8_t pad04[2]; int16_t f6; uint8_t pad08[0x6c]; };
    struct PLight { uint8_t pad00[0x2c]; SfAddress frame; uint8_t pad30[4]; };
    extern int16_t numGroups;
    extern struct PGroup *particleGroupPool;
    extern uint8_t *groupUpdateList;
    extern SfAddress camera2Particle;
    extern int16_t groupUpdateListIndex;
    extern int16_t D_80122550;
    extern struct PPart D_801332E0[];
    extern struct PLight D_80136974[];
    extern int16_t D_80122510;
    extern int16_t numActiveGroups;
    extern int16_t numActiveParticles;
    extern int16_t D_80122520;
    extern uint32_t sf_particle_find_floor_override_80122518;
    extern int16_t D_8012258C;
    extern int8_t D_80122534;
    extern int32_t fireLightGroup;
    extern int32_t prevFireLightGroup;
    extern int16_t particleTaserState;
    extern int32_t tracerGroup;
    extern int32_t shellGroup;
    extern int32_t D_80122554;
    extern int8_t particleHotboxFlag;
    extern int8_t D_8012257C;
    extern int8_t D_80122578;
    extern int32_t D_80136928;
    extern int32_t D_80136924;
    extern int32_t particleWind;
    extern int8_t externalWindFlag;
    extern int32_t D_80122524;
    extern int8_t D_80122530;
    extern int16_t cosTable[];
    extern int32_t EGSFrameCreate(SfAddress *frame);
    extern void ParticleUpdateGlass(struct PGroup *pool);
    int32_t i;

    numGroups = 40;
    particleGroupPool = (struct PGroup *)EGSMemMalloc(numGroups * sizeof(struct PGroup));
    groupUpdateList = (uint8_t *)EGSMemMalloc(numGroups + 1);
    if (gMultiPlayerFlag != 0)
        camera2Particle = EGSMemMalloc(0x2D00);
    for (i = 0; i < numGroups; i++) {
        struct PGroup *g = &particleGroupPool[i];
        g->f2c = 0xFF;
        g->f2f = 0;
        g->f2d = 0;
        g->f2e = 0;
        g->f30 = i;
        g->f0 = 0;
        g->f28 = -1;
        g->f20 = 0;
        groupUpdateList[i] = 0xFF;
    }
    groupUpdateList[numGroups] = 0xFF;
    groupUpdateListIndex = 0;
    D_80122550 = 0;
    for (i = 0; i < 120; i++) {
        D_801332E0[i].f6 = -0x8000;
        D_801332E0[i].f0 &= 0xF9FFFFFF;
    }
    D_80122510 = 0;
    numActiveGroups = 0;
    numActiveParticles = 0;
    D_80122520 = 0;
    sf_particle_find_floor_override_80122518 = 0x80000001;
    D_8012258C = 0;
    D_80122534 = 0;
    fireLightGroup = 0;
    prevFireLightGroup = 0;
    particleTaserState = 0;
    tracerGroup = 0;
    shellGroup = 0;
    D_80122554 = 0;
    particleHotboxFlag = 0;
    D_8012257C = 0;
    D_80122578 = 0;
    D_80136928 = 0;
    D_80136924 = 0;
    particleWind = 0;
    externalWindFlag = 0;
    D_80122524 = 0;
    D_80122530 = 0;
    for (i = 0; i < 2; i++) {
        EGSDisplayPointSourceInit((uint8_t *)&D_80136974[i]);
        EGSFrameCreate(&D_80136974[i].frame);
        EGSDisplayPointSourceFrame((uint32_t *)&D_80136974[i], D_80136974[i].frame);
        EGSDisplayPointSourceParams((uint8_t *)&D_80136974[i], 100, 0x20FFFFFF);
    }
    SysPostMessage(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    for (i = 0; i < 32; i++)
        cosTable[i] = rcos(i << 7);
    ParticleUpdateGlass(particleGroupPool);
}

/* SF3 unit: init_function_0c478 | InitFunction_0C478 */
#include "sf3/init_names.h"
#include <stdint.h>

typedef struct {
    int32_t vx, vy, vz, pad;
} InitVector;

/* SF3 INIT +0xC478: clears the x/y/z words of five consecutive vectors at +0x1330
 * of the passed object. Placeholder offset name; no SF1/SF2 name is attested. */
void InitClearCameraVectors(uint8_t *camera)
{
    InitVector *v = (InitVector *)(camera + 0x1330);

    v[0].vx = 0; v[0].vy = 0; v[0].vz = 0;
    v[1].vx = 0; v[1].vy = 0; v[1].vz = 0;
    v[2].vx = 0; v[2].vy = 0; v[2].vz = 0;
    v[3].vx = 0; v[3].vy = 0; v[3].vz = 0;
    v[4].vx = 0; v[4].vy = 0; v[4].vz = 0;
}
/* SF3 unit: init_function_0c4b8 | InitFunction_0C4B8 */
#include "sf3/init_names.h"
#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0xC4B8 (1,128 bytes): InitFunction_0C4B8. Placeholder offset name; no SF1/SF2
 * name is attested. Scrim setup: sets the camera's scrim flag depending on whether the level model is found,
 * then builds the thirteen DR_MOVE scrim primitives and their source rectangles and creates the scrim
 * animation. Fresh C from the SF3 disassembly. */
typedef struct { int16_t x, y, w, h; } SfRect;
typedef struct { int16_t vx, vy; } SfDVec;
typedef struct { uint32_t tag; uint32_t code[5]; } SfDrMove;
typedef struct { void *next; int16_t flag; int16_t pad; SfDrMove prim; } SfScrimMove;

extern uint8_t *gLevData;
extern SfScrimMove mPMI[13];
extern SfRect D_8012D360[13];
extern char D_8015ECA0[];
extern char D_8015ECAC[];
extern void LevelGetModel(char *name, uint8_t **model);
extern uint8_t *GameCameraCreateScrimAnim(uint8_t *camera, uint8_t *model);
extern void GameCameraSetScrimFlag(uint8_t *camera, int flag);
extern void GameCameraSetScrimFR(uint8_t *camera, int fr);
extern void SetDrawMove(SfDrMove *p, SfRect *rect, int x, int y);
extern void InitClearCameraVectors(uint8_t *camera);

void InitCameraScrim(uint8_t *camera)
{
    uint8_t *model = 0;
    uint8_t found = 0;
    uint8_t *anim;
    int i;
    SfScrimMove *m;

    if (camera == 0)
        return;
    for (i = 0; i < 2; i++) {
        switch (i) {
        case 0:
            LevelGetModel(D_8015ECA0, &model);
            break;
        case 1:
            LevelGetModel(D_8015ECAC, &model);
            break;
        }
        if (model) {
            anim = GameCameraCreateScrimAnim(camera, model);
            ((uint8_t **)(camera + 0x1320))[i] = anim;
            found = 1;
            *(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) |= 0x20000000;
        }
    }
    if (found)
        GameCameraSetScrimFlag(camera, 1);
    else
        GameCameraSetScrimFlag(camera, -1);
    if (*(int16_t *)(gLevData + 0x54)) {
        SfDVec vram, tex;

        vram.vx = *(int16_t *)(gLevData + 0x54);
        vram.vy = *(int16_t *)(gLevData + 0x56);
        tex.vx = *(int16_t *)(gLevData + 0x58);
        tex.vy = *(int16_t *)(gLevData + 0x5A);
        D_8012D360[0].x = vram.vx;        D_8012D360[0].y = vram.vy;        D_8012D360[0].w = 1; D_8012D360[0].h = 0x40;
        D_8012D360[1].x = vram.vx + 0x3F; D_8012D360[1].y = vram.vy + 0x40; D_8012D360[1].w = 1; D_8012D360[1].h = 0x40;
        D_8012D360[2].x = vram.vx;        D_8012D360[2].y = vram.vy + 0x40; D_8012D360[2].w = 1; D_8012D360[2].h = 0x40;
        D_8012D360[3].x = vram.vx;        D_8012D360[3].y = vram.vy + 0x80; D_8012D360[3].w = 1; D_8012D360[3].h = 0x40;
        D_8012D360[4].x = vram.vx + 0x3F; D_8012D360[4].y = vram.vy + 0xC0; D_8012D360[4].w = 1; D_8012D360[4].h = 0x40;
        D_8012D360[5].x = vram.vx;        D_8012D360[5].y = vram.vy + 0xC0; D_8012D360[5].w = 1; D_8012D360[5].h = 0x40;
        for (i = 0; i < 6; i++) {
            SetDrawMove(&mPMI[i].prim, &D_8012D360[i], tex.vx + i, tex.vy);
            m = &mPMI[i];
            m->flag = 1;
            m->next = 0;
        }
        D_8012D360[6].x = vram.vx + 1; D_8012D360[6].y = vram.vy; D_8012D360[6].w = 0x3F; D_8012D360[6].h = 0x100;
        SetDrawMove(&mPMI[6].prim, &D_8012D360[6], vram.vx, vram.vy);
        mPMI[6].flag = 1;
        mPMI[6].next = 0;
        for (i = 7; i < 13; i++) {
            int16_t x = tex.vx - 7;

            D_8012D360[i].x = x + i;
            D_8012D360[i].y = tex.vy;
            D_8012D360[i].w = 1;
            D_8012D360[i].h = 0x40;
        }
        SetDrawMove(&mPMI[7].prim, &D_8012D360[7], vram.vx + 0x3F, vram.vy + 0x40);
        mPMI[7].flag = 1;
        mPMI[7].next = 0;
        SetDrawMove(&mPMI[8].prim, &D_8012D360[8], vram.vx + 0x3E, vram.vy + 0x40);
        mPMI[8].flag = 1;
        mPMI[8].next = 0;
        SetDrawMove(&mPMI[9].prim, &D_8012D360[9], vram.vx + 0x3F, vram.vy);
        mPMI[9].flag = 1;
        mPMI[9].next = 0;
        SetDrawMove(&mPMI[10].prim, &D_8012D360[10], vram.vx + 0x3F, vram.vy + 0xC0);
        mPMI[10].flag = 1;
        mPMI[10].next = 0;
        SetDrawMove(&mPMI[11].prim, &D_8012D360[11], vram.vx + 0x3E, vram.vy + 0xC0);
        mPMI[11].flag = 1;
        mPMI[11].next = 0;
        SetDrawMove(&mPMI[12].prim, &D_8012D360[12], vram.vx + 0x3F, vram.vy + 0x80);
        mPMI[12].flag = 1;
        mPMI[12].next = 0;
        GameCameraSetScrimFR(camera, 1);
    } else {
        GameCameraSetScrimFR(camera, 0);
    }
    InitClearCameraVectors(camera);
}
/* SF3 unit: init_init_function_0c6b4 | InitFunction_0C6B4 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0xC920: InitFunction_0C6B4. Ported from the SF2 recovered
 * src/recovered/overlay_init_round67.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

typedef struct {
    uint8_t reserved[0x578];
    SfAddress active;
    SfAddress scratch;
} InitHotboxState;

void InitPlayerHotboxBitsets(uint8_t *object)
{
    extern int32_t initAllocLength_80121F78;
    extern int32_t initAllocBytes_80121F7C;
    InitHotboxState **player = (InitHotboxState **)(object + 0x20);
    int32_t bitCount = initAllocLength_80121F78;
    if (bitCount) {
        SfAddress active;
        SfAddress scratch;
        /* The collision pass clears scratch before testing the current
         * sector. The other bitset survives for the exit checks. */
        initAllocBytes_80121F7C = ((bitCount + 31) / 32) * 4;
        active = EGSMemMalloc(initAllocBytes_80121F7C);
        (*player)->active = active;
        EGSMiscMemset((uint32_t *)(uintptr_t)(*player)->active, 0, initAllocBytes_80121F7C);
        scratch = EGSMemMalloc(initAllocBytes_80121F7C);
        (*player)->scratch = scratch;
        EGSMiscMemset((uint32_t *)(uintptr_t)(*player)->scratch, 0, initAllocBytes_80121F7C);
    }
}

/* SF3 unit: init_script_init | ScriptInit */
/* SF3 retail BIN/INIT.OVL +0xC9D0..+0xCBAC: ScriptInit (476 bytes); the assembler pads its .text to 480 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* ScriptInit (SF2 twin): script system init - resets the script/XA/subtitle state, builds the opcode dictionaries once, loads the level script file and relocates each script's six section pointers, then resets the scripts or finds the level script. Renamed labels: D_8010C874->D_8010F594, D_8011F9D4->D_80122730, D_80158C50->D_8015ECB8, D_80158C5C->D_8015ECC4, D_80168940->D_8016EC1C, D_8011F330->D_80122078. */
/* ScriptInit: Script system init: resets the script/XA/subtitle state, builds the opcode dictionaries once, loads the level's script file and relocates every script's six section pointers (registering each in ssScriptArray), then resets the scripts or, for a level reload, finds the level script by name. */
void ScriptInit(int32_t level)
{
    struct Script { uint8_t pad00[8]; uint8_t *p8; uint8_t *pc; uint8_t *p10; uint8_t *p14; uint8_t *p18; uint8_t *p1c; };
    extern int16_t ssThisXA;
    extern int32_t ssScriptList;
    extern int32_t ssCurrentScript;
    extern int32_t gModelLoadedGobj;
    extern int32_t ssThisXATime;
    extern int32_t ssExecuteTime;
    extern int32_t ssSubtitleString;
    extern int32_t ssSubtitlePacket;
    extern int16_t D_80122078[];
    extern int16_t D_8012205A;
    extern int16_t D_8012205C;
    extern uint8_t D_8016EC1C;
    extern int16_t gSysInfo;
    extern char *D_8010F594[];
    extern char D_8015ECB8[];
    extern char D_8015ECC4[];
    extern int32_t *D_80122730;
    extern int16_t ssScriptCount;
    extern struct Script *ssScriptArray[];
    extern struct Script *ssLevelScript;
    extern void BuildOpcodeDictionaries(void);
    extern int32_t SysLoadData(char *name, int32_t **out, int32_t a);
    extern void ScriptReset(void);
    extern struct Script *FindScriptByName(char *name);
    char buf[40];
    int32_t i;
    int32_t *p;

    ssScriptList = 0;
    ssCurrentScript = 0;
    gModelLoadedGobj = 0;
    ssThisXA = -1;
    ssThisXATime = 0;
    ssExecuteTime = 0;
    ssSubtitleString = -1;
    ssSubtitlePacket = 0;
    D_8012205A = -1;
    D_8012205C = -1;
    { int32_t k; for (k = 0; k < 2; k++) D_80122078[k] = -1; }
    if (D_8016EC1C == 0) {
        BuildOpcodeDictionaries();
        D_8016EC1C = 1;
    }
    sprintf(buf, D_8015ECB8, D_8010F594[gSysInfo], D_8010F594[gSysInfo]);
    if (SysLoadData(buf, &D_80122730, 0) != 0) {
        ssScriptCount = D_80122730[0];
        p = D_80122730 + 1;
        for (i = 0; i < ssScriptCount; i++, p++) {
            struct Script *s = (struct Script *)((uint8_t *)D_80122730 + *p);
            s->p8 = (uint8_t *)s + (int32_t)s->p8;
            s->pc = (uint8_t *)s + (int32_t)s->pc;
            s->p10 = (uint8_t *)s + (int32_t)s->p10;
            s->p14 = (uint8_t *)s + (int32_t)s->p14;
            s->p18 = (uint8_t *)s + (int32_t)s->p18;
            s->p1c = (uint8_t *)s + (int32_t)s->p1c;
            ssScriptArray[i] = s;
        }
        if (level == 0)
            ScriptReset();
        else
            ssLevelScript = FindScriptByName(D_8015ECC4);
    }
}

/* SF3 unit: init_function_0cbec | InitFunction_0CBEC */
#include "sf3/init_names.h"
#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xCBEC (912 bytes): InitFunction_0CBEC. Placeholder offset name; no SF1/SF2
 * name is attested. Builds the multiplayer split-screen interface block (sf_mp_interface_801177dc, read by
 * iInterfaceAnimateMP): frame triangles, boxes, divider and tick lines, the text sprites and the score strings,
 * positioned by gSplitVertical; with the third string disabled the unused frame/box/tick primitives are
 * deleted again. Fresh C from the SF3 disassembly. */
extern uint8_t *sf_mp_interface_801177dc;
extern uint8_t *menuDisplay;
extern uint8_t gSplitVertical;
extern char D_8015ECCC[];
extern char D_8015ECD0[];
extern char D_8015EC3C[];

typedef struct SfMpInterface {
    uint8_t prims[0x2D8];
    uint8_t *strings[3];
    uint8_t sprites[14][16];
} SfMpInterface;

void InitSplitScreenInterface(void)
{
    extern uint8_t *TextAddPersistentString();
    extern void TextSetStringJustification();
    extern uint8_t *TextReplaceString();
    uint8_t *iface;
    uint8_t *s;
    int32_t i;
    int32_t flag = 0;

    iface = (uint8_t *)EGSMemMalloc(0x3C4);
    sf_mp_interface_801177dc = iface;
    for (i = 0; i < 6; i++) {
        uint8_t *p = iface + 0x150 + i * 0x24;
        EGSDisplayBuildPoly3G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 4; i++) {
        uint8_t *p = iface + 0x228 + i * 0x2C;
        EGSDisplayBuildPoly4G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400, 0, 0x503028, 0x503028);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 2; i++) {
        uint8_t *p = iface + i * 0x18;
        EGSDisplayBuildLineF(p, 0x503028, 0x04000400, 0x04000400);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 2;
    }
    for (i = 0; i < 12; i++) {
        uint8_t *p = iface + 0x30 + i * 0x18;
        EGSDisplayBuildLineF(p, 0x78463C, 0x04000400, 0x04000400);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 2;
    }
    TextSpriteInitialize(iface + 0x2E4, 14);
    if (gSplitVertical)
        s = TextAddPersistentString(D_8015ECCC, iface + 0x2E4, -9, -0x69);
    else
        s = TextAddPersistentString(D_8015ECCC, iface + 0x2E4, -0x93, -8);
    TextSetStringJustification(s, 1);
    ((SfMpInterface *)iface)->strings[0] = TextReplaceString(s, D_8015EC3C);
    if (gSplitVertical)
        s = TextAddPersistentString(D_8015ECCC, iface + 0x314, 8, 0x61);
    else
        s = TextAddPersistentString(D_8015ECCC, iface + 0x314, 0x93, 0);
    ((SfMpInterface *)iface)->strings[1] = TextReplaceString(s, D_8015EC3C);
    if (flag) {
        ((SfMpInterface *)iface)->strings[2] = TextReplaceString(TextAddPersistentString(D_8015ECD0, iface + 0x344, 0, -4), D_8015EC3C);
        TextSetStringJustification(((SfMpInterface *)iface)->strings[2], 0);
    } else {
        for (i = 2; i < 6; i++)
            EGSDisplayDeletePoly((SfAddress)menuDisplay, iface + 0x150 + i * 0x24);
        for (i = 2; i < 4; i++)
            EGSDisplayDeletePoly((SfAddress)menuDisplay, iface + 0x228 + i * 0x2C);
        for (i = 6; i < 12; i++)
            EGSDisplayDeletePoly((SfAddress)menuDisplay, iface + 0x30 + i * 0x18);
        ((SfMpInterface *)iface)->strings[2] = (uint8_t *)-1;
    }
}





/* SF3 unit: init_interface_create | InterfaceCreate */
/* SF3 retail BIN/INIT.OVL +0xCF7C: InterfaceCreate (2,000 bytes; the 2,000-byte .text is exactly the retail allocation). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round13.c (init_0CD00, SF2 637040a). SF3's interface block keeps 13 entries at +0x24 (SF2 12), so every field from +0x54 up moves +4 (block 0x14CC bytes, SF2 0x14C8), and the initial interface mode is 14 (SF2 13). Name from the SF2 SYPHON.MAP order (after iInterfaceCreateMultiplayer). Renamed SF2-address labels: D_8010A490->D_8010D168, D_80114918->D_80117680, D_80158BC8->D_8015EC3C, D_80158C74->D_8015ECDC, D_80168944->D_8016EC20, func_801651E8->func_8016B564. */
/* InterfaceCreate: Creates or reuses one of the two interface slots and builds its camera, display packets, text sprites, weapon sprites and HUD colours. */
uint8_t *InterfaceCreate(int32_t arg)
{
    extern uint8_t *gInterface[2];
    extern int32_t D_8010D168[4];
    extern uint8_t D_80117680[];
    extern uint8_t D_8015EC3C[];
    extern uint8_t D_8015ECDC[];
    extern uint8_t D_8016EC20[];
    extern void func_8016B564(void);
    extern void SpriteCreateMulti(uint8_t *, int32_t, uint8_t *);
    extern int32_t TextAddPersistentString(uint8_t *, uint8_t *, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, uint8_t *);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void LoadImage(uint8_t *, uint8_t *);
    uint8_t *iface;
    uint8_t *b1;
    uint8_t *b2;
    uint8_t *b3;
    uint8_t *b4;
    uint8_t *p;
    int32_t i;
    int32_t j;
    uint8_t *q;
    uint8_t *r;
    int32_t c;
    int32_t s;

    iface = (uint8_t *)EGSMemMalloc(0x14CC);
    for (i = 0; i < 2; i++) {
        if (gInterface[i] == 0) {
            iface = (uint8_t *)EGSMemMalloc(0x14CC);
            gInterface[i] = iface;
            break;
        }
        if (*(int32_t *)(gInterface[i] + 0x20) == 0) {
            iface = gInterface[i];
            *(int32_t *)iface = i;
            *(int32_t *)(iface + 0x20) = arg;
            return iface;
        }
    }
    if (i == 1) {
        func_8016B564();
    }
    *(int32_t *)iface = i;
    EGSCameraCreate(0, (const SfOffset4 *)D_8016EC20, 1, 0, 3, 3, 300, (SfAddress *)(iface + 0x1C));
    *(uint16_t *)(*(uint8_t **)(iface + 0x1C) + 6) &= 0xFFFE;
    *(int32_t *)(iface + 0x20) = arg;
    for (i = 0; i < 13; i++) {
        ((int32_t *)(iface + 0x24))[i] = -1;
    }
    *(int32_t *)(iface + 0x58) = -1;
    *(int32_t *)(iface + 0x60) = 0x1000;
    *(int32_t *)(iface + 0x68) = 14;
    *(int32_t *)(iface + 0x64) = 0;
    *(int32_t *)(iface + 0x6C) = 1;
    *(int32_t *)(iface + 0x70) = 0;
    b1 = iface + 0x74;
    for (i = 0; i < 4; i++) {
        c = D_8010D168[i];
        p = b1 + i * 32;
        EGSDisplayBuildPoly4F(p, c, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
        *(int16_t *)(p + 4) = 1;
        *(int32_t *)p = 0;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
        if (i < 3) {
            for (j = 0; j < 2; j++) {
                q = b1 + 0x80 + (i * 2 + j) * 24;
                EGSDisplayBuildLineF(q, 0xE77E6B, 0x04000400, 0x04000400);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), q);
                *(int16_t *)(q + 4) = 0;
                *(int32_t *)q = 0;
                q[15] |= 2;
            }
        }
    }
    *(int32_t *)(b1 + 0x110) = -1;
    *(int32_t *)(b1 + 0x114) = -1;
    *(int32_t *)(b1 + 0x118) = -1;
    TextSpriteInitialize(b1 + 0x11C, 19);
    *(int32_t *)(b1 + 0x24C) = -1;
    *(int32_t *)(b1 + 0x250) = 0;
    *(int32_t *)(b1 + 0x270) = 0;
    b2 = iface + 0x2E8;
    *(int32_t *)b2 = 0x04000400;
    for (i = 0; i < 12; i++) {
        p = b2 + 4 + i * 128;
        *(int32_t *)p = 0;
        *(int32_t *)(p + 4) = 0;
        EGSDisplayBuildPoly4F(p + 8, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 12) = 0;
        *(int32_t *)(p + 8) = 0;
        EGSDisplayBuildPoly4G(p + 40, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 44) = 3;
        *(int16_t *)(p + 46) = 1;
        *(int32_t *)(p + 40) = 0;
        p[55] |= 2;
        EGSDisplayBuildPoly4G(p + 84, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 88) = 1;
        *(int32_t *)(p + 84) = 0;
        p[99] |= 2;
    }
    EGSDisplayBuildPoly3G(b2 + 0x604, 0xFEC4C4, 0x04000400, 0x04000400, 0x04000400, 0x75583E, 0x75583E);
    *(int32_t *)(b2 + 0x604) = 0;
    for (i = 0; i < 2; i++) {
        p = b2 + 0x628 + i * 32;
        EGSDisplayBuildPoly4F(p, 0x503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 3;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildPoly3G(b2 + 0x668, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
    *(int16_t *)(b2 + 0x66C) = 4;
    *(int32_t *)(b2 + 0x668) = 0;
    b2[0x677] |= 2;
    for (i = 0; i < 5; i++) {
        p = b2 + 0x68C + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildLineG(b2 + 0x704, 0, 0x04000400, 0x04000400, 0);
    *(int32_t *)(b2 + 0x704) = 0;
    EGSDisplayBuildPoly3G(b2 + 0x720, 0, 0x04000400, 0x04000400, 0x04000400, 0, 0);
    *(int32_t *)(b2 + 0x720) = 0;
    b3 = iface + 0xA2C;
    *(int32_t *)b3 = 0;
    SpriteInit(iface + 0xA30, 3);
    for (i = 0; i < 3; i++) {
        r = b3 + 4 + i * 44;
        *(int16_t *)(r + 4) = i << 5;
        *(int16_t *)(r + 6) = 400;
    }
    SpriteCreateMulti(b3 + 0x88, 3, b3 + 4);
    TextSpriteInitialize(b3 + 0x94, 6);
    s = TextReplaceString(TextAddPersistentString(D_8015ECDC, b3 + 0x94, 400, 400), D_8015EC3C);
    TextSetStringIntensity(s, 208, 208, 208);
    *(int32_t *)(b3 + 0xF4) = s;
    *(int32_t *)(b3 + 0xF8) = -5;
    for (i = 0; i < 7; i++) {
        *(int32_t *)(b3 + 0x100 + i * 12) = 0;
    }
    *(int32_t *)(b3 + 0x150) = 6;
    *(int32_t *)(b3 + 0x154) = -1;
    b3[0x158] = 0;
    TextSpriteInitialize(iface + 0xB88, 12);
    *(int32_t *)(iface + 0xC48) = -1;
    *(int32_t *)(iface + 0xC4C) = -1;
    *(int32_t *)(iface + 0xC50) = -1;
    *(int32_t *)(iface + 0xC58) = 0;
    b4 = iface + 0xC60;
    for (i = 0; i < 4; i++) {
        p = b4 + 12 + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
    }
    for (i = 0; i < 36; i++) {
        p = b4 + 108 + i * 24;
        EGSDisplayBuildLineF(p, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 26; i++) {
        p = b4 + 972 + i * 32;
        EGSDisplayBuildPoly4F(p, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 8; i++) {
        p = b4 + 1804 + i * 28;
        EGSDisplayBuildPoly3F(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 4; i++) {
        p = b4 + 2028 + i * 28;
        EGSDisplayBuildLineG(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    iInterfaceHUDColor(iface, 0x503028, 0xE77E6B, 0xD0D0D0);
    *(int32_t *)(iface + 0x14BC) = 0;
    *(int32_t *)(iface + 0x14C0) = 0;
    *(int32_t *)(iface + 0x14C4) = 0;
    *(int32_t *)(iface + 0x14C8) = 0;
    LoadImage(D_80117680, D_80117680 - 0x200);
    return iface;
}

/* SF3 unit: init_interface_health_meter_texture | InterfaceHealthMeterTexture */
/* SF3 retail BIN/INIT.OVL +0xD74C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla.c (MIT). */
#include "sf2/recovered.h"

void InterfaceHealthMeterTexture(uint8_t *texture)
{
    typedef struct {
        uint8_t unknown_000[20];
        int16_t clut[256];
        int16_t rect[4];
    } SfInterfaceMeterView;
    extern SfInterfaceMeterView gInterface;
    extern void *memcpy(void *dest, const void *source, unsigned int size);
    int16_t *clut;
    int32_t i;
    gInterface.rect[0] = *(int16_t *)(texture + 28);
    gInterface.rect[1] = *(int16_t *)(texture + 30);
    gInterface.rect[2] = *(int16_t *)(texture + 32);
    gInterface.rect[3] = *(int16_t *)(texture + 34);
    memcpy(gInterface.clut, *(const void **)(texture + 36), gInterface.rect[2] * 2);
    clut = gInterface.clut;
    for (i = 0; i < 256; i++, clut++) {
        if (*clut & 0x7FFF) {
            *clut |= 0x8000;
        }
    }
}

/* SF3 unit: init_init_set_texture_info_d84c | InitSetTextureInfo_D84C */
/* SF3 retail BIN/INIT.OVL +0xD84C. Name is a guess: fills a 16-byte texture descriptor
 * (mode, texture page, U/V, size, CLUT) from a loaded TIM header view. */
#include "sf2/recovered.h"

extern uint8_t initTextureInfo_80132084[];

void InitSetTextureInfo_D84C(uint8_t *tim, int32_t slot)
{
    uint8_t *info = initTextureInfo_80132084 + slot * 16;
    int32_t mode = *(int32_t *)(tim + 12) & 3;
    uint32_t y = *(uint16_t *)(tim + 18);
    uint32_t x = *(uint16_t *)(tim + 16);
    int32_t shift;
    uint32_t tpage;
    *(int32_t *)info = mode << 24;
    tpage = (mode << 7) | ((y >> 4) & 0x10) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
    *(int16_t *)(info + 4) = tpage & 0x1F;
    shift = 2 - mode;
    info[6] = (*(int16_t *)(tim + 16) - ((tpage & 0xF) << 6)) << shift;
    info[7] = *(uint16_t *)(tim + 18);
    *(int16_t *)(info + 8) = *(uint16_t *)(tim + 20) << shift;
    *(int16_t *)(info + 10) = *(uint16_t *)(tim + 22);
    *(int16_t *)(info + 12) = *(uint16_t *)(tim + 28);
    *(int16_t *)(info + 14) = *(uint16_t *)(tim + 30);
}

/* SF3 unit: init_setup_multi_textures | SetupMultiTextures */
/* SetupMultiTextures: ported from SF2 src/recovered/overlay_sweep_round10.c (SF2 INIT 0x80165FA8, 344 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 INIT +0xD9AC twin; body unchanged. */
#include "sf2/recovered.h"

/* SetupMultiTextures: Loads the bullet, particle and lens-flare multi-texture sets into texture RAM and records their sprite records. */
uint8_t SetupMultiTextures(void *archive, int16_t count, void *list)
{
    typedef struct SfSpriteRecord44 { uint8_t bytes[44]; } SfSpriteRecord44;
    typedef struct TextureSet { int16_t count; int16_t pad; uint8_t **names; SfSpriteRecord44 *sprites; } TextureSet;
    extern TextureSet gMultiTextures[];
    extern int32_t SpriteInitTextureRam(uint32_t archive, uint32_t name, SfSpriteRecord44 *sprite);
    extern int32_t EGSTextureLoad(uint8_t *sprite);
    extern uint8_t *gBulletTextureFnames[];
    extern uint8_t *gParticleTextureFnames[];
    extern uint8_t *gLensFlareTextureFnames[];
    TextureSet *set = (TextureSet *)list;
    uint8_t ok = 1;
    int32_t i, j, n;

    gMultiTextures[0].names = gBulletTextureFnames;
    gMultiTextures[1].names = gParticleTextureFnames;
    gMultiTextures[2].names = gLensFlareTextureFnames;
    for (j = 0; j < count; j++) {
        n = set[j].count;
        for (i = 0; i < n; i++) {
            TextureSet *entry = &set[j];
            if (*entry->names[i] != 0) {
                ok = (uint8_t)SpriteInitTextureRam((uint32_t)(uintptr_t)archive, (uint32_t)(uintptr_t)entry->names[i], &entry->sprites[i]);
                if (ok) {
                    if (EGSTextureLoad((uint8_t *)&entry->sprites[i]))
                        ok = 0;
                }
            }
        }
    }
    return ok;
}

/* SF3 unit: init_face_list_bounding_box_pool | iFaceListInitBoundingBoxPool */
#include "sf3/recovered.h"

void iFaceListInitBoundingBoxPool(uint8_t *level)
{
    struct {
        uint8_t *volatile vertices[4];
        volatile int32_t group;
        int32_t pad0;
        volatile int32_t vertexOffset;
        int32_t pad1;
        volatile int32_t nodeOffset;
        int32_t pad2;
    } scratch;
    register uint8_t *pool __asm__("$11");
    register uint8_t *storage __asm__("$2");
    register int32_t faceIndex __asm__("$22") = 0x1344;
    register int32_t groupOffset __asm__("$19");
    register int32_t offset __asm__("$23");

#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND1(faceIndex);
    offset = 4;
    BIND1(offset);
    scratch.group = 0;
    scratch.nodeOffset = offset;
    storage = *(uint8_t **)(level + 0x20);
    BIND1(storage);
    groupOffset = 0;
    BIND1(groupOffset);
    storage = *(uint8_t **)(storage + 0x120);
    BIND1(storage);
    offset = 0xfc4;
    BIND1(offset);
    scratch.vertexOffset = offset;
    __asm__ ("" : "=r"(storage) : "0"(storage) : "memory");
    pool = storage + 0xbe0;
    BIND1(pool);
    do {
        register int32_t axis __asm__("$6") = 0;
        register int32_t axisOffset __asm__("$15");
        register int32_t nextAxisOffset __asm__("$21");
        register uint8_t *points __asm__("$14");

        BIND1(axis);
        offset = scratch.vertexOffset;
        BIND1(offset);
        nextAxisOffset = 0x30;
        axisOffset = 0;
        __asm__ ("" : "=r"(nextAxisOffset), "=r"(axisOffset) : "0"(nextAxisOffset), "1"(axisOffset));
        points = pool + offset;
        BIND1(points);
        do {
            register int32_t side __asm__("$7") = 0;
            register int32_t axisIndex;
            register int32_t groupStart __asm__("$20");
            register int32_t faceOffset __asm__("$9");
            register int32_t faceIndexInPool __asm__("$2");
            register uint8_t *first __asm__("$13");
            register uint8_t *second __asm__("$12");
            register uint8_t *node __asm__("$18");
            register uint8_t *sliceX __asm__("$5");
            register uint8_t *sliceY __asm__("$8");
            register uint8_t *sliceZ __asm__("$10");
            register int32_t farY __asm__("$24");
            register int32_t nearZ __asm__("$25");
            register int32_t farZ __asm__("$16");
            register int32_t upperZ __asm__("$17");

            BIND1(side);
            axisIndex = axis * 2;
            groupStart = groupOffset;
            __asm__ ("" : "=r"(axisIndex), "=r"(groupStart) : "0"(axisIndex), "1"(groupStart));
            faceIndexInPool = axisOffset + groupOffset;
            BIND1(faceIndexInPool);
            first = pool + faceIndexInPool;
            BIND1(first);
            faceIndexInPool = nextAxisOffset + groupOffset;
            BIND1(faceIndexInPool);
            second = pool + faceIndexInPool;
            BIND1(second);
            offset = scratch.nodeOffset;
            BIND1(offset);
            faceOffset = axisOffset;
            upperZ = 0x20;
            farZ = 0x30;
            nearZ = 0x10;
            sliceZ = points;
            farY = 0x20;
            __asm__ ("" : "=r"(faceOffset), "=r"(upperZ), "=r"(farZ), "=r"(nearZ), "=r"(sliceZ)
                        : "0"(faceOffset), "1"(upperZ), "2"(farZ), "3"(nearZ), "4"(sliceZ));
            BIND1(farY);
            sliceX = sliceZ;
            BIND1(sliceX);
            sliceY = sliceX;
            BIND1(sliceY);
            storage = pool + offset;
            BIND1(storage);
            node = storage + axisOffset;
            BIND1(node);
            do {
                register uint8_t *face __asm__("$3");
                register uintptr_t relativeFace __asm__("$3");
                register uint8_t *fourth __asm__("$2");
                register uint8_t *nodeLink __asm__("$4");
                register uint8_t *faceTag __asm__("$2");
                register int32_t one __asm__("$23") = 1;
                BIND1(one);
                if (axis == one)
                    goto vertices_y;
                if (axis < 2) {
                    if (axis == 0)
                        goto vertices_x;
                    goto set_face;
                }
                if (axis == 2)
                    goto vertices_z;
                goto set_face;
vertices_x:
                fourth = sliceX + 8;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth = sliceX + 24;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = sliceX + 16;
                BIND1(fourth);
                *(uint8_t **)&scratch.vertices[0] = sliceX;
                goto save_fourth;
vertices_y:
                fourth = points + farY;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth += 8;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = sliceY + 8;
                BIND1(fourth);
                *(uint8_t **)&scratch.vertices[0] = sliceY;
                goto save_fourth;
vertices_z:
                fourth = points + nearZ;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth = points + farZ;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = points + upperZ;
                BIND1(fourth);
                scratch.vertices[0] = sliceZ;
save_fourth:
                scratch.vertices[3] = fourth;
set_face:
                relativeFace = faceOffset + groupStart;
                BIND1(relativeFace);
                face = pool + relativeFace;
                *(uint32_t *)(face + 0x20) = 4;
                if (side == 0)
                    goto first_face;
                one = 1;
                BIND1(one);
                nodeLink = node + 0x14;
                if (side == one)
                    goto second_face;
                goto advance;
first_face:
                *(uint8_t **)(first + 0x24) = scratch.vertices[0];
                *(uint8_t **)(first + 0x28) = scratch.vertices[1];
                *(uint8_t **)(first + 0x2c) = scratch.vertices[2];
                *(uint8_t **)(first + 0x30) = scratch.vertices[3];
                goto set_link;
second_face:
                *(uint8_t **)(second + 0x24) = scratch.vertices[0];
                *(uint8_t **)(second + 0x28) = scratch.vertices[3];
                *(uint8_t **)(second + 0x2c) = scratch.vertices[2];
                *(uint8_t **)(second + 0x30) = scratch.vertices[1];
set_link:
                nodeLink = node + 0x14;
advance:
                BIND1(nodeLink);
                node += 0x30;
                relativeFace = faceOffset + groupStart;
                BIND1(relativeFace);
                faceOffset += 0x30;
                upperZ += 8;
                farZ += 8;
                nearZ += 8;
                sliceZ += 8;
                farY += 0x10;
                sliceY += 0x10;
                sliceX += 0x20;
                faceTag = pool + faceIndex;
                BIND1(faceTag);
                faceTag += axisIndex;
                BIND1(faceTag);
                faceTag += side;
                BIND1(faceTag);
                ++side;
                face = pool + relativeFace;
                *(uint8_t **)(face + 0x10) = faceTag;
                *(uint8_t **)(face + 0x14) = nodeLink;
            } while (side < 2);
            nextAxisOffset += 0x60;
            axisOffset += 0x60;
            ++axis;
        } while (axis < 3);
        offset = scratch.nodeOffset;
        BIND1(offset);
        scratch.nodeOffset = offset + 0x120;
        offset = scratch.vertexOffset;
        BIND1(offset);
        faceIndex += 6;
        BIND1(faceIndex);
        scratch.vertexOffset = offset + 0x40;
        offset = scratch.group;
        BIND1(offset);
        groupOffset += 0x120;
        BIND1(groupOffset);
        {
            register int32_t more __asm__("$2");
            ++offset;
            more = offset < 14;
            BIND1(more);
            *(int32_t *)&scratch.group = offset;
            if (!more)
                break;
        }
    } while (1);
    __asm__ ("" : : : "$2");
    *(uint32_t *)pool = 0;
#undef BIND1
}

/* SF3 unit: init_i_face_list_init_fake_face_pool | iFaceListInitFakeFacePool */
/* SF3 retail BIN/INIT.OVL +0xDDE4: iFaceListInitFakeFacePool. Ported from the SF2 recovered
 * src/recovered/overlay_init_round110.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iFaceListInitFakeFacePool(uint8_t *object)
{
    typedef struct FakeFaceShorts {
        uint8_t pad[0x5A4];
        int16_t first, second, third;
    } FakeFaceShorts;
    uint8_t *base = *(uint8_t **)(*(uint8_t **)(object + 0x20) + 0x120) + 0x1F78;
    int32_t index = 0;
    int32_t short_offset = 0x5A4;
    int32_t entry_offset = 4;
    uint8_t *short_base = base;
    do {
        uint8_t *entry = base + entry_offset;
        *(uint32_t *)(entry + 0x1C) = 0;
        {
            int32_t slot = 0;
            uint8_t *shorts = short_base;
            uint8_t *link = base + short_offset;
            uint8_t *out = entry;
            do {
                *(SfAddress *)(out + 0x20) = (SfAddress)(uintptr_t)link;
                ((volatile FakeFaceShorts *)shorts)->first = 0;
                ((volatile FakeFaceShorts *)shorts)->second = 0;
                ((volatile FakeFaceShorts *)shorts)->third = 0;
                shorts += 8;
                link += 8;
                slot++;
                out += 4;
            } while (slot < 4);
        }
        short_base += 0x20;
        short_offset += 0x20;
        entry_offset += 0x30;
        *(SfAddress *)(entry + 0x10) = (SfAddress)(uintptr_t)(entry + 0x14);
        *(int16_t *)(entry + 0x14) = 0;
        *(int16_t *)(entry + 0x16) = 0;
        *(int16_t *)(entry + 0x18) = 0;
        *(SfAddress *)(entry + 0x0C) = (SfAddress)(uintptr_t)(base + (index + 0x964));
        *(base + index + 0x964) = 0;
        *(uint32_t *)(entry + 0) = 0;
        *(uint32_t *)(entry + 4) = 0;
        index++;
    } while (index < 30);
    *(uint32_t *)base = 0;
}

/* SF3 unit: init_init_masters | FindMasterAnim InitMasters */
/* SF3 retail BIN/INIT.OVL +0xDED8..+0xE0F8: InitMasters (148 bytes) and FindMasterAnim (396 bytes), linked as one 544-byte .text that is exactly the retail allocation. InitMasters was ported from the SF2 recovered src/recovered/overlay_init_round69.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT); name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitMasters(void)
{
    extern int16_t initObjectCount_801219E0;
    extern int16_t initObjectIndex_801219E2;
    extern SfAddress initObjectArray_80122204;
    extern SfAddress initObjectArray2_80122220;
    int16_t index;
    initObjectArray_80122204 = EGSMemMalloc(initObjectCount_801219E0 * 4);
    initObjectArray2_80122220 = EGSMemMalloc(initObjectCount_801219E0 * 4);
    initObjectIndex_801219E2 = 0;
    for (index = 0; index < initObjectCount_801219E0; index++) {
        ((uint32_t *)(uintptr_t)initObjectArray_80122204)[index] = 0;
    }
}

/* FindMasterAnim (SF2 twin): finds or creates the master animation record for a model. Renamed labels: initObjectIndex_8011ED0E->initObjectIndex_801219E2. */
/* FindMasterAnim: Finds (or creates) the master animation record for a model: initialises the masters on first use, searches masterAnimTMDs, else allocates a 120-byte record (flags, HMD registration or the 0xBADBAD00 marker flag), then clears the record's +0x20/+0x24/+0x2C and stores it in the caller's object. */
void *FindMasterAnim(int32_t *model, struct AnimObj { uint8_t pad00[0x10]; void *master; } *obj, int32_t flags)
{
    struct Master { uint8_t pad00[0x20]; int32_t f20; int32_t f24; int32_t f28; int32_t f2c; uint8_t pad30[0x44]; int32_t f74; };
    extern int16_t initObjectIndex_801219E2;
    extern int16_t maxMasterAnims;
    extern int32_t **masterAnimTMDs;
    extern struct Master **masterAnims;
    extern void InitMasters(void);
    extern void EGSDisplayRegisterHMD(int32_t *model);
    int32_t idx;
    int32_t i;
    struct Master *m;

    idx = -1;
    if (initObjectIndex_801219E2 == -1)
        InitMasters();
    if (model != (int32_t *)-1) {
        for (i = 0; i < maxMasterAnims; i++) {
            if (masterAnimTMDs[i] == 0)
                break;
            if (masterAnimTMDs[i] == model) {
                idx = i;
                break;
            }
        }
    }
    if (idx == -1) {
        idx = initObjectIndex_801219E2;
        m = (struct Master *)EGSMemMalloc(0x78);
        masterAnims[initObjectIndex_801219E2] = m;
        masterAnimTMDs[initObjectIndex_801219E2++] = model;
        m->f28 = flags;
        m->f74 = -1;
        if (flags & 0x400000) {
            if (*model == 0xBADBAD00)
                m->f28 |= 0x800000;
            else
                EGSDisplayRegisterHMD(model);
        }
    }
    m = masterAnims[idx];
    m->f20 = 0;
    m->f24 = 0;
    m->f2c = 0;
    if (obj != 0)
        obj->master = m;
    return m;
}

/* SF3 unit: init_egs_anim_create_hmd_cache | EGSAnimCreateHMDCache */
/* SF3 retail BIN/INIT.OVL +0xE12C..+0xE3D0: EGSAnimCreateHMDCache (676 bytes); the assembler pads its .text to 688 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* EGSAnimCreateHMDCache (SF2 twin): HMD frame cache with one frame per node. Renamed labels: func_801666F4->EGSFrameLinkParent. */
/* SF2 include/sf/recovered.h type (not in the SF3 include tree): a short rotation matrix with translation. */
typedef struct SfSpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSpMatrix;

/* EGSAnimCreateHMDCache: Builds the HMD frame cache: allocates the cache header and n entries (or uses the animation itself when n is 0, with the player's HMD as fallback model and a new root frame), and for each entry creates one frame per HMD node from the node's transposed rotation and translation, then links every frame to its parent node frame or the root. */
void EGSAnimCreateHMDCache(struct HmdHdr { int32_t f0; int32_t count; int32_t off; int32_t fc; struct HmdCache { int32_t count; struct HmdCacheEntry { int32_t f0; SfFrame **frames; SfAddress f8; uint8_t pad0c[0x30]; } *entries; } *cache; uint8_t pad14[0x10]; int32_t data[1]; } *hdr, struct HmdAnim { uint8_t pad00[0xc]; SfFrame *root; uint8_t pad10[8]; SfFrame **frames; uint8_t pad1c[8]; SfAddress f24; } *anim, int32_t n)
{
    struct HmdNode { int32_t size; uint8_t pad04[0xc]; int16_t r[3][3]; int16_t t[3]; uint8_t pad28[0x10]; int16_t parent; int16_t pad3a; SfFrame *frame; };
    struct PI8 { uint8_t pad[0x10]; struct PI10 { uint8_t pad[0x20]; struct HmdHdr *hdr; } *p10; };
    struct PI { uint8_t pad[8]; struct PI8 *p8; };
    extern struct PI *gPlayerInfoP __asm__("gPlayerInfo");
    extern void EGSFrameCreateWithNode(SfFrame **frame, int32_t a);
    extern int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent);
    extern void EGSFrameSetMatrixParent(SfFrame *frame, SfSpMatrix *m);
    SfSpMatrix m;
    SfFrame *root;
    struct HmdCache *cache;
    struct HmdCacheEntry *entries;
    struct HmdNode *node;
    SfFrame **frames;
    int32_t i, j;

    cache = (struct HmdCache *)EGSMemMalloc(8);
    entries = (struct HmdCacheEntry *)EGSMemMalloc(n * sizeof(struct HmdCacheEntry));
    root = anim->root;
    if (n != 0) {
        cache->count = n;
        cache->entries = entries;
        hdr->cache = cache;
    }
    if (root == 0) {
        hdr = gPlayerInfoP->p8->p10->hdr;
        EGSFrameCreateWithNode(&root, 0);
    }
    for (i = 0; n != 0 ? i < n : i < 1; i++) {
        frames = (SfFrame **)EGSMemMalloc(hdr->count * 4);
        if (n != 0) {
            struct HmdCacheEntry *e = &entries[i];
            e->f0 = 0;
            e->frames = frames;
            e->f8 = EGSMemMalloc(hdr->count * 8);
        } else {
            anim->frames = frames;
            anim->f24 = EGSMemMalloc(hdr->count * 8);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            m.m[0][0] = node->r[0][0];
            m.m[1][0] = node->r[0][1];
            m.m[2][0] = node->r[0][2];
            m.m[0][1] = node->r[1][0];
            m.m[1][1] = node->r[1][1];
            m.m[2][1] = node->r[1][2];
            m.m[0][2] = node->r[2][0];
            m.m[1][2] = node->r[2][1];
            m.m[2][2] = node->r[2][2];
            m.t[0] = node->t[0];
            m.t[1] = node->t[1];
            m.t[2] = node->t[2];
            EGSFrameCreateWithNode(&frames[j], 0);
            node->frame = frames[j];
            EGSFrameSetMatrixParent(frames[j], &m);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            EGSFrameLinkParent(frames[j], node->parent >= 0 ? frames[node->parent] : root);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
    }
}

/* SF3 unit: init_egs_anim_hmd_create | EGSAnimHMDCreate */
/* EGSAnimHMDCreate: ported from SF2 src/recovered/overlay_sweep_round10.c (SF2 INIT 0x80166A70, 408 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 INIT +0xE474 twin; SF3 starts the record at intensity
 * 143 (0x8F) instead of 128. */
#include "sf2/recovered.h"

/* EGSAnimHMDCreate: Allocates and initialises an animated HMD record: links it to its master animation, clears its state bitfields and creates its frame. */
int32_t EGSAnimHMDCreate(void *model, int32_t animations, int32_t unused, uint8_t shaded, void **out, int32_t link)
{
    typedef struct { int32_t x, y, z, pad; } SfHmdBoxCorner;
    typedef struct {
        SfHmdBoxCorner min;
        SfHmdBoxCorner max;
        uint32_t opaque20[2];
        uint32_t flags;
    } SfHmdMaster;
    typedef struct {
        uint32_t word0;
        int16_t scale[3];
        int16_t pad0a;
        int16_t rotation[3];
        int16_t pad12;
    } SfHmdState;
    typedef struct {
        uint32_t word0;
        uint32_t word4;
        uint8_t byte8;
        uint8_t intensity;
        uint8_t byte10;
        uint8_t byte11;
        void *frame;
        SfHmdMaster *master;
        uint32_t half20 : 16;
        uint32_t byte22 : 8;
        uint32_t bit24 : 1;
        uint32_t bits25 : 7;
        uint32_t word24;
        SfHmdState *hmd;
        uint32_t opaque20[2];
        uint32_t word40;
    } SfHmdAnim;
    extern SfHmdBoxCorner hmdMin;
    extern SfHmdBoxCorner hmdMax;
    extern SfHmdMaster *FindMasterAnim(void *model, SfHmdAnim *anim, int32_t flags);
    extern void EGSAnimHMDLink(SfHmdAnim *anim, void *model, int32_t animations, int32_t link);
    SfHmdAnim *anim;
    SfHmdState *hmd;
    SfHmdMaster *master;

    anim = EGSMemMalloc(sizeof(SfHmdAnim));
    hmd = EGSMemMalloc(sizeof(SfHmdState));
    master = FindMasterAnim(model, anim, 0x400000);
    if (!shaded)
        master->flags |= 0x2000000;
    master->min = hmdMin;
    master->max = hmdMax;
    EGSFrameCreateWithNode(&anim->frame, 0);
    anim->intensity = 143;
    anim->word0 = 0;
    anim->word4 = 0;
    anim->byte8 = 0;
    anim->byte10 = 0;
    anim->byte11 = 0;
    anim->master = master;
    anim->half20 = 0;
    anim->byte22 = 0;
    anim->bit24 = 0;
    anim->bits25 = 0;
    anim->word40 = 0;
    hmd->scale[2] = 500;
    hmd->scale[1] = 500;
    hmd->scale[0] = 500;
    hmd->pad0a = 0;
    hmd->rotation[2] = 0;
    hmd->rotation[1] = 0;
    hmd->rotation[0] = 0;
    hmd->word0 = 0;
    anim->hmd = hmd;
    EGSAnimHMDLink(anim, model, animations, link);
    *out = anim;
    return 0;
}

/* SF3 unit: init_init_reset_level_state_e790 | InitResetLevelState_E790 */
/* SF3 retail BIN/INIT.OVL +0xE790. Name is a guess: resets level-start globals and the
 * 12-entry table at 0x80123FC0, then calls two native initialisers. */
#include "sf2/recovered.h"

typedef struct InitTriple12View {
    int32_t first;
    int32_t second;
    int32_t third;
} InitTriple12View;

extern int16_t initHalf_80121944;
extern int16_t initHalf_80122234;
extern int32_t initWord_801219D0;
extern int32_t initWord_8012197C;
extern int32_t initWord_80121964;
extern int32_t initWord_80121968;
extern uint8_t initByte_8012196C;
extern int32_t initWord_80121970;
extern int32_t initWord_80121978;
extern int32_t initWord_801219DC;
extern uint8_t initByte_8012196D;
extern uint8_t initByte_8012196E;
extern int32_t initWord_80121A80;
extern int32_t initWord_80121948;
extern InitTriple12View initTable_80123FC0[12];
extern int32_t initWord_801219C8;
extern int16_t initObjectIndex_801219E2;
extern void InitNative_80019B6C(void);
extern void InitNative_800171D8(void);

void InitResetLevelState_E790(void)
{
    int32_t i;
    initHalf_80121944 = 0;
    initHalf_80122234 = 0;
    initWord_801219D0 = 0;
    initWord_8012197C = 0;
    initWord_80121964 = 0;
    initWord_80121968 = 0;
    initByte_8012196C = 1;
    initWord_80121970 = 0;
    initWord_80121978 = 0;
    initWord_801219DC = 0;
    initByte_8012196D = 0;
    initByte_8012196E = 0;
    initWord_80121A80 = 0;
    initWord_80121948 = 0;
    for (i = 132; i >= 0; i -= 12) {
        *(int32_t *)((uint8_t *)initTable_80123FC0 + i) = 0;
    }
    initWord_801219C8 = 0;
    initObjectIndex_801219E2 = -1;
    InitNative_80019B6C();
    InitNative_800171D8();
}


/* SF3 unit: init_model_stream_init | ModelStreamInit */
/* SF3 INIT +0xE858: ported from SF2 src/recovered/overlay_sweep_round32.c (ModelStreamInit) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8011F328->D_80122070, D_8011F9E8->D_80122744, D_8013BF10->D_80140710, D_8013BF04->D_80140704, D_80158D54->D_8015EDB0. */
#include "sf2/recovered.h"

/* Bulk sweep round 32: INIT overlay routine. Compiled with gcc-2.7.2-psx and checked against its retail
 * INIT.OVL offset and SHA-256. */

/* ModelStreamInit: Opens the level model hog for streaming, reads its directory, allocates the HMD cache and records each model block header. */
void ModelStreamInit(int32_t count) {
    extern int32_t D_80140710;
    extern SfHogSectorHeaderView *gModelStreamHeader;
    extern SfHog D_80122744;
    extern char D_8015EDB0[];
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern SfAddress D_80122070;
    extern SfAddress gModelHogs[];
    extern uint8_t gModelHeaders[][0x28];
    extern int32_t D_80140704;
    extern void EGSAnimCreateHMDCache(void *, int32_t *, int32_t);
    char name[40];
    SfAddress block;
    SfHogSectorHeaderView *dir;
    int32_t i;
    int32_t n;
    SfAddress *file;
    if ((int16_t)gHMDVertTriplets < 100) gHMDVertTriplets = 100;
    D_80140710 = 0;
    D_80122744.header = (SfAddress)(gModelStreamHeader = (SfHogSectorHeaderView *)EGSMemMalloc(0x80));
    dir = (SfHogSectorHeaderView *)EGSMemMalloc(0x800);
    sprintf(name, D_8015EDB0, gLevelNames[gSysInfo]);
    file = &D_80122070;
    EGSFileOpen(name, file);
    EGSFileReadHogDirectory((SfFileSlot *)D_80122070, dir);
    EGSFileClose(file);
    EGSMiscMemcpy(gModelStreamHeader, dir, 0x20);
    OpenHogForStreaming(name, gModelStreamHeader);
    EGSMemFree((SfAddress)dir);
    for (i = 0; i < count; i++) {
        gModelHogs[i] = EGSMemMalloc(0x4000);
        EGSAnimCreateHMDCache(gModelHeaders[i], &D_80140704, 5);
    }
    n = EGSHogGetBlockCount(&D_80122744);
    for (i = 0; i < n; i++) {
        EGSHogGetBlockName(&D_80122744, i, &block);
    }
}

/* SF3 unit: lens_flare_init_camera | EGSLensFlareInitCamera */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_lens_flare_init_camera.c,
 * blob 0252184ccb66abee01039d0ccf30d80dcc70d2d0.
 *
 * MIT License
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

struct SfFt4;
extern void EGSDisplayBuildPoly4FT(struct SfFt4 *, uint32_t, uint32_t, uint32_t,
                                   uint32_t, uint32_t, uint8_t *, int32_t);

/* US retail INIT +0xEA60. Each of the three packet groups holds four flares.
 * The piece count selects a single quad, a mirrored pair, or four quadrants. */
void EGSLensFlareInitCamera(uint8_t *camera, int32_t count, void *textures)
{
    typedef struct { int16_t x, y, z, pad; } Vertex;
    typedef struct { int32_t pieces; Vertex vertices[16]; } Params;
    typedef struct { uint8_t pad[20]; uint16_t width, height; uint8_t rest[20]; } Texture;
    typedef struct { int32_t tag; uint8_t pad[11], flags, rest[32]; } Packet;
    typedef struct { Packet *first[4]; Packet packets[16]; } Group;
    typedef struct { int32_t active; Group groups[3]; int32_t lights[30][3]; } State;
    extern int32_t mTextureListIndexes[], mSizeFractions[];
    extern int32_t lensFlareLimitX[], lensFlareLimitY[];
    extern Params mEGSLensFlareParams[];
    State *state = (State *)(uintptr_t)EGSMemMalloc(0xaa0);
    int i, j, k;
    Group *group;
    int (*lights)[3];

    *(State **)(camera + 0x1d4) = state;
    state->active = 0;
    lights = state->lights;
    for (i = 29; i >= 0; --i)
        lights[i][0] = 0;
    for (i = 0, group = state->groups; i < 3; ++i, ++group) {
        Packet **first;
        int offset;
        Packet *packet;

        for (j = 0, first = group->first, offset = 0, packet = group->packets;
             j < 4; ++first, ++j, offset += sizeof(Params)) {
            int tex = mTextureListIndexes[j];
            int n = ((Params *)((uint8_t *)mEGSLensFlareParams + offset))->pieces;
            Vertex *base = ((Params *)((uint8_t *)mEGSLensFlareParams + offset))->vertices;
            Packet *head;
            int w, h, x, y;
            Texture *texture;

            *first = packet;
            if (tex >= count)
                tex %= count;
            texture = &((Texture *)textures)[tex];
            w = texture->width * mSizeFractions[j] / 8192;
            h = texture->height * mSizeFractions[j] * 320 / (8192 * 384);
            x = w >> 1;
            y = h >> 1;
            lensFlareLimitX[j] = w / 8192 + (*(int16_t **)(camera + 12))[2] / 2;
            lensFlareLimitY[j] = h / 8192 + (*(int16_t **)(camera + 12))[3] / 2;

            head = packet;
            for (k = 0; k < n; ++k) {
                Packet *cur = &head[k];
                Vertex *v = base + k * 4;

                switch (n) {
                case 1:
                    v[0].x = -x; v[0].y = y;
                    v[1].x = x; v[1].y = y;
                    v[2].x = -x; v[2].y = -y;
                    v[3].x = x; v[3].y = -y;
                    break;
                case 2:
                    v[0].x = 0; v[0].y = h;
                    if (k) v[1].x = -w; else v[1].x = w;
                    v[1].y = h;
                    v[2].x = 0; v[2].y = -h;
                    if (k) v[3].x = -w; else v[3].x = w;
                    v[3].y = -h;
                    break;
                case 4:
                    v[0].x = 0; v[0].y = 0;
                    if (k != 0 && k != 2) v[1].x = -w; else v[1].x = w;
                    v[1].y = 0;
                    v[2].x = 0;
                    if (k == 0 || k == 1) v[2].y = -h; else v[2].y = h;
                    if (k != 0 && k != 2) v[3].x = -w; else v[3].x = w;
                    if (k == 0 || k == 1) v[3].y = -h; else v[3].y = h;
                    break;
                }
                EGSDisplayBuildPoly4FT((struct SfFt4 *)cur, 0, 0, 0, 0, 0,
                                       (uint8_t *)&((Texture *)textures)[tex], 1);
                cur->tag = 0;
                cur->flags |= 2;
                ++packet;
            }
        }
    }
}

/* SF3 unit: init_camera_init | CameraInit */
/* SF3 retail BIN/INIT.OVL +0xEF14: CameraInit (288 bytes); its 288-byte .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_init_sweep.c (CameraInit). No level-14 special case in SF3. Renamed labels: cameraArenaLevel_80158D64->cameraArenaLevel_8015EDC0. */
/* SYPHON.MAP CameraInit (INIT offset 0xEC98, directly after the credited
 * SYSCameraInit). Creates a camera, chooses mode 0xB for split-screen,
 * level 0xE or ARENA levels, assigns the next camera id and sets its yaw. */
uint8_t *CameraInit(const SfOffset4 *defaults, int32_t angle, int32_t fov, uint8_t *fourth, uint8_t fifth, uint32_t seventh)
{
    extern void EGSDisplayProjectionAngleToDistance(int32_t angle, uint16_t *out);
    extern void EGSFrameSetRotationYXZ(void *frame, int32_t x, int32_t y);
    extern int strncmp(const char *a, const char *b, int n);
    extern uint16_t CameraGlobal0;
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern char cameraArenaLevel_8015EDC0[];
    uint16_t distance;
    struct { void *frame; uint16_t pad4; uint16_t flags; uint8_t pad8[0xC]; int32_t id; } *camera;
    uint32_t mode;

    EGSDisplayProjectionAngleToDistance(fov, &distance);
    mode = 2;
    if (gCameraID < 2 ||
        strncmp(gLevelNames[gSysInfo], cameraArenaLevel_8015EDC0, 5) == 0) {
        mode = 0xB;
    }
    EGSCameraCreate(0, defaults, distance, fourth, fifth, mode, seventh, (SfAddress *)&camera);
    camera->id = (int16_t)CameraGlobal0++;
    camera->flags |= 8;
    EGSFrameSetRotationYXZ(camera->frame, 0, angle);
    return (uint8_t *)camera;
}

/* SF3 unit: init_function_0f034 | InitFunction_0F034 */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0xF034..+0xF108: InitFunction_0F034 (212 bytes); the assembler pads its .text to 224 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* InitFunction_0F034 (offset placeholder; SF2 InitFunction_0EDC0): camera lens setup after CameraInit. Renamed labels: D_8011F04C->D_80121D44, D_80158BEC->D_8015EC60, func_80167510->CameraInit. */
/* InitFunction_0F034: Camera lens setup after CameraInit: copies the default 16-byte vector at 0x80158BEC twice and calls 0x80167510 with the projection distance rcos(0x19D) * 192 / rsin(0x19D), the table at 0x8011F04C, 0 and 2400. */
void InitDefaultCameraLens(void)
{
    typedef struct { int32_t v[4]; } Q;
    extern Q D_8015EC60;
    extern int32_t D_80121D44;
    extern int32_t rsin(int32_t a);
    extern void CameraInit(Q *a, Q *b, int32_t c, int32_t *d, int32_t e, int32_t f);
    Q a, b;
    int32_t s;

    a = D_8015EC60;
    b = D_8015EC60;
    s = rcos(0x19D);
    CameraInit(&a, &b, s * 192 / rsin(0x19D), &D_80121D44, 0, 0x960);
}

/* SF3 unit: init_function_0f108 | InitFunction_0F108 */
#include "sf3/init_names.h"
#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xF108 (808 bytes): InitFunction_0F108. Placeholder offset name; no SF1/SF2
 * name is attested. Full camera setup: validates the camera and view, initialises the camera through
 * CameraInit, resets its frame info and data buffers (defaulting to the shared camera buffers), sets the mode
 * and parameters, then activates and shows it as requested. Fresh C from the SF3 disassembly. */
typedef struct { int32_t v[4]; } SfCamQuad;
typedef struct { int32_t vx, vy, vz, pad; } SfCamVec;
typedef struct { SfCamVec value; SfCamVec vel; SfCamVec accel; } SfCamMotion;
typedef struct { int32_t mode; int32_t pad; } SfCamParams;
typedef struct { uint8_t data[140]; } SfCamFrameInfo;
typedef struct { uint8_t data[324]; } SfCamFrameData;
typedef struct {
    void **display;
    uint8_t pad04[8];
    void *frame;
    SfCamMotion pos;
    SfCamMotion angle;
    uint8_t pad70[0x28];
    int32_t infoCount;
    SfCamFrameInfo *info;
    int32_t dataCount;
    SfCamFrameData *data;
    uint8_t padA8[0x34];
} SfCamFull;

uint8_t InitCameraView(SfCamFull *cam, void **display, SfCamVec *pos, SfCamVec *angle, int32_t fov, uint8_t *view, uint8_t priority, uint32_t seventh, int32_t infoCount, int32_t dataCount, uint8_t *mode, SfCamParams *params, uint8_t activate, uint8_t show)
{
    extern SfCamVec D_8015EC60;
    extern SfCamFrameInfo Sf3CameraBuffer0[];
    extern SfCamFrameData Sf3CameraBuffer1[];
    extern int32_t Sf3CameraGlobal1;
    extern int32_t Sf3CameraGlobal2;
    extern void *memset();
    extern void **CameraInit(SfCamVec *pos, SfCamVec *angle, int32_t fov, uint8_t *view, uint8_t priority, uint32_t seventh);
    extern void CameraResetFrameInfo(SfCamFull *camera, int32_t index, int32_t value, SfCamVec *pos);
    extern void CameraSetMode(SfCamFull *camera, uint8_t *mode, SfCamParams *params);
    extern int CameraActivate(SfCamFull *camera, uint8_t enabled);
    extern int32_t CameraDisplay(SfCamFull *camera, uint32_t enabled);
    SfCamVec defPos = D_8015EC60;
    SfCamVec defAngle = D_8015EC60;
    SfCamParams defParams;
    uint8_t ret;
    int32_t i;

    memset(&defParams, 0, sizeof(defParams));
    ret = 1;
    defParams.mode = -1;
    if (cam == 0 || view == 0) {
        ret = 0;
    } else {
        memset(cam, 0, sizeof(*cam));
        cam->infoCount = infoCount;
        cam->info = &Sf3CameraBuffer0[Sf3CameraGlobal1];
        Sf3CameraGlobal1 += infoCount;
        cam->dataCount = dataCount;
        cam->data = &Sf3CameraBuffer1[Sf3CameraGlobal2];
        Sf3CameraGlobal2 += dataCount;
        if (pos == 0)
            pos = &defPos;
        if (fov < 0)
            fov = 0x2AA;
        if (priority >= 5)
            priority = 2;
        if (angle == 0)
            angle = &defAngle;
        if (params == 0)
            params = &defParams;
        if (display == 0)
            cam->display = CameraInit(pos, angle, fov, view, priority, seventh);
        else
            cam->display = display;
        cam->frame = *cam->display;
        cam->pos.value = *pos;
        cam->pos.vel.vx = 0;
        cam->pos.vel.vy = 0;
        cam->pos.vel.vz = 0;
        cam->pos.accel.vx = 0;
        cam->pos.accel.vy = 0;
        cam->pos.accel.vz = 0;
        cam->angle.value = *angle;
        cam->angle.vel.vx = 0;
        cam->angle.vel.vy = 0;
        cam->angle.vel.vz = 0;
        cam->angle.accel.vx = 0;
        cam->angle.accel.vy = 0;
        cam->angle.accel.vz = 0;
        for (i = 0; i < cam->infoCount; i++)
            CameraResetFrameInfo(cam, i, 0, 0);
        CameraSetMode(cam, mode, params);
        if (activate == 1)
            CameraActivate(cam, 1);
        CameraDisplay(cam, show);
    }
    return ret;
}


/* SF3 unit: init_init_function_0f1bc | InitFunction_0F1BC */
#include "sf3/init_names.h"
/* SF3 retail BIN/INIT.OVL +0xF430: InitFunction_0F1BC. Ported from the SF2 recovered
 * src/recovered/overlay_init_round8.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

SfAddress InitAllocateGameCamera(void)
{
    extern void InitCallee_8016DDE0(SfAddress object);
    SfAddress camera = EGSMemMalloc(0x1D44);
    InitCallee_8016DDE0(camera);
    return camera;
}

/* SF3 unit: init_function_0f468 | InitFunction_0F468 */
#include "sf3/init_names.h"
#include "sf3/camera_move.h"

/* SF3 retail BIN/INIT.OVL +0xF468 (1,272 bytes): InitFunction_0F468. Placeholder offset name; no SF1/SF2
 * name is attested. Game camera setup: clears the camera block, runs the full camera setup (InitFunction_0F108)
 * with the rcos/rsin(0x19D) projection distance, copies the default mode, target and channel tables, resets the
 * per-channel state, scrim and target slots, then seeds move channel 0 (0xAD, then 0x33B twice) through
 * CameraSetMoveValue. Retail keeps an empty five-iteration counting loop after the channel registration calls;
 * it is reproduced as written. Fresh C from the SF3 disassembly; assembled with --expand-div for the projection
 * divide-trap checks. */
typedef struct { int32_t vx, vy, vz, pad; } SfGcVec;
typedef struct { int32_t w[8]; } SfGcBlock;
typedef struct { int32_t w[56]; } SfGcE0;
typedef struct {
    int32_t a, b;
    int32_t z[4];
    SfGcBlock block;
    uint8_t flag;
    uint8_t pad[3];
} SfGc3C;
typedef struct { int32_t value; int32_t pad[4]; } SfGc14;
typedef struct { uint8_t flag; uint8_t pad[0x43]; } SfGc44;
typedef struct { int32_t id; int32_t pad[8]; } SfGc24;
typedef struct {
    uint8_t pad00[0xA4];
    SfCameraMoveChannel *channels;
    SfCameraMoveScratch scratch;
    uint8_t padD8[0x14];
    SfGcBlock blockEC;
    int32_t word10C;
    SfGcBlock block110;
    int32_t word130;
    int32_t word134;
    uint8_t byte138;
    uint8_t pad139[3];
    int32_t word13C;
    SfGcE0 e0[15];
    SfGc3C x3c[18];
    uint8_t byte1298;
    uint8_t byte1299;
    uint8_t byte129A;
    uint8_t pad129B[0x21];
    SfGc14 x14[5];
    void *scrim[2];
    int32_t word1328;
    uint8_t byte132C;
    uint8_t pad132D[0x4F];
    int32_t word137C;
    SfGc44 x44[5];
    uint8_t byte14D4;
    uint8_t byte14D5;
    uint8_t byte14D6;
    uint8_t pad14D7;
    int32_t word14D8;
    int32_t word14DC;
    int32_t word14E0;
    int32_t word14E4;
    int32_t word14E8;
    int32_t word14EC;
    SfGc24 x24[4];
    uint8_t pad1580[0x7C4];
} SfGameCam;

extern SfGcVec D_8015EDC8;
extern SfGcVec D_8015EDD8;
extern SfGcBlock D_8010F0D0;
extern SfGcE0 D_8010F630[15];
extern SfGc3C D_80110350[18];
extern uint8_t D_80121D44[];
extern uint8_t D_80121D4C[];
extern uint8_t D_80110884[];
extern uint8_t D_80122374;
extern void *memset();
extern int rcos(int a);
extern int rsin(int a);
extern uint8_t InitCameraView(void *cam, void **display, SfGcVec *pos, SfGcVec *angle, int32_t fov,
                                  uint8_t *view, uint8_t priority, uint32_t seventh, int32_t infoCount,
                                  int32_t dataCount, uint8_t *mode, void *params, uint8_t activate, uint8_t show);
extern void func_800372A0(SfGameCam *cam, int32_t value, int32_t index, uint8_t flag);

void InitGameCamera(SfGameCam *cam)
{
    SfGcVec pos = D_8015EDC8;
    SfGcVec angle = D_8015EDD8;
    int32_t s;
    int32_t i;
    int32_t j;
    SfCameraMoveChannel *ch;

    if (cam != 0) {
        memset(cam, 0, sizeof(*cam));
        s = rcos(0x19D);
        InitCameraView(cam, 0, &pos, &angle, s * 192 / rsin(0x19D), D_80121D44, 0, 0x960, 2, 9,
                           D_80110884, D_80121D4C, 0, 0);
        cam->blockEC = D_8010F0D0;
        cam->word10C = 0;
        cam->block110 = D_8010F0D0;
        cam->word130 = 0;
        cam->word134 = -1;
        cam->byte138 = 0;
        cam->word13C = 0;
        for (i = 0; i < 15; i++)
            cam->e0[i] = D_8010F630[i];
        for (i = 0; i < 18; i++)
            cam->x3c[i] = D_80110350[i];
        cam->byte1298 = 1;
        cam->byte1299 = 0;
        cam->byte129A = 1;
        for (j = 0; j < 18; j++) {
            cam->x3c[j].z[0] = 0;
            cam->x3c[j].z[1] = 0;
            cam->x3c[j].z[2] = 0;
            cam->x3c[j].z[3] = 0;
            cam->x3c[j].block = D_8010F0D0;
            cam->x3c[j].flag = 0;
        }
        for (i = 0; i < 5; i++)
            cam->x14[i].value = 0;
        func_800372A0(cam, 0x22, 0, 0);
        if (D_80122374)
            func_800372A0(cam, 0x1E0, 1, 0);
        else
            func_800372A0(cam, 0x160, 1, 0);
        func_800372A0(cam, 0x33B, 2, 0);
        func_800372A0(cam, 0x13, 3, 0);
        func_800372A0(cam, 0x80000001, 4, 0);
        for (i = 0; i < 5; i++)
            ;
        for (i = 0; i < 2; i++)
            cam->scrim[i] = 0;
        cam->word1328 = 0;
        cam->byte132C = 0;
        for (i = 0; i < 5; i++)
            cam->x44[i].flag = 0;
        cam->word137C = 0;
        cam->byte14D4 = 1;
        cam->byte14D5 = 1;
        cam->byte14D6 = 1;
        cam->word14D8 = 0;
        cam->word14DC = 0;
        cam->word14E0 = 0;
        cam->word14E8 = 0;
        for (i = 0; i < 4; i++)
            cam->x24[i].id = -1;
        cam->word14EC = 0;
        cam->scratch.packet_08.word[0] = 0xAD;
        cam->scratch.enabled_2c = 1;
        CameraSetMoveValue(&cam->channels->value_9c, &cam->channels->auxiliary_bc, cam->channels->word_04,
                           &cam->scratch);
        cam->scratch.packet_08.word[0] = 0x33B;
        cam->scratch.enabled_2c = 1;
        CameraSetMoveValue(&cam->channels->value_ac, &cam->channels->auxiliary_cc, cam->channels->word_04,
                           &cam->scratch);
        ch = cam->channels;
        cam->scratch.packet_08.word[0] = 0x33B;
        CameraSetMoveValue(&ch->value_0c, 0, ch->word_04, &cam->scratch);
        ch->state_1c.word[0] = 0;
        ch->state_1c.word[1] = 0;
        ch->state_1c.word[2] = 0;
        ch->state_2c.word[0] = 0;
        ch->state_2c.word[1] = 0;
        ch->state_2c.word[2] = 0;
    }
}

/* SF3 unit: init_init_function_0f6ec | InitFunction_0F6EC */
/* SF3 retail BIN/INIT.OVL +0xF960: InitFunction_0F6EC. Ported from the SF2 recovered
 * src/recovered/overlay_init_round87.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_0F6EC(void)
{
    extern int32_t InitGlobal_8012272C;
    extern volatile uint8_t InitArray_80140310;
    extern uint8_t InitArray_80140340;
    int32_t outer;
    int32_t offset;
    int32_t inner;
    InitGlobal_8012272C = 0;
    outer = 0;
    offset = 0;
    do {
        int32_t cell;
        inner = 0;
        cell = offset;
        do {
            *(volatile int32_t *)(&InitArray_80140310 + cell) = 0;
            *(int32_t *)(&InitArray_80140340 + offset) = 0;
            cell += 0x30;
        } while (++inner <= 0);
        outer++;
        offset += 0x3C;
    } while (outer < 6);
}

/* SF3 unit: init_shadow_create_texture | ShadowCreateTexture */
#include <stdint.h>

/* SF3 retail INIT +0xF9B4, 360 bytes. Ported from SF2
 * src/recovered/overlay_sweep_round41.c. Builds the 32-by-16 RGB15 shadow
 * texture using radial and Chebyshev-distance falloff. */
void ShadowCreateTexture(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SVec;
    extern uint16_t shadowTexture_8016FAB8[32][16];
    extern void EGSMath_VectorModulus(SVec *v, int32_t *len);
    SVec v;
    int32_t len;
    int32_t x, y, a, ax, ay, c, tv, rv;

    for (y = 0; y < 32; y++) {
        for (x = 0; x < 16; x++) {
            v.vx = (x - 7) << 9;
            v.vy = y * 256 - 0xF00;
            v.vz = 0;
            EGSMath_VectorModulus(&v, &len);
            a = (0x1000 - len) * 155 / 8192;
            ax = v.vx;
            ay = v.vy;
            c = (ax >= 0) ? ax : -ax;
            ay = (ay >= 0) ? ay : -ay;
            if (c < ay) {
                c = ay;
            }
            a = a * (0x1000 - c / 2) / 4096;
            tv = (0 < a);
            tv = a & -tv;
            if (tv < 31) {
                rv = tv;
            } else {
                rv = 31;
            }
            a = rv;
            shadowTexture_8016FAB8[y][x] = (a << 10) | ((a << 5) | 0x8000) | a;
        }
    }
}

/* SF3 unit: init_shadow_load_texture | ShadowLoadTexture */
/* SF3 retail BIN/INIT.OVL +0xFB1C: ShadowLoadTexture. Ported from the SF2 recovered
 * src/recovered/overlay_init_round10.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void ShadowLoadTexture(void)
{
    extern uint8_t shadowTexture_8016FAB8;
    extern void InitCallee_800F42AC(const int16_t *rect, const void *texture);
    int16_t rect[4];
    rect[0] = 0x3E0;
    rect[1] = 0x120;
    rect[2] = 0x10;
    rect[3] = 0x20;
    InitCallee_800F42AC(rect, &shadowTexture_8016FAB8);
}

/* SF3 unit: init_i_snd_load_to_sound_ram | iSndLoadToSoundRam */
/* SF3 retail BIN/INIT.OVL +0xFB8C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void iSndLoadToSoundRam(int32_t slot, char *name, int32_t unused, SfHog *hog)
{
    extern SfAddress mSndBankList[];
    extern SfHog *mSndHogFile;
    extern char sndHeaderSuffix_8015EDE8[];
    extern char sndBodySuffix_8015EDEC[];
    extern char *strcat(char *destination, const char *source);
    extern int32_t EGSHogGetBlockByName(SfHog *hog, const char *name, SfAddress *block);
    extern void snd_BankTransfer(SfAddress body, SfAddress header, uint32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress body);
    char path[16];
    uint32_t size;
    SfAddress header;
    SfAddress body;
    mSndBankList[slot] = 0;
    strcpy(path, name);
    strcat(path, sndHeaderSuffix_8015EDE8);
    EGSHogGetBlockSize(hog, EGSHogGetIdByName(hog, path), &size);
    EGSHogGetBlockByName(hog, path, &header);
    strcpy(path, name);
    strcat(path, sndBodySuffix_8015EDEC);
    EGSHogGetBlockByName(mSndHogFile, path, &body);
    snd_BankTransfer(body, header, size, 0, 0);
    while (!snd_IsCurrentTransferComplete()) {
    }
    snd_EndBankTransfer(body);
    mSndBankList[slot] = body;
}

/* SF3 unit: init_sys_init_sound | SysInitSound */
/* SF3 retail BIN/INIT.OVL +0xFC94..+0xFFC4: SysInitSound (816 bytes); its .text is exactly the retail allocation. retained_unused_local_evidence: the 32-byte vhName buffer at sp+0x10 is an unreferenced local kept from the original routine (see the row's evidence). */
#include "sf2/recovered.h"

/* SysInitSound (SF2 twin): sound system init - opens the sound hog, loads the four banks to sound RAM, registers the MIDI data, resolves bank cross references, resets the sound state, voice slots and excite records, and restores volumes, stereo mode and excite level. Renamed labels: D_8011F1A5->D_80121ED9, D_8011F1A6->D_80121EDA, D_8011F904->D_80122654, D_80134D4C->D_801388D0, D_80134E2C->D_801389B0, D_80158D94->D_8015EDF0, D_80158D9C->D_8015EDF8, D_80158DA0->D_8015EDFC, D_80158DA4->D_8015EE00, D_80158DA8->D_8015EE04, gLevelFlag_8011F6D8->gLevelFlag_80122428, sf_camera_fade_flag_8011f650->sf_camera_fade_flag_801223A0. */
/* SysInitSound: Sound system init: opens (SF3 drops SF2's per-level reverb selection) the sound hog, loads the four sound banks to sound RAM, registers the MIDI data (hog block and the bank's own), resolves the bank cross references, resets the sound state words, the eight voice slots and the five music-excite records (with the fixed excite table), and restores the master volumes, stereo mode and excite level. */
void SysInitSound(const char *name, uint32_t parameter)
{
    struct SndT1 { int32_t f0; int32_t f4; int32_t f8; uint8_t pad0c[0xc]; int32_t f18; };
    struct SndT2 { int8_t b0; int8_t b1; int8_t b2; uint8_t pad3; int32_t f4; int32_t f8; };
    extern int32_t *D_80122654[];
    extern int32_t mSndHogFile;
    extern SfAddress mSndMMD;
    extern int32_t *mMMD;
    extern char D_8015EDF0[];
    extern char D_8015EDF8[];
    extern char D_8015EDFC[];
    extern char D_8015EE00[];
    extern char D_8015EE04[];
    extern uint8_t mSoundSystemInitFlag;
    extern uint8_t mExciteShootFlag;
    extern int32_t mExciteConstant;
    extern int32_t mLoopSongUpdateCounter;
    extern int32_t mPeriodicTick;
    extern int32_t mPeriodicDelay;
    extern uint8_t sf_camera_fade_flag_801223A0;
    extern uint8_t gLevelFlag_80122428;
    extern struct SndT1 D_801388D0[];
    extern struct SndT2 D_801389B0[];
    extern int8_t mMstrVol;
    extern int8_t D_80121ED9;
    extern int8_t D_80121EDA;
    extern uint8_t mStereoModeFlag;
    extern int32_t EGSHogGetBlockByName(int32_t hog, char *name, SfAddress *out);
    extern void snd_RegisterMIDI(SfAddress mmd);
    extern void snd_ResolveBankXREFS(void);
    extern void snd_SetMasterVolume(int32_t which, int32_t vol);
    extern void snd_SetPlaybackMode(int32_t mode);
    extern void SysSoundClearCBINFO(void);
    /* Block-name buffer of the original routine. The SF1 prototype SysInitSound (SCUS_942.40, 0x8006A100) uses a
     * char[32] at sp+0x10 to turn each X.VB hog block name into X.VH (strcpy, strlen, buf[len-1] = 'H'), with the hog
     * handle right after it at sp+0x30. SF2 (and SF3 retail INIT 0x8016E60C) moved that per-bank loop into
     * iSndLoadToSoundRam, but SysInitSound keeps the same frame: 32 untouched bytes at sp+0x10, hog at sp+0x30. */
    char vhName[32];
    SfAddress hog;
    int32_t *data;
    int32_t i;
    int32_t count;

    if (name != 0) {
        EGSHogOpen(name, parameter, &hog);
        data = *(int32_t **)hog;
        D_80122654[0] = data + *data;
        iSndLoadToSoundRam(3, D_8015EDF0, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(0, D_8015EDF8, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(1, D_8015EDFC, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(2, D_8015EE00, mSndHogFile, (SfHog *)hog);
        EGSMemFree((SfAddress)D_80122654[0]);
        mSndMMD = 0;
        if (EGSHogGetBlockByName(mSndHogFile, D_8015EE04, &mSndMMD) == 0)
            snd_RegisterMIDI(mSndMMD);
        count = *D_80122654[0];
        mMMD = 0;
        if (count != 0) {
            mMMD = D_80122654[0] + count;
            snd_RegisterMIDI((SfAddress)mMMD);
        }
        snd_ResolveBankXREFS();
        mSoundSystemInitFlag = 1;
        mExciteShootFlag = 0;
        mExciteConstant = 0;
        mLoopSongUpdateCounter = 0;
        mPeriodicTick = 0;
        mPeriodicDelay = -1;
        sf_camera_fade_flag_801223A0 = 0;
        gLevelFlag_80122428 = 0;
        for (i = 0; i < 8; i++) {
            D_801388D0[i].f0 = -1;
            D_801388D0[i].f4 = -1;
            D_801388D0[i].f8 = 0;
            D_801388D0[i].f18 = 0;
        }
        for (i = 0; i < 5; i++) {
            D_801389B0[i].b0 = -1;
            D_801389B0[i].b1 = -1;
            D_801389B0[i].b2 = -1;
            D_801389B0[i].f4 = 0;
            D_801389B0[i].f8 = 0;
        }
        D_801389B0[0].b0 = 1;
        D_801389B0[0].b1 = 27;
        D_801389B0[0].b2 = 31;
        D_801389B0[0].f8 = 10;
        D_801389B0[1].b0 = 2;
        D_801389B0[1].b1 = 0;
        D_801389B0[1].b2 = 7;
        D_801389B0[1].f8 = 5;
        D_801389B0[2].b0 = 2;
        D_801389B0[2].b1 = 12;
        D_801389B0[2].b2 = 15;
        D_801389B0[2].f8 = 5;
        D_801389B0[3].b0 = 2;
        D_801389B0[3].b1 = 37;
        D_801389B0[3].b2 = 41;
        D_801389B0[3].f8 = 5;
        snd_SetMasterVolume(0, mMstrVol);
        snd_SetMasterVolume(1, D_80121ED9);
        snd_SetMasterVolume(2, D_80121EDA);
        snd_SetPlaybackMode(mStereoModeFlag);
        SysSetMusicExciteLevel(1);
        SysSoundClearCBINFO();
    }
}

/* SF3 unit: init_sys_init_menu_sound_bank | SysInitMenuSoundBank */
/* SF3 retail BIN/INIT.OVL +0xFFC4. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT).
 * SF3 selects reverb type 2 at depth 1638 (SF2: type 3 at 6553).
 * Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail
 * lease (padded row, flagged unowned_alignment_pad). */#include "sf2/recovered.h"

void SysInitMenuSoundBank(void)
{
    typedef struct { uint32_t word[5]; } SfPath20;
    extern SfPath20 D_8015EE0C;
    extern SfPath20 D_8015EE20;
    extern SfAddress mSndBankList[];
    extern int32_t SysLoadData(char *path, SfAddress *buffer, int32_t flags);
    extern void snd_BankTransfer(SfAddress first, SfAddress second, int32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress first);
    extern void snd_SetReverbType(int32_t type);
    extern void snd_SetReverbDepth(int32_t left, int32_t right);
    extern void snd_ResolveBankXREFS(void);
    union { SfPath20 literal; char text[32]; } path;
    SfAddress first;
    SfAddress second;
    SfAddress heap;
    int32_t size;
    path.literal = D_8015EE0C;
    SysLoadData(path.text, &first, 0);
    heap = EGSMemGetHeap();
    path.literal = D_8015EE20;
    size = SysLoadData(path.text, &second, 0);
    if (second != 0 && first != 0) {
        snd_BankTransfer(first, second, size, 0, 0);
        while (!snd_IsCurrentTransferComplete()) {
        }
        snd_EndBankTransfer(first);
        mSndBankList[5] = first;
    }
    EGSMemSetHeap(heap);
    snd_SetReverbType(2);
    snd_SetReverbDepth(1638, 1638);
    snd_ResolveBankXREFS();
}

/* SF3 unit: effects4_obj_init | EFFECTS4ObjInit */
#include "sf3/recovered.h"

void EFFECTS4ObjInit(uint8_t *obj)
{
    uint8_t flags = obj[0x24];
    obj[0x27] = 0;
    obj[0x24] = flags & 0xDF;
}

/* SF3 unit: virtual_obj_init | VIRTUALObjInit */
#include "sf3/recovered.h"

void VIRTUALObjInit(uint8_t *obj)
{
    uint8_t flags = obj[0x24];
    obj[0x27] = 0;
    obj[0x24] = flags & 0xD3;
}

/* SF3 unit: frame | EGSFrameLinkParent */
#include "sf3/recovered.h"

int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent)
{
    /* Reload node pointers between writes, as in the original. This also
     * preserves behavior when a node overlaps one of the frame headers. */
#ifdef SF_PS1_MATCHING
    ((SfFrameNode *)(uintptr_t)frame->node)->parent = (SfAddress)(uintptr_t)parent;
    ((SfFrameNode *)(uintptr_t)frame->node)->next_sibling =
        ((SfFrameNode *)(uintptr_t)parent->node)->first_child;
    ((SfFrameNode *)(uintptr_t)parent->node)->first_child = (SfAddress)(uintptr_t)frame;
#else
    const volatile SfFrame *frame_view = frame, *parent_view = parent;
    ((volatile SfFrameNode *)(uintptr_t)frame_view->node)->parent = (SfAddress)(uintptr_t)parent;
    ((volatile SfFrameNode *)(uintptr_t)frame_view->node)->next_sibling =
        ((const volatile SfFrameNode *)(uintptr_t)parent_view->node)->first_child;
    ((volatile SfFrameNode *)(uintptr_t)parent_view->node)->first_child = (SfAddress)(uintptr_t)frame;
#endif
    return 0;
}


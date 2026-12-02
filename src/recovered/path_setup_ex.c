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

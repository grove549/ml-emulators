#include "nes_config.h"

void nes6d_config_reset(void)
{
    nes6d_config_rom_id = 0;
    nes6d_config_video = 0;
    nes6d_config_buffer = 2;
    nes6d_config_audio = 1;
    nes6d_config_volume = 5;
    nes6d_config_debug = 0;
}


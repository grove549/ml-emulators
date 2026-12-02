#ifndef GB6D_CORE_H
#define GB6D_CORE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum gb6d_button
{
    GB6D_BUTTON_UP,
    GB6D_BUTTON_DOWN,
    GB6D_BUTTON_LEFT,
    GB6D_BUTTON_RIGHT,
    GB6D_BUTTON_A,
    GB6D_BUTTON_B,
    GB6D_BUTTON_SELECT,
    GB6D_BUTTON_START,
    GB6D_BUTTON_COUNT
};

struct gb6d_core_options
{
    int audio_enabled;
};

int gb6d_core_init(const uint8_t *rom_data, unsigned int rom_size,
                     const struct gb6d_core_options *options);
void gb6d_core_set_button(enum gb6d_button button, int pressed);
unsigned int gb6d_core_debug_joypad(void);
void gb6d_core_set_frameskip(int enabled);
void gb6d_core_run_frame(void);
const uint8_t *gb6d_core_framebuffer(void);
void gb6d_core_render_audio(int16_t *samples, unsigned int count);
const char *gb6d_core_error(void);
unsigned int gb6d_core_frame_count(void);
uint8_t *gb6d_core_cart_ram(void);
unsigned int gb6d_core_cart_ram_size(void);
int gb6d_core_battery_present(void);
int gb6d_core_is_cgb(void);
unsigned int gb6d_core_audio_underruns(void);
unsigned int gb6d_core_audio_overflows(void);
void gb6d_core_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif


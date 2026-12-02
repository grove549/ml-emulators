/*
 * Ciallo shutter sound module for Canon EOS 6D / Magic Lantern.
 *
 * Plays an embedded 48 kHz mono "Ciallo" PCM when the shutter is released.
 * No SD card file is required. The embedded sample is a generated voice
 * placeholder; replace ciallo_pcm.h to use your own recording.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <module.h>
#include <config.h>
#include <menu.h>
#include <dryos.h>
#include <audio.h>
#include <mem.h>
#include <timer.h>

#include "ciallo_pcm.h"

#define CIALLO_VOLUME_MAX 10

#define CIALLO_TRIGGER_SHUTTER 0
#define CIALLO_TRIGGER_PRESS   1
#define CIALLO_TRIGGER_RELEASE 2

extern void StartASIFDMADAC(void *buf1, int n1, void *buf2, int n2,
                            void (*continue_cbr)(void *), void *arg);
extern void StopASIFDMADAC(void (*stop_cbr)(void *), int arg);
extern void SetSamplingRate(int sample_rate, int unknown);
extern void PowerAudioOutput(void);
extern void SetAudioVolumeOut(int volume);
extern int beep_playing;

static CONFIG_INT("ciallo.enabled", ciallo_enabled, 1);
static CONFIG_INT("ciallo.trigger", ciallo_trigger, CIALLO_TRIGGER_SHUTTER);
static CONFIG_INT("ciallo.volume", ciallo_volume, 5);

static int16_t *ciallo_buf;
static volatile int ciallo_playing;

static void ciallo_stopped(void *ctx)
{
    (void)ctx;
    ciallo_playing = 0;
    beep_playing = 0;
    audio_configure(1);
}

static int ciallo_play(void)
{
    int volume;

    if (!ciallo_enabled || !ciallo_buf || ciallo_playing || beep_playing)
        return 0;

    beep_playing = 1;
    ciallo_playing = 1;

    SetSamplingRate(CIALLO_SAMPLE_RATE, 1);
    if (is_camera("6D", "*"))
        MEM(0xC0920210) = 4;
    PowerAudioOutput();
    audio_configure(1);

    volume = ciallo_volume;
    if (volume < 1) volume = 1;
    if (volume > CIALLO_VOLUME_MAX) volume = CIALLO_VOLUME_MAX;
    SetAudioVolumeOut(volume);

    StartASIFDMADAC(ciallo_buf,
                    CIALLO_SAMPLE_COUNT * (int)sizeof(int16_t),
                    0, 0, ciallo_stopped, 0);
    return 1;
}

static void ciallo_trigger_play(void)
{
    if (ciallo_enabled && !ciallo_playing && !beep_playing)
        ciallo_play();
}

static unsigned int ciallo_cbr_pre(unsigned int ctx)
{
    (void)ctx;
    if (ciallo_trigger == CIALLO_TRIGGER_SHUTTER)
        ciallo_trigger_play();
    return CBR_RET_CONTINUE;
}

static unsigned int ciallo_cbr_key(unsigned int ctx)
{
    unsigned int key = ctx;
    if (ciallo_trigger == CIALLO_TRIGGER_PRESS &&
        key == MODULE_KEY_PRESS_FULLSHUTTER)
        ciallo_trigger_play();
    else if (ciallo_trigger == CIALLO_TRIGGER_RELEASE &&
             key == MODULE_KEY_UNPRESS_FULLSHUTTER)
        ciallo_trigger_play();
    return CBR_RET_CONTINUE;
}

static MENU_SELECT_FUNC(ciallo_test)
{
    (void)priv;
    (void)delta;
    ciallo_play();
}

static MENU_SELECT_FUNC(ciallo_reset)
{
    (void)priv;
    (void)delta;
    ciallo_enabled = 1;
    ciallo_trigger = CIALLO_TRIGGER_SHUTTER;
    ciallo_volume = 5;
    NotifyBox(2000, "Ciallo settings reset");
}

static struct menu_entry ciallo_menu[] =
{
    {
        .name = "Ciallo",
        .help = "Play a Ciallo sound when the shutter is released.",
        .children = (struct menu_entry[])
        {
            {
                .name = "Enable",
                .priv = &ciallo_enabled,
                .min = 0, .max = 1,
                .choices = (const char *[]) { "OFF", "ON" },
                .help = "Enable the Ciallo shutter sound.",
            },
            {
                .name = "Trigger",
                .priv = &ciallo_trigger,
                .min = 0, .max = 2,
                .choices = (const char *[]) { "Shutter", "Full press", "Full release" },
                .help = "Shutter: when a photo is taken; press/release: shutter button.",
            },
            {
                .name = "Volume",
                .priv = &ciallo_volume,
                .min = 1, .max = CIALLO_VOLUME_MAX,
                .help = "Ciallo playback volume.",
            },
            {
                .name = "Test",
                .select = ciallo_test,
                .help = "Play the Ciallo sound now.",
            },
            {
                .name = "Reset settings",
                .select = ciallo_reset,
                .help = "Restore Ciallo defaults.",
            },
            MENU_EOL,
        },
    }
};

static unsigned int ciallo_init(void)
{
    ciallo_buf = malloc(CIALLO_SAMPLE_COUNT * sizeof(int16_t));
    if (!ciallo_buf)
    {
        NotifyBox(3000, "Ciallo: not enough memory");
        return 0;
    }
    memcpy(ciallo_buf, ciallo_pcm, CIALLO_SAMPLE_COUNT * sizeof(int16_t));
    menu_add("Ciallo", ciallo_menu, COUNT(ciallo_menu));
    return 0;
}

static unsigned int ciallo_deinit(void)
{
    if (ciallo_playing)
    {
        StopASIFDMADAC(0, 0);
        ciallo_playing = 0;
        beep_playing = 0;
    }
    free(ciallo_buf);
    ciallo_buf = 0;
    return 0;
}

MODULE_INFO_START()
    MODULE_INIT(ciallo_init)
    MODULE_DEINIT(ciallo_deinit)
MODULE_INFO_END()

MODULE_CBRS_START()
    MODULE_CBR(CBR_PRE_SHOOT, ciallo_cbr_pre, 0)
    MODULE_CBR(CBR_KEYPRESS, ciallo_cbr_key, 0)
MODULE_CBRS_END()

MODULE_CONFIGS_START()
    MODULE_CONFIG(ciallo_enabled)
    MODULE_CONFIG(ciallo_trigger)
    MODULE_CONFIG(ciallo_volume)
MODULE_CONFIGS_END()

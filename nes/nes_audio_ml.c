#include <stdint.h>
#include <string.h>

#include <audio.h>
#include <arm-mcr.h>
#include <dryos.h>
#include <mem.h>
#include <module.h>

#include "nes_audio_ml.h"
#include "nes_core.h"
#include "nes_config.h"
#ifdef NES6D_NO_AUDIO

int nes6d_audio_ml_start(void) { return 0; }
void nes6d_audio_ml_shutdown(void) { }
void nes6d_audio_ml_reset_stats(void) { }
unsigned int nes6d_audio_ml_callback_count(void) { return 0; }
unsigned int nes6d_audio_ml_render_total_ms(void) { return 0; }
unsigned int nes6d_audio_ml_render_peak_ms(void) { return 0; }
unsigned int nes6d_audio_ml_deadline_misses(void) { return 0; }

#else

#define NES6D_AUDIO_RATE 48000
#define NES6D_AUDIO_SAMPLES 2048
#define NES6D_AUDIO_VOLUME 5
#ifdef ASIF_MAX_VOL
#define NES6D_AUDIO_VOLUME_MAX ASIF_MAX_VOL
#else
#define NES6D_AUDIO_VOLUME_MAX 10
#endif

extern void StartASIFDMADAC(void *, int, void *, int, void (*)(void *), void *);
extern void SetNextASIFDACBuffer(void *, int);
extern void StopASIFDMADAC(void (*)(void *), int);
extern void SetSamplingRate(int, int);
extern void PowerAudioOutput(void);
extern void SetAudioVolumeOut(int);
extern int beep_playing;
extern int nes6d_platform_volume_max(void);
extern int nes6d_platform_audio_legacy_init(void);

static int16_t nes6d_audio_buffers[2][NES6D_AUDIO_SAMPLES];
static volatile int nes6d_audio_running;
static int nes6d_audio_next_buffer;
static volatile unsigned int nes6d_audio_callbacks;
static volatile unsigned int nes6d_audio_total_ms;
static volatile unsigned int nes6d_audio_peak_ms;
static volatile unsigned int nes6d_audio_misses;

static void nes6d_audio_fill(int16_t *buffer)
{
    unsigned int started = get_ms_clock();
    unsigned int elapsed;
    nes6d_core_render_audio(buffer, NES6D_AUDIO_SAMPLES);
    elapsed = get_ms_clock() - started;
    nes6d_audio_callbacks++;
    nes6d_audio_total_ms += elapsed;
    if (elapsed > nes6d_audio_peak_ms) nes6d_audio_peak_ms = elapsed;
    if (elapsed > 10) nes6d_audio_misses++;
}

static void nes6d_audio_stopped(void *context)
{
    (void)context;
    nes6d_audio_running = 0;
    beep_playing = 0;
    audio_configure(1);
}

static void nes6d_audio_next(void *context)
{
    (void)context;
    if (!nes6d_audio_running)
        return;
    nes6d_audio_fill(nes6d_audio_buffers[nes6d_audio_next_buffer]);
    SetNextASIFDACBuffer(
        nes6d_audio_buffers[nes6d_audio_next_buffer],
        sizeof(nes6d_audio_buffers[nes6d_audio_next_buffer]));
    nes6d_audio_next_buffer = !nes6d_audio_next_buffer;
}

int nes6d_audio_ml_start(void)
{
    if (nes6d_audio_running)
        return 1;
    if (beep_playing)
    {
        printf("nes6d: Canon audio output is already in use\n");
        return 0;
    }
    nes6d_audio_fill(nes6d_audio_buffers[0]);
    nes6d_audio_fill(nes6d_audio_buffers[1]);
    nes6d_audio_next_buffer = 0;
    nes6d_audio_running = 1;
    beep_playing = 1;
    SetSamplingRate(NES6D_AUDIO_RATE, 1);
    if (nes6d_platform_audio_legacy_init())
        MEM(0xC0920210) = 4;
    PowerAudioOutput();
    audio_configure(1);
    {
        int volume = nes6d_config_volume;
        if (volume < 1) volume = 1;
        if (volume > nes6d_platform_volume_max())
            volume = nes6d_platform_volume_max();
        SetAudioVolumeOut(volume);
    }
    StartASIFDMADAC(
        nes6d_audio_buffers[0], sizeof(nes6d_audio_buffers[0]),
        nes6d_audio_buffers[1], sizeof(nes6d_audio_buffers[1]),
        nes6d_audio_next, 0);
    return 1;
}

void nes6d_audio_ml_reset_stats(void)
{
    nes6d_audio_callbacks = 0;
    nes6d_audio_total_ms = 0;
    nes6d_audio_peak_ms = 0;
    nes6d_audio_misses = 0;
}

unsigned int nes6d_audio_ml_callback_count(void)
{
    return nes6d_audio_callbacks;
}

unsigned int nes6d_audio_ml_render_total_ms(void)
{
    return nes6d_audio_total_ms;
}

unsigned int nes6d_audio_ml_render_peak_ms(void)
{
    return nes6d_audio_peak_ms;
}

unsigned int nes6d_audio_ml_deadline_misses(void)
{
    return nes6d_audio_misses;
}

void nes6d_audio_ml_shutdown(void)
{
    if (nes6d_audio_running)
    {
        StopASIFDMADAC(nes6d_audio_stopped, 0);
        while (nes6d_audio_running)
            msleep(20);
    }
}

#endif /* NES6D_NO_AUDIO */

#ifndef NES6D_AUDIO_ML_H
#define NES6D_AUDIO_ML_H

int nes6d_audio_ml_start(void);
void nes6d_audio_ml_shutdown(void);
void nes6d_audio_ml_reset_stats(void);
unsigned int nes6d_audio_ml_callback_count(void);
unsigned int nes6d_audio_ml_render_total_ms(void);
unsigned int nes6d_audio_ml_render_peak_ms(void);
unsigned int nes6d_audio_ml_deadline_misses(void);

#endif


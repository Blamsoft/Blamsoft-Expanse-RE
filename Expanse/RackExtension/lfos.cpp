#include <math.h>
#include <stdlib.h>
#include "Jukebox.h"
#include "debug.h"
#include "dsp.h"
#include "complex.h"
#include "properties.h"
#include "outputs.h"
#include "simd.h"
#include "lfos.h"
#include "routing.h"

// --- Public ---
lfos_t::lfos_t(data_t const *const properties_init, outputs_t *const outputs_init) : properties(properties_init), outputs(outputs_init) {
    my_rand = new my_rand_t();
    raw_waveforms = NULL;
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        lfo_1_sample[voice] = 0.0f;
        lfo_2_sample[voice] = 0.0f;
        lfo_3_sample[voice] = 0.0f;
        lfo_1_calculated[voice] = false;
        lfo_2_calculated[voice] = false;
        lfo_3_calculated[voice] = false;
        lag[voice][0] = new lag_t();
        lag[voice][1] = new lag_t();
        lag[voice][2] = new lag_t();
    }
	update_counter = 0;
    reset();
}

TJBox_Float32 lfos_t::raw_waveform_interp(int pos, TJBox_Float32 index) {
    while (index < 0) {
        index += 2048;
    }
    while (index >= 2048) {
        index -= 2048;
    }
    int i = (int)index;
    TJBox_Float32 frac = index - i;
    if (i == 2047) {
        return (1.0f - frac)*raw_waveforms[2048*pos+i] + frac*raw_waveforms[2048*pos+0];
    }
    else {
        return (1.0f - frac)*raw_waveforms[2048*pos+i] + frac*raw_waveforms[2048*pos+i+1];
    }
}

void lfos_t::display_raw_waveform(int pos) {
    if (raw_waveforms == NULL) {
        return;
    }
    TJBox_Float32 index = -0.5f;
    TJBox_Float32 incr = 2048.0f/111.0f;
    outputs->lfo_waveform_1 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_2 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_3 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_4 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_5 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_6 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_7 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_8 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_9 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_10 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_11 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_12 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_13 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_14 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_15 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_16 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_17 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_18 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_19 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_20 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_21 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_22 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_23 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_24 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_25 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_26 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_27 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_28 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_29 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_30 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_31 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_32 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_33 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_34 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_35 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_36 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_37 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_38 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_39 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_40 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_41 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_42 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_43 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_44 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_45 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_46 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_47 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_48 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_49 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_50 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_51 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_52 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_53 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_54 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_55 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
    index += 2*incr;
    outputs->lfo_waveform_56 = floorf(4095*(raw_waveform_interp(pos, index)/8 + 0.5f))/4096.0f + floorf(4095*(raw_waveform_interp(pos, index+incr)/8 + 0.5f))/4096.0f/4096.0f;
}

void lfos_t::key_reset(int voice) {
    for (int lfo_num = 1; lfo_num <= 3; lfo_num++) {
        switch (lfo_num) {
            case 1:
            {
                int lfo1_voice = voice;
                if (properties->lfo1_sync != LFO1_SYNC_POLY && properties->lfo1_sync != LFO1_SYNC_POLY_RES) {
                    lfo1_voice = 0;
                }
                if (properties->lfo1_sync == LFO1_SYNC_KEY_RES || properties->lfo1_sync == LFO1_SYNC_POLY_RES) {
                    my_x[lfo1_voice][lfo_num] = 0.0;
                }
                fader[lfo1_voice][lfo_num] = 0.0;
                break;
            }
            case 2:
            {
                int lfo2_voice = voice;
                if (properties->lfo2_sync != LFO2_SYNC_POLY && properties->lfo2_sync != LFO2_SYNC_POLY_RES) {
                    lfo2_voice = 0;
                }
                if (properties->lfo2_sync == LFO2_SYNC_KEY_RES || properties->lfo2_sync == LFO2_SYNC_POLY_RES) {
                    my_x[lfo2_voice][lfo_num] = 0.0;
                }
                fader[lfo2_voice][lfo_num] = 0.0;
                break;
            }
            case 3:
            {
                int lfo3_voice = voice;
                if (properties->lfo3_sync != LFO3_SYNC_POLY && properties->lfo3_sync != LFO3_SYNC_POLY_RES) {
                    lfo3_voice = 0;
                }
                if (properties->lfo3_sync == LFO3_SYNC_KEY_RES || properties->lfo3_sync == LFO3_SYNC_POLY_RES) {
                    my_x[lfo3_voice][lfo_num] = 0.0;
                }
                fader[lfo3_voice][lfo_num] = 0.0;
                break;
            }
        }
    }
}

TJBox_Float32 lfos_t::waveform_sample(int voice, int lfo_num) {
    TJBox_Float32 sample = 0.0f;
    switch (lfo_num) {
        case 1:
            if (properties->lfo1_sync != LFO1_SYNC_POLY && properties->lfo1_sync != LFO1_SYNC_POLY_RES) {
                voice = 0;
            }
            if (!lfo_1_calculated[voice]) {
                lfo_1_sample[voice] = waveform_sample_calc(voice, 1);
                lfo_1_calculated[voice] = true;
            }
            sample = lfo_1_sample[voice];
            break;
        case 2:
            if (properties->lfo2_sync != LFO2_SYNC_POLY && properties->lfo2_sync != LFO2_SYNC_POLY_RES) {
                voice = 0;
            }
            if (!lfo_2_calculated[voice]) {
                lfo_2_sample[voice] = waveform_sample_calc(voice, 2);
                lfo_2_calculated[voice] = true;
            }
            sample = lfo_2_sample[voice];
            break;
        case 3:
            if (properties->lfo3_sync != LFO3_SYNC_POLY && properties->lfo3_sync != LFO3_SYNC_POLY_RES) {
                voice = 0;
            }
            if (!lfo_3_calculated[voice]) {
                lfo_3_sample[voice] = waveform_sample_calc(voice, 3);
                lfo_3_calculated[voice] = true;
            }
            sample = lfo_3_sample[voice];
            break;
    }
    return sample;
}

inline TJBox_Float32 lfos_t::waveform_sample_calc(int voice, int lfo_num) {
    if (raw_waveforms == NULL) {
        return 0.0;
    }
    TJBox_Float32 waveform = 0.0;
    if (lfo_num == 1) {
        waveform = raw_waveform_interp(properties->lfo1_waveform, 2048*my_x[voice][lfo_num]);
        if (fader[voice][lfo_num] < 0.001f*properties->lfo1_fade_value) {
            waveform *= 1000*fader[voice][lfo_num]/properties->lfo1_fade_value;
        }
        waveform = lag[voice][lfo_num-1]->tick(INTERNAL_SAMPLE_RATE, LFO_UPDATE_DIVIDER, 0.001f*properties->lfo1_lag_value, waveform);
        fader[voice][lfo_num] += (TJBox_Float32)LFO_UPDATE_DIVIDER/INTERNAL_SAMPLE_RATE;
    }
    else if (lfo_num == 2) {
        waveform = raw_waveform_interp(properties->lfo2_waveform, 2048*my_x[voice][lfo_num]);
        if (fader[voice][lfo_num] < 0.001f*properties->lfo2_fade_value) {
            waveform *= 1000*fader[voice][lfo_num]/properties->lfo2_fade_value;
        }
        waveform = lag[voice][lfo_num-1]->tick(INTERNAL_SAMPLE_RATE, LFO_UPDATE_DIVIDER, 0.001f*properties->lfo2_lag_value, waveform);
        fader[voice][lfo_num] += (TJBox_Float32)LFO_UPDATE_DIVIDER/INTERNAL_SAMPLE_RATE;
    }
    else if (lfo_num == 3) {
        waveform = raw_waveform_interp(properties->lfo3_waveform, 2048*my_x[voice][lfo_num]);
        if (fader[voice][lfo_num] < 0.001f*properties->lfo3_fade_value) {
            waveform *= 1000*fader[voice][lfo_num]/properties->lfo3_fade_value;
        }
        waveform = lag[voice][lfo_num-1]->tick(INTERNAL_SAMPLE_RATE, LFO_UPDATE_DIVIDER, 0.001f*properties->lfo3_lag_value, waveform);
        fader[voice][lfo_num] += (TJBox_Float32)LFO_UPDATE_DIVIDER/INTERNAL_SAMPLE_RATE;
    }
    return waveform;
}

void lfos_t::waveform_tick(int cur_voice) {
	if (update_counter == 0) {
		update_counter = LFO_UPDATE_DIVIDER;
		update_counter--;
        
        for (int voice = 0; voice < NUM_VOICES; voice++) {
            if (properties->lfo1_sync == LFO1_SYNC_POLY || properties->lfo1_sync == LFO1_SYNC_POLY_RES) {
                mod_value[voice][0] = routing->destination_lfo1_rate_value(voice);
            }
            else {
                mod_value[voice][0] = routing->destination_lfo1_rate_value(cur_voice);
            }
            if (properties->lfo2_sync == LFO2_SYNC_POLY || properties->lfo2_sync == LFO2_SYNC_POLY_RES) {
                mod_value[voice][1] = routing->destination_lfo2_rate_value(voice);
            }
            else {
                mod_value[voice][1] = routing->destination_lfo2_rate_value(cur_voice);
            }
            if (properties->lfo3_sync == LFO3_SYNC_POLY || properties->lfo3_sync == LFO3_SYNC_POLY_RES) {
                mod_value[voice][2] = routing->destination_lfo3_rate_value(voice);
            }
            else {
                mod_value[voice][2] = routing->destination_lfo3_rate_value(cur_voice);
            }
        }
        mod_connected[0] = routing->destination_lfo1_rate_connected();
        mod_connected[1] = routing->destination_lfo2_rate_connected();
        mod_connected[2] = routing->destination_lfo3_rate_connected();
	}
	else {
		update_counter--;
		return;
	}
    for (int lfo_num = 1; lfo_num <= 3; lfo_num++) {
        TJBox_Float32 freq = 0.0;
        bool synced = false;
        int synced_setting = 0;
        switch (lfo_num) {
            case 1:
                if (properties->lfo1_sync > LFO1_SYNC_POLY_RES) {
                    synced = true;
                    synced_setting = properties->lfo1_sync;
                }
                else {
                    freq = properties->lfo1_rate_value;
                }
                break;
            case 2:
                if (properties->lfo2_sync > LFO2_SYNC_POLY_RES) {
                    synced = true;
                    synced_setting = properties->lfo2_sync;
                }
                else {
                    freq = properties->lfo2_rate_value;
                }
                break;
            case 3:
                if (properties->lfo3_sync > LFO3_SYNC_POLY_RES) {
                    synced = true;
                    synced_setting = properties->lfo3_sync;
                }
                else {
                    freq = properties->lfo3_rate_value;
                }
                break;
        }
        if (synced) {
            freq = properties->tempo/60/4;
            switch (synced_setting) {
                case LFO1_SYNC_32_4 :
                    freq /= 32.0f/4;
                    break;
                case LFO1_SYNC_16_4 :
                    freq /= 16.0f/4;
                    break;
                case LFO1_SYNC_12_4 :
                    freq /= 12.0f/4;
                    break;
                case LFO1_SYNC_8_4 :
                    freq /= 8.0f/4;
                    break;
                case LFO1_SYNC_7_4 :
                    freq /= 7.0f/4;
                    break;
                case LFO1_SYNC_3_2 :
                    freq /= 3.0f/2;
                    break;
                case LFO1_SYNC_5_4 :
                    freq /= 5.0f/4;
                    break;
                case LFO1_SYNC_4_4 :
                    freq /= 4.0f/4;
                    break;
                case LFO1_SYNC_3_4 :
                    freq /= 3.0f/4;
                    break;
                case LFO1_SYNC_1_2 :
                    freq /= 1.0f/2;
                    break;
                case LFO1_SYNC_3_8 :
                    freq /= 3.0f/8;
                    break;
                case LFO1_SYNC_1_4 :
                    freq /= 1.0f/4;
                    break;
                case LFO1_SYNC_3_16 :
                    freq /= 3.0f/16;	
                    break;
                case LFO1_SYNC_1_4T :
                    freq /= 1.0f/6;	
                    break;
                case LFO1_SYNC_1_8 :
                    freq /= 1.0f/8;	
                    break;
                case LFO1_SYNC_3_32 :
                    freq /= 3.0f/32;
                    break;
                case LFO1_SYNC_1_8T :
                    freq /= 1.0f/12;	
                    break;
                case LFO1_SYNC_1_16 :
                    freq /= 1.0f/16;	
                    break;
                case LFO1_SYNC_1_16T :
                    freq /= 1.0f/24;	
                    break;
                case LFO1_SYNC_1_32 :
                    freq /= 1.0f/32;	
                    break;
                case LFO1_SYNC_1_64 :
                    freq /= 1.0f/64;	
                    break;
                case LFO1_SYNC_1_128 :
                    freq /= 1.0f/128;	
                    break;
            }
        }
        if (synced) {
            TJBox_Float32 voice_freq = freq;
            if (mod_connected[lfo_num-1]) {
                voice_freq = freq*fastpow2((127.0f/24)*mod_value[cur_voice][lfo_num-1]);
                my_x[0][lfo_num] += LFO_UPDATE_DIVIDER*voice_freq/INTERNAL_SAMPLE_RATE;
                while (my_x[0][lfo_num] > 1.0f) {
                    my_x[0][lfo_num] -= 1.0f;
                }
                while (my_x[0][lfo_num] < 0.0f) {
                    my_x[0][lfo_num] += 1.0f;
                }
            }
            else {
                TJBox_Float32 beat = properties->play_pos/4/240/16;
                TJBox_Float32 divider = properties->tempo/60/voice_freq;
                TJBox_Float32 sync = fmodf(beat, divider);
                my_x[0][lfo_num] = sync/divider;
            }
            switch (lfo_num) {
                case 1:
                    lfo_1_calculated[0] = false;
                    break;
                case 2:
                    lfo_2_calculated[0] = false;
                    break;
                case 3:
                    lfo_3_calculated[0] = false;
                    break;
            }
        }
        else {
            for (int voice = 0; voice < NUM_VOICES; voice++) {
                TJBox_Float32 voice_freq = freq;
                if (mod_connected[lfo_num-1]) {
                    voice_freq = freq*fastpow2((127.0f/24)*mod_value[voice][lfo_num-1]);
                }
                my_x[voice][lfo_num] += LFO_UPDATE_DIVIDER*voice_freq/INTERNAL_SAMPLE_RATE;
                while (my_x[voice][lfo_num] > 1.0f) {
                    my_x[voice][lfo_num] -= 1.0f;
                }
                while (my_x[voice][lfo_num] < 0.0f) {
                    my_x[voice][lfo_num] += 1.0f;
                }
                switch (lfo_num) {
                    case 1:
                        lfo_1_calculated[voice] = false;
                        break;
                    case 2:
                        lfo_2_calculated[voice] = false;
                        break;
                    case 3:
                        lfo_3_calculated[voice] = false;
                        break;
                }
            }
        }
    }
}

void lfos_t::reset(void) {
    my_rand->reset();
    my_x[0][1] = 0.0;
    my_x[0][2] = 0.0;
    my_x[0][3] = 0.0;
    lag[0][0]->reset();
    lag[0][1]->reset();
    lag[0][2]->reset();
    for (int voice = 1; voice < NUM_VOICES; voice++) {
        my_x[voice][1] = my_rand->tick();
        my_x[voice][2] = my_rand->tick();
        my_x[voice][3] = my_rand->tick();
        lag[voice][0]->reset();
        lag[voice][1]->reset();
        lag[voice][2]->reset();
    }
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        fader[voice][1] = 0.0;
        fader[voice][2] = 0.0;
        fader[voice][3] = 0.0;
    }
	update_counter = 0;
}

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Jukebox.h"
#include "properties.h"
#include "outputs.h"
#include "simd.h"
#include "dsp.h"
#include "debug.h"
#include "sin.h"
#include "envelope.h"
#include "lfos.h"
#include "routing.h"
#include "circular.h"
#include "circular_mono.h"
#include "oversample.h"
#include "resample.h"
#include "vcf.h"
#include "packed.h"
#include "complex.h"
#include "wavetables.h"
#include "oscillators.h"
#include "voice.h"
#include "cc_seq.h"

cc_seq_t::cc_seq_t(data_t const *const properties_init, routing_t *const routing_init, outputs_t *const outputs_init) : properties(properties_init), routing(routing_init), outputs(outputs_init) {
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        swing_state[voice] = 0;
        step[voice] = 0;
        x_prev[voice] = 1.0f;
        pend_state[voice] = PEND_STATE_GO_FORWARD;
        cc_seq_mode_prev[voice] = -1;
        step_counter[voice] = 0;
        lag[voice][0] = new lag_t();
        lag[voice][1] = new lag_t();
    }
    my_rand = new my_rand_t();
}

void cc_seq_t::unpack_strings(void) {
    for (int i = 0; i < NUM_STEPS; i++) {
        cc1[i] = ascii2num(properties->cc_seq_cc1 + i*8);
        cc2[i] = ascii2num(properties->cc_seq_cc2 + i*8);
    }
}

void cc_seq_t::change_step(int voice) {
    if (properties->cc_seq_mode == CC_SEQ_MODE_SHOT) {
        if (properties->cc_seq_direction == CC_SEQ_DIRECTION_PEND_1) {
            if (step_counter[voice] == 2*properties->cc_seq_num_steps+1) {
                return;
            }
        }
        else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_PEND_2) {
            if (step_counter[voice] == 2*properties->cc_seq_num_steps) {
                return;
            }
        }
        else {
            if (step_counter[voice] == properties->cc_seq_num_steps) {
                return;
            }
        }
    }
    if (properties->cc_seq_mode == CC_SEQ_MODE_STEP) {
        x_prev[voice] = 0.0;
        if (step_counter[voice] == 0) {
            reset(voice);
            step_counter[voice]++;
            return;
        }
    }
    if (properties->cc_seq_direction == CC_SEQ_DIRECTION_FOR) {
        step[voice]++;
        if (step[voice] > properties->cc_seq_num_steps) {
            step[voice] = 0;
        }
    }
    else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_REV) {
        step[voice]--;
        if (step[voice] < 0) {
            step[voice] = properties->cc_seq_num_steps;
        }
    }
    else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_PEND_1) {
        if (step[voice] <= 0 && pend_state[voice] == PEND_STATE_GO_REVERSE) {
            step[voice] = 0;
            pend_state[voice] = PEND_STATE_WAIT_FORWARD;
        }
        else if (step[voice] >= properties->cc_seq_num_steps && pend_state[voice] == PEND_STATE_GO_FORWARD) {
            step[voice] = properties->cc_seq_num_steps;
            pend_state[voice] = PEND_STATE_WAIT_REVERSE;
        }
        else if (pend_state[voice] == PEND_STATE_WAIT_FORWARD || pend_state[voice] == PEND_STATE_GO_FORWARD) {
            if (pend_state[voice] == PEND_STATE_WAIT_FORWARD) {
                pend_state[voice] = PEND_STATE_GO_FORWARD;
            }
            step[voice]++;
        }
        else if (pend_state[voice] == PEND_STATE_WAIT_REVERSE || pend_state[voice] == PEND_STATE_GO_REVERSE) {
            if (pend_state[voice] == PEND_STATE_WAIT_REVERSE) {
                pend_state[voice] = PEND_STATE_GO_REVERSE;
            }
            step[voice]--;
        }
    }
    else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_PEND_2) {
        if (step[voice] <= 0 && pend_state[voice] == PEND_STATE_GO_REVERSE) {
            step[voice] = 0;
            step[voice]++;
            pend_state[voice] = PEND_STATE_GO_FORWARD;
        }
        else if (step[voice] >= properties->cc_seq_num_steps && pend_state[voice] == PEND_STATE_GO_FORWARD) {
            step[voice] = properties->cc_seq_num_steps;
            step[voice]--;
            pend_state[voice] = PEND_STATE_GO_REVERSE;
        }
        else if (pend_state[voice] == PEND_STATE_GO_FORWARD) {
            step[voice]++;
        }
        else if (pend_state[voice] == PEND_STATE_GO_REVERSE) {
            step[voice]--;
        }
        else {
            pend_state[voice] = PEND_STATE_GO_FORWARD;
            step[voice]++;
        }
    }
    else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_RAND) {
        if (properties->cc_seq_mode == CC_SEQ_MODE_POLY || properties->cc_seq_mode == CC_SEQ_MODE_SHOT) {
            step[voice] = (int)((properties->cc_seq_num_steps+1)*my_rand->tick());
        }
        else if (voice == 0) {
            step[voice] = (int)((properties->cc_seq_num_steps+1)*my_rand->tick());
        }
        else {
            step[voice] = step[0];
        }
    }
    step_counter[voice]++;
}

void cc_seq_t::tick(voice_t **voices) {
    int poly_num_voices = (properties->polyphony+1);
    if (properties->cc_seq_mode == CC_SEQ_MODE_OFF) {
        outputs->cc_seq_cur_step = 16;
        for (int voice = 0; voice < poly_num_voices; voice++) {
            routing->seq_cc1[voice] = 0.5f;
            routing->seq_cc2[voice] = 0.5f;
        }
        return;
    }
    TJBox_Float32 freq = properties->tempo/60/4;
    switch (properties->cc_seq_rate) {
        case CC_SEQ_RATE_4_4 :
            freq /= 4.0f/4;
            break;
        case CC_SEQ_RATE_3_4 :
            freq /= 3.0f/4;
            break;
        case CC_SEQ_RATE_1_2 :
            freq /= 1.0f/2;
            break;
        case CC_SEQ_RATE_3_8 :
            freq /= 3.0f/8;
            break;
        case CC_SEQ_RATE_1_4 :
            freq /= 1.0f/4;
            break;
        case CC_SEQ_RATE_3_16 :
            freq /= 3.0f/16;
            break;
        case CC_SEQ_RATE_1_4T :
            freq /= 1.0f/6;
            break;
        case CC_SEQ_RATE_1_8 :
            freq /= 1.0f/8;
            break;
        case CC_SEQ_RATE_3_32 :
            freq /= 3.0f/32;
            break;
        case CC_SEQ_RATE_1_8T :
            freq /= 1.0f/12;
            break;
        case CC_SEQ_RATE_1_16 :
            freq /= 1.0f/16;
            break;
        case CC_SEQ_RATE_1_16T :
            freq /= 1.0f/24;
            break;
        case CC_SEQ_RATE_1_32 :
            freq /= 1.0f/32;
            break;
        case CC_SEQ_RATE_1_64 :
            freq /= 1.0f/64;
            break;
        case CC_SEQ_RATE_1_128 :
            freq /= 1.0f/128;
            break;
    }
    bool shot_end = false;
    TJBox_Float32 x[NUM_VOICES];
    for (int voice = 0; voice < poly_num_voices; voice++) {
        if (properties->cc_seq_mode != CC_SEQ_MODE_POLY && properties->cc_seq_mode != CC_SEQ_MODE_SHOT && (cc_seq_mode_prev[voice] == CC_SEQ_MODE_POLY || cc_seq_mode_prev[voice] == CC_SEQ_MODE_SHOT)) {
            reset(voice);
        }
        if (properties->cc_seq_mode == CC_SEQ_MODE_STEP && cc_seq_mode_prev[voice] != CC_SEQ_MODE_STEP) {
            step[voice] = 0;
        }
        if (properties->cc_seq_mode == CC_SEQ_MODE_SHOT && cc_seq_mode_prev[voice] != CC_SEQ_MODE_SHOT) {
            step_counter[voice] = 0;
        }
        cc_seq_mode_prev[voice] = properties->cc_seq_mode;
        x[voice] = x_prev[voice];
    }
    if (properties->cc_seq_mode == CC_SEQ_MODE_LFO && !routing->destination_cc_rate_connected()) {
        for (int voice = 0; voice < poly_num_voices; voice++) {
            TJBox_Float32 beat = properties->play_pos/4/240/16;
            TJBox_Float32 divider = properties->tempo/60/freq;
            TJBox_Float32 sync2 = fmodf(beat, 2*divider);
            TJBox_Float32 x2 = sync2/divider;
            if (x2 < 2*0.01f*properties->cc_seq_swing_value) {
                x[voice] = x2/(2*0.01f*properties->cc_seq_swing_value);
            }
            else {
                x[voice] = (x2 - 2*0.01f*properties->cc_seq_swing_value)/(2 - 2*0.01f*properties->cc_seq_swing_value);
            }
            int swing_step_comp = 0;
            if (x2 >= 1.0f && x2 < 2*0.01f*properties->cc_seq_swing_value) {
                swing_step_comp = -1;
            }
            else if (x2 <= 1.0f && x2 > 2*0.01f*properties->cc_seq_swing_value) {
                swing_step_comp = +1;
            }
            if (properties->cc_seq_direction == CC_SEQ_DIRECTION_FOR) {
                TJBox_Float32 step_divider = divider*(properties->cc_seq_num_steps+1);
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step[voice] = (int)((properties->cc_seq_num_steps+1)*step_x) + swing_step_comp;
                if (step[voice] < 0) {
                    step[voice] += properties->cc_seq_num_steps+1;
                }
            }
            else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_REV) {
                TJBox_Float32 step_divider = divider*(properties->cc_seq_num_steps+1);
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step[voice] = properties->cc_seq_num_steps - (int)((properties->cc_seq_num_steps+1)*step_x) - swing_step_comp;
                if (step[voice] > properties->cc_seq_num_steps) {
                    step[voice] -= properties->cc_seq_num_steps+1;
                }
            }
            else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_PEND_1) {
                TJBox_Float32 step_divider = divider*2*(properties->cc_seq_num_steps+1);
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step[voice] = (int)(2*(properties->cc_seq_num_steps+1)*step_x) + swing_step_comp;
                if (step[voice] > properties->cc_seq_num_steps) {
                    step[voice] = 2*(properties->cc_seq_num_steps+1) - step[voice] - 1;
                }
            }
            else if (properties->cc_seq_direction == CC_SEQ_DIRECTION_PEND_2) {
                TJBox_Float32 step_divider = divider*2*properties->cc_seq_num_steps;
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step[voice] = (int)(2*properties->cc_seq_num_steps*step_x) + swing_step_comp;
                if (step[voice] > properties->cc_seq_num_steps) {
                    step[voice] = 2*properties->cc_seq_num_steps - step[voice];
                }
            }
            else if (x[voice] < x_prev[voice]) {
                change_step(voice);
            }
        }
    }
    else {
        for (int voice = 0; voice < poly_num_voices; voice++) {
            if (x[voice] < 1.0f) {
                TJBox_Float32 freq_with_mod = freq;
                if (routing->destination_cc_rate_connected()) {
                    if (properties->cc_seq_mode == CC_SEQ_MODE_POLY || properties->cc_seq_mode == CC_SEQ_MODE_SHOT) {
                        freq_with_mod = freq_with_mod*fastpow2((127.0f/24)*routing->destination_cc_rate_value(voice));
                    }
                    else {
                        freq_with_mod = freq_with_mod*fastpow2((127.0f/24)*routing->destination_cc_rate_value(routing->cur_voice));
                    }

                }
                int my_swing_state = 0;
                if (properties->cc_seq_mode == CC_SEQ_MODE_POLY || properties->cc_seq_mode == CC_SEQ_MODE_SHOT) {
                    my_swing_state = swing_state[voice];
                }
                else {
                    my_swing_state = swing_state[routing->cur_voice];
                }
                TJBox_Float32 swing = 1.0f;
                if (my_swing_state == 0) {
                    swing = 2*0.01f*properties->cc_seq_swing_value;
                }
                else {
                    swing = 2 - 2*0.01f*properties->cc_seq_swing_value;
                }
                x[voice] += BATCH_SIZE*freq_with_mod/properties->system_sample_rate/swing;
                //x += freq/INTERNAL_SAMPLE_RATE;
            }
            if (properties->cc_seq_mode == CC_SEQ_MODE_STEP) {
                if (x[voice] >= 1.0) {
                    shot_end = true;
                }
            }
            else {
                if (x[voice] >= 1.0) {
                    x[voice] -= 1.0;
                    change_step(voice);
                    swing_state[voice] = swing_state[voice] == 0;
                }
            }
        }
    }
    bool held_or_shooting[NUM_VOICES];
    bool held_or_shooting_mono = false;
    for (int voice = 0; voice < poly_num_voices; voice++) {
        held_or_shooting[voice] = false;
    }
    int a_held_or_shooting_voice = -1;
    for (int voice = 0; voice < poly_num_voices; voice++) {
        if (properties->cc_seq_num_steps+1 == 1) {
            step[voice] = 0;
        }
        if (shot_end || properties->cc_seq_mode != CC_SEQ_MODE_STEP) {
            voices[voice]->shooting_cc_seq = false;
        }
        if (voices[voice]->held || voices[voice]->shooting_cc_seq) {
            if (properties->cc_seq_mode == CC_SEQ_MODE_STEP) {
                voices[voice]->shooting_cc_seq = true;
            }
            held_or_shooting[voice] = true;
        }
        bool voice_on = false;
        if (voices[voice]->is_on) {
            voice_on = true;
        }
        held_or_shooting[voice] |= voice_on;
        if (voice_on) {
            routing->seq_cc1[voice] = lag[voice][0]->tick(properties->system_sample_rate, BATCH_SIZE, 0.001f*properties->cc_seq_cc1_lag_value, cc1[step[voice]]);
            routing->seq_cc2[voice] = lag[voice][1]->tick(properties->system_sample_rate, BATCH_SIZE, 0.001f*properties->cc_seq_cc2_lag_value, cc2[step[voice]]);
        }
        else {
            lag[voice][0]->reset();
            lag[voice][1]->reset();
        }
        if (held_or_shooting[voice]) {
            a_held_or_shooting_voice = voice;
            held_or_shooting_mono = true;
        }
    }
    if (properties->cc_seq_mode == CC_SEQ_MODE_LFO) {
        held_or_shooting_mono = true;
    }
    for (int voice = 0; voice < poly_num_voices; voice++) {
        if (held_or_shooting[voice] || (properties->cc_seq_mode != CC_SEQ_MODE_POLY && properties->cc_seq_mode != CC_SEQ_MODE_SHOT && held_or_shooting_mono)) {
            // voice is sequencing
            x_prev[voice] = x[voice];
        }
        else {
            reset(voice);
        }
    }
    if (properties->cc_seq_mode != CC_SEQ_MODE_POLY && properties->cc_seq_mode != CC_SEQ_MODE_SHOT && held_or_shooting_mono) {
        outputs->cc_seq_cur_step = step[0];
    }
    else if (held_or_shooting[routing->cur_voice]) {
        outputs->cc_seq_cur_step = step[routing->cur_voice];
    }
    else if (a_held_or_shooting_voice >= 0) {
        outputs->cc_seq_cur_step = step[a_held_or_shooting_voice];
    }
    else {
        outputs->cc_seq_cur_step = 16;
    }
}

void cc_seq_t::reset(int voice) {
    swing_state[voice] = 0;
    x_prev[voice] = 0.0;
    if (properties->cc_seq_direction == CC_SEQ_DIRECTION_RAND) {
        if (properties->cc_seq_mode == CC_SEQ_MODE_POLY || properties->cc_seq_mode == CC_SEQ_MODE_SHOT) {
            step[voice] = (int)((properties->cc_seq_num_steps+1)*my_rand->tick());
        }
        else if (voice == 0) {
            step[voice] = (int)((properties->cc_seq_num_steps+1)*my_rand->tick());
        }
        else {
            step[voice] = step[0];
        }
    }
    else if (properties->cc_seq_mode == CC_SEQ_MODE_STEP) {
        // don't reset step
    }
    else {
        if (properties->cc_seq_direction == CC_SEQ_DIRECTION_REV) {
            step[voice] = properties->cc_seq_num_steps;
        }
        else {
            step[voice] = 0;
        }
        pend_state[voice] = PEND_STATE_GO_FORWARD;
    }
    if (properties->cc_seq_mode != CC_SEQ_MODE_STEP) {
        step_counter[voice] = 0;
    }
    lag[voice][0]->reset();
    lag[voice][1]->reset();
}

void cc_seq_t::reinitialize(void) {
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        reset(voice);
        cc_seq_mode_prev[voice] = -1;
        step_counter[voice] = 0;
        step[voice] = 0;
        pend_state[voice] = PEND_STATE_GO_FORWARD;
    }
}

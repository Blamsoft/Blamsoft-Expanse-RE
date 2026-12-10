#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Jukebox.h"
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
#include "note_seq.h"

note_seq_t::note_seq_t(data_t const *const properties_init, routing_t *const routing_init, outputs_t *const outputs_init) : properties(properties_init), routing(routing_init), outputs(outputs_init) {
    step = 0;
    x_prev = 1.0f;
    pend_state = PEND_STATE_GO_FORWARD;
    my_rand = new my_rand_t();
    step_counter = 0;
    note_seq_mode_prev = -1;
    shot_state = SHOT_STATE_GO;
    swing_state = 0;
}

void note_seq_t::unpack_strings(void) {
    for (int i = 0; i < NUM_STEPS; i++) {
        int midi_num_unpack = (int)ascii2num(properties->note_seq_notes + i*8);
        if (midi_num_unpack > 1000) {
            midi_num_unpack -= 2000;
        }
        midi_num_offsets[i] = -36 + midi_num_unpack;
        gates[i] = ascii2num(properties->note_seq_gates + i*8);
        velocities[i] = (int)(127*ascii2num(properties->note_seq_velocities + i*8));
    }
}

int note_seq_t::change_step(void) {
    int my_shot_state = SHOT_STATE_GO;
    if (properties->note_seq_mode == NOTE_SEQ_MODE_STEP) {
        x_prev = 0.0;
        if (properties->note_seq_mode != note_seq_mode_prev) {
            if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_REV) {
                step = properties->note_seq_num_steps;
            }
            else {
                step = 0;
            }
            note_seq_mode_prev = properties->note_seq_mode;
            return my_shot_state;
        }
    }
    note_seq_mode_prev = properties->note_seq_mode;
    if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_FOR) {
        step++;
        if (step == properties->note_seq_num_steps) {
            my_shot_state = SHOT_STATE_WILL_END;
        }
        else if (step > properties->note_seq_num_steps) {
            step = 0;
            my_shot_state = SHOT_STATE_ENDED;
        }
    }
    else if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_REV) {
        step--;
        if (step == 0) {
            my_shot_state = SHOT_STATE_WILL_END;
        }
        else if (step < 0) {
            step = properties->note_seq_num_steps;
            my_shot_state = SHOT_STATE_ENDED;
        }
    }
    else if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_PEND_1) {
        if (step <= 0 && pend_state == PEND_STATE_GO_REVERSE) {
            step = 0;
            pend_state = PEND_STATE_WAIT_FORWARD;
            my_shot_state = SHOT_STATE_ENDED;
        }
        else if (step >= properties->note_seq_num_steps && pend_state == PEND_STATE_GO_FORWARD) {
            step = properties->note_seq_num_steps;
            pend_state = PEND_STATE_WAIT_REVERSE;
        }
        else if (pend_state == PEND_STATE_WAIT_FORWARD || pend_state == PEND_STATE_GO_FORWARD) {
            if (pend_state == PEND_STATE_WAIT_FORWARD) {
                pend_state = PEND_STATE_GO_FORWARD;
            }
            step++;
        }
        else if (pend_state == PEND_STATE_WAIT_REVERSE || pend_state == PEND_STATE_GO_REVERSE) {
            if (pend_state == PEND_STATE_WAIT_REVERSE) {
                pend_state = PEND_STATE_GO_REVERSE;
            }
            step--;
            if (step == 0) {
                my_shot_state = SHOT_STATE_WILL_END;
            }
        }
    }
    else if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_PEND_2) {
        if (step <= 0 && pend_state == PEND_STATE_GO_REVERSE) {
            step = 0;
            step++;
            pend_state = PEND_STATE_GO_FORWARD;
            my_shot_state = SHOT_STATE_ENDED;
        }
        else if (step >= properties->note_seq_num_steps && pend_state == PEND_STATE_GO_FORWARD) {
            step = properties->note_seq_num_steps;
            step--;
            pend_state = PEND_STATE_GO_REVERSE;
        }
        else if (pend_state == PEND_STATE_GO_FORWARD) {
            step++;
        }
        else if (pend_state == PEND_STATE_GO_REVERSE) {
            step--;
            if (step == 0) {
                my_shot_state = SHOT_STATE_WILL_END;
            }
        }
        else {
            pend_state = PEND_STATE_GO_FORWARD;
            step++;
        }
    }
    else if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_RAND) {
        step = (int)((properties->note_seq_num_steps+1)*my_rand->tick());
        if (step_counter == properties->note_seq_num_steps-1) {
            my_shot_state = SHOT_STATE_WILL_END;
        }
        if (step_counter >= properties->note_seq_num_steps) {
            my_shot_state = SHOT_STATE_ENDED;
        }
    }
    step_counter++;
    return my_shot_state;
}

void note_seq_t::tick(voice_t **voices) {
    int poly_num_voices = (properties->polyphony+1);
    if (properties->note_seq_mode == NOTE_SEQ_MODE_OFF) {
        for (int voice = 0; voice < poly_num_voices; voice++) {
            voices[voice]->held_seq = voices[voice]->held;
            voices[voice]->midi_num_seq = voices[voice]->midi_num;
        }
        outputs->note_seq_cur_step = 16;
        return;
    }
    TJBox_Float32 freq = properties->tempo/60/4;
    switch (properties->note_seq_rate) {
        case NOTE_SEQ_RATE_4_4 :
            freq /= 4.0f/4;
            break;
        case NOTE_SEQ_RATE_3_4 :
            freq /= 3.0f/4;
            break;
        case NOTE_SEQ_RATE_1_2 :
            freq /= 1.0f/2;
            break;
        case NOTE_SEQ_RATE_3_8 :
            freq /= 3.0f/8;
            break;
        case NOTE_SEQ_RATE_1_4 :
            freq /= 1.0f/4;
            break;
        case NOTE_SEQ_RATE_3_16 :
            freq /= 3.0f/16;
            break;
        case NOTE_SEQ_RATE_1_4T :
            freq /= 1.0f/6;
            break;
        case NOTE_SEQ_RATE_1_8 :
            freq /= 1.0f/8;
            break;
        case NOTE_SEQ_RATE_3_32 :
            freq /= 3.0f/32;
            break;
        case NOTE_SEQ_RATE_1_8T :
            freq /= 1.0f/12;
            break;
        case NOTE_SEQ_RATE_1_16 :
            freq /= 1.0f/16;
            break;
        case NOTE_SEQ_RATE_1_16T :
            freq /= 1.0f/24;
            break;
        case NOTE_SEQ_RATE_1_32 :
            freq /= 1.0f/32;
            break;
        case NOTE_SEQ_RATE_1_64 :
            freq /= 1.0f/64;
            break;
        case NOTE_SEQ_RATE_1_128 :
            freq /= 1.0f/128;
            break;
    }
    TJBox_Float32 x = x_prev;
    if (properties->note_seq_mode == NOTE_SEQ_MODE_RUN && !routing->destination_seq_rate_connected()) {
        for (int voice = 0; voice < poly_num_voices; voice++) {
            TJBox_Float32 beat = properties->play_pos/4/240/16;
            TJBox_Float32 divider = properties->tempo/60/freq;
            TJBox_Float32 sync2 = fmodf(beat, 2*divider);
            TJBox_Float32 x2 = sync2/divider;
            if (x2 < 2*0.01f*properties->note_seq_swing_value) {
                x = x2/(2*0.01f*properties->note_seq_swing_value);
            }
            else {
                x = (x2 - 2*0.01f*properties->note_seq_swing_value)/(2 - 2*0.01f*properties->note_seq_swing_value);
            }
            int swing_step_comp = 0;
            if (x2 >= 1.0f && x2 < 2*0.01f*properties->note_seq_swing_value) {
                swing_step_comp = -1;
            }
            else if (x2 <= 1.0f && x2 > 2*0.01f*properties->note_seq_swing_value) {
                swing_step_comp = +1;
            }
            if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_FOR) {
                TJBox_Float32 step_divider = divider*(properties->note_seq_num_steps+1);
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step = (int)((properties->note_seq_num_steps+1)*step_x) + swing_step_comp;
                if (step < 0) {
                    step += properties->note_seq_num_steps+1;
                }
            }
            else if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_REV) {
                TJBox_Float32 step_divider = divider*(properties->note_seq_num_steps+1);
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step = properties->note_seq_num_steps - (int)((properties->note_seq_num_steps+1)*step_x) - swing_step_comp;
                if (step > properties->note_seq_num_steps) {
                    step -= properties->note_seq_num_steps+1;
                }
            }
            else if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_PEND_1) {
                TJBox_Float32 step_divider = divider*2*(properties->note_seq_num_steps+1);
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step = (int)(2*(properties->note_seq_num_steps+1)*step_x) + swing_step_comp;
                if (step > properties->note_seq_num_steps) {
                    step = 2*(properties->note_seq_num_steps+1) - step - 1;
                }
            }
            else if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_PEND_2) {
                TJBox_Float32 step_divider = divider*2*properties->note_seq_num_steps;
                TJBox_Float32 step_sync = fmodf(beat, step_divider);
                TJBox_Float32 step_x = step_sync/step_divider;
                step = (int)(2*properties->note_seq_num_steps*step_x) + swing_step_comp;
                if (step > properties->note_seq_num_steps) {
                    step = 2*properties->note_seq_num_steps - step;
                }
            }
            else if (x < x_prev) {
                change_step();
            }
        }
    }
    else {
        if (x < 1.0f) {
            TJBox_Float32 freq_with_mod = freq;
            if (routing->destination_seq_rate_connected()) {
                freq_with_mod = freq_with_mod*fastpow2((127.0f/24)*routing->destination_seq_rate_value(routing->cur_voice));
            }
            TJBox_Float32 swing = 1.0f;
            if (properties->note_seq_mode != NOTE_SEQ_MODE_STEP) {
                if (swing_state == 0) {
                    swing = 2*0.01f*properties->note_seq_swing_value;
                }
                else {
                    swing = 2 - 2*0.01f*properties->note_seq_swing_value;
                }
            }
            x += BATCH_SIZE*freq_with_mod/properties->system_sample_rate/swing;
            //x += freq/INTERNAL_SAMPLE_RATE;
        }
        if (properties->note_seq_mode == NOTE_SEQ_MODE_STEP) {
            if (x >= 1.0) {
                shot_state = SHOT_STATE_ENDED;
            }
        }
        else {
            if (x >= 1.0) {
                x -= 1.0;
                int step_prev = step;
                int new_shot_state = change_step();
                if (new_shot_state > shot_state) {
                    shot_state = new_shot_state;
                }
                if (shot_state == SHOT_STATE_ENDED && properties->note_seq_mode == NOTE_SEQ_MODE_SHOT) {
                    step = step_prev;
                }
                swing_state = swing_state == 0;
            }
        }
    }
    bool held_or_shooting = false;
    bool voice_on = false;
    for (int voice = 0; voice < poly_num_voices; voice++) {
        if (properties->note_seq_mode == NOTE_SEQ_MODE_MOD) {
            voices[voice]->held_seq = voices[voice]->held;
            voices[voice]->midi_num_seq = voices[voice]->midi_num;
        }
        else if ((shot_state == SHOT_STATE_ENDED || (shot_state == SHOT_STATE_WILL_END && voices[voice]->held)) && properties->note_seq_mode == NOTE_SEQ_MODE_SHOT) {
            voices[voice]->held_seq = voices[voice]->held;
            voices[voice]->midi_num_seq = voices[voice]->midi_num + midi_num_offsets[step];
        }
        else if (gates[step] > 0) {
            voices[voice]->midi_num_seq = voices[voice]->midi_num + midi_num_offsets[step];
            routing->note_number[voice] = (TJBox_Float32)voices[voice]->midi_num_seq;
            routing->velocity[voice] = velocities[step];
        }
        if (shot_state == SHOT_STATE_ENDED || (properties->note_seq_mode != NOTE_SEQ_MODE_SHOT && properties->note_seq_mode != NOTE_SEQ_MODE_STEP)) {
            voices[voice]->shooting_note_seq = false;
        }
        if (voices[voice]->held || voices[voice]->shooting_note_seq) {
            if (properties->note_seq_mode != NOTE_SEQ_MODE_MOD && ((shot_state < SHOT_STATE_WILL_END || (shot_state < SHOT_STATE_ENDED && !voices[voice]->held)) || properties->note_seq_mode != NOTE_SEQ_MODE_SHOT)) {
                voices[voice]->held_seq = x < gates[step];
            }
            if (properties->note_seq_mode == NOTE_SEQ_MODE_SHOT || properties->note_seq_mode == NOTE_SEQ_MODE_STEP) {
                voices[voice]->shooting_note_seq = true;
            }
            held_or_shooting = true;
        }
        else {
            voices[voice]->held_seq = false;
        }
        if (voices[voice]->is_on) {
            voice_on = true;
        }
    }
    if (properties->note_seq_mode == NOTE_SEQ_MODE_MOD) {
        held_or_shooting |= voice_on;
    }
    if (properties->note_seq_mode == NOTE_SEQ_MODE_RUN) {
        held_or_shooting = true;
    }
    if (properties->note_seq_num_steps+1 == 1) {
        step = 0;
    }
    routing->seq_note = midi_num_offsets[step]/48.0f;
    routing->seq_gate = velocities[step]*(x < gates[step])/127.0f;
    x_prev = x;
    if (held_or_shooting) {
        outputs->note_seq_cur_step = step;
    }
    else { // !held_or_shooting
        reset();
    }
}

void note_seq_t::reset(void) {
    swing_state = 0;
    shot_state = SHOT_STATE_GO;
    x_prev = 0.0;
    step_counter = 0;
    if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_RAND) {
        step = (int)((properties->note_seq_num_steps+1)*my_rand->tick());
    }
    else if (properties->note_seq_mode == NOTE_SEQ_MODE_STEP) {
        // don't reset step
    }
    else {
        if (properties->note_seq_direction == NOTE_SEQ_DIRECTION_REV) {
            step = properties->note_seq_num_steps;
        }
        else {
            step = 0;
        }
        pend_state = PEND_STATE_GO_FORWARD;
    }
    outputs->note_seq_cur_step = 16;
}

void note_seq_t::reinitialize(void) {
    reset();
    note_seq_mode_prev = -1;
    step = 0;
    pend_state = PEND_STATE_GO_FORWARD;
}

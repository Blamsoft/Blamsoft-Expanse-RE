#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Jukebox.h"
#include "simd.h"
#include "properties.h"
#include "outputs.h"
#include "debug.h"
#include "dsp.h"
#include "sin.h"
#include "packed.h"
#include "complex.h"
#include "circular.h"
#include "circular_mono.h"
#include "oversample.h"
#include "resample.h"
#include "vcf.h"
#include "envelope.h"
#include "lfos.h"
#include "routing.h"
#include "wavetables.h"
#include "oscillators.h"
#include "voice.h"

voice_t::voice_t(data_t const *const properties_init, outputs_t *const outputs_init, routing_t *const routing_init, wavetables_t *wavetables_init, int my_num_init) : routing(routing_init), properties(properties_init), outputs(outputs_init), my_num(my_num_init) {
    is_on = false;
    is_fresh = false;
    held = false;
    held_seq = false;
    midi_num = -1;
    oscillators = new oscillators_t(properties_init, outputs_init, routing_init, wavetables_init, my_num_init);
    oscillators->my_rand->seed(my_num);
    vcf1 = new vcf_t();
    vcf2 = new vcf_t();
    f2_in_delay = new circular_buffer_t();
    vol_mult1_filtered = 0.0f;
    vol_mult2_filtered = 0.0f;
    filter1_frequency_value_prev = 0.0;
    filter2_frequency_value_prev = 0.0;
    cutoff_note_1 = 0.0;
    cutoff_note_2 = 0.0;
    cutoff_note_1_total_prev = 0.0;
    cutoff_note_2_total_prev = 0.0;
    for (int i = 0; i < 5; i++) {
        envelopes[i] = new envelope_t(properties_init, routing_init, i);
    }
    midi_num_glide = 64;
    portamento_amount_value_prev = -1.0f;
    held_seq_prev = false;
    midi_num_seq = 64;
    midi_num_seq_prev = -1;
    shooting_note_seq = false;
    shooting_cc_seq = false;
    cv_env= false;
    for (int i = 0; i < 4; i++) {
        drift_walk[i] = new random_walk_t(i*my_num);
    }
    amp_env1_tick = 0.0;
    amp_env2_tick = 0.0;
    amp_env1_sample = 0.0;
    amp_env2_sample = 0.0;
    my_rand = new my_rand_t();
    my_rand->seed(my_num);
    filter_1_to_2_filtered = 0.0;
}


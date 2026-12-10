#define VOICE_UPDATE_DIVIDER 64
#define AMP_ENVELOPE_DIVIDER 8

class voice_t {
private:
    TJBox_Float32 filter_1_to_2_filtered;
    my_rand_t *my_rand;
    TJBox_Float32 osc_midi_nums[4];
    random_walk_t *drift_walk[4];
    bool held_seq_prev;
    int midi_num_seq_prev;
    TJBox_Float32 midi_num_glide;
    class routing_t *routing;
    TJBox_Float32 iir_new;
    TJBox_Float32 iir_old;
    float4x32 iir_old_vec;
    float4x32 iir_new_vec;
    float4x32 osc_solo;
    float4x32 osc_solo_filtered;
    class vcf_t *vcf1;
    class vcf_t *vcf2;
    circular_buffer_t *f2_in_delay;
    TJBox_Float32 iir_new_vol;
    TJBox_Float32 iir_old_vol;
    TJBox_Float32 vol_mult1;
    TJBox_Float32 vol_mult1_filtered;
    TJBox_Float32 vol_mult2;
    TJBox_Float32 vol_mult2_filtered;
    TJBox_Float32 filter1_frequency_value_prev;
    TJBox_Float32 filter2_frequency_value_prev;
    TJBox_Float32 filter1_frequency_value_total;
    TJBox_Float32 filter2_frequency_value_total;
    TJBox_Float32 filter1_frequency_value_total_filtered;
    TJBox_Float32 filter2_frequency_value_total_filtered;
    TJBox_Float32 filter1_resonance_with_mod;
    TJBox_Float32 filter2_resonance_with_mod;
    TJBox_Float32 filter1_resonance_with_mod_filtered;
    TJBox_Float32 filter2_resonance_with_mod_filtered;
    TJBox_Float32 cutoff_note_1;
    TJBox_Float32 cutoff_note_2;
    TJBox_Float32 cutoff_note_1_total_prev;
    TJBox_Float32 cutoff_note_2_total_prev;
    TJBox_Float32 pan;
    TJBox_Float32 pan_filtered;
    envelope_t *envelopes[5];
    TJBox_Float32 mod_env1_sample;
    TJBox_Float32 mod_env2_sample;
    TJBox_Float32 mod_env3_sample;
    TJBox_Float32 amp_env1_sample;
    TJBox_Float32 amp_env2_sample;
    TJBox_Float32 amp_env1_tick;
    TJBox_Float32 amp_env2_tick;
    TJBox_Float32 amp_env1_scale;
    TJBox_Float32 amp_env2_scale;
    TJBox_Float32 vol_mod;
    TJBox_Float32 glide_incr;
    TJBox_Float32 glide_diff;
    TJBox_Float32 portamento_amount_value_prev;
    float4x32 filter12_mix_vec;
    float4x32 filter12_mix_vec_filtered;
    class oscillators_t *oscillators;
	// functions
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// data
    int my_num;
    bool held;
    bool held_seq;
	bool is_on;
    bool is_fresh;
	int midi_num;
    int midi_num_seq;
    bool shooting_note_seq;
    bool shooting_cc_seq;
    bool cv_env;
	// Public Interface
	voice_t(data_t const *const properties_init, outputs_t *const outputs_init, routing_t *const routing_init, wavetables_t *wavetables_init, int my_num_init);
    
    void reset_envelopes(void) {
        for (int i = 0; i < 5; i++) {
            envelopes[i]->reset();
        }
    }
    
    void reset_phases(void) {
        oscillators->force_update = true;
    }
    
    void reset_volume(void) {
        vol_mult1_filtered = 0.0f;
        vol_mult2_filtered = 0.0f;
    }
    
    void reset_midi_num(void) {
        midi_num_glide = -1;
    }
    
    void reset_oscillators(void) {
        oscillators->my_rand->reset();
        oscillators->my_rand->seed(my_num);
    }
    
    void reset_drift(void) {
        for (int i = 0; i < 4; i++) {
            drift_walk[i]->reset(i*my_num);
        }
    }
    
    void reset_random(void) {
        my_rand->reset();
        my_rand->seed(my_num);
        for (int i = 0; i < 5; i++) {
            envelopes[i]->reset_random();
        }
    }
    
    inline float4x32 tick(int my_counter) {
        if (!held_seq && !is_on) {
            return zeros;
        }
        if (envelopes[ID_AMP1]->phase == 4 && envelopes[ID_AMP2]->phase == 4 && vol_mult1_filtered < 2e-8 && vol_mult2_filtered < 2e-8 && !held_seq) {
            vol_mult1_filtered = 0.0f;
            vol_mult2_filtered = 0.0f;
            if (is_on) {
                reset_envelopes();
            }
            is_on = false;
            held_seq_prev = false;
            return zeros;
        }
        if (held_seq && !held_seq_prev) {
            oscillators->new_note = true;
        }
        if (!is_on || my_counter % VOICE_UPDATE_DIVIDER == 0) {
            // slow rate
            if ((held_seq && !held_seq_prev) || midi_num_seq != midi_num_seq_prev) {
                for (int i = 0; i < NUM_MOD_MATRIX_ROWS; i++) {
                    routing->random[my_num][i] = my_rand->tick();
                }
            }
            
            // glide
            if (properties->portamento_amount_value != portamento_amount_value_prev) {
                glide_incr = VOICE_UPDATE_DIVIDER*0.05f*expf(-0.5f*0.1f*properties->portamento_amount_value);
                portamento_amount_value_prev = properties->portamento_amount_value;
            }
            if (midi_num_glide == -1 || (!held_seq_prev && properties->portamento_mode == PORTAMENTO_MODE_AUTO) || properties->portamento_amount_value == 0.0) {
                midi_num_glide = (TJBox_Float32)midi_num_seq;
            }
            if (midi_num_seq != midi_num_seq_prev) {
                glide_diff = my_fabs(midi_num_seq - midi_num_glide);
            }
            TJBox_Float32 my_glide_incr = glide_incr;
            if (properties->portamento_time_mode == PORTAMENTO_TIME_MODE_TIME) {
                my_glide_incr *= glide_diff/8;
            }
            TJBox_Float32 my_glide_diff = my_fabs(midi_num_seq - midi_num_glide);
            if (my_glide_diff < my_glide_incr) {
                my_glide_incr = my_glide_diff;
            }
            if (midi_num_glide < midi_num_seq) {
                midi_num_glide += my_glide_incr;
            }
            else {
                midi_num_glide -= my_glide_incr;
            }
            held_seq_prev = held_seq;
            midi_num_seq_prev = midi_num_seq;

            // mod envelopes tick
            TJBox_Float32 mod_env1_tick = envelopes[ID_MOD1]->tick(held_seq, VOICE_UPDATE_DIVIDER, 1, my_num);
            routing->set_mod_env1(my_num, mod_env1_tick);
            TJBox_Float32 mod_env2_tick = envelopes[ID_MOD2]->tick(held_seq, VOICE_UPDATE_DIVIDER, 1, my_num);
            routing->set_mod_env2(my_num, mod_env2_tick);
            TJBox_Float32 mod_env3_tick = envelopes[ID_MOD3]->tick(held_seq, VOICE_UPDATE_DIVIDER, 1, my_num);
            routing->set_mod_env3(my_num, mod_env3_tick);
            
            // amp envelopes tick
            routing->set_amp_env1(my_num, amp_env1_tick);
            routing->set_amp_env2(my_num, amp_env2_tick);
            
            if (cv_env) {
                outputs->cv_out_mod_env1 = mod_env1_tick;
                outputs->cv_out_mod_env2 = mod_env2_tick;
                outputs->cv_out_mod_env3 = mod_env3_tick;
                outputs->cv_out_amp_env1 = amp_env1_tick;
                outputs->cv_out_amp_env2 = amp_env2_tick;
            }
            
            // mod envelopes unipolar
            mod_env1_sample = 0.5f*(1.0f + mod_env1_tick);
            mod_env2_sample = 0.5f*(1.0f + mod_env2_tick);
            mod_env3_sample = 0.5f*(1.0f + mod_env3_tick);
            
            // mod envelopes scale
            TJBox_Float32 scale = 0.0;
            scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, routing->mod_env1_scale(my_num));
            mod_env1_sample *= scale;
            scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, routing->mod_env2_scale(my_num));
            mod_env2_sample *= scale;
            scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, routing->mod_env3_scale(my_num));
            mod_env3_sample *= scale;
            
            // amp envelopes scale
            amp_env1_scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, routing->amp_env1_scale(my_num));
            amp_env2_scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, routing->amp_env2_scale(my_num));
            
            iir_new = 0.01f/(properties->oversampling+1);
            iir_old = 1.0f - iir_new;
            float4x32 iir_new_vec_tmp = {iir_new, iir_new, iir_new, iir_new};
            iir_new_vec = iir_new_vec_tmp;
            iir_old_vec = ones - iir_new_vec;
            
            // solo
            if (!properties->osc1_solo && !properties->osc2_solo && !properties->osc3_solo && !properties->osc4_solo) {
                float4x32 osc_solo_tmp = {1.0f, 1.0f, 1.0f, 1.0f};
                osc_solo = osc_solo_tmp;
            }
            else {
                float4x32 osc_solo_tmp = {(TJBox_Float32)properties->osc1_solo, (TJBox_Float32)properties->osc2_solo, (TJBox_Float32)properties->osc3_solo, (TJBox_Float32)properties->osc4_solo};
                osc_solo = osc_solo_tmp;
            }
            if (!is_on) {
                osc_solo_filtered = osc_solo;
            }
            
            // volume modulation
            iir_new_vol = 0.01f/(properties->oversampling+1);
            iir_old_vol = 1.0f - iir_new_vol;
            vol_mod = routing->destination_volume_value(my_num);
            if (properties->cv_in_amp_connected) {
                vol_mod *= 0.5f + 0.5f*properties->cv_in_amp_value;
            }
            
            // pan modulation
            pan = 1.0f;
            pan += routing->destination_pan_value(my_num);
            if (properties->cv_in_pan_connected) {
                pan += properties->cv_in_pan_value;
            }
            if (pan < 0.0) {
                pan = 0.0;
            }
            else if (pan > 2.0f) {
                pan = 2.0f;
            }
            
            TJBox_Float32 osc1_filter12_mix_filtered = clip(properties->osc1_filter12_mix_filtered + routing->destination_osc1_filt_bal_value(my_num));
            TJBox_Float32 osc2_filter12_mix_filtered = clip(properties->osc2_filter12_mix_filtered + routing->destination_osc2_filt_bal_value(my_num));
            TJBox_Float32 osc3_filter12_mix_filtered = clip(properties->osc3_filter12_mix_filtered + routing->destination_osc3_filt_bal_value(my_num));
            TJBox_Float32 osc4_filter12_mix_filtered = clip(properties->osc4_filter12_mix_filtered + routing->destination_osc4_filt_bal_value(my_num));
            float4x32 filter12_mix_vec_tmp = {osc1_filter12_mix_filtered, osc2_filter12_mix_filtered, osc3_filter12_mix_filtered, osc4_filter12_mix_filtered};
            filter12_mix_vec = filter12_mix_vec_tmp;
            
            // cutoff modulation
            TJBox_Float32 cutoff_modulation = 0.75f*127*routing->destination_cutoff_value(my_num);
            
            // filter 1 frequency
            if (properties->filter1_frequency_with_cv_value != filter1_frequency_value_prev) {
                cutoff_note_1 = 69.0f + 12.0f*log10f(properties->filter1_frequency_with_cv_value/properties->master_tune_value)/0.30102999566398119521373889472449f;
                filter1_frequency_value_prev = properties->filter1_frequency_with_cv_value;
            }
            TJBox_Float32 filter1_envelope_amount_value = properties->filter1_env_amount_value + 100*routing->destination_filt_1_env_amt_value(my_num);
            TJBox_Float32 cutoff_note_1_total = cutoff_note_1;
            if (properties->filter1_env_select == FILTER1_ENV_SELECT_M1) {
                cutoff_note_1_total += mod_env1_sample*0.75f*127*0.01f*filter1_envelope_amount_value;
            }
            else if (properties->filter1_env_select == FILTER1_ENV_SELECT_M2) {
                cutoff_note_1_total += mod_env2_sample*0.75f*127*0.01f*filter1_envelope_amount_value;
            }
            else if (properties->filter1_env_select == FILTER1_ENV_SELECT_M3) {
                cutoff_note_1_total += mod_env3_sample*0.75f*127*0.01f*filter1_envelope_amount_value;
            }
            else if (properties->filter1_env_select == FILTER1_ENV_SELECT_A1) {
                cutoff_note_1_total += amp_env1_sample*0.75f*127*0.01f*filter1_envelope_amount_value;
            }
            else if (properties->filter1_env_select == FILTER1_ENV_SELECT_A2) {
                cutoff_note_1_total += amp_env2_sample*0.75f*127*0.01f*filter1_envelope_amount_value;
            }
            cutoff_note_1_total += properties->filter1_kbd_amount_filtered*(midi_num_glide - 64);
            cutoff_note_1_total += cutoff_modulation + 0.75f*127*routing->destination_filter1_freq_value(my_num);
            if (cutoff_note_1_total != cutoff_note_1_total_prev) {
                filter1_frequency_value_total = midi_to_freq(cutoff_note_1_total);
                cutoff_note_1_total_prev = cutoff_note_1_total;
                if (filter1_frequency_value_total > 20e3) {
                    filter1_frequency_value_total = 20e3;
                }
                else if (filter1_frequency_value_total < 20) {
                    filter1_frequency_value_total = 20;
                }
            }
            
            // filter 2 frequency
            if (properties->filter2_frequency_with_cv_value != filter2_frequency_value_prev) {
                cutoff_note_2 = 69.0f + 12.0f*log10f(properties->filter2_frequency_with_cv_value/properties->master_tune_value)/0.30102999566398119521373889472449f;
                filter2_frequency_value_prev = properties->filter2_frequency_with_cv_value;
            }
            TJBox_Float32 filter2_envelope_amount_value = properties->filter2_env_amount_value + 100*routing->destination_filt_2_env_amt_value(my_num);
            TJBox_Float32 cutoff_note_2_total = cutoff_note_2;
            if (properties->filter2_env_select == FILTER2_ENV_SELECT_M1) {
                cutoff_note_2_total += mod_env1_sample*0.75f*127*0.01f*filter2_envelope_amount_value;
            }
            else if (properties->filter2_env_select == FILTER2_ENV_SELECT_M2) {
                cutoff_note_2_total += mod_env2_sample*0.75f*127*0.01f*filter2_envelope_amount_value;
            }
            else if (properties->filter2_env_select == FILTER2_ENV_SELECT_M3) {
                cutoff_note_2_total += mod_env3_sample*0.75f*127*0.01f*filter2_envelope_amount_value;
            }
            else if (properties->filter2_env_select == FILTER2_ENV_SELECT_A1) {
                cutoff_note_2_total += amp_env1_sample*0.75f*127*0.01f*filter2_envelope_amount_value;
            }
            else if (properties->filter2_env_select == FILTER2_ENV_SELECT_A2) {
                cutoff_note_2_total += amp_env2_sample*0.75f*127*0.01f*filter2_envelope_amount_value;
            }
            cutoff_note_2_total += properties->filter2_kbd_amount_filtered*(midi_num_glide - 64);
            cutoff_note_2_total += cutoff_modulation + 0.75f*127*routing->destination_filter2_freq_value(my_num);;
            if (cutoff_note_2_total != cutoff_note_2_total_prev) {
                filter2_frequency_value_total = midi_to_freq(cutoff_note_2_total);
                cutoff_note_2_total_prev = cutoff_note_2_total;
                if (filter2_frequency_value_total > 20e3) {
                    filter2_frequency_value_total = 20e3;
                }
                else if (filter2_frequency_value_total < 20) {
                    filter2_frequency_value_total = 20;
                }
            }
            
            TJBox_Float32 resonance_modulation = routing->destination_res_value(my_num);
            // filter 1 resonance
            filter1_resonance_with_mod = properties->filter1_resonance_with_cv_filtered + routing->destination_filt_1_res_value(my_num) + resonance_modulation;
            if (filter1_resonance_with_mod < 0.0f) {
                filter1_resonance_with_mod = 0.0f;
            }
            else if (filter1_resonance_with_mod > 1.0f) {
                filter1_resonance_with_mod = 1.0f;
            }
            
            // filter 2 resonance
            filter2_resonance_with_mod = properties->filter2_resonance_with_cv_filtered + routing->destination_filt_2_res_value(my_num) + resonance_modulation;
            if (filter2_resonance_with_mod < 0.0f) {
                filter2_resonance_with_mod = 0.0f;
            }
            else if (filter2_resonance_with_mod > 1.0f) {
                filter2_resonance_with_mod = 1.0f;
            }
            
            if (properties->portamento_glide_mode == PORTAMENTO_GLIDE_MODE_GLISS) {
                int midi_num_rounded = (int)(midi_num_glide+0.5);
                osc_midi_nums[0] = midi_num_rounded + 0.02f*properties->osc1_drift*drift_walk[0]->tick(INTERNAL_SAMPLE_RATE, 333);
                osc_midi_nums[1] = midi_num_rounded + 0.02f*properties->osc2_drift*drift_walk[1]->tick(INTERNAL_SAMPLE_RATE, 350);
                osc_midi_nums[2] = midi_num_rounded + 0.02f*properties->osc3_drift*drift_walk[2]->tick(INTERNAL_SAMPLE_RATE, 377);
                osc_midi_nums[3] = midi_num_rounded + 0.02f*properties->osc4_drift*drift_walk[3]->tick(INTERNAL_SAMPLE_RATE, 366);
            }
            else {
                osc_midi_nums[0] = midi_num_glide + 0.02f*properties->osc1_drift*drift_walk[0]->tick(INTERNAL_SAMPLE_RATE, 333);
                osc_midi_nums[1] = midi_num_glide + 0.02f*properties->osc2_drift*drift_walk[1]->tick(INTERNAL_SAMPLE_RATE, 350);
                osc_midi_nums[2] = midi_num_glide + 0.02f*properties->osc3_drift*drift_walk[2]->tick(INTERNAL_SAMPLE_RATE, 377);
                osc_midi_nums[3] = midi_num_glide + 0.02f*properties->osc4_drift*drift_walk[3]->tick(INTERNAL_SAMPLE_RATE, 366);
            }
        }
        if (!is_on || my_counter % AMP_ENVELOPE_DIVIDER == 0) {
            // amp envelope slow rate
            amp_env1_tick = envelopes[ID_AMP1]->tick(held_seq, AMP_ENVELOPE_DIVIDER, 1, my_num);
            amp_env2_tick = envelopes[ID_AMP2]->tick(held_seq, AMP_ENVELOPE_DIVIDER, 1, my_num);
            
            // amp envelopes unipolar
            amp_env1_sample = 0.5f*(1.0f + amp_env1_tick);
            amp_env2_sample = 0.5f*(1.0f + amp_env2_tick);
            
            amp_env1_sample *= amp_env1_scale;
            amp_env2_sample *= amp_env2_scale;
            
            vol_mult1 = amp_env1_sample*vol_mod;
            if (properties->amp_env_1_2_connect) {
                vol_mult2 = amp_env1_sample*vol_mod;
            }
            else {
                vol_mult2 = amp_env2_sample*vol_mod;
            }
            
            vol_mult1 = vol_mult1*vol_mult1*vol_mult1;
            vol_mult2 = vol_mult2*vol_mult2*vol_mult2;
        }
        if (!is_on) {
            // turning on
            oscillators->force_update = true;
            filter1_frequency_value_total_filtered = filter1_frequency_value_total;
            filter2_frequency_value_total_filtered = filter2_frequency_value_total;
            filter1_resonance_with_mod_filtered = filter1_resonance_with_mod;
            filter2_resonance_with_mod_filtered = filter2_resonance_with_mod;
            vcf1->reset();
            vcf2->reset();
            pan_filtered = pan;
            filter12_mix_vec_filtered = filter12_mix_vec;
            filter_1_to_2_filtered = (TJBox_Float32)properties->filter_1_to_2;
        }
        // fast rate
        vol_mult1_filtered = iir_old_vol*vol_mult1_filtered + iir_new_vol*vol_mult1;
        vol_mult2_filtered = iir_old_vol*vol_mult2_filtered + iir_new_vol*vol_mult2;
        
        float4x32 osc_output[2];
        osc_output[0] = zeros;
        osc_output[1] = zeros;
        oscillators->tick(osc_output, osc_midi_nums, my_counter);

        osc_solo_filtered = iir_old_vec*osc_solo_filtered + iir_new_vec*osc_solo;
        osc_output[0] *= osc_solo_filtered;
        osc_output[1] *= osc_solo_filtered;
        
        filter12_mix_vec_filtered = iir_old_vec*filter12_mix_vec_filtered + iir_new_vec*filter12_mix_vec;
        
        float4x32 output = zeros;
        
        float4x32 f1_in = {0.0, 0.0, 0.0, 0.0};
        f1_in[0] += (1.0f - filter12_mix_vec_filtered[0])*osc_output[0][OSC1];
        f1_in[0] += (1.0f - filter12_mix_vec_filtered[1])*osc_output[0][OSC2];
        f1_in[0] += (1.0f - filter12_mix_vec_filtered[2])*osc_output[0][OSC3];
        f1_in[0] += (1.0f - filter12_mix_vec_filtered[3])*osc_output[0][OSC4];
        f1_in[1] += (1.0f - filter12_mix_vec_filtered[0])*osc_output[1][OSC1];
        f1_in[1] += (1.0f - filter12_mix_vec_filtered[1])*osc_output[1][OSC2];
        f1_in[1] += (1.0f - filter12_mix_vec_filtered[2])*osc_output[1][OSC3];
        f1_in[1] += (1.0f - filter12_mix_vec_filtered[3])*osc_output[1][OSC4];
        
        filter1_frequency_value_total_filtered = iir_old*filter1_frequency_value_total_filtered + iir_new*filter1_frequency_value_total;
        filter1_resonance_with_mod_filtered = iir_old*filter1_resonance_with_mod_filtered + iir_new*filter1_resonance_with_mod;
        
        float4x32 f1_out = {0.0, 0.0, 0.0, 0.0};
        if (properties->filter1_type == FILTER1_TYPE_BYPASS) {
            f1_out = f1_in;
        }
        else {
            f1_out = vcf1->tick_simd(INTERNAL_SAMPLE_RATE, filter1_frequency_value_total_filtered, filter1_resonance_with_mod_filtered, properties->filter1_type, 1<<properties->filter_oversampling, f1_in);
        }
        
        filter_1_to_2_filtered = iir_old*filter_1_to_2_filtered + iir_new*properties->filter_1_to_2;
        output[0] += (1.0f - filter_1_to_2_filtered)*vol_mult1_filtered*f1_out[0];
        output[1] += (1.0f - filter_1_to_2_filtered)*vol_mult1_filtered*f1_out[1];
        
        float4x32 f2_in = {0.0, 0.0, 0.0, 0.0};
        f2_in[0] += filter12_mix_vec_filtered[0]*osc_output[0][OSC1];
        f2_in[0] += filter12_mix_vec_filtered[1]*osc_output[0][OSC2];
        f2_in[0] += filter12_mix_vec_filtered[2]*osc_output[0][OSC3];
        f2_in[0] += filter12_mix_vec_filtered[3]*osc_output[0][OSC4];
        f2_in[1] += filter12_mix_vec_filtered[0]*osc_output[1][OSC1];
        f2_in[1] += filter12_mix_vec_filtered[1]*osc_output[1][OSC2];
        f2_in[1] += filter12_mix_vec_filtered[2]*osc_output[1][OSC3];
        f2_in[1] += filter12_mix_vec_filtered[3]*osc_output[1][OSC4];
        
        if (filter_1_to_2_filtered > 0.1f) {
            if (properties->filter_oversampling > 0) {
                f2_in_delay->pushSample(f2_in);
                f2_in = f2_in_delay->readSample(-NUM_SYNC_POINTS);
                f2_in_delay->popSample();
            }
            f2_in[0] += filter_1_to_2_filtered*f1_out[0];
            f2_in[1] += filter_1_to_2_filtered*f1_out[1];
        }
        
        filter2_frequency_value_total_filtered = iir_old*filter2_frequency_value_total_filtered + iir_new*filter2_frequency_value_total;
        filter2_resonance_with_mod_filtered = iir_old*filter2_resonance_with_mod_filtered + iir_new*filter2_resonance_with_mod;
        
        float4x32 f2_out = {0.0, 0.0, 0.0, 0.0};
        if (properties->filter2_type == FILTER2_TYPE_BYPASS) {
            f2_out = f2_in;
        }
        else {
            f2_out = vcf2->tick_simd(INTERNAL_SAMPLE_RATE, filter2_frequency_value_total_filtered, filter2_resonance_with_mod_filtered, properties->filter2_type, 1<<properties->filter_oversampling, f2_in);
        }
        output[0] += vol_mult2_filtered*f2_out[0];
        output[1] += vol_mult2_filtered*f2_out[1];
        
        pan_filtered = iir_old*pan_filtered + iir_new*pan;
        output[0] *= (2.0f - pan_filtered);
        output[1] *= pan_filtered;
        
        is_fresh = false;
        is_on = true;
        
        return output;
    }
};

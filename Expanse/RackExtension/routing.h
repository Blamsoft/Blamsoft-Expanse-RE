#define my_fabs(a) (((a) < 0) ? -(a) : (a))
#define sign(a) (((a) < 0) ? -1 : 1)
#define scale_help(a, b) (((a) < 0) ? (1.0f - (b)) : (b))

class routing_t {
private:
	// data
	TJBox_Float32 mod_env_storage[NUM_VOICES][4];
	TJBox_Float32 amp_env_storage[NUM_VOICES][2];
	class noise_t *noise;
	class lfos_t *lfos;
	// counters
    int counters[ROW1_DESTINATION1_SELECT_MAX+1];
    // destination prev
    int row1_destination1_select_prev;
    int row1_destination2_select_prev;
    int row1_destination3_select_prev;
    int row2_destination1_select_prev;
    int row2_destination2_select_prev;
    int row2_destination3_select_prev;
    int row3_destination1_select_prev;
    int row3_destination2_select_prev;
    int row3_destination3_select_prev;
    int row4_destination1_select_prev;
    int row4_destination2_select_prev;
    int row4_destination3_select_prev;
    int row5_destination1_select_prev;
    int row5_destination2_select_prev;
    int row5_destination3_select_prev;
    int row6_destination1_select_prev;
    int row6_destination2_select_prev;
    int row6_destination3_select_prev;
	// functions
	TJBox_Float32 row1_source(int voice);
	TJBox_Float32 row2_source(int voice);
	TJBox_Float32 row3_source(int voice);
	TJBox_Float32 row4_source(int voice);
	TJBox_Float32 row5_source(int voice);
	TJBox_Float32 row6_source(int voice);
    TJBox_Float32 lfo_1_scale(int voice);
    TJBox_Float32 lfo_2_scale(int voice);
    TJBox_Float32 lfo_3_scale(int voice);

    inline void reset_counters(void) {
        for (int i = 0; i <= ROW1_DESTINATION1_SELECT_MAX; i++) {
            counters[i] = 0;
        }
    }
    
    inline void reset_lfo_counters(void) {
        if (my_fabs(properties->lfo1_target_1_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_PITCH] = 0;
        }
        if (my_fabs(properties->lfo1_target_2_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_CUTOFF] = 0;
        }
        if (my_fabs(properties->lfo1_target_3_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_AMP] = 0;
        }
        if (my_fabs(properties->lfo1_target_4_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_PAN] = 0;
        }
        if (my_fabs(properties->lfo2_target_1_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_OSC1_PITCH] = 0;
        }
        if (my_fabs(properties->lfo2_target_2_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_OSC1_POS] = 0;
        }
        if (my_fabs(properties->lfo2_target_3_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_OSC2_PITCH] = 0;
        }
        if (my_fabs(properties->lfo2_target_4_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_OSC2_POS] = 0;
        }
        if (my_fabs(properties->lfo3_target_1_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_FILT_1_CUTOFF] = 0;
        }
        if (my_fabs(properties->lfo3_target_2_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_FILT_2_CUTOFF] = 0;
        }
        if (my_fabs(properties->lfo3_target_3_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_1_AMT] = 0;
        }
        if (my_fabs(properties->lfo3_target_4_value) > KNOB_AT_ZERO) {
            counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_1_AMT] = 0;
        }
    }

    // GUI Interface
    class data_t const *const properties;
public:
	// data
    int *velocity;
    TJBox_Float32 (*random)[NUM_MOD_MATRIX_ROWS];
    TJBox_Float32 *note_number;
    TJBox_Float32 seq_gate;
    TJBox_Float32 seq_note;
    TJBox_Float32 seq_cc1[NUM_VOICES];
    TJBox_Float32 seq_cc2[NUM_VOICES];
    int cur_voice;
	// Public Interface
	routing_t(data_t const *const properties_init, lfos_t *lfos_init);
    TJBox_Float32 mod_env1_scale(int voice);
    TJBox_Float32 mod_env2_scale(int voice);
    TJBox_Float32 mod_env3_scale(int voice);
    TJBox_Float32 amp_env1_scale(int voice);
    TJBox_Float32 amp_env2_scale(int voice);
    
	inline void set_mod_env1(int voice, TJBox_Float32 mod_env1_value) {
		mod_env_storage[voice][0] = mod_env1_value;
	}

    inline void set_mod_env2(int voice, TJBox_Float32 mod_env2_value) {
        mod_env_storage[voice][1] = mod_env2_value;
    }
    
    inline void set_mod_env3(int voice, TJBox_Float32 mod_env3_value) {
        mod_env_storage[voice][2] = mod_env3_value;
    }
    
    inline void set_amp_env1(int voice, TJBox_Float32 amp_env1_value) {
        amp_env_storage[voice][0] = amp_env1_value;
    }
    
    inline void set_amp_env2(int voice, TJBox_Float32 amp_env2_value) {
        amp_env_storage[voice][1] = amp_env2_value;
    }
    
    inline TJBox_Float32 destination_filter1_res_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FILT_1_RES] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FILT_1_RES]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FILT_1_RES], ROW1_DESTINATION1_SELECT_FILT_1_RES, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_pitch_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PITCH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PITCH]++;
        if (my_fabs(properties->lfo1_target_1_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo1_scale_amt_value;
            TJBox_Float32 mod_amt_value = 0.01f*my_fabs(properties->lfo1_target_1_value);
            mod_amt_value *= mod_amt_value;
            value += mod_amt_value*sign(properties->lfo1_target_1_value)*lfos->waveform_sample(voice, 1)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_1_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_PITCH] = 0;
        }
        value += destination_pitch_help(&counters[ROW1_DESTINATION1_SELECT_PITCH], ROW1_DESTINATION1_SELECT_PITCH, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_cutoff_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_CUTOFF] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_CUTOFF]++;
        if (my_fabs(properties->lfo1_target_2_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo1_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo1_target_2_value)*sign(properties->lfo1_target_2_value)*lfos->waveform_sample(voice, 1)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_1_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_CUTOFF] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_CUTOFF], ROW1_DESTINATION1_SELECT_CUTOFF, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_volume_value(int voice) {
        TJBox_Float32 value = 1.0f;
        if (counters[ROW1_DESTINATION1_SELECT_AMP] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_AMP]++;
        if (my_fabs(properties->lfo1_target_3_value) > KNOB_AT_ZERO) {
            TJBox_Float32 fade = 0.01f*my_fabs(properties->lfo1_target_3_value);
            TJBox_Float32 scale_amt_value = properties->lfo1_scale_amt_value;
            fade *= (1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_1_scale(voice)));
            TJBox_Float32 routing_sample = 0.6075f + 0.6075f*0.01f*my_fabs(properties->lfo1_target_3_value)*sign(properties->lfo1_target_3_value)*lfos->waveform_sample(voice, 1);
            TJBox_Float32 vol_mult = (1.0f - fade) + fade*routing_sample;
            value *= vol_mult;
            counters[ROW1_DESTINATION1_SELECT_AMP] = 0;
        }
        value *= destination_volume_help(&counters[ROW1_DESTINATION1_SELECT_AMP], ROW1_DESTINATION1_SELECT_AMP, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_pan_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PAN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PAN]++;
        if (my_fabs(properties->lfo1_target_4_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo1_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo1_target_4_value)*sign(properties->lfo1_target_4_value)*lfos->waveform_sample(voice, 1)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_1_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_PAN] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_PAN], ROW1_DESTINATION1_SELECT_PAN, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_osc1_pitch_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_PITCH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_PITCH]++;
        if (my_fabs(properties->lfo2_target_1_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo2_scale_amt_value;
            TJBox_Float32 mod_amt_value = 0.01f*my_fabs(properties->lfo2_target_1_value);
            mod_amt_value *= mod_amt_value;
            value += mod_amt_value*sign(properties->lfo2_target_1_value)*lfos->waveform_sample(voice, 2)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_2_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_OSC1_PITCH] = 0;
        }
        value += destination_pitch_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_PITCH], ROW1_DESTINATION1_SELECT_OSC1_PITCH, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_osc2_pitch_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_PITCH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_PITCH]++;
        if (my_fabs(properties->lfo2_target_3_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo2_scale_amt_value;
            TJBox_Float32 mod_amt_value = 0.01f*my_fabs(properties->lfo2_target_3_value);
            mod_amt_value *= mod_amt_value;
            value += mod_amt_value*sign(properties->lfo2_target_3_value)*lfos->waveform_sample(voice, 2)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_2_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_OSC2_PITCH] = 0;
        }
        value += destination_pitch_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_PITCH], ROW1_DESTINATION1_SELECT_OSC2_PITCH, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_osc1_pos_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_POS] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_POS]++;
        if (my_fabs(properties->lfo2_target_2_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo2_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo2_target_2_value)*sign(properties->lfo2_target_2_value)*lfos->waveform_sample(voice, 2)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_2_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_OSC1_POS] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_POS], ROW1_DESTINATION1_SELECT_OSC1_POS, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_osc2_pos_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_POS] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_POS]++;
        if (my_fabs(properties->lfo2_target_4_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo2_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo2_target_4_value)*sign(properties->lfo2_target_4_value)*lfos->waveform_sample(voice, 2)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_2_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_OSC2_POS] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_POS], ROW1_DESTINATION1_SELECT_OSC2_POS, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_filter1_freq_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FILT_1_CUTOFF] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FILT_1_CUTOFF]++;
        if (my_fabs(properties->lfo3_target_1_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo3_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo3_target_1_value)*sign(properties->lfo3_target_1_value)*lfos->waveform_sample(voice, 3)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_3_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_FILT_1_CUTOFF] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FILT_1_CUTOFF], ROW1_DESTINATION1_SELECT_FILT_1_CUTOFF, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_filter2_freq_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FILT_2_CUTOFF] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FILT_2_CUTOFF]++;
        if (my_fabs(properties->lfo3_target_2_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo3_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo3_target_2_value)*sign(properties->lfo3_target_2_value)*lfos->waveform_sample(voice, 3)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_3_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_FILT_2_CUTOFF] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FILT_2_CUTOFF], ROW1_DESTINATION1_SELECT_FILT_2_CUTOFF, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_osc1_mod_1_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_1_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_1_AMT]++;
        if (my_fabs(properties->lfo3_target_3_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo3_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo3_target_3_value)*sign(properties->lfo3_target_3_value)*lfos->waveform_sample(voice, 3)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_3_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_1_AMT] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_1_AMT], ROW1_DESTINATION1_SELECT_OSC1_MOD_1_AMT, voice);
        return value;
    }
    
    inline TJBox_Float32 destination_osc2_mod_1_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_1_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_1_AMT]++;
        if (my_fabs(properties->lfo3_target_4_value) > KNOB_AT_ZERO) {
            TJBox_Float32 scale_amt_value = properties->lfo3_scale_amt_value;
            value += 0.01f*my_fabs(properties->lfo3_target_4_value)*sign(properties->lfo3_target_4_value)*lfos->waveform_sample(voice, 3)*(1.0f - 0.01f*my_fabs(scale_amt_value) + 0.01f*my_fabs(scale_amt_value)*scale_help(scale_amt_value, lfo_3_scale(voice)));
            counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_1_AMT] = 0;
        }
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_1_AMT], ROW1_DESTINATION1_SELECT_OSC2_MOD_1_AMT, voice);
        return value;
    }
    
    // %GENERATE%
    // Destinations
    // Fine
    inline TJBox_Float32 destination_fine_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FINE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FINE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FINE], ROW1_DESTINATION1_SELECT_FINE, voice);
        return value;
    }

    // Res
    inline TJBox_Float32 destination_res_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_RES] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_RES]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_RES], ROW1_DESTINATION1_SELECT_RES, voice);
        return value;
    }

    // Filt 1 Res
    inline TJBox_Float32 destination_filt_1_res_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FILT_1_RES] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FILT_1_RES]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FILT_1_RES], ROW1_DESTINATION1_SELECT_FILT_1_RES, voice);
        return value;
    }

    // Filt 1 Env Amt
    inline TJBox_Float32 destination_filt_1_env_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FILT_1_ENV_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FILT_1_ENV_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FILT_1_ENV_AMT], ROW1_DESTINATION1_SELECT_FILT_1_ENV_AMT, voice);
        return value;
    }

    // Filt 2 Res
    inline TJBox_Float32 destination_filt_2_res_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FILT_2_RES] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FILT_2_RES]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FILT_2_RES], ROW1_DESTINATION1_SELECT_FILT_2_RES, voice);
        return value;
    }

    // Filt 2 Env Amt
    inline TJBox_Float32 destination_filt_2_env_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_FILT_2_ENV_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_FILT_2_ENV_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_FILT_2_ENV_AMT], ROW1_DESTINATION1_SELECT_FILT_2_ENV_AMT, voice);
        return value;
    }

    // OSC1 Fine
    inline TJBox_Float32 destination_osc1_fine_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_FINE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_FINE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_FINE], ROW1_DESTINATION1_SELECT_OSC1_FINE, voice);
        return value;
    }

    // OSC1 Noise Amt
    inline TJBox_Float32 destination_osc1_noise_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_NOISE_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_NOISE_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_NOISE_AMT], ROW1_DESTINATION1_SELECT_OSC1_NOISE_AMT, voice);
        return value;
    }

    // OSC1 Mod 2 Amt
    inline TJBox_Float32 destination_osc1_mod_2_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_2_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_2_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_2_AMT], ROW1_DESTINATION1_SELECT_OSC1_MOD_2_AMT, voice);
        return value;
    }

    // OSC1 Mod 3 Amt
    inline TJBox_Float32 destination_osc1_mod_3_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_3_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_3_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_MOD_3_AMT], ROW1_DESTINATION1_SELECT_OSC1_MOD_3_AMT, voice);
        return value;
    }

    // OSC1 Detune
    inline TJBox_Float32 destination_osc1_detune_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_DETUNE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_DETUNE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_DETUNE], ROW1_DESTINATION1_SELECT_OSC1_DETUNE, voice);
        return value;
    }

    // OSC1 Spread
    inline TJBox_Float32 destination_osc1_spread_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_SPREAD] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_SPREAD]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_SPREAD], ROW1_DESTINATION1_SELECT_OSC1_SPREAD, voice);
        return value;
    }

    // OSC1 Blend
    inline TJBox_Float32 destination_osc1_blend_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_BLEND] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_BLEND]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_BLEND], ROW1_DESTINATION1_SELECT_OSC1_BLEND, voice);
        return value;
    }

    // OSC1 Pan
    inline TJBox_Float32 destination_osc1_pan_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_PAN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_PAN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_PAN], ROW1_DESTINATION1_SELECT_OSC1_PAN, voice);
        return value;
    }

    // OSC1 Level
    inline TJBox_Float32 destination_osc1_level_value(int voice) {
        TJBox_Float32 value = 1.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_LEVEL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_LEVEL]++;
        value *= destination_volume_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_LEVEL], ROW1_DESTINATION1_SELECT_OSC1_LEVEL, voice);
        return value;
    }

    // OSC1 Filt Bal
    inline TJBox_Float32 destination_osc1_filt_bal_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_FILT_BAL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_FILT_BAL]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_FILT_BAL], ROW1_DESTINATION1_SELECT_OSC1_FILT_BAL, voice);
        return value;
    }

    // OSC2 Fine
    inline TJBox_Float32 destination_osc2_fine_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_FINE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_FINE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_FINE], ROW1_DESTINATION1_SELECT_OSC2_FINE, voice);
        return value;
    }

    // OSC2 Noise Amt
    inline TJBox_Float32 destination_osc2_noise_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_NOISE_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_NOISE_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_NOISE_AMT], ROW1_DESTINATION1_SELECT_OSC2_NOISE_AMT, voice);
        return value;
    }

    // OSC2 Mod 2 Amt
    inline TJBox_Float32 destination_osc2_mod_2_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_2_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_2_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_2_AMT], ROW1_DESTINATION1_SELECT_OSC2_MOD_2_AMT, voice);
        return value;
    }

    // OSC2 Mod 3 Amt
    inline TJBox_Float32 destination_osc2_mod_3_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_3_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_3_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_MOD_3_AMT], ROW1_DESTINATION1_SELECT_OSC2_MOD_3_AMT, voice);
        return value;
    }

    // OSC2 Detune
    inline TJBox_Float32 destination_osc2_detune_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_DETUNE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_DETUNE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_DETUNE], ROW1_DESTINATION1_SELECT_OSC2_DETUNE, voice);
        return value;
    }

    // OSC2 Spread
    inline TJBox_Float32 destination_osc2_spread_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_SPREAD] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_SPREAD]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_SPREAD], ROW1_DESTINATION1_SELECT_OSC2_SPREAD, voice);
        return value;
    }

    // OSC2 Blend
    inline TJBox_Float32 destination_osc2_blend_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_BLEND] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_BLEND]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_BLEND], ROW1_DESTINATION1_SELECT_OSC2_BLEND, voice);
        return value;
    }

    // OSC2 Pan
    inline TJBox_Float32 destination_osc2_pan_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_PAN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_PAN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_PAN], ROW1_DESTINATION1_SELECT_OSC2_PAN, voice);
        return value;
    }

    // OSC2 Level
    inline TJBox_Float32 destination_osc2_level_value(int voice) {
        TJBox_Float32 value = 1.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_LEVEL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_LEVEL]++;
        value *= destination_volume_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_LEVEL], ROW1_DESTINATION1_SELECT_OSC2_LEVEL, voice);
        return value;
    }

    // OSC2 Filt Bal
    inline TJBox_Float32 destination_osc2_filt_bal_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_FILT_BAL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_FILT_BAL]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_FILT_BAL], ROW1_DESTINATION1_SELECT_OSC2_FILT_BAL, voice);
        return value;
    }

    // OSC3 Pitch
    inline TJBox_Float32 destination_osc3_pitch_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_PITCH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_PITCH]++;
        value += destination_pitch_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_PITCH], ROW1_DESTINATION1_SELECT_OSC3_PITCH, voice);
        return value;
    }

    // OSC3 Fine
    inline TJBox_Float32 destination_osc3_fine_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_FINE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_FINE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_FINE], ROW1_DESTINATION1_SELECT_OSC3_FINE, voice);
        return value;
    }

    // OSC3 Pos
    inline TJBox_Float32 destination_osc3_pos_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_POS] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_POS]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_POS], ROW1_DESTINATION1_SELECT_OSC3_POS, voice);
        return value;
    }

    // OSC3 Noise Amt
    inline TJBox_Float32 destination_osc3_noise_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_NOISE_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_NOISE_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_NOISE_AMT], ROW1_DESTINATION1_SELECT_OSC3_NOISE_AMT, voice);
        return value;
    }

    // OSC3 Mod 1 Amt
    inline TJBox_Float32 destination_osc3_mod_1_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_1_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_1_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_1_AMT], ROW1_DESTINATION1_SELECT_OSC3_MOD_1_AMT, voice);
        return value;
    }

    // OSC3 Mod 2 Amt
    inline TJBox_Float32 destination_osc3_mod_2_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_2_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_2_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_2_AMT], ROW1_DESTINATION1_SELECT_OSC3_MOD_2_AMT, voice);
        return value;
    }

    // OSC3 Mod 3 Amt
    inline TJBox_Float32 destination_osc3_mod_3_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_3_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_3_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_MOD_3_AMT], ROW1_DESTINATION1_SELECT_OSC3_MOD_3_AMT, voice);
        return value;
    }

    // OSC3 Detune
    inline TJBox_Float32 destination_osc3_detune_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_DETUNE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_DETUNE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_DETUNE], ROW1_DESTINATION1_SELECT_OSC3_DETUNE, voice);
        return value;
    }

    // OSC3 Spread
    inline TJBox_Float32 destination_osc3_spread_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_SPREAD] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_SPREAD]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_SPREAD], ROW1_DESTINATION1_SELECT_OSC3_SPREAD, voice);
        return value;
    }

    // OSC3 Blend
    inline TJBox_Float32 destination_osc3_blend_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_BLEND] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_BLEND]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_BLEND], ROW1_DESTINATION1_SELECT_OSC3_BLEND, voice);
        return value;
    }

    // OSC3 Pan
    inline TJBox_Float32 destination_osc3_pan_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_PAN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_PAN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_PAN], ROW1_DESTINATION1_SELECT_OSC3_PAN, voice);
        return value;
    }

    // OSC3 Level
    inline TJBox_Float32 destination_osc3_level_value(int voice) {
        TJBox_Float32 value = 1.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_LEVEL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_LEVEL]++;
        value *= destination_volume_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_LEVEL], ROW1_DESTINATION1_SELECT_OSC3_LEVEL, voice);
        return value;
    }

    // OSC3 Filt Bal
    inline TJBox_Float32 destination_osc3_filt_bal_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_FILT_BAL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_FILT_BAL]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_FILT_BAL], ROW1_DESTINATION1_SELECT_OSC3_FILT_BAL, voice);
        return value;
    }

    // OSC4 Pitch
    inline TJBox_Float32 destination_osc4_pitch_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_PITCH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_PITCH]++;
        value += destination_pitch_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_PITCH], ROW1_DESTINATION1_SELECT_OSC4_PITCH, voice);
        return value;
    }

    // OSC4 Fine
    inline TJBox_Float32 destination_osc4_fine_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_FINE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_FINE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_FINE], ROW1_DESTINATION1_SELECT_OSC4_FINE, voice);
        return value;
    }

    // OSC4 Pos
    inline TJBox_Float32 destination_osc4_pos_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_POS] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_POS]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_POS], ROW1_DESTINATION1_SELECT_OSC4_POS, voice);
        return value;
    }

    // OSC4 Noise Amt
    inline TJBox_Float32 destination_osc4_noise_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_NOISE_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_NOISE_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_NOISE_AMT], ROW1_DESTINATION1_SELECT_OSC4_NOISE_AMT, voice);
        return value;
    }

    // OSC4 Mod 1 Amt
    inline TJBox_Float32 destination_osc4_mod_1_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_1_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_1_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_1_AMT], ROW1_DESTINATION1_SELECT_OSC4_MOD_1_AMT, voice);
        return value;
    }

    // OSC4 Mod 2 Amt
    inline TJBox_Float32 destination_osc4_mod_2_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_2_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_2_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_2_AMT], ROW1_DESTINATION1_SELECT_OSC4_MOD_2_AMT, voice);
        return value;
    }

    // OSC4 Mod 3 Amt
    inline TJBox_Float32 destination_osc4_mod_3_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_3_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_3_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_MOD_3_AMT], ROW1_DESTINATION1_SELECT_OSC4_MOD_3_AMT, voice);
        return value;
    }

    // OSC4 Detune
    inline TJBox_Float32 destination_osc4_detune_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_DETUNE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_DETUNE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_DETUNE], ROW1_DESTINATION1_SELECT_OSC4_DETUNE, voice);
        return value;
    }

    // OSC4 Spread
    inline TJBox_Float32 destination_osc4_spread_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_SPREAD] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_SPREAD]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_SPREAD], ROW1_DESTINATION1_SELECT_OSC4_SPREAD, voice);
        return value;
    }

    // OSC4 Blend
    inline TJBox_Float32 destination_osc4_blend_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_BLEND] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_BLEND]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_BLEND], ROW1_DESTINATION1_SELECT_OSC4_BLEND, voice);
        return value;
    }

    // OSC4 Pan
    inline TJBox_Float32 destination_osc4_pan_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_PAN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_PAN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_PAN], ROW1_DESTINATION1_SELECT_OSC4_PAN, voice);
        return value;
    }

    // OSC4 Level
    inline TJBox_Float32 destination_osc4_level_value(int voice) {
        TJBox_Float32 value = 1.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_LEVEL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_LEVEL]++;
        value *= destination_volume_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_LEVEL], ROW1_DESTINATION1_SELECT_OSC4_LEVEL, voice);
        return value;
    }

    // OSC4 Filt Bal
    inline TJBox_Float32 destination_osc4_filt_bal_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_FILT_BAL] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_FILT_BAL]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_FILT_BAL], ROW1_DESTINATION1_SELECT_OSC4_FILT_BAL, voice);
        return value;
    }

    // LFO1 Rate
    inline TJBox_Float32 destination_lfo1_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_LFO1_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_LFO1_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_LFO1_RATE], ROW1_DESTINATION1_SELECT_LFO1_RATE, voice);
        return value;
    }

    inline bool destination_lfo1_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_LFO1_RATE);
        return connected;
    }

    // LFO2 Rate
    inline TJBox_Float32 destination_lfo2_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_LFO2_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_LFO2_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_LFO2_RATE], ROW1_DESTINATION1_SELECT_LFO2_RATE, voice);
        return value;
    }

    inline bool destination_lfo2_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_LFO2_RATE);
        return connected;
    }

    // LFO3 Rate
    inline TJBox_Float32 destination_lfo3_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_LFO3_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_LFO3_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_LFO3_RATE], ROW1_DESTINATION1_SELECT_LFO3_RATE, voice);
        return value;
    }

    inline bool destination_lfo3_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_LFO3_RATE);
        return connected;
    }

    // Mod Env 1 Rate
    inline TJBox_Float32 destination_mod_env_1_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MOD_ENV_1_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MOD_ENV_1_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MOD_ENV_1_RATE], ROW1_DESTINATION1_SELECT_MOD_ENV_1_RATE, voice);
        return value;
    }

    inline bool destination_mod_env_1_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_MOD_ENV_1_RATE);
        return connected;
    }

    // Mod Env 2 Rate
    inline TJBox_Float32 destination_mod_env_2_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MOD_ENV_2_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MOD_ENV_2_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MOD_ENV_2_RATE], ROW1_DESTINATION1_SELECT_MOD_ENV_2_RATE, voice);
        return value;
    }

    inline bool destination_mod_env_2_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_MOD_ENV_2_RATE);
        return connected;
    }

    // Mod Env 3 Rate
    inline TJBox_Float32 destination_mod_env_3_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MOD_ENV_3_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MOD_ENV_3_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MOD_ENV_3_RATE], ROW1_DESTINATION1_SELECT_MOD_ENV_3_RATE, voice);
        return value;
    }

    inline bool destination_mod_env_3_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_MOD_ENV_3_RATE);
        return connected;
    }

    // Amp Env 1 Rate
    inline TJBox_Float32 destination_amp_env_1_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_AMP_ENV_1_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_AMP_ENV_1_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_AMP_ENV_1_RATE], ROW1_DESTINATION1_SELECT_AMP_ENV_1_RATE, voice);
        return value;
    }

    inline bool destination_amp_env_1_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_AMP_ENV_1_RATE);
        return connected;
    }

    // Amp Env 2 Rate
    inline TJBox_Float32 destination_amp_env_2_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_AMP_ENV_2_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_AMP_ENV_2_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_AMP_ENV_2_RATE], ROW1_DESTINATION1_SELECT_AMP_ENV_2_RATE, voice);
        return value;
    }

    inline bool destination_amp_env_2_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_AMP_ENV_2_RATE);
        return connected;
    }

    // Comp In Gain
    inline TJBox_Float32 destination_comp_in_gain_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_IN_GAIN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_IN_GAIN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_IN_GAIN], ROW1_DESTINATION1_SELECT_COMP_IN_GAIN, voice);
        return value;
    }

    // Comp Threshold
    inline TJBox_Float32 destination_comp_threshold_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_THRESHOLD] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_THRESHOLD]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_THRESHOLD], ROW1_DESTINATION1_SELECT_COMP_THRESHOLD, voice);
        return value;
    }

    // Comp Knee
    inline TJBox_Float32 destination_comp_knee_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_KNEE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_KNEE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_KNEE], ROW1_DESTINATION1_SELECT_COMP_KNEE, voice);
        return value;
    }

    // Comp Ratio
    inline TJBox_Float32 destination_comp_ratio_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_RATIO] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_RATIO]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_RATIO], ROW1_DESTINATION1_SELECT_COMP_RATIO, voice);
        return value;
    }

    // Comp Attack
    inline TJBox_Float32 destination_comp_attack_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_ATTACK] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_ATTACK]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_ATTACK], ROW1_DESTINATION1_SELECT_COMP_ATTACK, voice);
        return value;
    }

    // Comp Release
    inline TJBox_Float32 destination_comp_release_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_RELEASE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_RELEASE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_RELEASE], ROW1_DESTINATION1_SELECT_COMP_RELEASE, voice);
        return value;
    }

    // Comp Out Gain
    inline TJBox_Float32 destination_comp_out_gain_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_OUT_GAIN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_OUT_GAIN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_OUT_GAIN], ROW1_DESTINATION1_SELECT_COMP_OUT_GAIN, voice);
        return value;
    }

    // Comp Mix
    inline TJBox_Float32 destination_comp_mix_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_COMP_MIX] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_COMP_MIX]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_COMP_MIX], ROW1_DESTINATION1_SELECT_COMP_MIX, voice);
        return value;
    }

    // EQ Low Freq
    inline TJBox_Float32 destination_eq_low_freq_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_LOW_FREQ] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_LOW_FREQ]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_LOW_FREQ], ROW1_DESTINATION1_SELECT_EQ_LOW_FREQ, voice);
        return value;
    }

    // EQ Low Gain
    inline TJBox_Float32 destination_eq_low_gain_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_LOW_GAIN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_LOW_GAIN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_LOW_GAIN], ROW1_DESTINATION1_SELECT_EQ_LOW_GAIN, voice);
        return value;
    }

    // EQ Mid Freq
    inline TJBox_Float32 destination_eq_mid_freq_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_MID_FREQ] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_MID_FREQ]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_MID_FREQ], ROW1_DESTINATION1_SELECT_EQ_MID_FREQ, voice);
        return value;
    }

    // EQ Mid Q
    inline TJBox_Float32 destination_eq_mid_q_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_MID_Q] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_MID_Q]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_MID_Q], ROW1_DESTINATION1_SELECT_EQ_MID_Q, voice);
        return value;
    }

    // EQ Mid Gain
    inline TJBox_Float32 destination_eq_mid_gain_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_MID_GAIN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_MID_GAIN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_MID_GAIN], ROW1_DESTINATION1_SELECT_EQ_MID_GAIN, voice);
        return value;
    }

    // EQ High Freq
    inline TJBox_Float32 destination_eq_high_freq_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_HIGH_FREQ] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_HIGH_FREQ]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_HIGH_FREQ], ROW1_DESTINATION1_SELECT_EQ_HIGH_FREQ, voice);
        return value;
    }

    // EQ High Gain
    inline TJBox_Float32 destination_eq_high_gain_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_HIGH_GAIN] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_HIGH_GAIN]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_HIGH_GAIN], ROW1_DESTINATION1_SELECT_EQ_HIGH_GAIN, voice);
        return value;
    }

    // EQ Mix
    inline TJBox_Float32 destination_eq_mix_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_EQ_MIX] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_EQ_MIX]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_EQ_MIX], ROW1_DESTINATION1_SELECT_EQ_MIX, voice);
        return value;
    }

    // Dist Amt 1
    inline TJBox_Float32 destination_dist_amt_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DIST_AMT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DIST_AMT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DIST_AMT_1], ROW1_DESTINATION1_SELECT_DIST_AMT_1, voice);
        return value;
    }

    // Dist Tone 1
    inline TJBox_Float32 destination_dist_tone_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DIST_TONE_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DIST_TONE_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DIST_TONE_1], ROW1_DESTINATION1_SELECT_DIST_TONE_1, voice);
        return value;
    }

    // Dist Amt 2
    inline TJBox_Float32 destination_dist_amt_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DIST_AMT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DIST_AMT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DIST_AMT_2], ROW1_DESTINATION1_SELECT_DIST_AMT_2, voice);
        return value;
    }

    // Dist Tone 2
    inline TJBox_Float32 destination_dist_tone_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DIST_TONE_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DIST_TONE_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DIST_TONE_2], ROW1_DESTINATION1_SELECT_DIST_TONE_2, voice);
        return value;
    }

    // Dist Balance
    inline TJBox_Float32 destination_dist_balance_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DIST_BALANCE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DIST_BALANCE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DIST_BALANCE], ROW1_DESTINATION1_SELECT_DIST_BALANCE, voice);
        return value;
    }

    // Dist Mix
    inline TJBox_Float32 destination_dist_mix_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DIST_MIX] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DIST_MIX]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DIST_MIX], ROW1_DESTINATION1_SELECT_DIST_MIX, voice);
        return value;
    }

    // Phaser Rate
    inline TJBox_Float32 destination_phaser_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PHASER_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PHASER_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_PHASER_RATE], ROW1_DESTINATION1_SELECT_PHASER_RATE, voice);
        return value;
    }

    inline bool destination_phaser_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_PHASER_RATE);
        return connected;
    }

    // Phaser Freq
    inline TJBox_Float32 destination_phaser_freq_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PHASER_FREQ] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PHASER_FREQ]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_PHASER_FREQ], ROW1_DESTINATION1_SELECT_PHASER_FREQ, voice);
        return value;
    }

    // Phaser Feedbk
    inline TJBox_Float32 destination_phaser_feedbk_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PHASER_FEEDBK] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PHASER_FEEDBK]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_PHASER_FEEDBK], ROW1_DESTINATION1_SELECT_PHASER_FEEDBK, voice);
        return value;
    }

    // Phaser Offset
    inline TJBox_Float32 destination_phaser_offset_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PHASER_OFFSET] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PHASER_OFFSET]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_PHASER_OFFSET], ROW1_DESTINATION1_SELECT_PHASER_OFFSET, voice);
        return value;
    }

    // Phaser Spread
    inline TJBox_Float32 destination_phaser_spread_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PHASER_SPREAD] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PHASER_SPREAD]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_PHASER_SPREAD], ROW1_DESTINATION1_SELECT_PHASER_SPREAD, voice);
        return value;
    }

    // Phaser Mix
    inline TJBox_Float32 destination_phaser_mix_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_PHASER_MIX] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_PHASER_MIX]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_PHASER_MIX], ROW1_DESTINATION1_SELECT_PHASER_MIX, voice);
        return value;
    }

    // Delay L Time
    inline TJBox_Float32 destination_delay_l_time_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_L_TIME] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_L_TIME]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_L_TIME], ROW1_DESTINATION1_SELECT_DELAY_L_TIME, voice);
        return value;
    }

    // Delay R Time
    inline TJBox_Float32 destination_delay_r_time_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_R_TIME] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_R_TIME]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_R_TIME], ROW1_DESTINATION1_SELECT_DELAY_R_TIME, voice);
        return value;
    }

    // Delay Feedbk
    inline TJBox_Float32 destination_delay_feedbk_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_FEEDBK] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_FEEDBK]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_FEEDBK], ROW1_DESTINATION1_SELECT_DELAY_FEEDBK, voice);
        return value;
    }

    // Delay Tone
    inline TJBox_Float32 destination_delay_tone_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_TONE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_TONE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_TONE], ROW1_DESTINATION1_SELECT_DELAY_TONE, voice);
        return value;
    }

    // Delay Spread
    inline TJBox_Float32 destination_delay_spread_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_SPREAD] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_SPREAD]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_SPREAD], ROW1_DESTINATION1_SELECT_DELAY_SPREAD, voice);
        return value;
    }

    // Delay M. Amt
    inline TJBox_Float32 destination_delay_m_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_M_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_M_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_M_AMT], ROW1_DESTINATION1_SELECT_DELAY_M_AMT, voice);
        return value;
    }

    // Delay M. Rate
    inline TJBox_Float32 destination_delay_m_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_M_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_M_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_M_RATE], ROW1_DESTINATION1_SELECT_DELAY_M_RATE, voice);
        return value;
    }

    inline bool destination_delay_m_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_DELAY_M_RATE);
        return connected;
    }

    // Delay Mix
    inline TJBox_Float32 destination_delay_mix_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_DELAY_MIX] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_DELAY_MIX]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_DELAY_MIX], ROW1_DESTINATION1_SELECT_DELAY_MIX, voice);
        return value;
    }

    // Reverb Lo Time
    inline TJBox_Float32 destination_reverb_lo_time_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_LO_TIME] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_LO_TIME]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_LO_TIME], ROW1_DESTINATION1_SELECT_REVERB_LO_TIME, voice);
        return value;
    }

    // Reverb Mid Time
    inline TJBox_Float32 destination_reverb_mid_time_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_MID_TIME] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_MID_TIME]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_MID_TIME], ROW1_DESTINATION1_SELECT_REVERB_MID_TIME, voice);
        return value;
    }

    // Reverb X-Over
    inline TJBox_Float32 destination_reverb_x_over_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_X_OVER] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_X_OVER]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_X_OVER], ROW1_DESTINATION1_SELECT_REVERB_X_OVER, voice);
        return value;
    }

    // Reverb Damping
    inline TJBox_Float32 destination_reverb_damping_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_DAMPING] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_DAMPING]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_DAMPING], ROW1_DESTINATION1_SELECT_REVERB_DAMPING, voice);
        return value;
    }

    // Reverb In Delay
    inline TJBox_Float32 destination_reverb_in_delay_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_IN_DELAY] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_IN_DELAY]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_IN_DELAY], ROW1_DESTINATION1_SELECT_REVERB_IN_DELAY, voice);
        return value;
    }

    // Reverb M. Amt
    inline TJBox_Float32 destination_reverb_m_amt_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_M_AMT] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_M_AMT]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_M_AMT], ROW1_DESTINATION1_SELECT_REVERB_M_AMT, voice);
        return value;
    }

    // Reverb M. Rate
    inline TJBox_Float32 destination_reverb_m_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_M_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_M_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_M_RATE], ROW1_DESTINATION1_SELECT_REVERB_M_RATE, voice);
        return value;
    }

    inline bool destination_reverb_m_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_REVERB_M_RATE);
        return connected;
    }

    // Reverb Mix
    inline TJBox_Float32 destination_reverb_mix_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_REVERB_MIX] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_REVERB_MIX]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_REVERB_MIX], ROW1_DESTINATION1_SELECT_REVERB_MIX, voice);
        return value;
    }

    // Seq Rate
    inline TJBox_Float32 destination_seq_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_SEQ_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_SEQ_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_SEQ_RATE], ROW1_DESTINATION1_SELECT_SEQ_RATE, voice);
        return value;
    }

    inline bool destination_seq_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_SEQ_RATE);
        return connected;
    }

    // CC Rate
    inline TJBox_Float32 destination_cc_rate_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_CC_RATE] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_CC_RATE]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_CC_RATE], ROW1_DESTINATION1_SELECT_CC_RATE, voice);
        return value;
    }

    inline bool destination_cc_rate_connected(void) {
        bool connected = destination_connected_help(ROW1_DESTINATION1_SELECT_CC_RATE);
        return connected;
    }

    // Matrix 1 Amt 1
    inline TJBox_Float32 destination_matrix_1_amt_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_1], ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_1, voice);
        return value;
    }

    // Matrix 1 Amt 2
    inline TJBox_Float32 destination_matrix_1_amt_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_2], ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_2, voice);
        return value;
    }

    // Matrix 1 Amt 3
    inline TJBox_Float32 destination_matrix_1_amt_3_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_3] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_3]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_3], ROW1_DESTINATION1_SELECT_MATRIX_1_AMT_3, voice);
        return value;
    }

    // Matrix 2 Amt 1
    inline TJBox_Float32 destination_matrix_2_amt_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_1], ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_1, voice);
        return value;
    }

    // Matrix 2 Amt 2
    inline TJBox_Float32 destination_matrix_2_amt_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_2], ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_2, voice);
        return value;
    }

    // Matrix 2 Amt 3
    inline TJBox_Float32 destination_matrix_2_amt_3_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_3] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_3]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_3], ROW1_DESTINATION1_SELECT_MATRIX_2_AMT_3, voice);
        return value;
    }

    // Matrix 3 Amt 1
    inline TJBox_Float32 destination_matrix_3_amt_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_1], ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_1, voice);
        return value;
    }

    // Matrix 3 Amt 2
    inline TJBox_Float32 destination_matrix_3_amt_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_2], ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_2, voice);
        return value;
    }

    // Matrix 3 Amt 3
    inline TJBox_Float32 destination_matrix_3_amt_3_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_3] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_3]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_3], ROW1_DESTINATION1_SELECT_MATRIX_3_AMT_3, voice);
        return value;
    }

    // Matrix 4 Amt 1
    inline TJBox_Float32 destination_matrix_4_amt_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_1], ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_1, voice);
        return value;
    }

    // Matrix 4 Amt 2
    inline TJBox_Float32 destination_matrix_4_amt_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_2], ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_2, voice);
        return value;
    }

    // Matrix 4 Amt 3
    inline TJBox_Float32 destination_matrix_4_amt_3_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_3] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_3]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_3], ROW1_DESTINATION1_SELECT_MATRIX_4_AMT_3, voice);
        return value;
    }

    // Matrix 5 Amt 1
    inline TJBox_Float32 destination_matrix_5_amt_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_1], ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_1, voice);
        return value;
    }

    // Matrix 5 Amt 2
    inline TJBox_Float32 destination_matrix_5_amt_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_2], ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_2, voice);
        return value;
    }

    // Matrix 5 Amt 3
    inline TJBox_Float32 destination_matrix_5_amt_3_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_3] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_3]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_3], ROW1_DESTINATION1_SELECT_MATRIX_5_AMT_3, voice);
        return value;
    }

    // Matrix 6 Amt 1
    inline TJBox_Float32 destination_matrix_6_amt_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_1], ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_1, voice);
        return value;
    }

    // Matrix 6 Amt 2
    inline TJBox_Float32 destination_matrix_6_amt_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_2], ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_2, voice);
        return value;
    }

    // Matrix 6 Amt 3
    inline TJBox_Float32 destination_matrix_6_amt_3_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_3] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_3]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_3], ROW1_DESTINATION1_SELECT_MATRIX_6_AMT_3, voice);
        return value;
    }

    // CV Out 1
    inline TJBox_Float32 destination_cv_out_1_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_CV_OUT_1] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_CV_OUT_1]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_CV_OUT_1], ROW1_DESTINATION1_SELECT_CV_OUT_1, voice);
        return value;
    }

    // CV Out 2
    inline TJBox_Float32 destination_cv_out_2_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_CV_OUT_2] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_CV_OUT_2]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_CV_OUT_2], ROW1_DESTINATION1_SELECT_CV_OUT_2, voice);
        return value;
    }

    // CV Out 3
    inline TJBox_Float32 destination_cv_out_3_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_CV_OUT_3] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_CV_OUT_3]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_CV_OUT_3], ROW1_DESTINATION1_SELECT_CV_OUT_3, voice);
        return value;
    }

    // OSC1 EQ Offset
    inline TJBox_Float32 destination_osc1_eq_offset_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_EQ_OFFSET] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_EQ_OFFSET]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_EQ_OFFSET], ROW1_DESTINATION1_SELECT_OSC1_EQ_OFFSET, voice);
        return value;
    }

    // OSC1 EQ Depth
    inline TJBox_Float32 destination_osc1_eq_depth_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC1_EQ_DEPTH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC1_EQ_DEPTH]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC1_EQ_DEPTH], ROW1_DESTINATION1_SELECT_OSC1_EQ_DEPTH, voice);
        return value;
    }

    // OSC2 EQ Offset
    inline TJBox_Float32 destination_osc2_eq_offset_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_EQ_OFFSET] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_EQ_OFFSET]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_EQ_OFFSET], ROW1_DESTINATION1_SELECT_OSC2_EQ_OFFSET, voice);
        return value;
    }

    // OSC2 EQ Depth
    inline TJBox_Float32 destination_osc2_eq_depth_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC2_EQ_DEPTH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC2_EQ_DEPTH]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC2_EQ_DEPTH], ROW1_DESTINATION1_SELECT_OSC2_EQ_DEPTH, voice);
        return value;
    }

    // OSC3 EQ Offset
    inline TJBox_Float32 destination_osc3_eq_offset_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_EQ_OFFSET] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_EQ_OFFSET]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_EQ_OFFSET], ROW1_DESTINATION1_SELECT_OSC3_EQ_OFFSET, voice);
        return value;
    }

    // OSC3 EQ Depth
    inline TJBox_Float32 destination_osc3_eq_depth_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC3_EQ_DEPTH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC3_EQ_DEPTH]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC3_EQ_DEPTH], ROW1_DESTINATION1_SELECT_OSC3_EQ_DEPTH, voice);
        return value;
    }

    // OSC4 EQ Offset
    inline TJBox_Float32 destination_osc4_eq_offset_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_EQ_OFFSET] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_EQ_OFFSET]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_EQ_OFFSET], ROW1_DESTINATION1_SELECT_OSC4_EQ_OFFSET, voice);
        return value;
    }

    // OSC4 EQ Depth
    inline TJBox_Float32 destination_osc4_eq_depth_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[ROW1_DESTINATION1_SELECT_OSC4_EQ_DEPTH] != 0) {
            return value;
        }
        counters[ROW1_DESTINATION1_SELECT_OSC4_EQ_DEPTH]++;
        value += destination_standard_help(&counters[ROW1_DESTINATION1_SELECT_OSC4_EQ_DEPTH], ROW1_DESTINATION1_SELECT_OSC4_EQ_DEPTH, voice);
        return value;
    }

    // Pitch Help
    inline TJBox_Float32 destination_pitch_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 0.0f;
        if (properties->row1_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination1_amount_value + destination_matrix_1_amt_1_value(voice);
            value += mod_amt_value*row1_source(voice);
            *counter = 0;
        }
        if (properties->row1_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination2_amount_value + destination_matrix_1_amt_2_value(voice);
            value += mod_amt_value*row1_source(voice);
            *counter = 0;
        }
        if (properties->row1_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination3_amount_value + destination_matrix_1_amt_3_value(voice);
            value += mod_amt_value*row1_source(voice);
            *counter = 0;
        }
        if (properties->row2_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination1_amount_value + destination_matrix_2_amt_1_value(voice);
            value += mod_amt_value*row2_source(voice);
            *counter = 0;
        }
        if (properties->row2_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination2_amount_value + destination_matrix_2_amt_2_value(voice);
            value += mod_amt_value*row2_source(voice);
            *counter = 0;
        }
        if (properties->row2_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination3_amount_value + destination_matrix_2_amt_3_value(voice);
            value += mod_amt_value*row2_source(voice);
            *counter = 0;
        }
        if (properties->row3_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination1_amount_value + destination_matrix_3_amt_1_value(voice);
            value += mod_amt_value*row3_source(voice);
            *counter = 0;
        }
        if (properties->row3_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination2_amount_value + destination_matrix_3_amt_2_value(voice);
            value += mod_amt_value*row3_source(voice);
            *counter = 0;
        }
        if (properties->row3_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination3_amount_value + destination_matrix_3_amt_3_value(voice);
            value += mod_amt_value*row3_source(voice);
            *counter = 0;
        }
        if (properties->row4_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination1_amount_value + destination_matrix_4_amt_1_value(voice);
            value += mod_amt_value*row4_source(voice);
            *counter = 0;
        }
        if (properties->row4_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination2_amount_value + destination_matrix_4_amt_2_value(voice);
            value += mod_amt_value*row4_source(voice);
            *counter = 0;
        }
        if (properties->row4_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination3_amount_value + destination_matrix_4_amt_3_value(voice);
            value += mod_amt_value*row4_source(voice);
            *counter = 0;
        }
        if (properties->row5_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination1_amount_value + destination_matrix_5_amt_1_value(voice);
            value += mod_amt_value*row5_source(voice);
            *counter = 0;
        }
        if (properties->row5_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination2_amount_value + destination_matrix_5_amt_2_value(voice);
            value += mod_amt_value*row5_source(voice);
            *counter = 0;
        }
        if (properties->row5_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination3_amount_value + destination_matrix_5_amt_3_value(voice);
            value += mod_amt_value*row5_source(voice);
            *counter = 0;
        }
        if (properties->row6_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination1_amount_value + destination_matrix_6_amt_1_value(voice);
            value += mod_amt_value*row6_source(voice);
            *counter = 0;
        }
        if (properties->row6_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination2_amount_value + destination_matrix_6_amt_2_value(voice);
            value += mod_amt_value*row6_source(voice);
            *counter = 0;
        }
        if (properties->row6_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination3_amount_value + destination_matrix_6_amt_3_value(voice);
            value += mod_amt_value*row6_source(voice);
            *counter = 0;
        }
        return value;
    }

    // Standard Help
    inline TJBox_Float32 destination_standard_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 0.0f;
        if (properties->row1_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination1_amount_value + destination_matrix_1_amt_1_value(voice);
            value += mod_amt_value*row1_source(voice);
            *counter = 0;
        }
        if (properties->row1_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination2_amount_value + destination_matrix_1_amt_2_value(voice);
            value += mod_amt_value*row1_source(voice);
            *counter = 0;
        }
        if (properties->row1_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination3_amount_value + destination_matrix_1_amt_3_value(voice);
            value += mod_amt_value*row1_source(voice);
            *counter = 0;
        }
        if (properties->row2_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination1_amount_value + destination_matrix_2_amt_1_value(voice);
            value += mod_amt_value*row2_source(voice);
            *counter = 0;
        }
        if (properties->row2_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination2_amount_value + destination_matrix_2_amt_2_value(voice);
            value += mod_amt_value*row2_source(voice);
            *counter = 0;
        }
        if (properties->row2_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination3_amount_value + destination_matrix_2_amt_3_value(voice);
            value += mod_amt_value*row2_source(voice);
            *counter = 0;
        }
        if (properties->row3_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination1_amount_value + destination_matrix_3_amt_1_value(voice);
            value += mod_amt_value*row3_source(voice);
            *counter = 0;
        }
        if (properties->row3_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination2_amount_value + destination_matrix_3_amt_2_value(voice);
            value += mod_amt_value*row3_source(voice);
            *counter = 0;
        }
        if (properties->row3_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination3_amount_value + destination_matrix_3_amt_3_value(voice);
            value += mod_amt_value*row3_source(voice);
            *counter = 0;
        }
        if (properties->row4_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination1_amount_value + destination_matrix_4_amt_1_value(voice);
            value += mod_amt_value*row4_source(voice);
            *counter = 0;
        }
        if (properties->row4_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination2_amount_value + destination_matrix_4_amt_2_value(voice);
            value += mod_amt_value*row4_source(voice);
            *counter = 0;
        }
        if (properties->row4_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination3_amount_value + destination_matrix_4_amt_3_value(voice);
            value += mod_amt_value*row4_source(voice);
            *counter = 0;
        }
        if (properties->row5_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination1_amount_value + destination_matrix_5_amt_1_value(voice);
            value += mod_amt_value*row5_source(voice);
            *counter = 0;
        }
        if (properties->row5_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination2_amount_value + destination_matrix_5_amt_2_value(voice);
            value += mod_amt_value*row5_source(voice);
            *counter = 0;
        }
        if (properties->row5_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination3_amount_value + destination_matrix_5_amt_3_value(voice);
            value += mod_amt_value*row5_source(voice);
            *counter = 0;
        }
        if (properties->row6_destination1_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination1_amount_value + destination_matrix_6_amt_1_value(voice);
            value += mod_amt_value*row6_source(voice);
            *counter = 0;
        }
        if (properties->row6_destination2_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination2_amount_value + destination_matrix_6_amt_2_value(voice);
            value += mod_amt_value*row6_source(voice);
            *counter = 0;
        }
        if (properties->row6_destination3_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination3_amount_value + destination_matrix_6_amt_3_value(voice);
            value += mod_amt_value*row6_source(voice);
            *counter = 0;
        }
        return value;
    }

    // Mult Help
    inline TJBox_Float32 destination_mult_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 1.0f;
        if (properties->row1_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination1_amount_value + destination_matrix_1_amt_1_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row1_source(voice));
            *counter = 0;
        }
        if (properties->row1_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination2_amount_value + destination_matrix_1_amt_2_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row1_source(voice));
            *counter = 0;
        }
        if (properties->row1_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination3_amount_value + destination_matrix_1_amt_3_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row1_source(voice));
            *counter = 0;
        }
        if (properties->row2_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination1_amount_value + destination_matrix_2_amt_1_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row2_source(voice));
            *counter = 0;
        }
        if (properties->row2_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination2_amount_value + destination_matrix_2_amt_2_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row2_source(voice));
            *counter = 0;
        }
        if (properties->row2_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination3_amount_value + destination_matrix_2_amt_3_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row2_source(voice));
            *counter = 0;
        }
        if (properties->row3_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination1_amount_value + destination_matrix_3_amt_1_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row3_source(voice));
            *counter = 0;
        }
        if (properties->row3_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination2_amount_value + destination_matrix_3_amt_2_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row3_source(voice));
            *counter = 0;
        }
        if (properties->row3_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination3_amount_value + destination_matrix_3_amt_3_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row3_source(voice));
            *counter = 0;
        }
        if (properties->row4_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination1_amount_value + destination_matrix_4_amt_1_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row4_source(voice));
            *counter = 0;
        }
        if (properties->row4_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination2_amount_value + destination_matrix_4_amt_2_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row4_source(voice));
            *counter = 0;
        }
        if (properties->row4_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination3_amount_value + destination_matrix_4_amt_3_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row4_source(voice));
            *counter = 0;
        }
        if (properties->row5_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination1_amount_value + destination_matrix_5_amt_1_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row5_source(voice));
            *counter = 0;
        }
        if (properties->row5_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination2_amount_value + destination_matrix_5_amt_2_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row5_source(voice));
            *counter = 0;
        }
        if (properties->row5_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination3_amount_value + destination_matrix_5_amt_3_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row5_source(voice));
            *counter = 0;
        }
        if (properties->row6_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination1_amount_value + destination_matrix_6_amt_1_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row6_source(voice));
            *counter = 0;
        }
        if (properties->row6_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination2_amount_value + destination_matrix_6_amt_2_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row6_source(voice));
            *counter = 0;
        }
        if (properties->row6_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination3_amount_value + destination_matrix_6_amt_3_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row6_source(voice));
            *counter = 0;
        }
        return value;
    }

    // Volume Help
    inline TJBox_Float32 destination_volume_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 1.0f;
        if (properties->row1_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination1_amount_value + destination_matrix_1_amt_1_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row1_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row1_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination2_amount_value + destination_matrix_1_amt_2_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row1_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row1_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row1_destination3_amount_value + destination_matrix_1_amt_3_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row1_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row2_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination1_amount_value + destination_matrix_2_amt_1_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row2_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row2_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination2_amount_value + destination_matrix_2_amt_2_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row2_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row2_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row2_destination3_amount_value + destination_matrix_2_amt_3_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row2_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row3_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination1_amount_value + destination_matrix_3_amt_1_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row3_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row3_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination2_amount_value + destination_matrix_3_amt_2_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row3_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row3_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row3_destination3_amount_value + destination_matrix_3_amt_3_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row3_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row4_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination1_amount_value + destination_matrix_4_amt_1_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row4_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row4_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination2_amount_value + destination_matrix_4_amt_2_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row4_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row4_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row4_destination3_amount_value + destination_matrix_4_amt_3_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row4_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row5_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination1_amount_value + destination_matrix_5_amt_1_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row5_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row5_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination2_amount_value + destination_matrix_5_amt_2_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row5_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row5_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row5_destination3_amount_value + destination_matrix_5_amt_3_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row5_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row6_destination1_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination1_amount_value + destination_matrix_6_amt_1_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row6_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row6_destination2_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination2_amount_value + destination_matrix_6_amt_2_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row6_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        if (properties->row6_destination3_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row6_destination3_amount_value + destination_matrix_6_amt_3_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row6_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
        return value;
    }

    // Connected Help
    inline bool destination_connected_help(int select_value) {
        bool connected = false;
        if (properties->row1_destination1_select == select_value) {
            connected = true;
        }
        if (properties->row1_destination2_select == select_value) {
            connected = true;
        }
        if (properties->row1_destination3_select == select_value) {
            connected = true;
        }
        if (properties->row2_destination1_select == select_value) {
            connected = true;
        }
        if (properties->row2_destination2_select == select_value) {
            connected = true;
        }
        if (properties->row2_destination3_select == select_value) {
            connected = true;
        }
        if (properties->row3_destination1_select == select_value) {
            connected = true;
        }
        if (properties->row3_destination2_select == select_value) {
            connected = true;
        }
        if (properties->row3_destination3_select == select_value) {
            connected = true;
        }
        if (properties->row4_destination1_select == select_value) {
            connected = true;
        }
        if (properties->row4_destination2_select == select_value) {
            connected = true;
        }
        if (properties->row4_destination3_select == select_value) {
            connected = true;
        }
        if (properties->row5_destination1_select == select_value) {
            connected = true;
        }
        if (properties->row5_destination2_select == select_value) {
            connected = true;
        }
        if (properties->row5_destination3_select == select_value) {
            connected = true;
        }
        if (properties->row6_destination1_select == select_value) {
            connected = true;
        }
        if (properties->row6_destination2_select == select_value) {
            connected = true;
        }
        if (properties->row6_destination3_select == select_value) {
            connected = true;
        }
        return connected;
    }

    // Counters Calc
    inline void counters_calc(void) {
        reset_lfo_counters();
        bool reset = false;
        if (properties->row1_destination1_select != row1_destination1_select_prev) {
            reset = true;
        }
        row1_destination1_select_prev = properties->row1_destination1_select;
        if (properties->row1_destination2_select != row1_destination2_select_prev) {
            reset = true;
        }
        row1_destination2_select_prev = properties->row1_destination2_select;
        if (properties->row1_destination3_select != row1_destination3_select_prev) {
            reset = true;
        }
        row1_destination3_select_prev = properties->row1_destination3_select;
        if (properties->row2_destination1_select != row2_destination1_select_prev) {
            reset = true;
        }
        row2_destination1_select_prev = properties->row2_destination1_select;
        if (properties->row2_destination2_select != row2_destination2_select_prev) {
            reset = true;
        }
        row2_destination2_select_prev = properties->row2_destination2_select;
        if (properties->row2_destination3_select != row2_destination3_select_prev) {
            reset = true;
        }
        row2_destination3_select_prev = properties->row2_destination3_select;
        if (properties->row3_destination1_select != row3_destination1_select_prev) {
            reset = true;
        }
        row3_destination1_select_prev = properties->row3_destination1_select;
        if (properties->row3_destination2_select != row3_destination2_select_prev) {
            reset = true;
        }
        row3_destination2_select_prev = properties->row3_destination2_select;
        if (properties->row3_destination3_select != row3_destination3_select_prev) {
            reset = true;
        }
        row3_destination3_select_prev = properties->row3_destination3_select;
        if (properties->row4_destination1_select != row4_destination1_select_prev) {
            reset = true;
        }
        row4_destination1_select_prev = properties->row4_destination1_select;
        if (properties->row4_destination2_select != row4_destination2_select_prev) {
            reset = true;
        }
        row4_destination2_select_prev = properties->row4_destination2_select;
        if (properties->row4_destination3_select != row4_destination3_select_prev) {
            reset = true;
        }
        row4_destination3_select_prev = properties->row4_destination3_select;
        if (properties->row5_destination1_select != row5_destination1_select_prev) {
            reset = true;
        }
        row5_destination1_select_prev = properties->row5_destination1_select;
        if (properties->row5_destination2_select != row5_destination2_select_prev) {
            reset = true;
        }
        row5_destination2_select_prev = properties->row5_destination2_select;
        if (properties->row5_destination3_select != row5_destination3_select_prev) {
            reset = true;
        }
        row5_destination3_select_prev = properties->row5_destination3_select;
        if (properties->row6_destination1_select != row6_destination1_select_prev) {
            reset = true;
        }
        row6_destination1_select_prev = properties->row6_destination1_select;
        if (properties->row6_destination2_select != row6_destination2_select_prev) {
            reset = true;
        }
        row6_destination2_select_prev = properties->row6_destination2_select;
        if (properties->row6_destination3_select != row6_destination3_select_prev) {
            reset = true;
        }
        row6_destination3_select_prev = properties->row6_destination3_select;
        if (reset) {
            reset_counters();
        }
    }

    // %END_GENERATE%
};

#include <math.h>
#include <stdlib.h>
#include "Jukebox.h"
#include "properties.h"
#include "debug.h"
#include "simd.h"
#include "dsp.h"
#include "lfos.h"
#include "routing.h"

routing_t::routing_t(data_t const *const properties_init, lfos_t *lfos_init) : lfos(lfos_init), properties(properties_init) {
	noise = new noise_t();
	for (int voice = 0; voice < NUM_VOICES; voice++) {
		mod_env_storage[voice][0] = -1.0;
        mod_env_storage[voice][1] = -1.0;
        mod_env_storage[voice][2] = -1.0;
		amp_env_storage[voice][0] = -1.0;
        amp_env_storage[voice][1] = -1.0;
        seq_cc1[voice] = 0.0;
        seq_cc2[voice] = 0.0;
	}
    row1_destination1_select_prev = -1;
    row1_destination2_select_prev = -1;
    row1_destination3_select_prev = -1;
    row2_destination1_select_prev = -1;
    row2_destination2_select_prev = -1;
    row2_destination3_select_prev = -1;
    row3_destination1_select_prev = -1;
    row3_destination2_select_prev = -1;
    row3_destination3_select_prev = -1;
    row4_destination1_select_prev = -1;
    row4_destination2_select_prev = -1;
    row4_destination3_select_prev = -1;
    row5_destination1_select_prev = -1;
    row5_destination2_select_prev = -1;
    row5_destination3_select_prev = -1;
    row6_destination1_select_prev = -1;
    row6_destination2_select_prev = -1;
    row6_destination3_select_prev = -1;
	reset_lfo_counters();
    seq_note = 0.0;
    seq_gate = 0.0;
    cur_voice = 0;
}

// %GENERATE%
// Sources
TJBox_Float32 routing_t::row1_source(int voice) {
    TJBox_Float32 source = 0.0;
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_WHEEL) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->mod_wheel_with_cv_filtered;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_PITCH_BEND) {
        if (properties->row1_unipolar) {
			source = properties->pitch_bend_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AFTERTOUCH) {
		if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered;	
		}
		else {
			source = -1.0f + 2.0f*properties->aftertouch_with_cv_filtered;
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_KEYBOARD) {
		TJBox_Float32 source_note = note_number[voice]/127;
		if (properties->row1_unipolar) {
			source = source_note;
		}
		else {
			source = -1.0f + 2.0f*source_note;
		}
			
	}
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_VELOCITY) {
        if (properties->row1_unipolar) {
			source = velocity[voice]/127.0f;
		}
		else {
			source = -1.0f + 2.0f*velocity[voice]/127.0f;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_RANDOM) {
        if (properties->row1_unipolar) {
			source = random[voice][0];
		}
		else {
			source = -1.0f + 2.0f*random[voice][0];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_NOISE) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*noise->tick();
		}
		else {
			source = noise->tick();
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_1) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 1);
		}
		else {
			source = lfos->waveform_sample(voice, 1);
		}	
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_1_SCALED) {
        if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 1))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = lfos->waveform_sample(voice, 1)*scale;
		}	
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_1TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_1TIMESAT) {
        if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_1TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 1);
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_2) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 2);
		}
		else {
			source = lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_2_SCALED) {    
        if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 2))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice)); 
			source = lfos->waveform_sample(voice, 2)*scale;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_2TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));	
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 2);	
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_2TIMESAT) {
        if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 2);
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_2TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_3) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 3);
		}
		else {
			source = lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_3_SCALED) {       
		if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 3))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = lfos->waveform_sample(voice, 3)*scale;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_3TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_3TIMESAT) {
        if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_LFO_3TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_1) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][0];
		}
		else {
			source = mod_env_storage[voice][0];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_1_SCALED) {       
        if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = mod_env_storage[voice][0]*scale;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_1TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_1TIMESAT) {
        if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_1TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][0];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_2) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][1];
		}
		else {
			source = mod_env_storage[voice][1];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_2_SCALED) {        
		if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = (0.5f + 0.5f*mod_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = mod_env_storage[voice][1]*scale;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_2TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_2TIMESAT) {
        if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_2TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][1];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_3) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][2];
		}
		else {
			source = mod_env_storage[voice][2];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_3_SCALED) {       
		if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][2])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = mod_env_storage[voice][2]*scale;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_3TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_3TIMESAT) {
        if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_MOD_ENV_3TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][2];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_1) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][0];
		}
		else {
			source = amp_env_storage[voice][0];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_1_SCALED) {       
		if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = (0.5f + 0.5f*amp_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = amp_env_storage[voice][0]*scale;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_1TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_1TIMESAT) {
        if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_1TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][0];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_2) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][1];
		}
		else {
			source = amp_env_storage[voice][1];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_2_SCALED) {        
		if (properties->row1_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = (0.5f + 0.5f*amp_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = amp_env_storage[voice][1]*scale;
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_2TIMESMW) {
        if (properties->row1_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_2TIMESAT) {
		if (properties->row1_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_ENV_2TIMESVEL) {
        if (properties->row1_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][1];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_SEQ_GATETIMESVEL) {
        if (properties->row1_unipolar) {
			source = seq_gate;
		}
		else {
			source = -1.0f + 2.0f*seq_gate;
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_SEQ_NOTE) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*seq_note;
		}
		else {
			source = seq_note;
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_CC_1) {
        if (properties->row1_unipolar) {
			source = seq_cc1[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc1[voice];
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_CC_2) {
        if (properties->row1_unipolar) {
			source = seq_cc2[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc2[voice];
		}
    }
    if (properties->row1_source_select == ROW1_SOURCE_SELECT_AMP_LEVEL) {
        TJBox_Float32 amp_level = -1.0f;
        for (int i = 0; i < NUM_VOICES; i++) {
            if (amp_env_storage[i][0] > amp_level) {
                amp_level = amp_env_storage[i][0];
            }
            if (amp_env_storage[i][1] > amp_level) {
                amp_level = amp_env_storage[i][1];
            }
        }
        if (properties->row1_unipolar) {
            source = 0.5f + 0.5f*amp_level;
        }
        else {
            source = amp_level;
        }
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_CV_IN_1) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_1_value;
		}
		else {
			source = properties->cv_in_1_value;
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_CV_IN_2) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_2_value;
		}
		else {
			source = properties->cv_in_2_value;
		}
    }
	if (properties->row1_source_select == ROW1_SOURCE_SELECT_CV_IN_3) {
        if (properties->row1_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_3_value;
		}
		else {
			source = properties->cv_in_3_value;
		}
    }
	return source;
}

TJBox_Float32 routing_t::row2_source(int voice) {
    TJBox_Float32 source = 0.0;
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_WHEEL) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->mod_wheel_with_cv_filtered;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_PITCH_BEND) {
        if (properties->row2_unipolar) {
			source = properties->pitch_bend_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AFTERTOUCH) {
		if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered;	
		}
		else {
			source = -1.0f + 2.0f*properties->aftertouch_with_cv_filtered;
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_KEYBOARD) {
		TJBox_Float32 source_note = note_number[voice]/127;
		if (properties->row2_unipolar) {
			source = source_note;
		}
		else {
			source = -1.0f + 2.0f*source_note;
		}
			
	}
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_VELOCITY) {
        if (properties->row2_unipolar) {
			source = velocity[voice]/127.0f;
		}
		else {
			source = -1.0f + 2.0f*velocity[voice]/127.0f;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_RANDOM) {
        if (properties->row2_unipolar) {
			source = random[voice][1];
		}
		else {
			source = -1.0f + 2.0f*random[voice][1];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_NOISE) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*noise->tick();
		}
		else {
			source = noise->tick();
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_1) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 1);
		}
		else {
			source = lfos->waveform_sample(voice, 1);
		}	
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_1_SCALED) {
        if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 1))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = lfos->waveform_sample(voice, 1)*scale;
		}	
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_1TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_1TIMESAT) {
        if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_1TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 1);
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_2) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 2);
		}
		else {
			source = lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_2_SCALED) {    
        if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 2))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice)); 
			source = lfos->waveform_sample(voice, 2)*scale;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_2TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));	
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 2);	
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_2TIMESAT) {
        if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 2);
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_2TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_3) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 3);
		}
		else {
			source = lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_3_SCALED) {       
		if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 3))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = lfos->waveform_sample(voice, 3)*scale;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_3TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_3TIMESAT) {
        if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_LFO_3TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_1) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][0];
		}
		else {
			source = mod_env_storage[voice][0];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_1_SCALED) {       
        if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = mod_env_storage[voice][0]*scale;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_1TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_1TIMESAT) {
        if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_1TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][0];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_2) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][1];
		}
		else {
			source = mod_env_storage[voice][1];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_2_SCALED) {        
		if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = (0.5f + 0.5f*mod_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = mod_env_storage[voice][1]*scale;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_2TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_2TIMESAT) {
        if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_2TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][1];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_3) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][2];
		}
		else {
			source = mod_env_storage[voice][2];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_3_SCALED) {       
		if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][2])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = mod_env_storage[voice][2]*scale;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_3TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_3TIMESAT) {
        if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_MOD_ENV_3TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][2];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_1) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][0];
		}
		else {
			source = amp_env_storage[voice][0];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_1_SCALED) {       
		if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = (0.5f + 0.5f*amp_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = amp_env_storage[voice][0]*scale;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_1TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_1TIMESAT) {
        if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_1TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][0];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_2) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][1];
		}
		else {
			source = amp_env_storage[voice][1];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_2_SCALED) {        
		if (properties->row2_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = (0.5f + 0.5f*amp_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = amp_env_storage[voice][1]*scale;
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_2TIMESMW) {
        if (properties->row2_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_2TIMESAT) {
		if (properties->row2_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_ENV_2TIMESVEL) {
        if (properties->row2_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][1];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_SEQ_GATETIMESVEL) {
        if (properties->row2_unipolar) {
			source = seq_gate;
		}
		else {
			source = -1.0f + 2.0f*seq_gate;
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_SEQ_NOTE) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*seq_note;
		}
		else {
			source = seq_note;
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_CC_1) {
        if (properties->row2_unipolar) {
			source = seq_cc1[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc1[voice];
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_CC_2) {
        if (properties->row2_unipolar) {
			source = seq_cc2[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc2[voice];
		}
    }
    if (properties->row2_source_select == ROW2_SOURCE_SELECT_AMP_LEVEL) {
        TJBox_Float32 amp_level = -1.0f;
        for (int i = 0; i < NUM_VOICES; i++) {
            if (amp_env_storage[i][0] > amp_level) {
                amp_level = amp_env_storage[i][0];
            }
            if (amp_env_storage[i][1] > amp_level) {
                amp_level = amp_env_storage[i][1];
            }
        }
        if (properties->row2_unipolar) {
            source = 0.5f + 0.5f*amp_level;
        }
        else {
            source = amp_level;
        }
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_CV_IN_1) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_1_value;
		}
		else {
			source = properties->cv_in_1_value;
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_CV_IN_2) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_2_value;
		}
		else {
			source = properties->cv_in_2_value;
		}
    }
	if (properties->row2_source_select == ROW2_SOURCE_SELECT_CV_IN_3) {
        if (properties->row2_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_3_value;
		}
		else {
			source = properties->cv_in_3_value;
		}
    }
	return source;
}

TJBox_Float32 routing_t::row3_source(int voice) {
    TJBox_Float32 source = 0.0;
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_WHEEL) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->mod_wheel_with_cv_filtered;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_PITCH_BEND) {
        if (properties->row3_unipolar) {
			source = properties->pitch_bend_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AFTERTOUCH) {
		if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered;	
		}
		else {
			source = -1.0f + 2.0f*properties->aftertouch_with_cv_filtered;
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_KEYBOARD) {
		TJBox_Float32 source_note = note_number[voice]/127;
		if (properties->row3_unipolar) {
			source = source_note;
		}
		else {
			source = -1.0f + 2.0f*source_note;
		}
			
	}
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_VELOCITY) {
        if (properties->row3_unipolar) {
			source = velocity[voice]/127.0f;
		}
		else {
			source = -1.0f + 2.0f*velocity[voice]/127.0f;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_RANDOM) {
        if (properties->row3_unipolar) {
			source = random[voice][2];
		}
		else {
			source = -1.0f + 2.0f*random[voice][2];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_NOISE) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*noise->tick();
		}
		else {
			source = noise->tick();
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_1) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 1);
		}
		else {
			source = lfos->waveform_sample(voice, 1);
		}	
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_1_SCALED) {
        if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 1))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = lfos->waveform_sample(voice, 1)*scale;
		}	
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_1TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_1TIMESAT) {
        if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_1TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 1);
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_2) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 2);
		}
		else {
			source = lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_2_SCALED) {    
        if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 2))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice)); 
			source = lfos->waveform_sample(voice, 2)*scale;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_2TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));	
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 2);	
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_2TIMESAT) {
        if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 2);
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_2TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_3) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 3);
		}
		else {
			source = lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_3_SCALED) {       
		if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 3))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = lfos->waveform_sample(voice, 3)*scale;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_3TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_3TIMESAT) {
        if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_LFO_3TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_1) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][0];
		}
		else {
			source = mod_env_storage[voice][0];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_1_SCALED) {       
        if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = mod_env_storage[voice][0]*scale;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_1TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_1TIMESAT) {
        if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_1TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][0];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_2) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][1];
		}
		else {
			source = mod_env_storage[voice][1];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_2_SCALED) {        
		if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = (0.5f + 0.5f*mod_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = mod_env_storage[voice][1]*scale;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_2TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_2TIMESAT) {
        if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_2TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][1];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_3) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][2];
		}
		else {
			source = mod_env_storage[voice][2];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_3_SCALED) {       
		if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][2])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = mod_env_storage[voice][2]*scale;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_3TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_3TIMESAT) {
        if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_MOD_ENV_3TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][2];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_1) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][0];
		}
		else {
			source = amp_env_storage[voice][0];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_1_SCALED) {       
		if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = (0.5f + 0.5f*amp_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = amp_env_storage[voice][0]*scale;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_1TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_1TIMESAT) {
        if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_1TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][0];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_2) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][1];
		}
		else {
			source = amp_env_storage[voice][1];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_2_SCALED) {        
		if (properties->row3_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = (0.5f + 0.5f*amp_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = amp_env_storage[voice][1]*scale;
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_2TIMESMW) {
        if (properties->row3_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_2TIMESAT) {
		if (properties->row3_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_ENV_2TIMESVEL) {
        if (properties->row3_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][1];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_SEQ_GATETIMESVEL) {
        if (properties->row3_unipolar) {
			source = seq_gate;
		}
		else {
			source = -1.0f + 2.0f*seq_gate;
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_SEQ_NOTE) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*seq_note;
		}
		else {
			source = seq_note;
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_CC_1) {
        if (properties->row3_unipolar) {
			source = seq_cc1[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc1[voice];
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_CC_2) {
        if (properties->row3_unipolar) {
			source = seq_cc2[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc2[voice];
		}
    }
    if (properties->row3_source_select == ROW3_SOURCE_SELECT_AMP_LEVEL) {
        TJBox_Float32 amp_level = -1.0f;
        for (int i = 0; i < NUM_VOICES; i++) {
            if (amp_env_storage[i][0] > amp_level) {
                amp_level = amp_env_storage[i][0];
            }
            if (amp_env_storage[i][1] > amp_level) {
                amp_level = amp_env_storage[i][1];
            }
        }
        if (properties->row3_unipolar) {
            source = 0.5f + 0.5f*amp_level;
        }
        else {
            source = amp_level;
        }
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_CV_IN_1) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_1_value;
		}
		else {
			source = properties->cv_in_1_value;
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_CV_IN_2) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_2_value;
		}
		else {
			source = properties->cv_in_2_value;
		}
    }
	if (properties->row3_source_select == ROW3_SOURCE_SELECT_CV_IN_3) {
        if (properties->row3_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_3_value;
		}
		else {
			source = properties->cv_in_3_value;
		}
    }
	return source;
}

TJBox_Float32 routing_t::row4_source(int voice) {
    TJBox_Float32 source = 0.0;
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_WHEEL) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->mod_wheel_with_cv_filtered;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_PITCH_BEND) {
        if (properties->row4_unipolar) {
			source = properties->pitch_bend_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AFTERTOUCH) {
		if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered;	
		}
		else {
			source = -1.0f + 2.0f*properties->aftertouch_with_cv_filtered;
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_KEYBOARD) {
		TJBox_Float32 source_note = note_number[voice]/127;
		if (properties->row4_unipolar) {
			source = source_note;
		}
		else {
			source = -1.0f + 2.0f*source_note;
		}
			
	}
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_VELOCITY) {
        if (properties->row4_unipolar) {
			source = velocity[voice]/127.0f;
		}
		else {
			source = -1.0f + 2.0f*velocity[voice]/127.0f;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_RANDOM) {
        if (properties->row4_unipolar) {
			source = random[voice][3];
		}
		else {
			source = -1.0f + 2.0f*random[voice][3];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_NOISE) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*noise->tick();
		}
		else {
			source = noise->tick();
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_1) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 1);
		}
		else {
			source = lfos->waveform_sample(voice, 1);
		}	
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_1_SCALED) {
        if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 1))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = lfos->waveform_sample(voice, 1)*scale;
		}	
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_1TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_1TIMESAT) {
        if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_1TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 1);
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_2) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 2);
		}
		else {
			source = lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_2_SCALED) {    
        if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 2))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice)); 
			source = lfos->waveform_sample(voice, 2)*scale;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_2TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));	
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 2);	
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_2TIMESAT) {
        if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 2);
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_2TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_3) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 3);
		}
		else {
			source = lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_3_SCALED) {       
		if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 3))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = lfos->waveform_sample(voice, 3)*scale;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_3TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_3TIMESAT) {
        if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_LFO_3TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_1) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][0];
		}
		else {
			source = mod_env_storage[voice][0];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_1_SCALED) {       
        if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = mod_env_storage[voice][0]*scale;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_1TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_1TIMESAT) {
        if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_1TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][0];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_2) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][1];
		}
		else {
			source = mod_env_storage[voice][1];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_2_SCALED) {        
		if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = (0.5f + 0.5f*mod_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = mod_env_storage[voice][1]*scale;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_2TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_2TIMESAT) {
        if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_2TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][1];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_3) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][2];
		}
		else {
			source = mod_env_storage[voice][2];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_3_SCALED) {       
		if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][2])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = mod_env_storage[voice][2]*scale;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_3TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_3TIMESAT) {
        if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_MOD_ENV_3TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][2];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_1) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][0];
		}
		else {
			source = amp_env_storage[voice][0];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_1_SCALED) {       
		if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = (0.5f + 0.5f*amp_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = amp_env_storage[voice][0]*scale;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_1TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_1TIMESAT) {
        if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_1TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][0];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_2) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][1];
		}
		else {
			source = amp_env_storage[voice][1];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_2_SCALED) {        
		if (properties->row4_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = (0.5f + 0.5f*amp_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = amp_env_storage[voice][1]*scale;
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_2TIMESMW) {
        if (properties->row4_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_2TIMESAT) {
		if (properties->row4_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_ENV_2TIMESVEL) {
        if (properties->row4_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][1];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_SEQ_GATETIMESVEL) {
        if (properties->row4_unipolar) {
			source = seq_gate;
		}
		else {
			source = -1.0f + 2.0f*seq_gate;
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_SEQ_NOTE) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*seq_note;
		}
		else {
			source = seq_note;
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_CC_1) {
        if (properties->row4_unipolar) {
			source = seq_cc1[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc1[voice];
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_CC_2) {
        if (properties->row4_unipolar) {
			source = seq_cc2[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc2[voice];
		}
    }
    if (properties->row4_source_select == ROW4_SOURCE_SELECT_AMP_LEVEL) {
        TJBox_Float32 amp_level = -1.0f;
        for (int i = 0; i < NUM_VOICES; i++) {
            if (amp_env_storage[i][0] > amp_level) {
                amp_level = amp_env_storage[i][0];
            }
            if (amp_env_storage[i][1] > amp_level) {
                amp_level = amp_env_storage[i][1];
            }
        }
        if (properties->row4_unipolar) {
            source = 0.5f + 0.5f*amp_level;
        }
        else {
            source = amp_level;
        }
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_CV_IN_1) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_1_value;
		}
		else {
			source = properties->cv_in_1_value;
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_CV_IN_2) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_2_value;
		}
		else {
			source = properties->cv_in_2_value;
		}
    }
	if (properties->row4_source_select == ROW4_SOURCE_SELECT_CV_IN_3) {
        if (properties->row4_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_3_value;
		}
		else {
			source = properties->cv_in_3_value;
		}
    }
	return source;
}

TJBox_Float32 routing_t::row5_source(int voice) {
    TJBox_Float32 source = 0.0;
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_WHEEL) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->mod_wheel_with_cv_filtered;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_PITCH_BEND) {
        if (properties->row5_unipolar) {
			source = properties->pitch_bend_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AFTERTOUCH) {
		if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered;	
		}
		else {
			source = -1.0f + 2.0f*properties->aftertouch_with_cv_filtered;
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_KEYBOARD) {
		TJBox_Float32 source_note = note_number[voice]/127;
		if (properties->row5_unipolar) {
			source = source_note;
		}
		else {
			source = -1.0f + 2.0f*source_note;
		}
			
	}
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_VELOCITY) {
        if (properties->row5_unipolar) {
			source = velocity[voice]/127.0f;
		}
		else {
			source = -1.0f + 2.0f*velocity[voice]/127.0f;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_RANDOM) {
        if (properties->row5_unipolar) {
			source = random[voice][4];
		}
		else {
			source = -1.0f + 2.0f*random[voice][4];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_NOISE) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*noise->tick();
		}
		else {
			source = noise->tick();
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_1) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 1);
		}
		else {
			source = lfos->waveform_sample(voice, 1);
		}	
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_1_SCALED) {
        if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 1))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = lfos->waveform_sample(voice, 1)*scale;
		}	
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_1TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_1TIMESAT) {
        if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_1TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 1);
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_2) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 2);
		}
		else {
			source = lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_2_SCALED) {    
        if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 2))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice)); 
			source = lfos->waveform_sample(voice, 2)*scale;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_2TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));	
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 2);	
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_2TIMESAT) {
        if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 2);
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_2TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_3) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 3);
		}
		else {
			source = lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_3_SCALED) {       
		if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 3))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = lfos->waveform_sample(voice, 3)*scale;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_3TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_3TIMESAT) {
        if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_LFO_3TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_1) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][0];
		}
		else {
			source = mod_env_storage[voice][0];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_1_SCALED) {       
        if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = mod_env_storage[voice][0]*scale;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_1TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_1TIMESAT) {
        if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_1TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][0];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_2) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][1];
		}
		else {
			source = mod_env_storage[voice][1];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_2_SCALED) {        
		if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = (0.5f + 0.5f*mod_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = mod_env_storage[voice][1]*scale;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_2TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_2TIMESAT) {
        if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_2TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][1];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_3) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][2];
		}
		else {
			source = mod_env_storage[voice][2];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_3_SCALED) {       
		if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][2])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = mod_env_storage[voice][2]*scale;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_3TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_3TIMESAT) {
        if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_MOD_ENV_3TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][2];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_1) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][0];
		}
		else {
			source = amp_env_storage[voice][0];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_1_SCALED) {       
		if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = (0.5f + 0.5f*amp_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = amp_env_storage[voice][0]*scale;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_1TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_1TIMESAT) {
        if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_1TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][0];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_2) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][1];
		}
		else {
			source = amp_env_storage[voice][1];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_2_SCALED) {        
		if (properties->row5_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = (0.5f + 0.5f*amp_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = amp_env_storage[voice][1]*scale;
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_2TIMESMW) {
        if (properties->row5_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_2TIMESAT) {
		if (properties->row5_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_ENV_2TIMESVEL) {
        if (properties->row5_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][1];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_SEQ_GATETIMESVEL) {
        if (properties->row5_unipolar) {
			source = seq_gate;
		}
		else {
			source = -1.0f + 2.0f*seq_gate;
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_SEQ_NOTE) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*seq_note;
		}
		else {
			source = seq_note;
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_CC_1) {
        if (properties->row5_unipolar) {
			source = seq_cc1[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc1[voice];
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_CC_2) {
        if (properties->row5_unipolar) {
			source = seq_cc2[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc2[voice];
		}
    }
    if (properties->row5_source_select == ROW5_SOURCE_SELECT_AMP_LEVEL) {
        TJBox_Float32 amp_level = -1.0f;
        for (int i = 0; i < NUM_VOICES; i++) {
            if (amp_env_storage[i][0] > amp_level) {
                amp_level = amp_env_storage[i][0];
            }
            if (amp_env_storage[i][1] > amp_level) {
                amp_level = amp_env_storage[i][1];
            }
        }
        if (properties->row5_unipolar) {
            source = 0.5f + 0.5f*amp_level;
        }
        else {
            source = amp_level;
        }
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_CV_IN_1) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_1_value;
		}
		else {
			source = properties->cv_in_1_value;
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_CV_IN_2) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_2_value;
		}
		else {
			source = properties->cv_in_2_value;
		}
    }
	if (properties->row5_source_select == ROW5_SOURCE_SELECT_CV_IN_3) {
        if (properties->row5_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_3_value;
		}
		else {
			source = properties->cv_in_3_value;
		}
    }
	return source;
}

TJBox_Float32 routing_t::row6_source(int voice) {
    TJBox_Float32 source = 0.0;
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_WHEEL) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->mod_wheel_with_cv_filtered;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_PITCH_BEND) {
        if (properties->row6_unipolar) {
			source = properties->pitch_bend_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AFTERTOUCH) {
		if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered;	
		}
		else {
			source = -1.0f + 2.0f*properties->aftertouch_with_cv_filtered;
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_KEYBOARD) {
		TJBox_Float32 source_note = note_number[voice]/127;
		if (properties->row6_unipolar) {
			source = source_note;
		}
		else {
			source = -1.0f + 2.0f*source_note;
		}
			
	}
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_VELOCITY) {
        if (properties->row6_unipolar) {
			source = velocity[voice]/127.0f;
		}
		else {
			source = -1.0f + 2.0f*velocity[voice]/127.0f;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_RANDOM) {
        if (properties->row6_unipolar) {
			source = random[voice][5];
		}
		else {
			source = -1.0f + 2.0f*random[voice][5];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_NOISE) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*noise->tick();
		}
		else {
			source = noise->tick();
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_1) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 1);
		}
		else {
			source = lfos->waveform_sample(voice, 1);
		}	
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_1_SCALED) {
        if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 1))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = lfos->waveform_sample(voice, 1)*scale;
		}	
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_1TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_1TIMESAT) {
        if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_1TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 1);
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_2) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 2);
		}
		else {
			source = lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_2_SCALED) {    
        if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 2))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice)); 
			source = lfos->waveform_sample(voice, 2)*scale;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_2TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));	
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 2);	
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_2TIMESAT) {
        if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 2);
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_2TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_3) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 3);
		}
		else {
			source = lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_3_SCALED) {       
		if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 3))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = lfos->waveform_sample(voice, 3)*scale;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_3TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_3TIMESAT) {
        if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_LFO_3TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_1) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][0];
		}
		else {
			source = mod_env_storage[voice][0];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_1_SCALED) {       
        if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = mod_env_storage[voice][0]*scale;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_1TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_1TIMESAT) {
        if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_1TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][0];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_2) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][1];
		}
		else {
			source = mod_env_storage[voice][1];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_2_SCALED) {        
		if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = (0.5f + 0.5f*mod_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = mod_env_storage[voice][1]*scale;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_2TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_2TIMESAT) {
        if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_2TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][1];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_3) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][2];
		}
		else {
			source = mod_env_storage[voice][2];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_3_SCALED) {       
		if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][2])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = mod_env_storage[voice][2]*scale;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_3TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_3TIMESAT) {
        if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_MOD_ENV_3TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][2];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_1) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][0];
		}
		else {
			source = amp_env_storage[voice][0];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_1_SCALED) {       
		if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = (0.5f + 0.5f*amp_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = amp_env_storage[voice][0]*scale;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_1TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_1TIMESAT) {
        if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_1TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][0];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_2) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][1];
		}
		else {
			source = amp_env_storage[voice][1];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_2_SCALED) {        
		if (properties->row6_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = (0.5f + 0.5f*amp_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = amp_env_storage[voice][1]*scale;
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_2TIMESMW) {
        if (properties->row6_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_2TIMESAT) {
		if (properties->row6_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_ENV_2TIMESVEL) {
        if (properties->row6_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][1];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_SEQ_GATETIMESVEL) {
        if (properties->row6_unipolar) {
			source = seq_gate;
		}
		else {
			source = -1.0f + 2.0f*seq_gate;
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_SEQ_NOTE) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*seq_note;
		}
		else {
			source = seq_note;
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_CC_1) {
        if (properties->row6_unipolar) {
			source = seq_cc1[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc1[voice];
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_CC_2) {
        if (properties->row6_unipolar) {
			source = seq_cc2[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc2[voice];
		}
    }
    if (properties->row6_source_select == ROW6_SOURCE_SELECT_AMP_LEVEL) {
        TJBox_Float32 amp_level = -1.0f;
        for (int i = 0; i < NUM_VOICES; i++) {
            if (amp_env_storage[i][0] > amp_level) {
                amp_level = amp_env_storage[i][0];
            }
            if (amp_env_storage[i][1] > amp_level) {
                amp_level = amp_env_storage[i][1];
            }
        }
        if (properties->row6_unipolar) {
            source = 0.5f + 0.5f*amp_level;
        }
        else {
            source = amp_level;
        }
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_CV_IN_1) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_1_value;
		}
		else {
			source = properties->cv_in_1_value;
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_CV_IN_2) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_2_value;
		}
		else {
			source = properties->cv_in_2_value;
		}
    }
	if (properties->row6_source_select == ROW6_SOURCE_SELECT_CV_IN_3) {
        if (properties->row6_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_3_value;
		}
		else {
			source = properties->cv_in_3_value;
		}
    }
	return source;
}

// %END_GENERATE%

TJBox_Float32 routing_t::lfo_1_scale(int voice) {
    if (properties->lfo1_scale == LFO1_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->lfo1_scale == LFO1_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->lfo1_scale == LFO1_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->lfo1_scale == LFO1_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->lfo1_scale == LFO1_SCALE_RANDOM) {
        return random[voice][0];
    }
    if (properties->lfo1_scale == LFO1_SCALE_M1_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][0];
    }
    if (properties->lfo1_scale == LFO1_SCALE_M2_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][1];
    }
    if (properties->lfo1_scale == LFO1_SCALE_M3_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][2];
    }
    if (properties->lfo1_scale == LFO1_SCALE_A1_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][0];
    }
    if (properties->lfo1_scale == LFO1_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->lfo1_scale == LFO1_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->lfo1_scale == LFO1_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

TJBox_Float32 routing_t::lfo_2_scale(int voice) {
    if (properties->lfo2_scale == LFO2_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->lfo2_scale == LFO2_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->lfo2_scale == LFO2_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->lfo2_scale == LFO2_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->lfo2_scale == LFO2_SCALE_RANDOM) {
        return random[voice][1];
    }
    if (properties->lfo2_scale == LFO2_SCALE_M1_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][0];
    }
    if (properties->lfo2_scale == LFO2_SCALE_M2_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][1];
    }
    if (properties->lfo2_scale == LFO2_SCALE_M3_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][2];
    }
    if (properties->lfo2_scale == LFO2_SCALE_A1_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][0];
    }
    if (properties->lfo2_scale == LFO2_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->lfo2_scale == LFO2_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->lfo2_scale == LFO2_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

TJBox_Float32 routing_t::lfo_3_scale(int voice) {
    if (properties->lfo3_scale == LFO3_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->lfo3_scale == LFO3_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->lfo3_scale == LFO3_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->lfo3_scale == LFO3_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->lfo3_scale == LFO3_SCALE_RANDOM) {
        return random[voice][2];
    }
    if (properties->lfo3_scale == LFO3_SCALE_M1_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][0];
    }
    if (properties->lfo3_scale == LFO3_SCALE_M2_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][1];
    }
    if (properties->lfo3_scale == LFO3_SCALE_M3_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][2];
    }
    if (properties->lfo3_scale == LFO3_SCALE_A1_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][0];
    }
    if (properties->lfo3_scale == LFO3_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->lfo3_scale == LFO3_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->lfo3_scale == LFO3_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

TJBox_Float32 routing_t::mod_env1_scale(int voice) {
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_RANDOM) {
        return random[voice][0];
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_M2_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][1];
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_M3_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][2];
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_A1_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][0];
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->mod_env1_scale == MOD_ENV1_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

TJBox_Float32 routing_t::mod_env2_scale(int voice) {
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_RANDOM) {
        return random[voice][1];
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_M1_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][0];
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_M3_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][2];
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_A1_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][0];
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->mod_env2_scale == MOD_ENV2_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

TJBox_Float32 routing_t::mod_env3_scale(int voice) {
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_RANDOM) {
        return random[voice][2];
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_M1_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][0];
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_M2_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][1];
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_A1_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][0];
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->mod_env3_scale == MOD_ENV3_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

TJBox_Float32 routing_t::amp_env1_scale(int voice) {
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_RANDOM) {
        return random[voice][3];
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_M1_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][0];
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_M2_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][1];
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_M3_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][2];
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->amp_env1_scale == AMP_ENV1_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

TJBox_Float32 routing_t::amp_env2_scale(int voice) {
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_MOD_WHEEL) {
        return properties->mod_wheel_with_cv_filtered;
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_VELOCITY) {
        return velocity[voice]/127.0f;
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_A_TOUCH) {
        return properties->aftertouch_with_cv_filtered;
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_KEYBOARD) {
        TJBox_Float32 scale_note = (note_number[voice] - 16)/95;
        if (scale_note > 1.0f) {
            scale_note = 1.0f;
        }
        else if (scale_note < 0.0) {
            scale_note = 0.0;
        }
        return scale_note;
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_RANDOM) {
        return random[voice][4];
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_M1_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][0];
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_M2_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][1];
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_M3_ENV) {
        return 0.5f + 0.5f*mod_env_storage[voice][2];
    }
    if (properties->amp_env2_scale == AMP_ENV1_SCALE_A2_ENV) {
        return 0.5f + 0.5f*amp_env_storage[voice][1];
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_CC_1) {
        return seq_cc1[voice];
    }
    if (properties->amp_env2_scale == AMP_ENV2_SCALE_CC_2) {
        return seq_cc2[voice];
    }
    return 1.0f;
}

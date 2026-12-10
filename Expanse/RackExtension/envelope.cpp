#include <math.h>
#include <stdlib.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "packed.h"
#include "dsp.h"
#include "simd.h"
#include "lfos.h"
#include "routing.h"
#include "envelope.h"

envelope_t::envelope_t(data_t const *const properties_init, routing_t *const routing_init, int id_init) : id(id_init), properties(properties_init), routing(routing_init) {
	waveform_counter = 0;
	properties_counter = 0;
	output = 0.0;
	output_filtered = 0.0;
	iir_new_amount = 0.5f;
	waveform = 0.0;
	phase = 4;
	stage_number = 0;
	now = 0.0;
	stage_fraction = 0.0;
	held_prev = false;
	my_init_level = 0.0;
	next_init_level = 0.0;
	curve_prev = 0.0;
	exp_c_prev = 0.0;
	exp_neg_c_prev = 0.0;
	start_time_prev = 0.0;
	exp_opt = 0.0;
	now_prev = 0.0;
	my_sustain_level = 0.0;
	for (int i = 0; i < 4; i++) {
		time_values[i] = 0.0;
	}
	properties_level_0 = 0.0;
	properties_level_1 = 0.0;
	properties_level_2 = 0.0;
	properties_level_3 = 0.0;
	properties_level_4 = 0.0;
	properties_time_1_value = 1.0f;
	properties_time_2_value = 1.0f;
	properties_time_3_value = 1.0f;
	properties_time_4_value = 1.0f;
	properties_time_1_synced = 1;
	properties_time_2_synced = 1;
	properties_time_3_synced = 1;
	properties_time_4_synced = 1;
	properties_curve_1_value = 0.5f;
	properties_curve_2_value = 0.5f;
	properties_curve_3_value = 0.5f;
	properties_curve_4_value = 0.5f;
	properties_sustain_stage_value = 2;
	properties_end_stage_value = 3;
	properties_time_mode = 1;
	properties_loop_mode = 0;
	properties_loop_sync = 0;
    properties_loop_start = 0;
    properties_loop_end = 0;
	incr_mod_value = 0.0;
    incr_mod_connected = false;
    my_rand = new my_rand_t();
    my_rand->seed(id);
	mod_env1_mode_prev = -1;
	mod_env2_mode_prev = -1;
	mod_env3_mode_prev = -1;
	amp_env1_mode_prev = -1;
	amp_env2_mode_prev = -1;
}

inline void envelope_t::unpack_points(const char *points) {
    int i = 0;
    int j = 0;
    while (true) {
        draw_x[i] = ascii2num(points + j);
        j += 8;
        draw_y[i] = ascii2num(points + j);
        j += 8;
        draw_curve[i] = ascii2num(points + j);
        draw_curve[i] = MOD_ENV1_CURVE1_MIN + (MOD_ENV1_CURVE1_MAX - MOD_ENV1_CURVE1_MIN)*draw_curve[i];
        draw_curve[i] *= 2.5;
        j += 8;
        i++;
        if (points[j] == 0) {
            break;
        }
    }
    num_draw_points = i;
}

inline void envelope_t::refresh_properties(void) {
    switch (id) {
		case ID_MOD1:
			properties_level_0 = properties->mod_env1_level0;
			properties_level_1 = properties->mod_env1_level1;
			properties_level_2 = properties->mod_env1_level2;
			properties_level_3 = properties->mod_env1_level3;
			properties_level_4 = properties->mod_env1_level4;
			properties_time_1_value = properties->mod_env1_time1_sec_value;
			properties_time_2_value = properties->mod_env1_time2_sec_value;
			properties_time_3_value = properties->mod_env1_time3_sec_value;
			properties_time_4_value = properties->mod_env1_time4_sec_value;
			properties_loop_mode = properties->mod_env1_loop;
            properties_curve_1_value = properties->mod_env1_curve1_value;
            properties_curve_2_value = properties->mod_env1_curve2_value;
            properties_curve_3_value = properties->mod_env1_curve3_value;
            properties_curve_4_value = properties->mod_env1_curve4_value;
            properties_time_1_synced = properties->mod_env1_time1_div;
            properties_time_2_synced = properties->mod_env1_time2_div;
            properties_time_3_synced = properties->mod_env1_time3_div;
            properties_time_4_synced = properties->mod_env1_time4_div;
			properties_sustain_stage_value = properties->mod_env1_mode;
            properties_end_stage_value = 4;
            properties_time_mode = properties->mod_env1_units;
            properties_loop_sync = properties->mod_env1_loop - 3;
            properties_loop_start = properties->mod_env1_loop_start_value;
            properties_loop_end = properties->mod_env1_loop_end_value;
            properties_mode = properties->mod_env1_mode;
            if (properties_mode == MOD_ENV1_MODE_EDITOR) {
                unpack_points(properties->mod_env1_draw_points);
                properties_draw_time_synced = properties->mod_env1_draw_time_div;
                properties_draw_time_value = properties->mod_env1_draw_time_sec_value;
                properties_loop_start = properties->mod_env1_draw_loop_start_value+1;
                properties_loop_end = properties->mod_env1_draw_loop_end_value+1;
                properties_sustain_stage_value = properties->mod_env1_draw_sustain_stage_value;
                properties_end_stage_value = num_draw_points-1;
            }
            break;
        case ID_MOD2:
            properties_level_0 = properties->mod_env2_level0;
            properties_level_1 = properties->mod_env2_level1;
            properties_level_2 = properties->mod_env2_level2;
            properties_level_3 = properties->mod_env2_level3;
            properties_level_4 = properties->mod_env2_level4;
            properties_time_1_value = properties->mod_env2_time1_sec_value;
            properties_time_2_value = properties->mod_env2_time2_sec_value;
            properties_time_3_value = properties->mod_env2_time3_sec_value;
            properties_time_4_value = properties->mod_env2_time4_sec_value;
            properties_loop_mode = properties->mod_env2_loop;
            properties_curve_1_value = properties->mod_env2_curve1_value;
            properties_curve_2_value = properties->mod_env2_curve2_value;
            properties_curve_3_value = properties->mod_env2_curve3_value;
            properties_curve_4_value = properties->mod_env2_curve4_value;
            properties_time_1_synced = properties->mod_env2_time1_div;
            properties_time_2_synced = properties->mod_env2_time2_div;
            properties_time_3_synced = properties->mod_env2_time3_div;
            properties_time_4_synced = properties->mod_env2_time4_div;
            properties_sustain_stage_value = properties->mod_env2_mode;
            properties_end_stage_value = 4;
            properties_time_mode = properties->mod_env2_units;
            properties_loop_sync = properties->mod_env2_loop - 3;
            properties_loop_start = properties->mod_env2_loop_start_value;
            properties_loop_end = properties->mod_env2_loop_end_value;
            properties_mode = properties->mod_env2_mode;
            if (properties_mode == MOD_ENV2_MODE_EDITOR) {
                unpack_points(properties->mod_env2_draw_points);
                properties_draw_time_synced = properties->mod_env2_draw_time_div;
                properties_draw_time_value = properties->mod_env2_draw_time_sec_value;
                properties_loop_start = properties->mod_env2_draw_loop_start_value+1;
                properties_loop_end = properties->mod_env2_draw_loop_end_value+1;
                properties_sustain_stage_value = properties->mod_env2_draw_sustain_stage_value;
                properties_end_stage_value = num_draw_points-1;
            }
            break;
        case ID_MOD3:
            properties_level_0 = properties->mod_env3_level0;
            properties_level_1 = properties->mod_env3_level1;
            properties_level_2 = properties->mod_env3_level2;
            properties_level_3 = properties->mod_env3_level3;
            properties_level_4 = properties->mod_env3_level4;
            properties_time_1_value = properties->mod_env3_time1_sec_value;
            properties_time_2_value = properties->mod_env3_time2_sec_value;
            properties_time_3_value = properties->mod_env3_time3_sec_value;
            properties_time_4_value = properties->mod_env3_time4_sec_value;
            properties_loop_mode = properties->mod_env3_loop;
            properties_curve_1_value = properties->mod_env3_curve1_value;
            properties_curve_2_value = properties->mod_env3_curve2_value;
            properties_curve_3_value = properties->mod_env3_curve3_value;
            properties_curve_4_value = properties->mod_env2_curve4_value;
            properties_time_1_synced = properties->mod_env3_time1_div;
            properties_time_2_synced = properties->mod_env3_time2_div;
            properties_time_3_synced = properties->mod_env3_time3_div;
            properties_time_4_synced = properties->mod_env3_time4_div;
            properties_sustain_stage_value = properties->mod_env3_mode;
            properties_end_stage_value = 4;
            properties_time_mode = properties->mod_env3_units;
            properties_loop_sync = properties->mod_env3_loop - 3;
            properties_loop_start = properties->mod_env3_loop_start_value;
            properties_loop_end = properties->mod_env3_loop_end_value;
            properties_mode = properties->mod_env3_mode;
            if (properties_mode == MOD_ENV3_MODE_EDITOR) {
                unpack_points(properties->mod_env3_draw_points);
                properties_draw_time_synced = properties->mod_env3_draw_time_div;
                properties_draw_time_value = properties->mod_env3_draw_time_sec_value;
                properties_loop_start = properties->mod_env3_draw_loop_start_value+1;
                properties_loop_end = properties->mod_env3_draw_loop_end_value+1;
                properties_sustain_stage_value = properties->mod_env3_draw_sustain_stage_value;
                properties_end_stage_value = num_draw_points-1;
            }
            break;
        case ID_AMP1:
            properties_level_0 = properties->amp_env1_level0;
            properties_level_1 = properties->amp_env1_level1;
            properties_level_2 = properties->amp_env1_level2;
            properties_level_3 = properties->amp_env1_level3;
            properties_level_4 = properties->amp_env1_level4;
            properties_time_1_value = properties->amp_env1_time1_sec_value;
            properties_time_2_value = properties->amp_env1_time2_sec_value;
            properties_time_3_value = properties->amp_env1_time3_sec_value;
            properties_time_4_value = properties->amp_env1_time4_sec_value;
            properties_loop_mode = properties->amp_env1_loop;
            properties_curve_1_value = properties->amp_env1_curve1_value;
            properties_curve_2_value = properties->amp_env1_curve2_value;
            properties_curve_3_value = properties->amp_env1_curve3_value;
            properties_curve_4_value = properties->mod_env2_curve4_value;
            properties_time_1_synced = properties->amp_env1_time1_div;
            properties_time_2_synced = properties->amp_env1_time2_div;
            properties_time_3_synced = properties->amp_env1_time3_div;
            properties_time_4_synced = properties->amp_env1_time4_div;
            properties_sustain_stage_value = properties->amp_env1_mode;
            properties_end_stage_value = 4;
            properties_time_mode = properties->amp_env1_units;
            properties_loop_sync = properties->amp_env1_loop - 3;
            properties_loop_start = properties->amp_env1_loop_start_value;
            properties_loop_end = properties->amp_env1_loop_end_value;
            properties_mode = properties->amp_env1_mode;
            if (properties_mode == AMP_ENV1_MODE_EDITOR) {
                unpack_points(properties->amp_env1_draw_points);
                properties_draw_time_synced = properties->amp_env1_draw_time_div;
                properties_draw_time_value = properties->amp_env1_draw_time_sec_value;
                properties_loop_start = properties->amp_env1_draw_loop_start_value+1;
                properties_loop_end = properties->amp_env1_draw_loop_end_value+1;
                properties_sustain_stage_value = properties->amp_env1_draw_sustain_stage_value;
                properties_end_stage_value = num_draw_points-1;
            }
            break;
        case ID_AMP2:
            properties_level_0 = properties->amp_env2_level0;
            properties_level_1 = properties->amp_env2_level1;
            properties_level_2 = properties->amp_env2_level2;
            properties_level_3 = properties->amp_env2_level3;
            properties_level_4 = properties->amp_env2_level4;
            properties_time_1_value = properties->amp_env2_time1_sec_value;
            properties_time_2_value = properties->amp_env2_time2_sec_value;
            properties_time_3_value = properties->amp_env2_time3_sec_value;
            properties_time_4_value = properties->amp_env2_time4_sec_value;
            properties_loop_mode = properties->amp_env2_loop;
            properties_curve_1_value = properties->amp_env2_curve1_value;
            properties_curve_2_value = properties->amp_env2_curve2_value;
            properties_curve_3_value = properties->amp_env2_curve3_value;
            properties_curve_4_value = properties->mod_env2_curve4_value;
            properties_time_1_synced = properties->amp_env2_time1_div;
            properties_time_2_synced = properties->amp_env2_time2_div;
            properties_time_3_synced = properties->amp_env2_time3_div;
            properties_time_4_synced = properties->amp_env2_time4_div;
            properties_sustain_stage_value = properties->amp_env2_mode;
            properties_end_stage_value = 4;
            properties_time_mode = properties->amp_env2_units;
            properties_loop_sync = properties->amp_env2_loop - 3;
            properties_loop_start = properties->amp_env2_loop_start_value;
            properties_loop_end = properties->amp_env2_loop_end_value;
            properties_mode = properties->amp_env2_mode;
            if (properties_mode == AMP_ENV2_MODE_EDITOR) {
                unpack_points(properties->amp_env2_draw_points);
                properties_draw_time_synced = properties->amp_env2_draw_time_div;
                properties_draw_time_value = properties->amp_env2_draw_time_sec_value;
                properties_loop_start = properties->amp_env2_draw_loop_start_value+1;
                properties_loop_end = properties->amp_env2_draw_loop_end_value+1;
                properties_sustain_stage_value = properties->amp_env2_draw_sustain_stage_value;
                properties_end_stage_value = num_draw_points-1;
            }
            break;
        case ID_OSC1:
            properties_mode = MOD_ENV1_MODE_EDITOR;
            properties_loop_mode = MOD_ENV1_LOOP_OFF;
            unpack_points(properties->osc1_eq_draw_points);
            properties_sustain_stage_value = 100;
            properties_draw_time_value = (TJBox_Float32)SPECTRUM_SIZE/INTERNAL_SAMPLE_RATE;
            properties_time_mode = MOD_ENV1_UNITS_SEC;
            break;
        case ID_OSC2:
            properties_mode = MOD_ENV1_MODE_EDITOR;
            properties_loop_mode = MOD_ENV1_LOOP_OFF;
            unpack_points(properties->osc2_eq_draw_points);
            properties_sustain_stage_value = 100;
            properties_draw_time_value = (TJBox_Float32)SPECTRUM_SIZE/INTERNAL_SAMPLE_RATE;
            properties_time_mode = MOD_ENV1_UNITS_SEC;
            break;
        case ID_OSC3:
            properties_mode = MOD_ENV1_MODE_EDITOR;
            properties_loop_mode = MOD_ENV1_LOOP_OFF;
            unpack_points(properties->osc3_eq_draw_points);
            properties_sustain_stage_value = 100;
            properties_draw_time_value = (TJBox_Float32)SPECTRUM_SIZE/INTERNAL_SAMPLE_RATE;
            properties_time_mode = MOD_ENV1_UNITS_SEC;
            break;
        case ID_OSC4:
            properties_mode = MOD_ENV1_MODE_EDITOR;
            properties_loop_mode = MOD_ENV1_LOOP_OFF;
            unpack_points(properties->osc4_eq_draw_points);
            properties_sustain_stage_value = 100;
            properties_draw_time_value = (TJBox_Float32)SPECTRUM_SIZE/INTERNAL_SAMPLE_RATE;
            properties_time_mode = MOD_ENV1_UNITS_SEC;
            break;
    }
}

inline TJBox_Float32 envelope_t::get_time_synced(int time_synced) {
	TJBox_Float32 time = 0.0;
	TJBox_Float32 bar = 4*60/properties->tempo;
	//properties->tempo;
	switch (time_synced) {
		case MOD_ENV1_TIME1_DIV_0:
			time = 0.0;
			break;
		case MOD_ENV1_TIME1_DIV_1_128:
			time = bar/128;
			break;
		case MOD_ENV1_TIME1_DIV_1_64:
			time = bar/64;
			break;
		case MOD_ENV1_TIME1_DIV_1_32:
			time = bar/32;
			break;
		case MOD_ENV1_TIME1_DIV_1_16T:
			time = bar/24;
			break;
		case MOD_ENV1_TIME1_DIV_1_16:
			time = bar/16;
			break;
		case MOD_ENV1_TIME1_DIV_1_8T:
			time = bar/12;
			break;
        case MOD_ENV1_TIME1_DIV_3_32:
            time = 3*bar/32;
            break;
		case MOD_ENV1_TIME1_DIV_1_8:
			time = bar/8;
			break;
		case MOD_ENV1_TIME1_DIV_1_4T:
			time = bar/6;
			break;
		case MOD_ENV1_TIME1_DIV_3_16:
			time = 3*bar/16;
			break;
		case MOD_ENV1_TIME1_DIV_1_4:
			time = bar/4;
			break;
		case MOD_ENV1_TIME1_DIV_3_8:
			time = 3*bar/8;
			break;
		case MOD_ENV1_TIME1_DIV_1_2:
			time = bar/2;
			break;
		case MOD_ENV1_TIME1_DIV_3_4:
			time = 3*bar/4;
			break;
		case MOD_ENV1_TIME1_DIV_4_4:
			time = 4*bar/4;
			break;
		case MOD_ENV1_TIME1_DIV_5_4:
			time = 5*bar/4;
			break;
		case MOD_ENV1_TIME1_DIV_3_2:
			time = 3*bar/2;
			break;
		case MOD_ENV1_TIME1_DIV_7_4:
			time = 7*bar/4;
			break;
		case MOD_ENV1_TIME1_DIV_8_4:
			time = 8*bar/4;
			break;
		case MOD_ENV1_TIME1_DIV_12_4:
			time = 12*bar/4;
			break;
		case MOD_ENV1_TIME1_DIV_16_4:
			time = 16*bar/4;
			break;
        case MOD_ENV1_TIME1_DIV_32_4:
            time = 32*bar/4;
            break;
        case MOD_ENV1_TIME1_DIV_64_4:
            time = 64*bar/4;
            break;
	}
	return time;
}

inline TJBox_Float32 envelope_t::get_loop_time(int setting) {
	TJBox_Float32 time = 0.0;
	TJBox_Float32 bar = 4*60/properties->tempo;
	//properties->tempo;
	switch (setting) {
		case MOD_ENV1_LOOP_OFF:
			time = 0.0;
			break;
		case MOD_ENV1_LOOP_RESET:
			time = 0.0;
			break;
        case MOD_ENV1_LOOP_LFO:
            time = 0.0;
            break;
        case MOD_ENV1_LOOP_ALR:
            time = 0.0;
            break;
		case MOD_ENV1_LOOP_1_128:
			time = bar/128;
			break;
		case MOD_ENV1_LOOP_1_64:
			time = bar/64;
			break;
		case MOD_ENV1_LOOP_1_32:
			time = bar/32;
			break;
		case MOD_ENV1_LOOP_1_16T:
			time = bar/24;
			break;
		case MOD_ENV1_LOOP_1_16:
			time = bar/16;
			break;
		case MOD_ENV1_LOOP_1_8T:
			time = bar/12;
			break;
        case MOD_ENV1_LOOP_3_32:
            time = 3*bar/32;
            break;
		case MOD_ENV1_LOOP_1_8:
			time = bar/8;
			break;
		case MOD_ENV1_LOOP_1_4T:
			time = bar/6;
			break;
		case MOD_ENV1_LOOP_3_16:
			time = 3*bar/16;
			break;
		case MOD_ENV1_LOOP_1_4:
			time = bar/4;
			break;
		case MOD_ENV1_LOOP_3_8:
			time = 3*bar/8;
			break;
		case MOD_ENV1_LOOP_1_2:
			time = bar/2;
			break;
		case MOD_ENV1_LOOP_3_4:
			time = 3*bar/4;
			break;
		case MOD_ENV1_LOOP_4_4:
			time = 4*bar/4;
			break;
		case MOD_ENV1_LOOP_5_4:
			time = 5*bar/4;
			break;
		case MOD_ENV1_LOOP_3_2:
			time = 3*bar/2;
			break;
		case MOD_ENV1_LOOP_7_4:
			time = 7*bar/4;
			break;
		case MOD_ENV1_LOOP_8_4:
			time = 8*bar/4;
			break;
		case MOD_ENV1_LOOP_12_4:
			time = 12*bar/4;
			break;
		case MOD_ENV1_LOOP_16_4:
			time = 16*bar/4;
			break;
        case MOD_ENV1_LOOP_32_4:
            time = 32*bar/4;
            break;
        case MOD_ENV1_LOOP_64_4:
            time = 64*bar/4;
            break;
	}
	return time;
}

inline void envelope_t::get_time_values(void) {
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        TJBox_Float32 total_time = 0;
        if (properties_time_mode == MOD_ENV1_UNITS_DIV) {
            total_time = get_time_synced(properties_draw_time_synced);
        }
        else {
            total_time = properties_draw_time_value;
        }
        TJBox_Float32 time_prev = 0;
        for (int i = 0; i < num_draw_points; i++) {
            TJBox_Float32 time_cur = draw_x[i]*total_time;
            time_values[i] = time_cur - time_prev;
            time_prev = time_cur;
        }
    }
    else {
        if (properties_time_mode == MOD_ENV1_UNITS_DIV) {
            time_values[0] = get_time_synced(properties_time_1_synced);
            time_values[1] = get_time_synced(properties_time_2_synced);
            time_values[2] = get_time_synced(properties_time_3_synced);
            time_values[3] = get_time_synced(properties_time_4_synced);
        }
        else {
            time_values[0] = properties_time_1_value;
            time_values[1] = properties_time_2_value;
            time_values[2] = properties_time_3_value;
            time_values[3] = properties_time_4_value;
        }
    }
}

inline TJBox_Float32 envelope_t::end_time_lookup(void) {
    int num_stages = 4;
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        num_stages = num_draw_points;
    }
    TJBox_Float32 end_time = 0.0;
    for (int i = 0; i < num_stages; i++) {
        end_time += time_values[i];
        if (now < end_time) {
            return end_time;
        }
    }
    return -1.0;
}

inline TJBox_Float32 envelope_t::end_time_lookup(int stage) {
    int num_stages = 4;
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        num_stages = num_draw_points;
    }
    if (stage == 0) {
        return 0.0;
    }
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < num_stages; i++) {
		end_time += time_values[i];
		if (stage == i+1) {
			return end_time;
		}
	}
	return end_time;
}

inline TJBox_Float32 envelope_t::start_time_lookup(void) {
    int num_stages = 4;
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        num_stages = num_draw_points;
    }
	TJBox_Float32 start_time = 0.0;
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < num_stages; i++) {
		end_time += time_values[i];
		if (now < end_time) {
			return start_time;
		}
		start_time = end_time;
	}
	return -1.0;
}

inline TJBox_Float32 envelope_t::start_time_lookup(int stage) {
    int num_stages = 4;
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        num_stages = num_draw_points;
    }
	TJBox_Float32 start_time = 0.0;
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < num_stages; i++) {
		end_time += time_values[i];
		if (stage == i+1) {
			return start_time;
		}
		start_time = end_time;
	}
	return -1.0;
}

inline int envelope_t::stage_lookup() {
    int num_stages = 4;
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        num_stages = num_draw_points;
    }
	TJBox_Float32 end_time = 0.0;
	for (int i = 0; i < num_stages; i++) {
		end_time += time_values[i];
		if (now < end_time) {
			return i+1;
		}
	}
	return -1;
}

inline TJBox_Float32 envelope_t::start_level_lookup(int stage) {
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        if (stage > 0) {
            return 100*draw_y[stage-1];
        }
        else {
            return 100*draw_y[0];
        }
    }
    else {
        switch (stage) {
            case 5:
                return 100*properties_level_4;
            case 4:
                return 100*properties_level_3;
            case 3:
                return 100*properties_level_2;
            case 2:
                return 100*properties_level_1;
            case 1:
                return 100*properties_level_0;
        }
    }
	return 0.0;
}

inline TJBox_Float32 envelope_t::finish_level_lookup(int stage) {
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        if (stage >= num_draw_points) {
            return 100*draw_y[num_draw_points-1];
        }
        else {
            return 100*draw_y[stage];
        }
    }
    else {
        TJBox_Float32 finish_levels[5];
        finish_levels[0] = 100*properties_level_0;
        finish_levels[1] = 100*properties_level_1;
        finish_levels[2] = 100*properties_level_2;
        finish_levels[3] = 100*properties_level_3;
        finish_levels[4] = 100*properties_level_4;
        return finish_levels[stage];
    }
}

inline TJBox_Float32 envelope_t::waveform_lookup(TJBox_Float32 sustain_level, TJBox_Float32 init_level) {
	TJBox_Float32 value = 0.0;
	TJBox_Float32 start_time = 0.0;
	TJBox_Float32 end_time = 0.0;
	TJBox_Float32 start_level = 0.0;
	TJBox_Float32 end_level = 0.0;
	TJBox_Float32 curve = 0;
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        bool found = false;
        for (int i = 0; i <= num_draw_points; i++) {
            if (!found && now < end_time) {
                // stage 1
                curve = draw_curve[i-1];
                found = true;
            }
            else if (!found && i < num_draw_points) {
                start_time = end_time;
                end_time += time_values[i];
                if (sustain_level >= 0 && properties_sustain_stage_value == i) {
                    start_level = sustain_level;
                }
                else {
                    start_level = start_level_lookup(i);
                }
                end_level = 100*draw_y[i];
            }
            if (found) {
                break;
            }
        }
        if (!found) {
            return 0.01f*finish_level_lookup(num_draw_points-1);
        }
    }
    else {
        bool found = false;
        if (!found && now < end_time) {
            // stage 0
            //curve = properties_curve_0_value;
            //found = true;
        }
        else if (!found) {
            // try stage 1
            start_time = end_time;
            end_time += time_values[0];
            if (init_level != -1) {
                start_level = init_level;
            }
            else {
                start_level = start_level_lookup(1);
            }
            end_level = 100*properties_level_1;
        }
        if (!found && now < end_time) {
            // stage 1
            curve = properties_curve_1_value;
            found = true;
        }
        else if (!found) {
            // try stage 2
            start_time = end_time;
            end_time += time_values[1];
            if (sustain_level >= 0 && properties_sustain_stage_value == 1 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/) {
                start_level = sustain_level;
            }
            else {
                start_level = start_level_lookup(2);
            }
            end_level = 100*properties_level_2;
        }
        if (!found && now < end_time) {
            // stage 2
            curve = properties_curve_2_value;
            found = true;
        }
        else if (!found) {
            // try stage 3
            start_time = end_time;
            end_time += time_values[2];
            if (sustain_level >= 0 && properties_sustain_stage_value == 2 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/) {
                start_level = sustain_level;
            }
            else {
                start_level = start_level_lookup(3);
            }
            end_level = 100*properties_level_3;
        }
        if (!found && now < end_time) {
            // stage 3
            curve = properties_curve_3_value;
            found = true;
        }
        else if (!found) {
            // try stage 4
            start_time = end_time;
            end_time += time_values[3];
            if (sustain_level >= 0 && properties_sustain_stage_value == 3 && true/*properties->attack_mode == ATTACK_MODE_ADAPTIVE*/) {
                start_level = sustain_level;
            }
            else {
                start_level = start_level_lookup(4);
            }
            end_level = 100*properties_level_4;
        }
        if (!found && now < end_time) {
            // stage 4
            curve = properties_curve_4_value;
            //found = true;
        }
        else if (!found) {
            // beyond stage 4
            return 0.01f*end_level;
        }
    }
	if (curve < 0.1 && curve > -0.1) {
		// linear curve
		value = 0.01f*(start_level + (end_level - start_level)*(now - start_time)/(end_time - start_time));
	}
	else if (curve < 0.0) {
		// down curve
		TJBox_Float32 c = -curve/5.0f;
		TJBox_Float32 exp_c;
		//bool curve_change = false;
		if (curve == curve_prev) {
			exp_c = exp_c_prev;
		}
		else {
			exp_c = expf(c);
			exp_c_prev = exp_c;
			curve_prev = curve;
			//curve_change = true;
		}
		//if (true || start_time != start_time_prev || exp_opt == 0.0 || curve_change) {
			TJBox_Float32 t = now - start_time;
			exp_opt = expf(t*c/(end_time - start_time));
			start_time_prev = start_time;
		//}
		//else {
		//	// mathworld.wolfram.com/ExponentialGrowth.html
		//	TJBox_Float32 lambda = c/(end_time - start_time);
		//	TJBox_Float32 dt = now - now_prev;
		//	TJBox_Float32 dN = lambda*exp_opt*dt;
		//	exp_opt += dN;
		//}
		value = 0.01f*(start_level + (end_level - start_level)*(exp_opt - 1.0f)/(exp_c - 1.0f));
		now_prev = now;
	}
	else {
		// up curve
		TJBox_Float32 c = curve/5.0f;
		TJBox_Float32 exp_neg_c;
		//bool curve_change = false;
		if (curve == curve_prev) {
			exp_neg_c = exp_neg_c_prev;
		}
		else {
			exp_neg_c = expf(-c);
			exp_neg_c_prev = exp_neg_c;
			curve_prev = curve;
			//curve_change = true;
		}
		//if (true || start_time != start_time_prev || exp_opt == 0.0 || curve_change) {
			TJBox_Float32 t = now - start_time;
			exp_opt = expf(-t*c/(end_time - start_time));
			start_time_prev = start_time;
		//}
		//else {
		//	// mathworld.wolfram.com/ExponentialGrowth.html
		//	TJBox_Float32 lambda = -c/(end_time - start_time);
		//	TJBox_Float32 dt = now - now_prev;
		//	TJBox_Float32 dN = lambda*exp_opt*dt;
		//	exp_opt += dN;
		//}
		TJBox_Float32 end_val = exp_neg_c;
		value = 0.01f*(end_level + (start_level - end_level)*(exp_opt - end_val)/(1.0f - end_val));
		now_prev = now;
	}
	return value;
}

void envelope_t::reset(void) {
	held_prev = false;
	phase = 4;
	waveform_counter = 0;
	properties_counter = 0;
}

void envelope_t::reset_random(void) {
    my_rand->seed(id);
}

inline void envelope_t::refresh_incr_mod(int voice) {
    switch (id) {
        case ID_MOD1:
            incr_mod_value = routing->destination_mod_env_1_rate_value(voice);
            incr_mod_connected = routing->destination_mod_env_1_rate_connected();
            break;
        case ID_MOD2:
            incr_mod_value = routing->destination_mod_env_2_rate_value(voice);
            incr_mod_connected = routing->destination_mod_env_2_rate_connected();
            break;
        case ID_MOD3:
            incr_mod_value = routing->destination_mod_env_3_rate_value(voice);
            incr_mod_connected = routing->destination_mod_env_3_rate_connected();
            break;
        case ID_AMP1:
            incr_mod_value = routing->destination_amp_env_1_rate_value(voice);
            incr_mod_connected = routing->destination_amp_env_1_rate_connected();
            break;
        case ID_AMP2:
            incr_mod_value = routing->destination_amp_env_2_rate_value(voice);
            incr_mod_connected = routing->destination_amp_env_2_rate_connected();
            break;
    }
}

void envelope_t::check_mode_change() {
    if (id == ID_MOD1 && properties->mod_env1_mode != mod_env1_mode_prev) {
        reset();
        mod_env1_mode_prev = properties->mod_env1_mode;
    }
    if (id == ID_MOD2 && properties->mod_env2_mode != mod_env2_mode_prev) {
        reset();
        mod_env2_mode_prev = properties->mod_env2_mode;
    }
    if (id == ID_MOD3 && properties->mod_env3_mode != mod_env3_mode_prev) {
        reset();
        mod_env3_mode_prev = properties->mod_env3_mode;
    }
    if (id == ID_AMP1 && properties->amp_env1_mode != amp_env1_mode_prev) {
        reset();
        amp_env1_mode_prev = properties->amp_env1_mode;
    }
    if (id == ID_AMP2 && properties->amp_env2_mode != amp_env2_mode_prev) {
        reset();
        amp_env2_mode_prev = properties->amp_env2_mode;
    }
}


TJBox_Float32 envelope_t::tick(bool held, int ext_divider, int waveform_divider, int voice) {
    check_mode_change();
	if (waveform_counter == 0) {
        waveform_counter = waveform_divider;
        waveform_counter--;
    }
    else {
        waveform_counter--;
		if (my_fabs(*(int*)&output_filtered - *(int*)&output) > 300) {
			if (output_filtered < 1e-12 && output == 0) {
				output_filtered = 0.0;
			}
			output_filtered = iir_new_amount*output + (1.0f - iir_new_amount)*output_filtered;
			next_init_level = 50*(output_filtered + 1.0f);
		}
		return output_filtered;
    }
    if (properties_counter == 0) {
        properties_counter = ENV_PROPERTIES_DIVIDER;
        properties_counter--;
		refresh_properties();
		refresh_incr_mod(voice);
	}
    else {
        properties_counter--;
	}
	get_time_values();
	TJBox_Float32 total_time = 0.0;
    TJBox_Float32 loop_time = 0.0;
    for (int i = properties_loop_start; i < properties_loop_end; i++) {
        loop_time += time_values[i];
    }
    if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        if (properties_time_mode == MOD_ENV1_UNITS_DIV) {
            total_time = get_time_synced(properties_draw_time_synced);
        }
        else {
            total_time = properties_draw_time_value;
        }
    }
    else {
        for (int i = 0; i < 4; i++) {
            total_time += time_values[i];
        }
    }
    if (held && !held_prev) {
        if (properties_loop_mode == MOD_ENV1_LOOP_LFO && properties_time_mode == MOD_ENV1_UNITS_SEC) {
            // don't reset now time
            now = start_time_lookup(properties_loop_start+1) + loop_time*my_rand->tick();
        }
        else if (properties_loop_mode > MOD_ENV1_LOOP_OFF && properties_loop_mode != MOD_ENV1_LOOP_ALR) {
            now = start_time_lookup(properties_loop_start+1);
        }
        else {
            my_init_level = -1;
            phase = 0;
            now = 0.0;
        }
    }
    TJBox_Float32 incr = (TJBox_Float32)waveform_divider*ext_divider/INTERNAL_SAMPLE_RATE;
	TJBox_Float32 desired_time = loop_time;
	if (properties_loop_mode > MOD_ENV1_LOOP_ALR) {
		desired_time = get_loop_time(properties_loop_mode);
		incr *= loop_time/desired_time;
	}
	// routing modulation
	if (incr_mod_connected) {
		incr *= fastpow2((127.0f/24)*incr_mod_value);
	}
    TJBox_Float32 sustain_end_time = total_time;
    if (properties_mode < MOD_ENV1_MODE_SUS_OFF) {
        sustain_end_time = end_time_lookup(properties_sustain_stage_value);
    }
    else if (properties_mode == MOD_ENV1_MODE_EDITOR) {
        sustain_end_time = end_time_lookup(properties_sustain_stage_value+1);
    }
    if (!incr_mod_connected && (properties_loop_mode > MOD_ENV1_LOOP_ALR || (properties_loop_mode == MOD_ENV1_LOOP_LFO && properties_time_mode == MOD_ENV1_UNITS_DIV))) {
        TJBox_Float32 play_time = 60*properties->play_pos/4/240/16/properties->tempo;
        now = loop_time*fmodf(play_time, desired_time)/desired_time + start_time_lookup(properties_loop_start+1);
    }
    else {
        // calculate stage fraction
        TJBox_Float32 cur_stage_start = start_time_lookup(stage_number);
        TJBox_Float32 cur_stage_end = end_time_lookup(stage_number);
        TJBox_Float32 new_stage_fraction = (now - cur_stage_start)/(cur_stage_end - cur_stage_start);
        int new_stage_number = stage_lookup();
        if ((new_stage_fraction != stage_fraction || new_stage_number != stage_number) && held == held_prev) {
            if (stage_number > 0) {
                now = cur_stage_start + stage_fraction*(cur_stage_end - cur_stage_start);
                //WriteDebug("Fraction Correction: %f, %f, %f, %d, %d\n", stage_fraction, new_stage_fraction, new_stage_fraction - stage_fraction[me], stage_number[me], new_stage_number);
            }
        }
    }
    bool held_or_sust = held || (properties->sustain_pedal_with_cv > 0.5f);
	if (properties_loop_mode > MOD_ENV1_LOOP_OFF && (properties_loop_mode != MOD_ENV1_LOOP_ALR || held_or_sust)) {
        if (now < start_time_lookup(properties_loop_start+1) && properties_loop_mode != MOD_ENV1_LOOP_ALR) {
            now = start_time_lookup(properties_loop_start+1);
        }
		phase = 0;
		// loop all
		if (loop_time > 0.0 && (id < ID_AMP1 || held_or_sust)) {
			// looping
			waveform = waveform_lookup();
			now += incr;
			while (now > loop_time + start_time_lookup(properties_loop_start+1)) {
				now -= loop_time;
			}
		}
		else {
			waveform = 0.0;
		}
	}
	else if (properties_loop_mode > MOD_ENV1_LOOP_OFF && phase < 2) {
		phase = 2;
	}
	else if (phase == 0 && held_or_sust) {
		// key down phase
		waveform = waveform_lookup(-1, my_init_level);
		my_sustain_level = 100*waveform;
		//WriteDebug("held: %f, %f, %f\n", waveform, nows[me], total_time);
		now += incr;
		if (now > sustain_end_time) {
			now = sustain_end_time;
			phase = 1;
		}
	}
	else if (phase == 1 && held_or_sust) {
		// sustain phase
		waveform = waveform_lookup();
		my_sustain_level = 100*waveform;
        if (properties_mode < MOD_ENV1_MODE_SUS_OFF || properties_mode == MOD_ENV1_MODE_EDITOR) {
            waveform = 0.01f*finish_level_lookup(properties_sustain_stage_value);
        }
        else if (properties_mode == MOD_ENV1_MODE_SHOT) {
            phase = 2;
        }
        else {
            waveform = 0.0;
        }
	}
	else if (phase < 3) {
		phase = 2;
        if (properties_mode != MOD_ENV1_MODE_SHOT && properties_loop_mode != MOD_ENV1_LOOP_ALR) {
            if (now < sustain_end_time) {
                now = sustain_end_time;
            }
        }
		// release phase
		if (properties_mode == MOD_ENV1_MODE_SUS_OFF) {
            waveform = 0.0;
        }
        else {
			waveform = waveform_lookup(my_sustain_level);
		}
		now += incr;
		if (now > total_time) {
			phase = 3;
		}
	}
	else if (phase == 3) {
        if (properties_mode == MOD_ENV1_MODE_SUS_OFF) {
            waveform = 0.0;
        }
        else {
            waveform = 0.01f*finish_level_lookup(properties_end_stage_value);
        }
		if (id >= ID_AMP1) {
			waveform = 0.0f;
		}
		if (waveform_divider == 1) {
			phase = 4;
		}
		else {
			TJBox_Float32 output_check = 2*waveform - 1.0f;
			if (my_fabs(*(int*)&output_filtered - *(int*)&output_check) <= 300) {
				phase = 4;
			}
		}
	}
	else if (phase == 4) {
        if (properties_mode == MOD_ENV1_MODE_SUS_OFF) {
            waveform = 0.0;
        }
        else {
            waveform = 0.01f*finish_level_lookup(properties_end_stage_value);
        }
		if (id >= ID_AMP1) {
			waveform = 0.0f;
		}
	}
	held_prev = held;

	// calculate stage fraction
	TJBox_Float32 stage_start = start_time_lookup();
	TJBox_Float32 stage_end = end_time_lookup();
	stage_fraction = (now- stage_start)/(stage_end - stage_start);
	stage_number = stage_lookup(); 
   
	output = 2*waveform - 1.0f;
    
	//if (mode == MODE_AMP) {
	//	WriteDebug("output: %.16f, now: %f, phase: %d, stage: %d\n", output, now, phase, stage_number);
	//}
	if (waveform_divider == 1 || true) {
		next_init_level = 50*(output + 1.0f);
		return output;
	}
	else {
		if (my_fabs(*(int*)&output_filtered - *(int*)&output) > 300) {
			if (output_filtered < 1e-12 && output == 0) {
				output_filtered = 0.0;
			}
			output_filtered = iir_new_amount*output + (1.0f - iir_new_amount)*output_filtered;
			next_init_level = 50*(output_filtered + 1.0f);
		}
		return output_filtered;
	}
}

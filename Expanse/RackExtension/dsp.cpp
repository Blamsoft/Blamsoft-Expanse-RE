#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Jukebox.h"
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "simd.h"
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
#include "effects.h"
#include "note_seq.h"
#include "cc_seq.h"
#include "PolyCV.h"

dsp_t::dsp_t(data_t const *const properties_init, outputs_t *const outputs_init) : properties(properties_init), outputs(outputs_init) {
    cur_voice = 0;
    in_samples = new circular_buffer_t();
    out_samples = new circular_buffer_t();
    ext_in_samples = new circular_buffer_t();
    ext_re_samples = new circular_buffer_t();
    sidechain_in_samples = new circular_buffer_t();
    sidechain_re_samples = new circular_buffer_t();
    resampler = new resample_t();
    // gate/note
    polycv_receiver = new PolyCV_receiver_t;
    polygate_valid_prev = false;
    polynote_valid_prev = false;
    gate_value_prev = 0.0;
    cv_midi_num_prev = 0;
    // note list
    note_list[0].prev = note_list+NUM_MIDI_NOTES-1;
    for (int i = 0; i < NUM_MIDI_NOTES; i++) {
        note_list[i].midi_num = 60;
        note_list[i].velocity = 0;
        note_list[i].is_on = false;
        if (i < NUM_MIDI_NOTES-1) {
            note_list[i].next = note_list+i+1;
            note_list[i+1].prev = note_list+i;
        }
        else {
            note_list[i].next = note_list;
        }
    }
    head = note_list;
    tail = note_list;
    for (int i = 0; i < 128; i++) {
        note_on_array[i].change = false;
        note_on_array[i].velocity = 0;
        note_on_array[i].start_index = 0;
        note_off_array[i].change = false;
        note_off_array[i].velocity = 0;
        note_off_array[i].start_index = 0;
    }
    note_changed = false;
    wavetables = new wavetables_t(properties_init, outputs_init);
    lfos = new lfos_t(properties_init, outputs_init);
    routing = new routing_t(properties_init, lfos);
    lfos->routing = routing;
    effects = new effects_t(properties_init, routing);
    note_sequencer = new note_seq_t(properties_init, routing, outputs);
    cc_sequencer = new cc_seq_t(properties_init, routing, outputs);
    routing->velocity = routing_velocity;
    routing->random = routing_random;
    routing->note_number = routing_note_number;
    for (int i = 0; i < NUM_VOICES; i++) {
        voices[i] = new voice_t(properties_init, outputs_init, routing, wavetables, i);
        routing_velocity[i] = 0;
        for (int j = 0; j < NUM_MOD_MATRIX_ROWS; j++) {
            routing_random[i][j] = 0.0;
        }
        routing_note_number[i] = 0.0;
    }
	my_counter = 0;
    // previous
    osc1_mod1_amount_prev = -1;
    osc1_mod2_amount_prev = -1;
    osc1_mod3_amount_prev = -1;
    osc2_mod1_amount_prev = -1;
    osc2_mod2_amount_prev = -1;
    osc2_mod3_amount_prev = -1;
    osc3_mod1_amount_prev = -1;
    osc3_mod2_amount_prev = -1;
    osc3_mod3_amount_prev = -1;
    osc4_mod1_amount_prev = -1;
    osc4_mod2_amount_prev = -1;
    osc4_mod3_amount_prev = -1;
    osc1_wavetable_position_prev = -1;
    osc2_wavetable_position_prev = -1;
    osc3_wavetable_position_prev = -1;
    osc4_wavetable_position_prev = -1;
    display_voice_prev = -1;
    osc_select_prev = -1;
    table_size_prev = -1;
    // double click
    double_click_snapshot_prev = 0.0;
    double_click_timer_timer = 0.0;
}

inline void dsp_t::process_notes(int index) {
    if (note_changed) {
        // process note off
        for (int midi_num = 0; midi_num < 128; midi_num++) {
            if (note_off_array[midi_num].change) {
                if (index >= note_off_array[midi_num].start_index) {
                    note_off_array[midi_num].change = false;
                    note_change(midi_num, note_off_array[midi_num].velocity);
                }
            }
        }
        // process note on
        for (int midi_num = 0; midi_num < 128; midi_num++) {
            if (note_on_array[midi_num].change) {
                if (index >= note_on_array[midi_num].start_index) {
                    note_on_array[midi_num].change = false;
                    note_change(midi_num, note_on_array[midi_num].velocity);
                }
            }
        }
    }
}

void dsp_t::note_change(int midi_num, int velocity) {
    if (velocity > 0) {
        // note on
        head->is_on = true;
        head->midi_num = midi_num;
        head->velocity = velocity;
        head = head->next;
        // envelope outputs
        for (int i = 0; i < NUM_VOICES; i++) {
            voices[i]->cv_env = false;
        }
        // step sequencer
        if (properties->note_seq_mode == NOTE_SEQ_MODE_STEP) {
            note_sequencer->change_step();
        }
        if (properties->cc_seq_mode == CC_SEQ_MODE_STEP) {
            for (int voice = 0; voice < NUM_VOICES; voice++) {
                cc_sequencer->change_step(voice);
            }
        }
        if (properties->polyphony > 0) {
            int poly_num_voices = (properties->polyphony+1);
            
            // increment voice
            cur_voice++;
            cur_voice %= poly_num_voices;
            // check for sounding voices
            int k = 0;
            while (voices[cur_voice]->is_on && k < poly_num_voices) {
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            bool steal = false;
            if (voices[cur_voice]->is_on) { // going to steal
                steal = true;
            }
            // try to steal released voice
            k = 0;
            while (voices[cur_voice]->is_on && k < poly_num_voices) {
                if (!voices[cur_voice]->held) {
                    break;
                }
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            // try to steal the same note
            k = 0;
            while (voices[cur_voice]->is_on && k < poly_num_voices) {
                if (voices[cur_voice]->midi_num == midi_num) {
                    break;
                }
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            // check for newly held and try not to steal them
            k = 0;
            while (voices[cur_voice]->is_fresh && k < poly_num_voices) {
                cur_voice++;
                cur_voice %= poly_num_voices;
                k++;
            }
            
            // reset
            if (voices[cur_voice]->held && properties->legato == LEGATO_LEGATO) {
                // don't reset
            }
            else {
                voices[cur_voice]->reset_envelopes();
                //voices[cur_voice]->reset_counters();
            }
            
            voices[cur_voice]->midi_num = midi_num;
            //voices[cur_voice]->velocity = velocity;
            voices[cur_voice]->held = true;
            voices[cur_voice]->is_fresh = true;
            voices[cur_voice]->cv_env = true;
            routing->note_number[cur_voice] = (TJBox_Float32)midi_num;
            routing->velocity[cur_voice] = velocity;
            routing->cur_voice = cur_voice;
            lfos->key_reset(cur_voice);
            
            if (steal) {
                if (properties->cc_seq_mode == CC_SEQ_MODE_SHOT) {
                    cc_sequencer->reset(cur_voice);
                }
            }
           
            WriteDebug("on: midi num: %d, velocity: %d cur_voice: %d\n", midi_num, velocity, cur_voice);
        }
        else { // Monophonic
            // reset
            if (voices[0]->held && properties->legato == LEGATO_LEGATO) {
                // don't reset
            }
            else {
                voices[0]->reset_envelopes();
                voices[0]->reset_phases();
                //voices[0]->reset_counters();
                note_sequencer->reset();
                cc_sequencer->reset(0);
            }
            
            // shut off polyphonic
            for (int i = 0; i < NUM_VOICES; i++) {
                voices[i]->held = false;
            }
            
            voices[0]->midi_num = midi_num;
            //voices[0]->velocity = velocity;
            voices[0]->held = true;
            voices[0]->cv_env = true;
            routing->note_number[0] = (TJBox_Float32)midi_num;
            routing->velocity[0] = velocity;
            cur_voice = 0;
            routing->cur_voice = cur_voice;
            lfos->key_reset(0);
        }
    }
    else {
        // note off
        if (midi_num == -1) {
            for (int i = 0; i < NUM_MIDI_NOTES; i++) {
                note_list[i].is_on = false;
            }
        }
        else {
            for (int i = 0; i < NUM_MIDI_NOTES; i++) {
                if (note_list[i].midi_num == midi_num) {
                    note_list[i].is_on = false;
                }
            }
        }
        if (properties->polyphony+1 > 1) {
            bool replace_cur_voice = false;
            for (int i = 0; i < NUM_VOICES; i++) {
                if ((midi_num == voices[i]->midi_num || midi_num == -1) && voices[i]->held) {
                    voices[i]->held = false;
                    if (i == cur_voice) {
                        replace_cur_voice = true;
                    }
                }
            }
            if (replace_cur_voice) {
                for (int i = 0; i < NUM_VOICES; i++) {
                    if (voices[i]->held) {
                        cur_voice = i;
                        routing->cur_voice = i;
                        break;
                    }
                }
            }
        }
        else { // monophonic
            if (midi_num == voices[0]->midi_num || midi_num == -1) {
                bool old_note = false;
                note_t *cur = head->prev;
                while (cur != head) {
                    if (cur->is_on) {
                        // reset
                        if (voices[0]->held && properties->legato == LEGATO_LEGATO) {
                            // don't reset
                        }
                        else {
                            voices[0]->reset_envelopes();
                            voices[0]->reset_phases();
                            //voices[0]->reset_counters();
                            note_sequencer->reset();
                            cc_sequencer->reset(0);
                        }
                        
                        voices[0]->midi_num = cur->midi_num;
                        //voices[0]->velocity = cur->velocity;
                        routing->note_number[0] = (TJBox_Float32)cur->midi_num;
                        routing->velocity[0] = cur->velocity;
                        cur_voice = 0;
                        routing->cur_voice = cur_voice;
                        lfos->key_reset(0);
                        
                        head = cur->next;
                        
                        old_note = true;
                        break;						
                    }
                    cur = cur->prev;
                }
                if (!old_note) {
                    for (int i = 0; i < NUM_VOICES; i++) {
                        if ((midi_num == voices[i]->midi_num || midi_num == -1) && voices[i]->held) {
                            voices[i]->held = false;
                        }
                    }
                }
            }
        }
    }
}

void dsp_t::wavetable_select_change(void) {
    osc1_native_object_change();
    osc2_native_object_change();
    osc3_native_object_change();
    osc4_native_object_change();
    mod_env12_native_object_change();
    mod_env23_native_object_change();
    mod_env123_native_object_change();
    amp_env12_native_object_change();
}

void dsp_t::osc1_native_object_change(void) {
    if (properties->osc1_native_object != NULL) {
        wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->osc1_native_object;
        //wavetables->wavetable_select[OSC1] = properties->osc1_wavetable_select;
        wavetables->wavetable_select[OSC1]++;
        osc1_waveform_change();
    }
}

void dsp_t::osc2_native_object_change(void) {
    if (properties->osc2_native_object != NULL) {
        wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->osc2_native_object;
        //wavetables->wavetable_select[OSC2] = properties->osc2_wavetable_select;
        wavetables->wavetable_select[OSC2]++;
        osc2_waveform_change();
    }
}

void dsp_t::osc3_native_object_change(void) {
    if (properties->osc3_native_object != NULL) {
        wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->osc3_native_object;
        //wavetables->wavetable_select[OSC3] = properties->osc3_wavetable_select;
        wavetables->wavetable_select[OSC3]++;
        osc3_waveform_change();
    }
}

void dsp_t::osc4_native_object_change(void) {
    if (properties->osc4_native_object != NULL) {
        wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->osc4_native_object;
        //wavetables->wavetable_select[OSC4] = properties->osc4_wavetable_select;
        wavetables->wavetable_select[OSC4]++;
        osc4_waveform_change();
    }
}

void dsp_t::osc1_eq_draw_points_change(void) {
    wavetables->load_spectrum(OSC1);
    wavetables->wavetable_select[OSC1]++;
}

void dsp_t::osc2_eq_draw_points_change(void) {
    wavetables->load_spectrum(OSC2);
    wavetables->wavetable_select[OSC2]++;
}

void dsp_t::osc3_eq_draw_points_change(void) {
    wavetables->load_spectrum(OSC3);
    wavetables->wavetable_select[OSC3]++;
}

void dsp_t::osc4_eq_draw_points_change(void) {
    wavetables->load_spectrum(OSC4);
    wavetables->wavetable_select[OSC4]++;
}

void dsp_t::osc1_eq_dirty(void) {
    wavetables->spectrum_hash[OSC1] += 1.0f;
}

void dsp_t::osc2_eq_dirty(void) {
    wavetables->spectrum_hash[OSC2] += 1.0f;
}

void dsp_t::osc3_eq_dirty(void) {
    wavetables->spectrum_hash[OSC3] += 1.0f;
}

void dsp_t::osc4_eq_dirty(void) {
    wavetables->spectrum_hash[OSC4] += 1.0f;
}

void dsp_t::lfo_native_object_change(void) {
    if (properties->lfo_native_object != NULL) {
        lfos->raw_waveforms = (TJBox_Float32*)properties->lfo_native_object;
        lfo_waveform_change();
    }
}

void dsp_t::env_morph_select_change(void) {
    mod_env12_native_object_change();
    mod_env23_native_object_change();
    mod_env123_native_object_change();
    amp_env12_native_object_change();
}


void dsp_t::mod_env12_native_object_change(void) {
    if (properties->osc1_wavetable_select == 996) {
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
    }
    if (properties->osc2_wavetable_select == 996) {
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
    }
    if (properties->osc3_wavetable_select == 996) {
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
    }
    if (properties->osc4_wavetable_select == 996) {
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
    }
}

void dsp_t::mod_env23_native_object_change(void) {
    if (properties->osc1_wavetable_select == 997) {
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env23_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env23_native_object_morph_off;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env23_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env23_native_object_morph_fade;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env23_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env23_native_object_morph_spec;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
    }
    if (properties->osc2_wavetable_select == 997) {
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env23_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env23_native_object_morph_off;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env23_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env23_native_object_morph_fade;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env23_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env23_native_object_morph_spec;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
    }
    if (properties->osc3_wavetable_select == 997) {
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env23_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env23_native_object_morph_off;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env23_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env23_native_object_morph_fade;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env23_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env23_native_object_morph_spec;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
    }
    if (properties->osc4_wavetable_select == 997) {
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env23_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env23_native_object_morph_off;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env23_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env23_native_object_morph_fade;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env23_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env23_native_object_morph_spec;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
    }
}

void dsp_t::mod_env123_native_object_change(void) {
    if (properties->osc1_wavetable_select == 998) {
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env123_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env123_native_object_morph_off;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env123_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env123_native_object_morph_fade;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env123_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->mod_env123_native_object_morph_spec;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
    }
    if (properties->osc2_wavetable_select == 998) {
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env123_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env123_native_object_morph_off;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env123_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env123_native_object_morph_fade;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env123_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->mod_env123_native_object_morph_spec;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
    }
    if (properties->osc3_wavetable_select == 998) {
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env123_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env123_native_object_morph_off;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env123_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env123_native_object_morph_fade;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env123_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->mod_env123_native_object_morph_spec;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
    }
    if (properties->osc4_wavetable_select == 998) {
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_OFF) {
            if (properties->mod_env123_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env123_native_object_morph_off;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->mod_env123_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env123_native_object_morph_fade;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->mod_env123_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->mod_env123_native_object_morph_spec;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
    }
}

void dsp_t::amp_env12_native_object_change(void) {
    if (properties->osc1_wavetable_select == 999) {
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_OFF) {
            if (properties->amp_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->amp_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->amp_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->amp_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
        if (properties->osc1_env_morph_select == OSC1_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->amp_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC1] = (TJBox_Float32*)properties->amp_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC1]++;
                osc1_waveform_change();
            }
        }
    }
    if (properties->osc2_wavetable_select == 999) {
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_OFF) {
            if (properties->amp_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->amp_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->amp_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->amp_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
        if (properties->osc2_env_morph_select == OSC2_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->amp_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC2] = (TJBox_Float32*)properties->amp_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC2]++;
                osc2_waveform_change();
            }
        }
    }
    if (properties->osc3_wavetable_select == 999) {
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_OFF) {
            if (properties->amp_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->amp_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->amp_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->amp_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
        if (properties->osc3_env_morph_select == OSC3_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->amp_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC3] = (TJBox_Float32*)properties->amp_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC3]++;
                osc3_waveform_change();
            }
        }
    }
    if (properties->osc4_wavetable_select == 999) {
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_OFF) {
            if (properties->amp_env12_native_object_morph_off != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->amp_env12_native_object_morph_off;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_CROSSFADE) {
            if (properties->amp_env12_native_object_morph_fade != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->amp_env12_native_object_morph_fade;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
        if (properties->osc4_env_morph_select == OSC4_ENV_MORPH_SELECT_SPECTRAL_MORPH) {
            if (properties->amp_env12_native_object_morph_spec != NULL) {
                wavetables->raw_waveforms[OSC4] = (TJBox_Float32*)properties->amp_env12_native_object_morph_spec;
                wavetables->wavetable_select[OSC4]++;
                osc4_waveform_change();
            }
        }
    }
}

void dsp_t::lfo_waveform_change(void) {
    if (properties->lfo_select == 0) {
        lfos->display_raw_waveform(properties->lfo1_waveform);
    }
    else if (properties->lfo_select == 1) {
        lfos->display_raw_waveform(properties->lfo2_waveform);
    }
    else if (properties->lfo_select == 2) {
        lfos->display_raw_waveform(properties->lfo3_waveform);
    }
}

void dsp_t::osc1_waveform_change(void) {
    osc1_wavetable_position_prev = -1;
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        wavetables->reload[voice][OSC1] = true;
    }
}

void dsp_t::osc2_waveform_change(void) {
    osc2_wavetable_position_prev = -1;
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        wavetables->reload[voice][OSC2] = true;
    }
}

void dsp_t::osc3_waveform_change(void) {
    osc3_wavetable_position_prev = -1;
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        wavetables->reload[voice][OSC3] = true;
    }
}

void dsp_t::osc4_waveform_change(void) {
    osc4_wavetable_position_prev = -1;
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        wavetables->reload[voice][OSC4] = true;
    }
}

void dsp_t::osc1_mod_select_change(void) {
    osc1_waveform_change();
}

void dsp_t::osc2_mod_select_change(void) {
    osc2_waveform_change();
}

void dsp_t::osc3_mod_select_change(void) {
    osc3_waveform_change();
}

void dsp_t::osc4_mod_select_change(void) {
    osc4_waveform_change();
}

void dsp_t::osc1_harmonics_change(void) {
    wavetables->load_gui_harmonics(OSC1, properties->osc1_magnitudes, properties->osc1_phases);
    osc1_waveform_change();
}

void dsp_t::osc2_harmonics_change(void) {
    wavetables->load_gui_harmonics(OSC2, properties->osc2_magnitudes, properties->osc2_phases);
    osc2_waveform_change();
}

void dsp_t::osc3_harmonics_change(void) {
    wavetables->load_gui_harmonics(OSC3, properties->osc3_magnitudes, properties->osc3_phases);
    osc3_waveform_change();
}

void dsp_t::osc4_harmonics_change(void) {
    wavetables->load_gui_harmonics(OSC4, properties->osc4_magnitudes, properties->osc4_phases);
    osc4_waveform_change();
}

void dsp_t::note_seq_string_change(void) {
    note_sequencer->unpack_strings();
}

void dsp_t::cc_seq_string_change(void) {
    cc_sequencer->unpack_strings();
}

void dsp_t::reset(void) {
    for (int i = 0; i < NUM_VOICES; i++) {
        voices[i]->held = false;
        voices[i]->reset_envelopes();
        voices[i]->reset_volume();
        voices[i]->reset_midi_num();
        voices[i]->reset_oscillators();
        voices[i]->reset_drift();
        voices[i]->reset_random();
    }
    for (int i = 0; i < NUM_MIDI_NOTES; i++) {
        note_list[i].is_on = false;
    }
    note_sequencer->reinitialize();
    cc_sequencer->reinitialize();
    lfos->reset();
    effects->reset();
    
    // reset randomness
    note_sequencer->my_rand->reset();
    cc_sequencer->my_rand->reset();
}

void dsp_t::init(dsp_t const *const prev) {
    if (prev) {
    }
}

void dsp_t::note(int start_index, int midi_num, int velocity) {
    if (velocity > 0) {
        note_on_array[midi_num].change = true;
        note_on_array[midi_num].velocity = velocity;
        note_on_array[midi_num].start_index = start_index;
    }
    else {
        note_off_array[midi_num].change = true;
        note_off_array[midi_num].velocity = velocity;
        note_off_array[midi_num].start_index = start_index;
    }
    note_changed = true;
}

void dsp_t::transport(TJBox_Float32 play_position) {
    if (play_position == 0) {
        note_sequencer->reinitialize();
        cc_sequencer->reinitialize();
    }
}

void dsp_t::update_current_display_waveform(int display_voice) {
	if (properties->osc_select == OSC1) {
		// OSC 1
        TJBox_Float32 osc1_wavetable_position_with_cv_value_with_mod = properties->osc1_wavetable_position_with_cv_value-1;
        TJBox_Float32 mod = clip_bi(routing->destination_osc1_pos_value(display_voice));
        if (mod > 0.0) {
            osc1_wavetable_position_with_cv_value_with_mod += (255 - osc1_wavetable_position_with_cv_value_with_mod)*mod;
        }
        else {
            osc1_wavetable_position_with_cv_value_with_mod += osc1_wavetable_position_with_cv_value_with_mod*mod;
        }
        int osc1_wavetable_position = (int)(osc1_wavetable_position_with_cv_value_with_mod + 0.5f);
        TJBox_Float32 osc1_mod1_amount_with_cv_with_mod = properties->osc1_mod1_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc1_mod_1_amt_value(display_voice));
        if (mod > 0.0) {
            osc1_mod1_amount_with_cv_with_mod += (1.0f - osc1_mod1_amount_with_cv_with_mod)*mod;
        }
        else {
            osc1_mod1_amount_with_cv_with_mod += osc1_mod1_amount_with_cv_with_mod*mod;
        }
		int osc1_mod1_amount_with_cv = (int)(MOD_AMT_MAX*osc1_mod1_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc1_mod2_amount_with_cv_with_mod = properties->osc1_mod2_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc1_mod_2_amt_value(display_voice));
        if (mod > 0.0) {
            osc1_mod2_amount_with_cv_with_mod += (1.0f - osc1_mod2_amount_with_cv_with_mod)*mod;
        }
        else {
            osc1_mod2_amount_with_cv_with_mod += osc1_mod2_amount_with_cv_with_mod*mod;
        }
		int osc1_mod2_amount_with_cv = (int)(MOD_AMT_MAX*osc1_mod2_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc1_mod3_amount_with_cv_with_mod = properties->osc1_mod3_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc1_mod_3_amt_value(display_voice));
        if (mod > 0.0) {
            osc1_mod3_amount_with_cv_with_mod += (1.0f - osc1_mod3_amount_with_cv_with_mod)*mod;
        }
        else {
            osc1_mod3_amount_with_cv_with_mod += osc1_mod3_amount_with_cv_with_mod*mod;
        }
        int osc1_mod3_amount_with_cv = (int)(MOD_AMT_MAX*osc1_mod3_amount_with_cv_with_mod + 0.5f);
        if (properties->table_size != table_size_prev || properties->osc_select != osc_select_prev || display_voice != display_voice_prev || osc1_wavetable_position != osc1_wavetable_position_prev || osc1_mod1_amount_with_cv != osc1_mod1_amount_prev || osc1_mod2_amount_with_cv != osc1_mod2_amount_prev || osc1_mod3_amount_with_cv != osc1_mod3_amount_prev) {
			wavetables->update_current_processed_waveform(display_voice, OSC1, osc1_wavetable_position, properties->osc1_mod1_select, properties->osc1_mod2_select, properties->osc1_mod3_select, osc1_mod1_amount_with_cv, osc1_mod2_amount_with_cv, osc1_mod3_amount_with_cv);
			osc1_wavetable_position_prev = osc1_wavetable_position;
			osc1_mod1_amount_prev = osc1_mod1_amount_with_cv;
			osc1_mod2_amount_prev = osc1_mod2_amount_with_cv;
			osc1_mod3_amount_prev = osc1_mod3_amount_with_cv;
            display_voice_prev = display_voice;
            osc_select_prev = properties->osc_select;
            table_size_prev = properties->table_size;
		}
	}
	else if (properties->osc_select == OSC2) {
		// OSC 2
        TJBox_Float32 osc2_wavetable_position_with_cv_value_with_mod = properties->osc2_wavetable_position_with_cv_value-1;
        TJBox_Float32 mod = clip_bi(routing->destination_osc2_pos_value(display_voice));
        if (mod > 0.0) {
            osc2_wavetable_position_with_cv_value_with_mod += (255 - osc2_wavetable_position_with_cv_value_with_mod)*mod;
        }
        else {
            osc2_wavetable_position_with_cv_value_with_mod += osc2_wavetable_position_with_cv_value_with_mod*mod;
        }
        int osc2_wavetable_position = (int)(osc2_wavetable_position_with_cv_value_with_mod + 0.5f);
        TJBox_Float32 osc2_mod1_amount_with_cv_with_mod = properties->osc2_mod1_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc2_mod_1_amt_value(display_voice));
        if (mod > 0.0) {
            osc2_mod1_amount_with_cv_with_mod += (1.0f - osc2_mod1_amount_with_cv_with_mod)*mod;
        }
        else {
            osc2_mod1_amount_with_cv_with_mod += osc2_mod1_amount_with_cv_with_mod*mod;
        }
        int osc2_mod1_amount_with_cv = (int)(MOD_AMT_MAX*osc2_mod1_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc2_mod2_amount_with_cv_with_mod = properties->osc2_mod2_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc2_mod_2_amt_value(display_voice));
        if (mod > 0.0) {
            osc2_mod2_amount_with_cv_with_mod += (1.0f - osc2_mod2_amount_with_cv_with_mod)*mod;
        }
        else {
            osc2_mod2_amount_with_cv_with_mod += osc2_mod2_amount_with_cv_with_mod*mod;
        }
        int osc2_mod2_amount_with_cv = (int)(MOD_AMT_MAX*osc2_mod2_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc2_mod3_amount_with_cv_with_mod = properties->osc2_mod3_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc2_mod_3_amt_value(display_voice));
        if (mod > 0.0) {
            osc2_mod3_amount_with_cv_with_mod += (1.0f - osc2_mod3_amount_with_cv_with_mod)*mod;
        }
        else {
            osc2_mod3_amount_with_cv_with_mod += osc2_mod3_amount_with_cv_with_mod*mod;
        }
        int osc2_mod3_amount_with_cv = (int)(MOD_AMT_MAX*osc2_mod3_amount_with_cv_with_mod + 0.5f);
		if (properties->table_size != table_size_prev || properties->osc_select != osc_select_prev || display_voice != display_voice_prev || osc2_wavetable_position != osc2_wavetable_position_prev || osc2_mod1_amount_with_cv != osc2_mod1_amount_prev || osc2_mod2_amount_with_cv != osc2_mod2_amount_prev || osc2_mod3_amount_with_cv != osc2_mod3_amount_prev) {
			wavetables->update_current_processed_waveform(display_voice, OSC2, osc2_wavetable_position, properties->osc2_mod1_select, properties->osc2_mod2_select, properties->osc2_mod3_select, osc2_mod1_amount_with_cv, osc2_mod2_amount_with_cv, osc2_mod3_amount_with_cv);
			osc2_wavetable_position_prev = osc2_wavetable_position;
			osc2_mod1_amount_prev = osc2_mod1_amount_with_cv;
			osc2_mod2_amount_prev = osc2_mod2_amount_with_cv;
			osc2_mod3_amount_prev = osc2_mod3_amount_with_cv;
            display_voice_prev = display_voice;
            osc_select_prev = properties->osc_select;
            table_size_prev = properties->table_size;
		}
	}
	else if (properties->osc_select == OSC3) {
		// OSC 3
        TJBox_Float32 osc3_wavetable_position_with_cv_value_with_mod = properties->osc3_wavetable_position_with_cv_value-1;
        TJBox_Float32 mod = clip_bi(routing->destination_osc3_pos_value(display_voice));
        if (mod > 0.0) {
            osc3_wavetable_position_with_cv_value_with_mod += (255 - osc3_wavetable_position_with_cv_value_with_mod)*mod;
        }
        else {
            osc3_wavetable_position_with_cv_value_with_mod += osc3_wavetable_position_with_cv_value_with_mod*mod;
        }
        int osc3_wavetable_position = (int)(osc3_wavetable_position_with_cv_value_with_mod + 0.5f);
        TJBox_Float32 osc3_mod1_amount_with_cv_with_mod = properties->osc3_mod1_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc3_mod_1_amt_value(display_voice));
        if (mod > 0.0) {
            osc3_mod1_amount_with_cv_with_mod += (1.0f - osc3_mod1_amount_with_cv_with_mod)*mod;
        }
        else {
            osc3_mod1_amount_with_cv_with_mod += osc3_mod1_amount_with_cv_with_mod*mod;
        }
        int osc3_mod1_amount_with_cv = (int)(MOD_AMT_MAX*osc3_mod1_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc3_mod2_amount_with_cv_with_mod = properties->osc3_mod2_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc3_mod_2_amt_value(display_voice));
        if (mod > 0.0) {
            osc3_mod2_amount_with_cv_with_mod += (1.0f - osc3_mod2_amount_with_cv_with_mod)*mod;
        }
        else {
            osc3_mod2_amount_with_cv_with_mod += osc3_mod2_amount_with_cv_with_mod*mod;
        }
        int osc3_mod2_amount_with_cv = (int)(MOD_AMT_MAX*osc3_mod2_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc3_mod3_amount_with_cv_with_mod = properties->osc3_mod3_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc3_mod_3_amt_value(display_voice));
        if (mod > 0.0) {
            osc3_mod3_amount_with_cv_with_mod += (1.0f - osc3_mod3_amount_with_cv_with_mod)*mod;
        }
        else {
            osc3_mod3_amount_with_cv_with_mod += osc3_mod3_amount_with_cv_with_mod*mod;
        }
        int osc3_mod3_amount_with_cv = (int)(MOD_AMT_MAX*osc3_mod3_amount_with_cv_with_mod + 0.5f);
		if (properties->table_size != table_size_prev || properties->osc_select != osc_select_prev || display_voice != display_voice_prev || osc3_wavetable_position != osc3_wavetable_position_prev || osc3_mod1_amount_with_cv != osc3_mod1_amount_prev || osc3_mod2_amount_with_cv != osc3_mod2_amount_prev || osc3_mod3_amount_with_cv != osc3_mod3_amount_prev) {
			wavetables->update_current_processed_waveform(display_voice, OSC3, osc3_wavetable_position, properties->osc3_mod1_select, properties->osc3_mod2_select, properties->osc3_mod3_select, osc3_mod1_amount_with_cv, osc3_mod2_amount_with_cv, osc3_mod3_amount_with_cv);
			osc3_wavetable_position_prev = osc3_wavetable_position;
			osc3_mod1_amount_prev = osc3_mod1_amount_with_cv;
			osc3_mod2_amount_prev = osc3_mod2_amount_with_cv;
			osc3_mod3_amount_prev = osc3_mod3_amount_with_cv;
            display_voice_prev = display_voice;
            osc_select_prev = properties->osc_select;
            table_size_prev = properties->table_size;
		}
	}
	else if (properties->osc_select == OSC4) {
		// OSC 4
        TJBox_Float32 osc4_wavetable_position_with_cv_value_with_mod = properties->osc4_wavetable_position_with_cv_value-1;
        TJBox_Float32 mod = clip_bi(routing->destination_osc4_pos_value(display_voice));
        if (mod > 0.0) {
            osc4_wavetable_position_with_cv_value_with_mod += (255 - osc4_wavetable_position_with_cv_value_with_mod)*mod;
        }
        else {
            osc4_wavetable_position_with_cv_value_with_mod += osc4_wavetable_position_with_cv_value_with_mod*mod;
        }
        int osc4_wavetable_position = (int)(osc4_wavetable_position_with_cv_value_with_mod + 0.5f);
        TJBox_Float32 osc4_mod1_amount_with_cv_with_mod = properties->osc4_mod1_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc4_mod_1_amt_value(display_voice));
        if (mod > 0.0) {
            osc4_mod1_amount_with_cv_with_mod += (1.0f - osc4_mod1_amount_with_cv_with_mod)*mod;
        }
        else {
            osc4_mod1_amount_with_cv_with_mod += osc4_mod1_amount_with_cv_with_mod*mod;
        }
        int osc4_mod1_amount_with_cv = (int)(MOD_AMT_MAX*osc4_mod1_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc4_mod2_amount_with_cv_with_mod = properties->osc4_mod2_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc4_mod_2_amt_value(display_voice));
        if (mod > 0.0) {
            osc4_mod2_amount_with_cv_with_mod += (1.0f - osc4_mod2_amount_with_cv_with_mod)*mod;
        }
        else {
            osc4_mod2_amount_with_cv_with_mod += osc4_mod2_amount_with_cv_with_mod*mod;
        }
        int osc4_mod2_amount_with_cv = (int)(MOD_AMT_MAX*osc4_mod2_amount_with_cv_with_mod + 0.5f);
        TJBox_Float32 osc4_mod3_amount_with_cv_with_mod = properties->osc4_mod3_amount_with_cv_filtered;
        mod = clip_bi(routing->destination_osc4_mod_3_amt_value(display_voice));
        if (mod > 0.0) {
            osc4_mod3_amount_with_cv_with_mod += (1.0f - osc4_mod3_amount_with_cv_with_mod)*mod;
        }
        else {
            osc4_mod3_amount_with_cv_with_mod += osc4_mod3_amount_with_cv_with_mod*mod;
        }
        int osc4_mod3_amount_with_cv = (int)(MOD_AMT_MAX*osc4_mod3_amount_with_cv_with_mod + 0.5f);
		if (properties->table_size != table_size_prev || properties->osc_select != osc_select_prev || display_voice != display_voice_prev || osc4_wavetable_position != osc4_wavetable_position_prev || osc4_mod1_amount_with_cv != osc4_mod1_amount_prev || osc4_mod2_amount_with_cv != osc4_mod2_amount_prev || osc4_mod3_amount_with_cv != osc4_mod3_amount_prev) {
			wavetables->update_current_processed_waveform(display_voice, OSC4, osc4_wavetable_position, properties->osc4_mod1_select, properties->osc4_mod2_select, properties->osc4_mod3_select, osc4_mod1_amount_with_cv, osc4_mod2_amount_with_cv, osc4_mod3_amount_with_cv);
			osc4_wavetable_position_prev = osc4_wavetable_position;
			osc4_mod1_amount_prev = osc4_mod1_amount_with_cv;
			osc4_mod2_amount_prev = osc4_mod2_amount_with_cv;
			osc4_mod3_amount_prev = osc4_mod3_amount_with_cv;
            display_voice_prev = display_voice;
            osc_select_prev = properties->osc_select;
            table_size_prev = properties->table_size;
		}
	}
}

void dsp_t::process_gate_note(void) {
    // Note and gate
    bool polygate_valid = false;
    if (properties->cv_in_gate_connected && properties->cv_in_gate_value < 0) {
        if (polycv_receiver->gate_handshake((TJBox_Float32)properties->cv_in_gate_value) == 1) {
            polygate_valid = true;
        }
    }
    else {
        polycv_receiver->reset_gate_handshake();
    }
    bool polynote_valid = false;
    if (properties->cv_in_note_connected && properties->cv_in_note_value < 0) {
        if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_note_value) == 1) {
            polynote_valid = true;
        }
    }
    else {
        polycv_receiver->reset_note_handshake();
    }
    if (polygate_valid && polynote_valid) {
        // PolyCV
        PolyCV_event_t my_event;
        polycv_receiver->receive_values((TJBox_Float32)properties->cv_in_note_value, (TJBox_Float32)properties->cv_in_gate_value);
        while (polycv_receiver->pop_event(&my_event)) {
            // Process Event
            WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
            note_change(my_event.note, my_event.gate);
        }
    }
    else {
        if (properties->cv_in_gate_connected && properties->cv_in_gate_value >= 0) {
            bool velocity_to_nonzero = false;
            int midi_num = 60;
            if (properties->cv_in_note_connected) {
                midi_num = (int)(properties->cv_in_note_value*127.0 + 0.5);
            }
            if (properties->cv_in_gate_value != gate_value_prev) {
                int velocity = (int)(properties->cv_in_gate_value*127.0 + 0.5);
                int velocity_prev = (int)(gate_value_prev*127.0 + 0.5);
                if (velocity == 0) {
                    note_change(-1, 0);
                }
                else if (velocity_prev == 0) {
                    note_change(midi_num, velocity);
                    velocity_to_nonzero = true;
                }
                else {
                    routing->velocity[cur_voice] = velocity;
                }
                gate_value_prev = properties->cv_in_gate_value;
            }
            if (properties->cv_in_note_value >= 0 && midi_num != cv_midi_num_prev && !velocity_to_nonzero) {
                int velocity = 127;
                if (properties->cv_in_gate_connected) {
                    velocity = (int)(properties->cv_in_gate_value*127.0 + 0.5);
                }
                note_change(midi_num, velocity);
            }
            cv_midi_num_prev = midi_num;
        }
        else if (gate_value_prev != 0.0) {
            note_change(-1, 0);
            gate_value_prev = 0.0;
        }
    }
    if (!polygate_valid && polygate_valid_prev) {
        note_change(-1, 0);
    }
    if (!polynote_valid && polynote_valid_prev) {
        note_change(-1, 0);
    }
    polygate_valid_prev = polygate_valid;
    polynote_valid_prev = polynote_valid;
}

void dsp_t::process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size) {
    // shut off extra voices
    for (int i = properties->polyphony+1; i < NUM_VOICES; i++) {
        if (voices[i]->is_on) {
            voices[i]->held = false;
            voices[i]->is_on = false;
            voices[i]->reset_envelopes();
        }
    }
    process_gate_note();
    if (properties->audio_in_l_connected || properties->audio_in_r_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->audio_in_l_connected) {
                sample[0] = input_buffers[AUDIO_IN_L][i];
            }
            else {
                sample[0] = input_buffers[AUDIO_IN_R][i];
            }
            if (properties->audio_in_r_connected) {
                sample[1] = input_buffers[AUDIO_IN_R][i];
            }
            else {
                sample[1] = input_buffers[AUDIO_IN_L][i];
            }
            ext_in_samples->pushSample(sample);
        }
        double rho = (double)INTERNAL_SAMPLE_RATE/properties->system_sample_rate;
        resampler->ccrma(ext_in_samples, ext_re_samples, rho);
    }
    if (properties->sidechain_in_l_connected || properties->sidechain_in_r_connected) {
        for (int i = 0; i < batch_size; i++) {
            float4x32 sample = zeros;
            if (properties->sidechain_in_l_connected) {
                sample[0] = input_buffers[SIDECHAIN_IN_L][i];
            }
            else {
                sample[0] = input_buffers[SIDECHAIN_IN_R][i];
            }
            if (properties->sidechain_in_r_connected) {
                sample[1] = input_buffers[SIDECHAIN_IN_R][i];
            }
            else {
                sample[1] = input_buffers[SIDECHAIN_IN_L][i];
            }
            sidechain_in_samples->pushSample(sample);
        }
        double rho = (double)INTERNAL_SAMPLE_RATE/properties->system_sample_rate;
        resampler->ccrma(sidechain_in_samples, sidechain_re_samples, rho);
    }
    routing->counters_calc();
    TJBox_Float32 rho = (TJBox_Float32)properties->system_sample_rate/INTERNAL_SAMPLE_RATE;
    note_sequencer->tick(voices);
    cc_sequencer->tick(voices);
    while (out_samples->offset() < batch_size) {
		if (my_counter % 1024 == 0) {
            wavetables->decrement_use_counters();
        }
        process_notes(out_samples->offset());
        float4x32 output_vec = {0.0, 0.0, 0.0, 0.0};
        for (int j = 0; j < properties->polyphony+1; j++) {
            output_vec += voices[j]->tick(my_counter);
        }
        if (properties->audio_in_l_connected || properties->audio_in_r_connected) {
            output_vec += ext_re_samples->popSample();
        }
        float4x32 sidechain_vec = zeros;
        bool sidechain_connected = false;
        if (properties->sidechain_in_l_connected || properties->sidechain_in_r_connected) {
            sidechain_vec = sidechain_re_samples->popSample();
            sidechain_connected = true;
        }
        output_vec = effects->tick(output_vec, sidechain_vec, sidechain_connected);
        output_vec[0] *= properties->volume_filtered*properties->volume_filtered*properties->volume_filtered;
        output_vec[1] *= properties->volume_filtered*properties->volume_filtered*properties->volume_filtered;
        if (properties->system_sample_rate != INTERNAL_SAMPLE_RATE) {
            in_samples->pushSample(output_vec);
            resampler->ccrma(in_samples, out_samples, rho);
        }
        else {
            out_samples->pushSample(output_vec);
        }
        lfos->waveform_tick(cur_voice);
        ((data_t *const)properties)->tick(6);
        // update waveform display
        if (my_counter % 1024 == 0) {
            bool voice_on = false;
            int display_voice = cur_voice;
            for (int i = 0; i < NUM_VOICES; i++) {
                if (voices[display_voice]->is_on) {
                    voice_on = true;
                    break;
                }
                display_voice--;
                if (display_voice < 0) {
                    display_voice += NUM_VOICES;
                }
            }
            if (voice_on) {
                update_current_display_waveform(display_voice);
                wavetables->display_current_processed_waveform(display_voice, properties->osc_select);
            }
            else {
                update_current_display_waveform(cur_voice);
                wavetables->display_current_processed_waveform(cur_voice, properties->osc_select);
            }
        }
        if (my_counter % 8192 == 0) {
            if (properties->double_click_snapshot != double_click_snapshot_prev) {
                double_click_timer_timer = 0.0;
                double_click_snapshot_prev = properties->double_click_snapshot;
            }
            if (double_click_timer_timer < 0.51f) {
                outputs->double_click_timer += (TJBox_Float32)8192/INTERNAL_SAMPLE_RATE/1000;
                if (outputs->double_click_timer > 1.0) {
                    outputs->double_click_timer -= 1.0;
                }
                double_click_timer_timer += (TJBox_Float32)8192/INTERNAL_SAMPLE_RATE;
            }
        }
        my_counter++;
        my_counter %= 8192;
    }
    process_notes(out_samples->offset()); // needed if offset skips values
    note_changed = false;
    for (int i = 0; i < batch_size; i++) {
		float4x32 sample = out_samples->popSample();
        output_buffers[AUDIO_OUT_L][i] = sample[0];
        output_buffers[AUDIO_OUT_R][i] = sample[1];
    }
    outputs->cv_out_lfo_1 = lfos->waveform_sample(cur_voice, 1);
    outputs->cv_out_lfo_2 = lfos->waveform_sample(cur_voice, 2);
    outputs->cv_out_lfo_3 = lfos->waveform_sample(cur_voice, 3);
    outputs->cv_out_1 = routing->destination_cv_out_1_value(cur_voice);
    outputs->cv_out_2 = routing->destination_cv_out_2_value(cur_voice);
    outputs->cv_out_3 = routing->destination_cv_out_3_value(cur_voice);
    outputs->cv_out_seq_gate = routing->seq_gate*voices[cur_voice]->held_seq;
    outputs->cv_out_seq_note = voices[cur_voice]->midi_num_seq/127.0f;
    outputs->cv_out_cc1 = -1.0f + 2.0f*routing->seq_cc1[cur_voice];
    outputs->cv_out_cc2 = -1.0f + 2.0f*routing->seq_cc2[cur_voice];
    outputs->note_on = false;
    for (int voice = 0; voice < NUM_VOICES; voice++) {
        if (voices[voice]->held) {
            outputs->note_on = true;
        }
    }
}

void *dsp_t::create_native_object(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iOperation[0] && iParamCount > 0) {
        if (iOperation[0] == '3' || iOperation[0] == '4' || iOperation[0] == '5' || iOperation[0] == '6') { // Envelopes
            
            data_t *properties = new data_t();
            
            int mod_env12_morph_select = 0;
            int mod_env23_morph_select = 0;
            int mod_env123_morph_select = 0;
            int amp_env12_morph_select = 0;
            
            if (iOperation[0] == '3' || iOperation[0] == '4' || iOperation[0] == '5') {
                #define mod_env12_morph_select_param 0
                #define mod_env23_morph_select_param 1
                #define mod_env123_morph_select_param 2
                #define mod_env1_draw_points_param 3
                #define mod_env2_draw_points_param 4
                #define mod_env3_draw_points_param 5
                
                mod_env12_morph_select = (int)JBox_GetNumber(iParams[mod_env12_morph_select_param]);
                mod_env23_morph_select = (int)JBox_GetNumber(iParams[mod_env23_morph_select_param]);
                mod_env123_morph_select = (int)JBox_GetNumber(iParams[mod_env123_morph_select_param]);
                
                unsigned int mod_env1_draw_points_length = JBox_GetStringLength(iParams[mod_env1_draw_points_param]);
                if (mod_env1_draw_points_length > 0) {
                    JBox_GetSubstring(iParams[mod_env1_draw_points_param], 0, mod_env1_draw_points_length, properties->mod_env1_draw_points);
                }
                
                unsigned int mod_env2_draw_points_length = JBox_GetStringLength(iParams[mod_env2_draw_points_param]);
                if (mod_env2_draw_points_length > 0) {
                    JBox_GetSubstring(iParams[mod_env2_draw_points_param], 0, mod_env2_draw_points_length, properties->mod_env2_draw_points);
                }
                
                unsigned int mod_env3_draw_points_length = JBox_GetStringLength(iParams[mod_env3_draw_points_param]);
                if (mod_env3_draw_points_length > 0) {
                    JBox_GetSubstring(iParams[mod_env3_draw_points_param], 0, mod_env3_draw_points_length, properties->mod_env3_draw_points);
                }

                properties->mod_env1_mode = MOD_ENV1_MODE_EDITOR;
                properties->mod_env1_loop = MOD_ENV1_LOOP_OFF;
                properties->mod_env1_draw_sustain_stage_value = 100;
                properties->mod_env1_draw_time_sec_value = 2048.0f/INTERNAL_SAMPLE_RATE;
                
                properties->mod_env2_mode = MOD_ENV2_MODE_EDITOR;
                properties->mod_env2_loop = MOD_ENV2_LOOP_OFF;
                properties->mod_env2_draw_sustain_stage_value = 100;
                properties->mod_env2_draw_time_sec_value = 2048.0f/INTERNAL_SAMPLE_RATE;
                
                properties->mod_env3_mode = MOD_ENV3_MODE_EDITOR;
                properties->mod_env3_loop = MOD_ENV3_LOOP_OFF;
                properties->mod_env3_draw_sustain_stage_value = 100;
                properties->mod_env3_draw_time_sec_value = 2048.0f/INTERNAL_SAMPLE_RATE;
            }
            else if (iOperation[0] == '6') {
                #define amp_env12_morph_select_param 0
                #define amp_env1_draw_points_param 1
                #define amp_env2_draw_points_param 2
                
                amp_env12_morph_select = (int)JBox_GetNumber(iParams[amp_env12_morph_select_param]);
                
                unsigned int amp_env1_draw_points_length = JBox_GetStringLength(iParams[amp_env1_draw_points_param]);
                if (amp_env1_draw_points_length > 0) {
                    JBox_GetSubstring(iParams[amp_env1_draw_points_param], 0, amp_env1_draw_points_length, properties->amp_env1_draw_points);
                }
                
                unsigned int amp_env2_draw_points_length = JBox_GetStringLength(iParams[amp_env2_draw_points_param]);
                if (amp_env2_draw_points_length > 0) {
                    JBox_GetSubstring(iParams[amp_env2_draw_points_param], 0, amp_env2_draw_points_length, properties->amp_env2_draw_points);
                }
                
                
                properties->amp_env1_mode = AMP_ENV1_MODE_EDITOR;
                properties->amp_env1_loop = AMP_ENV1_LOOP_OFF;
                properties->amp_env1_draw_sustain_stage_value = 100;
                properties->amp_env1_draw_time_sec_value = 2048.0f/INTERNAL_SAMPLE_RATE;
                
                properties->amp_env2_mode = AMP_ENV2_MODE_EDITOR;
                properties->amp_env2_loop = AMP_ENV2_LOOP_OFF;
                properties->amp_env2_draw_sustain_stage_value = 100;
                properties->amp_env2_draw_time_sec_value = 2048.0f/INTERNAL_SAMPLE_RATE;
            }
            
            routing_t *routing = new routing_t(properties, NULL);
            
            envelope_t *mod_env1 = new envelope_t(properties, routing, ID_MOD1);
            envelope_t *mod_env2 = new envelope_t(properties, routing, ID_MOD2);
            envelope_t *mod_env3 = new envelope_t(properties, routing, ID_MOD3);
            envelope_t *amp_env1 = new envelope_t(properties, routing, ID_AMP1);
            envelope_t *amp_env2 = new envelope_t(properties, routing, ID_AMP2);
            
            TJBox_Float32 *import_data = new TJBox_Float32[3*2048];
            memset(import_data, 0, 3*2048*sizeof(TJBox_Float32));
            
            int number_of_frames = 2;
            int morph_select;
            
            if (iOperation[0] == '3') {
                for (int i = 0; i < 2048; i++) {
                    import_data[i] = mod_env1->tick(true, 1, 1, 0);
                }
                for (int i = 2048; i < 4096; i++) {
                    import_data[i] = mod_env2->tick(true, 1, 1, 0);
                }
                morph_select = mod_env12_morph_select;
            }
            else if (iOperation[0] == '4') {
                for (int i = 0; i < 2048; i++) {
                    import_data[i] = mod_env2->tick(true, 1, 1, 0);
                }
                for (int i = 2048; i < 4096; i++) {
                    import_data[i] = mod_env3->tick(true, 1, 1, 0);
                }
                morph_select = mod_env23_morph_select;
            }
            else if (iOperation[0] == '5') {
                for (int i = 0; i < 2048; i++) {
                    import_data[i] = mod_env1->tick(true, 1, 1, 0);
                }
                for (int i = 2048; i < 4096; i++) {
                    import_data[i] = mod_env2->tick(true, 1, 1, 0);
                }
                for (int i = 4096; i < 6144; i++) {
                    import_data[i] = mod_env3->tick(true, 1, 1, 0);
                }
                number_of_frames = 3;
                morph_select = mod_env123_morph_select;
            }
            else { // iOperation[0] == '6'
                for (int i = 0; i < 2048; i++) {
                    import_data[i] = amp_env1->tick(true, 1, 1, 0);
                }
                for (int i = 2048; i < 4096; i++) {
                    import_data[i] = amp_env2->tick(true, 1, 1, 0);
                }
                morph_select = amp_env12_morph_select;
            }
            
            TJBox_Float32 *sample_buffer = new TJBox_Float32[256*2048];
            memset(sample_buffer, 0, 256*2048*sizeof(TJBox_Float32));
            
            if (morph_select== OSC1_ENV_MORPH_SELECT_OFF) {
                // no morph
                WriteDebug("Mod Env: No morph: Number of frames: %d\n", number_of_frames);
                for (int i = 0; i < 256; i++) {
                    int j;
                    if (i < 256/number_of_frames) {
                        j = 0;
                    }
                    else if (i < 2*256/number_of_frames) {
                        j = 1;
                    }
                    else {
                        j = 2;
                    }
                    for (int k = 0; k < 2048; k++) {
                        sample_buffer[i*2048+k] = import_data[2048*j + k];
                    }
                }
            }
            else if (morph_select == OSC1_ENV_MORPH_SELECT_CROSSFADE) {
                // cross fade
                WriteDebug("Mod En: Crossfade: Number of frames: %d\n", number_of_frames);
                int max_position = number_of_frames-1;
                TJBox_Float32 samples_0[2048];
                TJBox_Float32 samples_1[2048];
                for (int i = 0; i < 256; i++) {
                    TJBox_Float32 fade_position = max_position*(TJBox_Float32)i/255;
                    int j = (int)fade_position;
                    TJBox_Float32 cross_fader = fade_position - j;
                    for (int k = 0; k < 2048; k++) {
                        samples_0[k] = import_data[2048*(j+0)+k];
                    }
                    if (j < max_position) {
                        for (int k = 0; k < 2048; k++) {
                            samples_1[k] = import_data[2048*(j+1)+k];
                        }
                    }
                    else {
                        for (int k = 0; k < 2048; k++) {
                            samples_1[k] = import_data[2048*(j+0)+k];
                        }
                    }
                    WriteDebug("cross fader: %f\n", cross_fader);
                    for (int k = 0; k < 2048; k++) {
                        sample_buffer[i*2048+k] = (1.0f - cross_fader)*samples_0[k] + cross_fader*samples_1[k];
                    }
                }
            }
            else {
                // morph
                WriteDebug("Mod Env: Spectral morph: Number of frames: %d\n", number_of_frames);
                int max_position = number_of_frames-1;
                TJBox_Float32 samples_0[2048];
                TJBox_Float32 samples_1[2048];
                complex_t complex_values_0[1024];
                complex_t complex_values_1[1024];
                for (int i = 0; i < 256; i++) {
                    TJBox_Float32 morph_position = max_position*(TJBox_Float32)i/255;
                    int j = (int)morph_position;
                    TJBox_Float32 cross_fader = morph_position - j;
                    for (int k = 0; k < 2048; k++) {
                        samples_0[k] = import_data[2048*(j+0)+k];
                    }
                    if (j < max_position) {
                        for (int k = 0; k < 2048; k++) {
                            samples_1[k] = import_data[2048*(j+1)+k];
                        }
                    }
                    else {
                        for (int k = 0; k < 2048; k++) {
                            samples_1[k] = import_data[2048*(j+0)+k];
                        }
                    }
                    JBox_FFTRealForward(11, samples_0);
                    JBox_FFTRealForward(11, samples_1);
                    for (int k = 0; k < 1024; k++) {
                        complex_values_0[k].a = samples_0[2*k+0];
                        complex_values_0[k].b = samples_0[2*k+1];
                        complex_values_0[k].calc_polar();
                        complex_values_1[k].a = samples_1[2*k+0];
                        complex_values_1[k].b = samples_1[2*k+1];
                        complex_values_1[k].calc_polar();
                        if (complex_values_0[k].mag < 1e-4) {
                            complex_values_0[k].arg = complex_values_1[k].arg;
                        }
                    }
                    // morph
                    complex_t complex_values_morph[1024];
                    for (int k = 0; k < 1024; k++) {
                        while (complex_values_1[k].arg - complex_values_0[k].arg > 0.5f) {
                            complex_values_0[k].arg += 1.0f;
                        }
                        while (complex_values_0[k].arg - complex_values_1[k].arg > 0.5f) {
                            complex_values_1[k].arg += 1.0f;
                        }
                        complex_values_morph[k].mag = (1.0f - cross_fader)*complex_values_0[k].mag + cross_fader*complex_values_1[k].mag;
                        complex_values_morph[k].arg = (1.0f - cross_fader)*complex_values_0[k].arg + cross_fader*complex_values_1[k].arg;
                        complex_values_morph[k].calc_cartesian();
                        sample_buffer[i*2048+2*k+0] = complex_values_morph[k].a;
                        sample_buffer[i*2048+2*k+1] = complex_values_morph[k].b;
                    }
                    JBox_FFTRealInverse(11, sample_buffer+i*2048);
                }
            }
            // normalize
            for (int i = 0; i < 256; i++) {
                // x_max = max(x);
                // x_min = min(x);
                TJBox_Float32 my_min = +1.0;
                TJBox_Float32 my_max = -1.0;
                for (int j = 0; j < 2048; j++) {
                    int k = 2048*i + j;
                    if (sample_buffer[k] < my_min) {
                        my_min = sample_buffer[k];
                    }
                    if (sample_buffer[k] > my_max) {
                        my_max = sample_buffer[k];
                    }
                }
                // x = x - (x_max + x_min)/2;
                if (my_max > my_min) {
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        sample_buffer[k] = sample_buffer[k] - (my_max + my_min)/2;
                    }
                }
                // x_max = max(x);
                TJBox_Float32 my_abs_max = 0.0;
                for (int j = 0; j < 2048; j++) {
                    int k = 2048*i + j;
                    if (my_fabs(sample_buffer[k]) > my_abs_max) {
                        my_abs_max = my_fabs(sample_buffer[k]);
                    }
                }
                // x = x/x_max;
                if (my_abs_max > 0.0) {
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        sample_buffer[k] = sample_buffer[k]/my_abs_max;
                    }
                }
            }
            return sample_buffer;
        }
        // Not Mod Envelopes 2-3
        TJBox_Float32 *sample_buffer = new TJBox_Float32[256*2048];
        memset(sample_buffer, 0, 256*2048*sizeof(TJBox_Float32));
        TJBox_Value sample_value = iParams[0];
        TJBox_SampleInfo sample_info = JBox_GetSampleInfo(sample_value);
        WriteDebug("create_native_object: sample, channels: %d, frame count: %lld, resident frame count: %lld\n", sample_info.fChannels, sample_info.fFrameCount, sample_info.fResidentFrameCount);
        if (iOperation[0] == '1' || iOperation[0] == 'l') { // legacy samples
            int wavetable_select = 0;
            if (iOperation[0] != 'l') { // not LFO
                wavetable_select = (int)JBox_GetNumber(iParams[1]);
            }
            if (sample_info.fFrameCount == 256*2048 || iOperation[0] == 'l') {
                WriteDebug("Legacy: full table\n");
                JBox_GetSampleData(sample_value, 0, (TJBox_AudioFramePos)sample_info.fFrameCount, sample_buffer);
                /*
                // get initial phase for phase adjustment
                TJBox_Float32 samples[2048];
                JBox_GetSampleData(sample_value, 0, 2048, samples);
                JBox_FFTRealForward(11, samples);
                complex_t fundamental;
                fundamental.a = samples[2];
                fundamental.b = samples[3];
                fundamental.calc_polar();
                int offset = -(int)(2048*fundamental.arg + 0.5f);
                for (int i = 0; i < number_of_frames; i++) {
                    JBox_GetSampleData(sample_value, 2048*i, 2048*i + 2048, samples);
                    for (int j = 0; j < 2048; j++) {
                        int k = j + offset + 1024; // phase adjustment
                        k %= 2048;
                        if (k < 0) {
                            k += 2048;
                        }
                        sample_buffer[i*2048 + j] = samples[k];
                    }
                }
                */
            }
            else if (sample_info.fFrameCount % 2048 == 0 && sample_info.fFrameCount < 256*2048){
                int number_of_frames = (int)sample_info.fFrameCount/2048;
                WriteDebug("Legacy: Spectral morph: Number of frames: %d\n", number_of_frames);
                // morph
                TJBox_Float32 section_size = 256.0f/(number_of_frames-1);
                TJBox_Float32 samples_0[2048];
                TJBox_Float32 samples_1[2048];
                complex_t complex_values_0[1024];
                complex_t complex_values_1[1024];
                TJBox_Float32 section_begin = 0.0;
                int j_prev = -1;
                for (int i = 0; i < 256; i++) {
                    int j = (int)(i/section_size);
                    if (j != j_prev) {
                        section_begin = j*section_size;
                        JBox_GetSampleData(sample_value, 2048*(j+0), 2048*(j+0) + 2048, samples_0);
                        JBox_GetSampleData(sample_value, 2048*(j+1), 2048*(j+1) + 2048, samples_1);
                        JBox_FFTRealForward(11, samples_0);
                        JBox_FFTRealForward(11, samples_1);
                        for (int k = 0; k < 1024; k++) {
                            complex_values_0[k].a = samples_0[2*k+0];
                            complex_values_0[k].b = samples_0[2*k+1];
                            complex_values_0[k].calc_polar();
                            complex_values_1[k].a = samples_1[2*k+0];
                            complex_values_1[k].b = samples_1[2*k+1];
                            complex_values_1[k].calc_polar();
                            if (complex_values_0[k].mag < 1e-4) {
                                complex_values_0[k].arg = complex_values_1[k].arg;
                            }
                        }
                        j_prev = j;
                    }
                    // morph
                    TJBox_Float32 cross_fader = (i - section_begin)/section_size;
                    complex_t complex_values_morph[1024];
                    for (int k = 0; k < 1024; k++) {
                        complex_values_morph[k].mag = (1.0f - cross_fader)*complex_values_0[k].mag + cross_fader*complex_values_1[k].mag;
                        complex_values_morph[k].arg = (1.0f - cross_fader)*complex_values_0[k].arg + cross_fader*complex_values_1[k].arg;
                        complex_values_morph[k].calc_cartesian();
                        sample_buffer[i*2048+2*k+0] = complex_values_morph[k].a;
                        sample_buffer[i*2048+2*k+1] = complex_values_morph[k].b;
                    }
                    JBox_FFTRealInverse(11, sample_buffer+i*2048);
                }
            }
            else {
                // error
            }
            // normalize
            if (wavetable_select != 64 && wavetable_select != 65 && wavetable_select != 66) {
                for (int i = 0; i < 256; i++) {
                    // x_max = max(x);
                    // x_min = min(x);
                    TJBox_Float32 my_min = +1.0;
                    TJBox_Float32 my_max = -1.0;
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        if (sample_buffer[k] < my_min) {
                            my_min = sample_buffer[k];
                        }
                        if (sample_buffer[k] > my_max) {
                            my_max = sample_buffer[k];
                        }
                    }
                    // x = x - (x_max + x_min)/2;
                    if (my_max > my_min) {
                        for (int j = 0; j < 2048; j++) {
                            int k = 2048*i + j;
                            sample_buffer[k] = sample_buffer[k] - (my_max + my_min)/2;
                        }
                    }
                    // x_max = max(x);
                    TJBox_Float32 my_abs_max = 0.0;
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        if (my_fabs(sample_buffer[k]) > my_abs_max) {
                            my_abs_max = my_fabs(sample_buffer[k]);
                        }
                    }
                    // x = x/x_max;
                    if (my_abs_max > 0.0) {
                        for (int j = 0; j < 2048; j++) {
                            int k = 2048*i + j;
                            sample_buffer[k] = sample_buffer[k]/my_abs_max;
                        }
                    }
                }
            }
        }
        else { // User sample
            TJBox_Float32 *import_data = new TJBox_Float32[256*2048];
            memset(import_data, 0, 256*2048*sizeof(TJBox_Float32));
            int morph_select = (int)JBox_GetNumber(iParams[1]);
            if (sample_info.fFrameCount == 256*2048 && (morph_select == OSC1_MORPH_SELECT_OFF || morph_select == OSC1_MORPH_SELECT_CROSSFADE_ALL_FRAMES || morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_ALL_FRAMES)) {
                WriteDebug("User: full table\n");
                JBox_GetSampleData(sample_value, 0, (TJBox_AudioFramePos)sample_info.fFrameCount, sample_buffer);
            }
            else if (sample_info.fFrameCount % 2048 == 0 && sample_info.fFrameCount < 256*2048) {
                int number_of_frames = (int)sample_info.fFrameCount/2048;
                if (morph_select == OSC1_MORPH_SELECT_OFF) {
                    // no morph
                    WriteDebug("User: No morph: Number of frames: %d\n", number_of_frames);
                    TJBox_Float32 samples_0[2048];
                    for (int i = 0; i < 256; i++) {
                        int max_position = number_of_frames-1;
                        TJBox_Float32 fade_position = max_position*(TJBox_Float32)i/255;
                        int j = (int)fade_position;
                        JBox_GetSampleData(sample_value, 2048*j, 2048*j + 2048, samples_0);
                        for (int k = 0; k < 2048; k++) {
                            sample_buffer[i*2048+k] = samples_0[k];
                        }
                    }
                }
                else if (morph_select <= OSC1_MORPH_SELECT_CROSSFADE_ALL_FRAMES) {
                    // cross fade
                    WriteDebug("User: Crossfade: Number of frames: %d\n", number_of_frames);
                    int max_position = number_of_frames-1;
                    if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_2_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_CROSSFADE_3_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_CROSSFADE_4_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_CROSSFADE_5_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_CROSSFADE_6_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_CROSSFADE_7_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_CROSSFADE_8_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_CROSSFADE_9_FRAMES) {
                        if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_2_FRAMES && number_of_frames >= 2) {
                            number_of_frames = 2;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_3_FRAMES && number_of_frames >= 3) {
                            number_of_frames = 3;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_4_FRAMES && number_of_frames >= 4) {
                            number_of_frames = 4;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_5_FRAMES && number_of_frames >= 5) {
                            number_of_frames = 5;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_6_FRAMES && number_of_frames >= 6) {
                            number_of_frames = 6;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_7_FRAMES && number_of_frames >= 7) {
                            number_of_frames = 7;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_8_FRAMES && number_of_frames >= 8) {
                            number_of_frames = 8;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_9_FRAMES && number_of_frames >= 9) {
                            number_of_frames = 9;
                        }
                    }
                    for (int frame = 0; frame < number_of_frames; frame++) {
                        int frame_pos = (int)(frame*max_position/((TJBox_Float32)(number_of_frames-1)));
                        // copy to frame
                        JBox_GetSampleData(sample_value, 2048*frame_pos, 2048*frame_pos + 2048, import_data+2048*frame);
                    }
                    max_position = number_of_frames-1;
                    TJBox_Float32 samples_0[2048];
                    TJBox_Float32 samples_1[2048];
                    for (int i = 0; i < 256; i++) {
                        TJBox_Float32 fade_position = max_position*(TJBox_Float32)i/255;
                        int j = (int)fade_position;
                        TJBox_Float32 cross_fader = fade_position - j;
                        for (int k = 0; k < 2048; k++) {
                            samples_0[k] = import_data[2048*(j+0)+k];
                        }
                        if (j < max_position) {
                            for (int k = 0; k < 2048; k++) {
                                samples_1[k] = import_data[2048*(j+1)+k];
                            }
                        }
                        else {
                            for (int k = 0; k < 2048; k++) {
                                samples_1[k] = import_data[2048*(j+0)+k];
                            }
                        }
                        WriteDebug("cross fader: %f\n", cross_fader);
                        for (int k = 0; k < 2048; k++) {
                            sample_buffer[i*2048+k] = (1.0f - cross_fader)*samples_0[k] + cross_fader*samples_1[k];
                        }
                    }
                }
                else {
                    // morph
                    WriteDebug("User: Spectral morph: Number of frames: %d\n", number_of_frames);
                    int max_position = number_of_frames-1;
                    if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_2_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_3_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_4_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_5_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_6_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_7_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_8_FRAMES ||
                        morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_9_FRAMES) {
                        if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_2_FRAMES && number_of_frames >= 2) {
                            number_of_frames = 2;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_3_FRAMES && number_of_frames >= 3) {
                            number_of_frames = 3;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_4_FRAMES && number_of_frames >= 4) {
                            number_of_frames = 4;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_5_FRAMES && number_of_frames >= 5) {
                            number_of_frames = 5;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_6_FRAMES && number_of_frames >= 6) {
                            number_of_frames = 6;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_7_FRAMES && number_of_frames >= 7) {
                            number_of_frames = 7;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_8_FRAMES && number_of_frames >= 8) {
                            number_of_frames = 8;
                        }
                        else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_9_FRAMES && number_of_frames >= 9) {
                            number_of_frames = 9;
                        }
                    }
                    for (int frame = 0; frame < number_of_frames; frame++) {
                        int frame_pos = (int)(frame*max_position/((TJBox_Float32)(number_of_frames-1)));
                        // copy to frame
                        JBox_GetSampleData(sample_value, 2048*frame_pos, 2048*frame_pos + 2048, import_data+2048*frame);
                    }
                    max_position = number_of_frames-1;
                    TJBox_Float32 samples_0[2048];
                    TJBox_Float32 samples_1[2048];
                    complex_t complex_values_0[1024];
                    complex_t complex_values_1[1024];
                    for (int i = 0; i < 256; i++) {
                        TJBox_Float32 morph_position = max_position*(TJBox_Float32)i/255;
                        int j = (int)morph_position;
                        TJBox_Float32 cross_fader = morph_position - j;
                        for (int k = 0; k < 2048; k++) {
                            samples_0[k] = import_data[2048*(j+0)+k];
                        }
                        if (j < max_position) {
                            for (int k = 0; k < 2048; k++) {
                                samples_1[k] = import_data[2048*(j+1)+k];
                            }
                        }
                        else {
                            for (int k = 0; k < 2048; k++) {
                                samples_1[k] = import_data[2048*(j+0)+k];
                            }
                        }
                        JBox_FFTRealForward(11, samples_0);
                        JBox_FFTRealForward(11, samples_1);
                        for (int k = 0; k < 1024; k++) {
                            complex_values_0[k].a = samples_0[2*k+0];
                            complex_values_0[k].b = samples_0[2*k+1];
                            complex_values_0[k].calc_polar();
                            complex_values_1[k].a = samples_1[2*k+0];
                            complex_values_1[k].b = samples_1[2*k+1];
                            complex_values_1[k].calc_polar();
                            if (complex_values_0[k].mag < 1e-4) {
                                complex_values_0[k].arg = complex_values_1[k].arg;
                            }
                        }
                        // morph
                        complex_t complex_values_morph[1024];
                        for (int k = 0; k < 1024; k++) {
                            while (complex_values_1[k].arg - complex_values_0[k].arg > 0.5f) {
                                complex_values_0[k].arg += 1.0f;
                            }
                            while (complex_values_0[k].arg - complex_values_1[k].arg > 0.5f) {
                                complex_values_1[k].arg += 1.0f;
                            }
                            complex_values_morph[k].mag = (1.0f - cross_fader)*complex_values_0[k].mag + cross_fader*complex_values_1[k].mag;
                            complex_values_morph[k].arg = (1.0f - cross_fader)*complex_values_0[k].arg + cross_fader*complex_values_1[k].arg;
                            complex_values_morph[k].calc_cartesian();
                            sample_buffer[i*2048+2*k+0] = complex_values_morph[k].a;
                            sample_buffer[i*2048+2*k+1] = complex_values_morph[k].b;
                        }
                        JBox_FFTRealInverse(11, sample_buffer+i*2048);
                    }
                }
            }
            else {
                // import
                WriteDebug("User: Non-Serum Import\n");
                int min_period = 100;
                int max_period = 4096;
                int play_start = (int)(sample_info.fFrameCount*JBox_GetNumber(iParams[2]));
                int play_end = (int)(sample_info.fFrameCount*JBox_GetNumber(iParams[3]));
                int my_frame_count = play_end - play_start;
                TJBox_Float32 *sample_data = new TJBox_Float32[sample_info.fChannels*my_frame_count];
                JBox_GetSampleData(sample_value, play_start, play_end, sample_data);
                if (my_frame_count/2 < max_period) {
                    max_period = my_frame_count/2;
                }
                double global_period_est = period_estimation(sample_data+my_frame_count/2, my_frame_count/2, sample_info.fChannels, min_period, max_period, true, true);
                double position = global_period_est;
                double num_periods = my_frame_count/global_period_est;
                WriteDebug("Global Period Estimation: %f, Num periods: %f\n", global_period_est, num_periods);
                int fade_size = 256;
                int number_of_frames = 0;
                for (int i = 0; i < 256; i++) {
                    int pos_int = (int)position;
                    if (pos_int + (int)(4*global_period_est) >= my_frame_count || pos_int+(2048+fade_size)*(global_period_est+10)/2048.0 >= my_frame_count) {
                        break;
                    }
                    number_of_frames++;
                    double period_est = period_estimation(sample_data+sample_info.fChannels*pos_int, (int)(4*global_period_est), sample_info.fChannels, (int)(global_period_est-10), (int)(global_period_est+10), true, false);
                    WriteDebug("Period Estimation: %f\n", period_est);
                    double x = pos_int;
                    double x_incr = period_est/2048.0;
                    TJBox_Float32 samples[2048];
                    for (int j = 0; j < 2048; j++) {
                        int x_int = (int)x;
                        double interp = x - x_int;
                        samples[j] = (TJBox_Float32)((1.0 - interp)*sample_data[sample_info.fChannels*x_int] + interp*sample_data[sample_info.fChannels*(x_int+1)]);
                        x = x + x_incr;
                    }
                    for (int j = 0; j < fade_size; j++) {
                        TJBox_Float32 fader = j/(TJBox_Float32)fade_size;
                        int x_int = (int)x;
                        double interp = x - x_int;
                        samples[j] = fader*samples[j] + (1 - fader)*(TJBox_Float32)((1.0 - interp)*sample_data[sample_info.fChannels*x_int] + interp*sample_data[sample_info.fChannels*(x_int+1)]);
                        x = x + x_incr;
                    }
                    for (int k = 0; k < 2048; k++) {
                        import_data[i*2048+k] = samples[k];
                    }
                    double hop_size = period_est*(int)(num_periods/256.0);
                    if (hop_size < period_est) {
                        hop_size = period_est;
                    }
                    position = position + hop_size;
                    while (position < (i+1)*my_frame_count/256.0) {
                        position += period_est;
                    }
                }
                if (number_of_frames == 0) {
                    // very short - just read samples directly
                    for (int i = 0; i < my_frame_count; i++) {
                        import_data[i] = sample_data[sample_info.fChannels*i];
                    }
                    number_of_frames = (int)(my_frame_count/2048);
                    if (my_frame_count % 2048) {
                        number_of_frames++;
                    }
                }
                // Initial normalization
                for (int i = 0; i < number_of_frames; i++) {
                    // x_max = max(x);
                    // x_min = min(x);
                    TJBox_Float32 my_min = +1.0;
                    TJBox_Float32 my_max = -1.0;
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        if (import_data[k] < my_min) {
                            my_min = import_data[k];
                        }
                        if (import_data[k] > my_max) {
                            my_max = import_data[k];
                        }
                    }
                    // x = x - (x_max + x_min)/2;
                    if (my_max > my_min) {
                        for (int j = 0; j < 2048; j++) {
                            int k = 2048*i + j;
                            import_data[k] = import_data[k] - (my_max + my_min)/2;
                        }
                    }
                    // x_max = max(x);
                    TJBox_Float32 my_abs_max = 0.0;
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        if (my_fabs(import_data[k]) > my_abs_max) {
                            my_abs_max = my_fabs(import_data[k]);
                        }
                    }
                    // x = x/x_max;
                    if (my_abs_max > 0.0) {
                        for (int j = 0; j < 2048; j++) {
                            int k = 2048*i + j;
                            import_data[k] = import_data[k]/my_abs_max;
                        }
                    }
                }
                if (number_of_frames == 256 && (morph_select == OSC1_MORPH_SELECT_OFF || morph_select == OSC1_MORPH_SELECT_CROSSFADE_ALL_FRAMES || morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_ALL_FRAMES)) {
                    // long sample
                    for (int i = 0; i < number_of_frames; i++) {
                        for (int k = 0; k < 2048; k++) {
                            sample_buffer[i*2048+k] = import_data[i*2048+k];
                        }
                    }
                }
                else if (number_of_frames >= 1) {
                    // short sample
                    if (morph_select == OSC1_MORPH_SELECT_OFF) {
                        // no morph
                        WriteDebug("User: Non-Serum Import: No morph: Number of frames: %d\n", number_of_frames);
                        TJBox_Float32 samples_0[2048];
                        for (int i = 0; i < 256; i++) {
                            int max_position = number_of_frames-1;
                            TJBox_Float32 fade_position = max_position*(TJBox_Float32)i/255;
                            int j = (int)fade_position;
                            for (int k = 0; k < 2048; k++) {
                                samples_0[k] = import_data[2048*(j+0)+k];
                            }
                            for (int k = 0; k < 2048; k++) {
                                sample_buffer[i*2048+k] = samples_0[k];
                            }
                        }
                    }
                    else if (morph_select <= OSC1_MORPH_SELECT_CROSSFADE_ALL_FRAMES) {
                        // cross fade
                        WriteDebug("User: Non-Serum Import: Crossfade: Number of frames: %d\n", number_of_frames);
                        int max_position = number_of_frames-1;
                        if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_2_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_CROSSFADE_3_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_CROSSFADE_4_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_CROSSFADE_5_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_CROSSFADE_6_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_CROSSFADE_7_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_CROSSFADE_8_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_CROSSFADE_9_FRAMES) {
                            if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_2_FRAMES && number_of_frames >= 2) {
                                number_of_frames = 2;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_3_FRAMES && number_of_frames >= 3) {
                                number_of_frames = 3;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_4_FRAMES && number_of_frames >= 4) {
                                number_of_frames = 4;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_5_FRAMES && number_of_frames >= 5) {
                                number_of_frames = 5;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_6_FRAMES && number_of_frames >= 6) {
                                number_of_frames = 6;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_7_FRAMES && number_of_frames >= 7) {
                                number_of_frames = 7;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_8_FRAMES && number_of_frames >= 8) {
                                number_of_frames = 8;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_CROSSFADE_9_FRAMES && number_of_frames >= 9) {
                                number_of_frames = 9;
                            }
                            for (int frame = 1; frame < number_of_frames; frame++) {
                                int frame_pos = (int)(frame*max_position/((TJBox_Float32)(number_of_frames-1)));
                                // copy to frame
                                for (int k = 0; k < 2048; k++) {
                                    import_data[2048*frame+k] = import_data[2048*frame_pos+k];
                                }
                            }
                        }
                        max_position = number_of_frames-1;
                        TJBox_Float32 samples_0[2048];
                        TJBox_Float32 samples_1[2048];
                        for (int i = 0; i < 256; i++) {
                            TJBox_Float32 fade_position = max_position*(TJBox_Float32)i/255;
                            int j = (int)fade_position;
                            TJBox_Float32 cross_fader = fade_position - j;
                            for (int k = 0; k < 2048; k++) {
                                samples_0[k] = import_data[2048*(j+0)+k];
                            }
                            if (j < max_position) {
                                for (int k = 0; k < 2048; k++) {
                                    samples_1[k] = import_data[2048*(j+1)+k];
                                }
                            }
                            else {
                                for (int k = 0; k < 2048; k++) {
                                    samples_1[k] = import_data[2048*(j+0)+k];
                                }
                            }
                            WriteDebug("cross fader: %f\n", cross_fader);
                            for (int k = 0; k < 2048; k++) {
                                sample_buffer[i*2048+k] = (1.0f - cross_fader)*samples_0[k] + cross_fader*samples_1[k];
                            }
                        }
                    }
                    else {
                        // morph
                        WriteDebug("User: Non-Serum Import: Spectral morph: Number of frames: %d\n", number_of_frames);
                        int max_position = number_of_frames-1;
                        if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_2_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_3_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_4_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_5_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_6_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_7_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_8_FRAMES ||
                            morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_9_FRAMES) {
                            if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_2_FRAMES && number_of_frames >= 2) {
                                number_of_frames = 2;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_3_FRAMES && number_of_frames >= 3) {
                                number_of_frames = 3;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_4_FRAMES && number_of_frames >= 4) {
                                number_of_frames = 4;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_5_FRAMES && number_of_frames >= 5) {
                                number_of_frames = 5;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_6_FRAMES && number_of_frames >= 6) {
                                number_of_frames = 6;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_7_FRAMES && number_of_frames >= 7) {
                                number_of_frames = 7;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_8_FRAMES && number_of_frames >= 8) {
                                number_of_frames = 8;
                            }
                            else if (morph_select == OSC1_MORPH_SELECT_SPECTRAL_MORPH_9_FRAMES && number_of_frames >= 9) {
                                number_of_frames = 9;
                            }
                            for (int frame = 1; frame < number_of_frames; frame++) {
                                int frame_pos = (int)(frame*max_position/((TJBox_Float32)(number_of_frames-1)));
                                // copy to frame
                                for (int k = 0; k < 2048; k++) {
                                    import_data[2048*frame+k] = import_data[2048*frame_pos+k];
                                }
                            }
                        }
                        max_position = number_of_frames-1;
                        TJBox_Float32 samples_0[2048];
                        TJBox_Float32 samples_1[2048];
                        complex_t complex_values_0[1024];
                        complex_t complex_values_1[1024];
                        for (int i = 0; i < 256; i++) {
                            TJBox_Float32 morph_position = max_position*(TJBox_Float32)i/255;
                            int j = (int)morph_position;
                            TJBox_Float32 cross_fader = morph_position - j;
                            for (int k = 0; k < 2048; k++) {
                                samples_0[k] = import_data[2048*(j+0)+k];
                            }
                            if (j < max_position) {
                                for (int k = 0; k < 2048; k++) {
                                    samples_1[k] = import_data[2048*(j+1)+k];
                                }
                            }
                            else {
                                for (int k = 0; k < 2048; k++) {
                                    samples_1[k] = import_data[2048*(j+0)+k];
                                }
                            }
                            JBox_FFTRealForward(11, samples_0);
                            JBox_FFTRealForward(11, samples_1);
                            for (int k = 0; k < 1024; k++) {
                                complex_values_0[k].a = samples_0[2*k+0];
                                complex_values_0[k].b = samples_0[2*k+1];
                                complex_values_0[k].calc_polar();
                                complex_values_1[k].a = samples_1[2*k+0];
                                complex_values_1[k].b = samples_1[2*k+1];
                                complex_values_1[k].calc_polar();
                                if (complex_values_0[k].mag < 1e-4) {
                                    complex_values_0[k].arg = complex_values_1[k].arg;
                                }
                            }
                            // morph
                            complex_t complex_values_morph[1024];
                            for (int k = 0; k < 1024; k++) {
                                while (complex_values_1[k].arg - complex_values_0[k].arg > 0.5f) {
                                    complex_values_0[k].arg += 1.0f;
                                }
                                while (complex_values_0[k].arg - complex_values_1[k].arg > 0.5f) {
                                    complex_values_1[k].arg += 1.0f;
                                }
                                complex_values_morph[k].mag = (1.0f - cross_fader)*complex_values_0[k].mag + cross_fader*complex_values_1[k].mag;
                                complex_values_morph[k].arg = (1.0f - cross_fader)*complex_values_0[k].arg + cross_fader*complex_values_1[k].arg;
                                complex_values_morph[k].calc_cartesian();
                                sample_buffer[i*2048+2*k+0] = complex_values_morph[k].a;
                                sample_buffer[i*2048+2*k+1] = complex_values_morph[k].b;
                            }
                            JBox_FFTRealInverse(11, sample_buffer+i*2048);
                        }
                    }
                }
                // Final normalization
                /*
                for (int i = 0; i < 256; i++) {
                    // x_max = max(abs(x));
                    TJBox_Float32 my_max = 0.0;
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        if (fabs(sample_buffer[k]) > my_max) {
                            my_max = fabs(sample_buffer[k]);
                        }
                    }
                    // x = x/x_max;
                    if (my_max > 0.0) {
                        for (int j = 0; j < 2048; j++) {
                            int k = 2048*i + j;
                            sample_buffer[k] = sample_buffer[k]/my_max;
                        }
                    }
                }
                */
                for (int i = 0; i < 256; i++) {
                    // x_max = max(x);
                    // x_min = min(x);
                    TJBox_Float32 my_min = +1.0;
                    TJBox_Float32 my_max = -1.0;
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        if (sample_buffer[k] < my_min) {
                            my_min = sample_buffer[k];
                        }
                        if (sample_buffer[k] > my_max) {
                            my_max = sample_buffer[k];
                        }
                    }
                    // x = x - (x_max + x_min)/2;
                    if (my_max > my_min) {
                        for (int j = 0; j < 2048; j++) {
                            int k = 2048*i + j;
                            sample_buffer[k] = sample_buffer[k] - (my_max + my_min)/2;
                        }
                    }
                    // x_max = max(x);
                    TJBox_Float32 my_abs_max = 0.0;
                    for (int j = 0; j < 2048; j++) {
                        int k = 2048*i + j;
                        if (my_fabs(sample_buffer[k]) > my_abs_max) {
                            my_abs_max = my_fabs(sample_buffer[k]);
                        }
                    }
                    // x = x/x_max;
                    if (my_abs_max > 0.0) {
                        for (int j = 0; j < 2048; j++) {
                            int k = 2048*i + j;
                            sample_buffer[k] = sample_buffer[k]/my_abs_max;
                        }
                    }
                }
            }
        }
        WriteDebug("Sample buffer @ %x\n", (unsigned int)(unsigned long)sample_buffer);
        return sample_buffer;
    }
    else {
        return NULL;
    }
}

#define ACF_CHUNK 16384

double dsp_t::period_estimation(TJBox_Float32 *samples, int chunk_size, int num_channels, int min, int max, bool use_max, bool use_slope) {
    if (chunk_size > ACF_CHUNK) {
        chunk_size = ACF_CHUNK;
    }
    // WACF - Patricio de la Cuadra, Aaron Master, Craig Sapp - Efficient Pitch Detection Techniques for Interactive Music
    double autocorrelation[ACF_CHUNK];
    for (int i = 0; i < ACF_CHUNK; i++) {
        autocorrelation[i] = 0.0;
    }
    double amdf[ACF_CHUNK];
    for (int i = 0; i < max-min; i++) {
        //TJBox_Float32 top_sum = 0.0;
        //TJBox_Float32 bot_sum = 0.0;
        autocorrelation[i] = 0.0;
        amdf[i] = 0.0;
        for (int j = 0; j < chunk_size-min-i; j++) {
            //top_sum += samples[num_channels*j]*samples[num_channels*(min+i+j)];
            //bot_sum += samples[num_channels*j]*samples[num_channels*j];
            autocorrelation[i] += samples[num_channels*j]*samples[num_channels*(min+i+j)];
            amdf[i] += my_fabs(samples[num_channels*j] - samples[num_channels*(min+i+j)]);
        }
        //autocorrelation[i] = top_sum/bot_sum;
        autocorrelation[i] /= chunk_size-min-i;
        amdf[i] /= chunk_size-min-i;
        autocorrelation[i] = autocorrelation[i]/(1.0f + amdf[i]);
        if (use_slope) {
            autocorrelation[i] *= 1.0 - 1e-5*i;
        }
    }
    // smooth
    double autocorrelation_smoothed[ACF_CHUNK];
    for (int i = 0; i < ACF_CHUNK; i++) {
        autocorrelation_smoothed[i] = 0.0;
    }
    for (int i = 0; i < max-min; i++) {
        double smoothed = 0.0;
        if (i == 0) {
            smoothed = (autocorrelation[i+0] + autocorrelation[i+1])/2.0f;
        }
        else if (i == max-min-1) {
            smoothed = (autocorrelation[i-1] + autocorrelation[i+0])/2.0f;
        }
        else {
            smoothed = (0.5*autocorrelation[i-1] + autocorrelation[i+0] + 0.5*autocorrelation[i+1])/2.0f;
        }
        autocorrelation_smoothed[i] = smoothed;
        autocorrelation_smoothed[i] = autocorrelation[i]; // !!! Don't smooth
    }
    // find peak
    int index = 0;
    if (use_max) {
         // find max
         double max_ac = -1.0f;
         for (int i = 0; i < max-min; i++) {
             if (autocorrelation_smoothed[i] > max_ac) {
                 max_ac = autocorrelation_smoothed[i];
                 index = i;
             }
         }
    }
    else {
        // find peak
        for (int i = 1; i < max-min-1; i++) {
            if (autocorrelation_smoothed[i] > autocorrelation_smoothed[i-1] && autocorrelation_smoothed[i] > autocorrelation_smoothed[i+1]) {
                index = i;
                break;
            }
        }
    }
    // interpolate
    if (index > 0 && index < max-min-1) {
        double y1 = autocorrelation_smoothed[index-1];
        double y2 = autocorrelation_smoothed[index+0];
        double y3 = autocorrelation_smoothed[index+1];
        double d = (y3 - y1) / (2 * (2 * y2 - y1 - y3));
        return min + index + d;
    }
    else {
        return (double)(min + index);
    }
}

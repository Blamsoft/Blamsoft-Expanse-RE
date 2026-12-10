// Expanse Hyperwave Synthesizer Main
// Copyright 2016 Blamsoft, Inc.
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"
#include "simd.h"
#include "lfos.h"
#include "routing.h"

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance_index] = (int)propertyTag;
    // Note On LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_on");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_on_index] = (int)propertyTag;
    // Pitch Wheel
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_bend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_bend_index] = (int)propertyTag;
    // Mod Wheel
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_wheel");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_wheel_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "expression");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[expression_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "aftertouch");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[aftertouch_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "breath_control");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[breath_control_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "sustain_pedal");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[sustain_pedal_index] = (int)propertyTag;
    // Pitch Wheel Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_wheel_range");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_wheel_range_index] = (int)propertyTag;
    // Polyphony
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "polyphony");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[polyphony_index] = (int)propertyTag;
    // Keyboard Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "legato");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[legato_index] = (int)propertyTag;
    // Portamento
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "portamento_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[portamento_amount_index] = (int)propertyTag;
    // Portamento Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "portamento_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[portamento_mode_index] = (int)propertyTag;
    // Glide Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "portamento_glide_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[portamento_glide_mode_index] = (int)propertyTag;
    // Time Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "portamento_time_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[portamento_time_mode_index] = (int)propertyTag;
    // Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "volume");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[volume_index] = (int)propertyTag;
    // Waveform 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_1_index] = (int)propertyTag;
    // Waveform 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_2_index] = (int)propertyTag;
    // Waveform 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_3_index] = (int)propertyTag;
    // Waveform 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_4_index] = (int)propertyTag;
    // Waveform 5
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_5_index] = (int)propertyTag;
    // Waveform 6
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_6_index] = (int)propertyTag;
    // Waveform 7
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_7_index] = (int)propertyTag;
    // Waveform 8
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_8_index] = (int)propertyTag;
    // Waveform 9
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_9");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_9_index] = (int)propertyTag;
    // Waveform 10
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_10");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_10_index] = (int)propertyTag;
    // Waveform 11
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_11");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_11_index] = (int)propertyTag;
    // Waveform 12
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_12");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_12_index] = (int)propertyTag;
    // Waveform 13
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_13");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_13_index] = (int)propertyTag;
    // Waveform 14
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_14");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_14_index] = (int)propertyTag;
    // Waveform 15
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_15");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_15_index] = (int)propertyTag;
    // Waveform 16
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_16");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_16_index] = (int)propertyTag;
    // Waveform 17
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_17");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_17_index] = (int)propertyTag;
    // Waveform 18
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_18");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_18_index] = (int)propertyTag;
    // Waveform 19
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_19");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_19_index] = (int)propertyTag;
    // Waveform 20
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_20");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_20_index] = (int)propertyTag;
    // Waveform 21
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_21");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_21_index] = (int)propertyTag;
    // Waveform 22
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_22");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_22_index] = (int)propertyTag;
    // Waveform 23
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_23");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_23_index] = (int)propertyTag;
    // Waveform 24
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_24");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_24_index] = (int)propertyTag;
    // Waveform 25
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_25");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_25_index] = (int)propertyTag;
    // Waveform 26
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_26");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_26_index] = (int)propertyTag;
    // Waveform 27
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_27");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_27_index] = (int)propertyTag;
    // Waveform 28
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_28");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_28_index] = (int)propertyTag;
    // Waveform 29
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_29");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_29_index] = (int)propertyTag;
    // Waveform 30
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_30");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_30_index] = (int)propertyTag;
    // Waveform 31
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_31");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_31_index] = (int)propertyTag;
    // Waveform 32
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_32");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_32_index] = (int)propertyTag;
    // Waveform 33
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_33");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_33_index] = (int)propertyTag;
    // Waveform 34
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_34");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_34_index] = (int)propertyTag;
    // Waveform 35
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_35");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_35_index] = (int)propertyTag;
    // Waveform 36
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_36");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_36_index] = (int)propertyTag;
    // Waveform 37
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_37");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_37_index] = (int)propertyTag;
    // Waveform 38
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_38");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_38_index] = (int)propertyTag;
    // Waveform 39
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_39");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_39_index] = (int)propertyTag;
    // Waveform 40
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_40");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_40_index] = (int)propertyTag;
    // Waveform 41
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_41");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_41_index] = (int)propertyTag;
    // Waveform 42
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_42");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_42_index] = (int)propertyTag;
    // Waveform 43
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_43");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_43_index] = (int)propertyTag;
    // Waveform 44
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_44");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_44_index] = (int)propertyTag;
    // Waveform 45
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_45");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_45_index] = (int)propertyTag;
    // Waveform 46
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_46");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_46_index] = (int)propertyTag;
    // Waveform 47
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_47");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_47_index] = (int)propertyTag;
    // Waveform 48
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_48");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_48_index] = (int)propertyTag;
    // Waveform 49
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_49");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_49_index] = (int)propertyTag;
    // Waveform 50
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_50");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_50_index] = (int)propertyTag;
    // Waveform 51
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_51");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_51_index] = (int)propertyTag;
    // Waveform 52
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_52");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_52_index] = (int)propertyTag;
    // Waveform 53
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_53");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_53_index] = (int)propertyTag;
    // Waveform 54
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_54");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_54_index] = (int)propertyTag;
    // Waveform 55
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_55");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_55_index] = (int)propertyTag;
    // Waveform 56
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "waveform_56");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[waveform_56_index] = (int)propertyTag;
    // Note Sequencer Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_mode_index] = (int)propertyTag;
    // Note Sequencer Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_rate_index] = (int)propertyTag;
    // Note Sequencer Swing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_swing");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_swing_index] = (int)propertyTag;
    // Note Sequencer Direction
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_direction");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_direction_index] = (int)propertyTag;
    // Note Sequencer Steps Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_select_index] = (int)propertyTag;
    // Note Sequencer Number of Steps
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_num_steps");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_num_steps_index] = (int)propertyTag;
    // Note Sequencer Current Step
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_cur_step");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_cur_step_index] = (int)propertyTag;
    // Note Sequencer Notes
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_notes");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_notes_index] = (int)propertyTag;
    // Note Sequencer Gates
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_gates");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_gates_index] = (int)propertyTag;
    // Note Sequencer Velocities
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_seq_velocities");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_seq_velocities_index] = (int)propertyTag;
    // CC Sequencer Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_mode_index] = (int)propertyTag;
    // CC Sequencer Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_rate_index] = (int)propertyTag;
    // CC Sequencer Swing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_swing");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_swing_index] = (int)propertyTag;
    // CC Sequencer Direction
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_direction");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_direction_index] = (int)propertyTag;
    // CC Sequencer Steps Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_select_index] = (int)propertyTag;
    // CC Sequencer Number of Steps
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_num_steps");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_num_steps_index] = (int)propertyTag;
    // CC Sequencer Current Step
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_cur_step");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_cur_step_index] = (int)propertyTag;
    // CC Sequencer CC 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_cc1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_cc1_index] = (int)propertyTag;
    // CC Sequencer CC 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_cc2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_cc2_index] = (int)propertyTag;
    // CC Sequencer CC 1 Lag
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_cc1_lag");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_cc1_lag_index] = (int)propertyTag;
    // CC Sequencer CC 2 Lag
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "cc_seq_cc2_lag");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[cc_seq_cc2_lag_index] = (int)propertyTag;
    // OSC Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc_select_index] = (int)propertyTag;
    // OSC 1 Waveform
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_wavetable_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_wavetable_select_index] = (int)propertyTag;
    // OSC 2 Waveform
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_wavetable_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_wavetable_select_index] = (int)propertyTag;
    // OSC 3 Waveform
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_wavetable_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_wavetable_select_index] = (int)propertyTag;
    // OSC 4 Waveform
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_wavetable_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_wavetable_select_index] = (int)propertyTag;
    // OSC 1 Wavetable Position
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_wavetable_position");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_wavetable_position_index] = (int)propertyTag;
    // OSC 2 Wavetable Position
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_wavetable_position");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_wavetable_position_index] = (int)propertyTag;
    // OSC 3 Wavetable Position
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_wavetable_position");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_wavetable_position_index] = (int)propertyTag;
    // OSC 4 Wavetable Position
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_wavetable_position");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_wavetable_position_index] = (int)propertyTag;
    // OSC 1 Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_morph_select_index] = (int)propertyTag;
    // OSC 2 Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_morph_select_index] = (int)propertyTag;
    // OSC 3 Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_morph_select_index] = (int)propertyTag;
    // OSC 4 Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_morph_select_index] = (int)propertyTag;
    // OSC 1 Envelope Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_env_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_env_morph_select_index] = (int)propertyTag;
    // OSC 2 Envelope Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_env_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_env_morph_select_index] = (int)propertyTag;
    // OSC 3 Envelope Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_env_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_env_morph_select_index] = (int)propertyTag;
    // OSC 4 Envelope Morph Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_env_morph_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_env_morph_select_index] = (int)propertyTag;
    // OSC 1 Random Phase
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_random");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_random_index] = (int)propertyTag;
    // OSC 2 Random Phase
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_random");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_random_index] = (int)propertyTag;
    // OSC 3 Random Phase
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_random");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_random_index] = (int)propertyTag;
    // OSC 4 Random Phase
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_random");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_random_index] = (int)propertyTag;
    // OSC 1 Noise Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_noise");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_noise_index] = (int)propertyTag;
    // OSC 2 Noise Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_noise");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_noise_index] = (int)propertyTag;
    // OSC 3 Noise Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_noise");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_noise_index] = (int)propertyTag;
    // OSC 4 Noise Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_noise");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_noise_index] = (int)propertyTag;
    // OSC 1 Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod1_select_index] = (int)propertyTag;
    // OSC 2 Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod1_select_index] = (int)propertyTag;
    // OSC 3 Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod1_select_index] = (int)propertyTag;
    // OSC 4 Mod 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod1_select_index] = (int)propertyTag;
    // OSC 1 Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod2_select_index] = (int)propertyTag;
    // OSC 2 Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod2_select_index] = (int)propertyTag;
    // OSC 3 Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod2_select_index] = (int)propertyTag;
    // OSC 4 Mod 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod2_select_index] = (int)propertyTag;
    // OSC 1 Mod 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod3_select_index] = (int)propertyTag;
    // OSC 2 Mod 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod3_select_index] = (int)propertyTag;
    // OSC 3 Mod 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod3_select_index] = (int)propertyTag;
    // OSC 4 Mod 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod3_select_index] = (int)propertyTag;
    // OSC 1 Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod1_amount_index] = (int)propertyTag;
    // OSC 2 Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod1_amount_index] = (int)propertyTag;
    // OSC 3 Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod1_amount_index] = (int)propertyTag;
    // OSC 4 Mod 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod1_amount_index] = (int)propertyTag;
    // OSC 1 Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod2_amount_index] = (int)propertyTag;
    // OSC 2 Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod2_amount_index] = (int)propertyTag;
    // OSC 3 Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod2_amount_index] = (int)propertyTag;
    // OSC 4 Mod 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod2_amount_index] = (int)propertyTag;
    // OSC 1 Mod 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod3_amount_index] = (int)propertyTag;
    // OSC 2 Mod 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod3_amount_index] = (int)propertyTag;
    // OSC 3 Mod 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod3_amount_index] = (int)propertyTag;
    // OSC 4 Mod 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod3_amount_index] = (int)propertyTag;
    // OSC 1 Mod 1 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod1_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod1_post_index] = (int)propertyTag;
    // OSC 2 Mod 1 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod1_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod1_post_index] = (int)propertyTag;
    // OSC 3 Mod 1 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod1_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod1_post_index] = (int)propertyTag;
    // OSC 4 Mod 1 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod1_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod1_post_index] = (int)propertyTag;
    // OSC 1 Mod 2 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod2_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod2_post_index] = (int)propertyTag;
    // OSC 2 Mod 2 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod2_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod2_post_index] = (int)propertyTag;
    // OSC 3 Mod 2 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod2_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod2_post_index] = (int)propertyTag;
    // OSC 4 Mod 2 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod2_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod2_post_index] = (int)propertyTag;
    // OSC 1 Mod 3 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mod3_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mod3_post_index] = (int)propertyTag;
    // OSC 2 Mod 3 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mod3_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mod3_post_index] = (int)propertyTag;
    // OSC 3 Mod 3 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mod3_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mod3_post_index] = (int)propertyTag;
    // OSC 4 Mod 3 Routing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mod3_post");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mod3_post_index] = (int)propertyTag;
    // Main Display Page
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "main_display_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[main_display_select_index] = (int)propertyTag;
    // Oscillator Copy Buffer
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc_copy_buffer");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc_copy_buffer_index] = (int)propertyTag;
    // Oscillator Harmonics Copy Buffer
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "harmonics_copy_buffer");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[harmonics_copy_buffer_index] = (int)propertyTag;
    // Oscillator EQ Copy Buffer
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "eq_copy_buffer");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[eq_copy_buffer_index] = (int)propertyTag;
    // Envelope Copy Buffer
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env_copy_buffer");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env_copy_buffer_index] = (int)propertyTag;
    // Editor Copy Buffer
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "editor_copy_buffer");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[editor_copy_buffer_index] = (int)propertyTag;
    // OSC 1 Magnitudes
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_magnitudes");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_magnitudes_index] = (int)propertyTag;
    // OSC 1 Phases
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_phases");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_phases_index] = (int)propertyTag;
    // OSC 2 Magnitudes
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_magnitudes");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_magnitudes_index] = (int)propertyTag;
    // OSC 2 Phases
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_phases");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_phases_index] = (int)propertyTag;
    // OSC 3 Magnitudes
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_magnitudes");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_magnitudes_index] = (int)propertyTag;
    // OSC 3 Phases
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_phases");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_phases_index] = (int)propertyTag;
    // OSC 4 Magnitudes
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_magnitudes");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_magnitudes_index] = (int)propertyTag;
    // OSC 4 Phases
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_phases");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_phases_index] = (int)propertyTag;
    // OSC 1 Keyboard Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_kbd");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_kbd_index] = (int)propertyTag;
    // OSC 2 Keyboard Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_kbd");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_kbd_index] = (int)propertyTag;
    // OSC 3 Keyboard Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_kbd");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_kbd_index] = (int)propertyTag;
    // OSC 4 Keyboard Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_kbd");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_kbd_index] = (int)propertyTag;
    // OSC 1 Drift
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_drift");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_drift_index] = (int)propertyTag;
    // OSC 2 Drift
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_drift");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_drift_index] = (int)propertyTag;
    // OSC 3 Drift
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_drift");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_drift_index] = (int)propertyTag;
    // OSC 4 Drift
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_drift");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_drift_index] = (int)propertyTag;
    // Harmonics Updating String
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "harmonics_updating_string");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[harmonics_updating_string_index] = (int)propertyTag;
    // OSC 1 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_octave_index] = (int)propertyTag;
    // OSC 2 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_octave_index] = (int)propertyTag;
    // OSC 3 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_octave_index] = (int)propertyTag;
    // OSC 4 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_octave_index] = (int)propertyTag;
    // OSC 1 Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_semi");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_semi_index] = (int)propertyTag;
    // OSC 2 Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_semi");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_semi_index] = (int)propertyTag;
    // OSC 3 Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_semi");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_semi_index] = (int)propertyTag;
    // OSC 4 Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_semi");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_semi_index] = (int)propertyTag;
    // OSC 1 Fine Tune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_fine_index] = (int)propertyTag;
    // OSC 2 Fine Tune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_fine_index] = (int)propertyTag;
    // OSC 3 Fine Tune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_fine_index] = (int)propertyTag;
    // OSC 4 Fine Tune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_fine_index] = (int)propertyTag;
    // OSC 1 Unison Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_unison_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_unison_tuning_index] = (int)propertyTag;
    // OSC 2 Unison Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_unison_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_unison_tuning_index] = (int)propertyTag;
    // OSC 3 Unison Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_unison_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_unison_tuning_index] = (int)propertyTag;
    // OSC 4 Unison Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_unison_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_unison_tuning_index] = (int)propertyTag;
    // OSC 1 Unison Density
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_unison_density");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_unison_density_index] = (int)propertyTag;
    // OSC 2 Unison Density
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_unison_density");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_unison_density_index] = (int)propertyTag;
    // OSC 3 Unison Density
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_unison_density");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_unison_density_index] = (int)propertyTag;
    // OSC 4 Unison Density
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_unison_density");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_unison_density_index] = (int)propertyTag;
    // OSC 1 Unison Blend
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_unison_blend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_unison_blend_index] = (int)propertyTag;
    // OSC 2 Unison Blend
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_unison_blend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_unison_blend_index] = (int)propertyTag;
    // OSC 3 Unison Blend
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_unison_blend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_unison_blend_index] = (int)propertyTag;
    // OSC 4 Unison Blend
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_unison_blend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_unison_blend_index] = (int)propertyTag;
    // OSC 1 Unison Detune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_unison_detune");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_unison_detune_index] = (int)propertyTag;
    // OSC 2 Unison Detune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_unison_detune");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_unison_detune_index] = (int)propertyTag;
    // OSC 3 Unison Detune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_unison_detune");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_unison_detune_index] = (int)propertyTag;
    // OSC 4 Unison Detune
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_unison_detune");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_unison_detune_index] = (int)propertyTag;
    // OSC 1 Unison Spread
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_unison_spread");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_unison_spread_index] = (int)propertyTag;
    // OSC 2 Unison Spread
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_unison_spread");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_unison_spread_index] = (int)propertyTag;
    // OSC 3 Unison Spread
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_unison_spread");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_unison_spread_index] = (int)propertyTag;
    // OSC 4 Unison Spread
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_unison_spread");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_unison_spread_index] = (int)propertyTag;
    // OSC 1 Pan
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_pan");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_pan_index] = (int)propertyTag;
    // OSC 2 Pan
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_pan");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_pan_index] = (int)propertyTag;
    // OSC 3 Pan
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_pan");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_pan_index] = (int)propertyTag;
    // OSC 4 Pan
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_pan");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_pan_index] = (int)propertyTag;
    // OSC 1 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mix_index] = (int)propertyTag;
    // OSC 2 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mix_index] = (int)propertyTag;
    // OSC 3 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_mix_index] = (int)propertyTag;
    // OSC 4 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_mix_index] = (int)propertyTag;
    // OSC 1 Filter 1-2 Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_filter12_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_filter12_mix_index] = (int)propertyTag;
    // OSC 2 Filter 1-2 Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_filter12_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_filter12_mix_index] = (int)propertyTag;
    // OSC 3 Filter 1-2 Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_filter12_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_filter12_mix_index] = (int)propertyTag;
    // OSC 4 Filter 1-2 Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_filter12_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_filter12_mix_index] = (int)propertyTag;
    // OSC 1 Solo
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_solo");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_solo_index] = (int)propertyTag;
    // OSC 2 Solo
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_solo");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_solo_index] = (int)propertyTag;
    // OSC 3 Solo
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_solo");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_solo_index] = (int)propertyTag;
    // OSC 4 Solo
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_solo");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_solo_index] = (int)propertyTag;
    // OSC 1 EQ Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_eq_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_eq_draw_points_index] = (int)propertyTag;
    // OSC 2 EQ Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_eq_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_eq_draw_points_index] = (int)propertyTag;
    // OSC 3 EQ Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_eq_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_eq_draw_points_index] = (int)propertyTag;
    // OSC 4 EQ Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_eq_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_eq_draw_points_index] = (int)propertyTag;
    // OSC 1 EQ Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_eq_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_eq_enable_index] = (int)propertyTag;
    // OSC 2 EQ Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_eq_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_eq_enable_index] = (int)propertyTag;
    // OSC 3 EQ Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_eq_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_eq_enable_index] = (int)propertyTag;
    // OSC 4 EQ Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_eq_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_eq_enable_index] = (int)propertyTag;
    // OSC 1 EQ Octave Offset
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_eq_offset");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_eq_offset_index] = (int)propertyTag;
    // OSC 2 EQ Octave Offset
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_eq_offset");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_eq_offset_index] = (int)propertyTag;
    // OSC 3 EQ Octave Offset
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_eq_offset");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_eq_offset_index] = (int)propertyTag;
    // OSC 4 EQ Octave Offset
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_eq_offset");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_eq_offset_index] = (int)propertyTag;
    // OSC 1 EQ Depth
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_eq_depth");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_eq_depth_index] = (int)propertyTag;
    // OSC 2 EQ Depth
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_eq_depth");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_eq_depth_index] = (int)propertyTag;
    // OSC 3 EQ Depth
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_eq_depth");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_eq_depth_index] = (int)propertyTag;
    // OSC 4 EQ Depth
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_eq_depth");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_eq_depth_index] = (int)propertyTag;
    // Filter 1 Type
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter1_type");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter1_type_index] = (int)propertyTag;
    // Filter 1 Cutoff
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter1_frequency");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter1_frequency_index] = (int)propertyTag;
    // Filter 1 Resonance
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter1_resonance");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter1_resonance_index] = (int)propertyTag;
    // Filter 1 Keyboard Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter1_kbd_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter1_kbd_amount_index] = (int)propertyTag;
    // Filter 1 Envelope Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter1_env_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter1_env_amount_index] = (int)propertyTag;
    // Filter 1 Envelope Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter1_env_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter1_env_select_index] = (int)propertyTag;
    // Filter 1 to Filter 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_1_to_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_1_to_2_index] = (int)propertyTag;
    // Filter 2 Type
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter2_type");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter2_type_index] = (int)propertyTag;
    // Filter 2 Cutoff
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter2_frequency");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter2_frequency_index] = (int)propertyTag;
    // Filter 2 Resonance
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter2_resonance");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter2_resonance_index] = (int)propertyTag;
    // Filter 2 Keyboard Tracking
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter2_kbd_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter2_kbd_amount_index] = (int)propertyTag;
    // Filter 2 Envelope Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter2_env_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter2_env_amount_index] = (int)propertyTag;
    // Filter 2 Envelope Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter2_env_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter2_env_select_index] = (int)propertyTag;
    // LFO Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_select_index] = (int)propertyTag;
    // LFO 1 Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_rate_index] = (int)propertyTag;
    // LFO 2 Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_rate_index] = (int)propertyTag;
    // LFO 3 Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_rate_index] = (int)propertyTag;
    // LFO 1 Fade
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_fade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_fade_index] = (int)propertyTag;
    // LFO 2 Fade
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_fade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_fade_index] = (int)propertyTag;
    // LFO 3 Fade
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_fade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_fade_index] = (int)propertyTag;
    // LFO 1 Lag
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_lag");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_lag_index] = (int)propertyTag;
    // LFO 2 Lag
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_lag");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_lag_index] = (int)propertyTag;
    // LFO 3 Lag
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_lag");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_lag_index] = (int)propertyTag;
    // LFO 1 Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_sync_index] = (int)propertyTag;
    // LFO 2 Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_sync_index] = (int)propertyTag;
    // LFO 3 Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_sync_index] = (int)propertyTag;
    // LFO 1 Scale Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_scale_index] = (int)propertyTag;
    // LFO 2 Scale Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_scale_index] = (int)propertyTag;
    // LFO 3 Scale Source
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_scale_index] = (int)propertyTag;
    // LFO 1 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_scale_amt");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_scale_amt_index] = (int)propertyTag;
    // LFO 2 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_scale_amt");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_scale_amt_index] = (int)propertyTag;
    // LFO 3 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_scale_amt");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_scale_amt_index] = (int)propertyTag;
    // LFO 1 Target 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_target_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_target_1_index] = (int)propertyTag;
    // LFO 2 Target 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_target_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_target_1_index] = (int)propertyTag;
    // LFO 3 Target 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_target_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_target_1_index] = (int)propertyTag;
    // LFO 1 Target 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_target_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_target_2_index] = (int)propertyTag;
    // LFO 2 Target 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_target_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_target_2_index] = (int)propertyTag;
    // LFO 3 Target 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_target_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_target_2_index] = (int)propertyTag;
    // LFO 1 Target 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_target_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_target_3_index] = (int)propertyTag;
    // LFO 2 Target 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_target_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_target_3_index] = (int)propertyTag;
    // LFO 3 Target 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_target_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_target_3_index] = (int)propertyTag;
    // LFO 1 Target 4 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_target_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_target_4_index] = (int)propertyTag;
    // LFO 2 Target 4 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_target_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_target_4_index] = (int)propertyTag;
    // LFO 3 Target 4 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_target_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_target_4_index] = (int)propertyTag;
    // LFO 1 Waveform
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo1_waveform");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo1_waveform_index] = (int)propertyTag;
    // LFO 2 Waveform
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo2_waveform");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo2_waveform_index] = (int)propertyTag;
    // LFO 3 Waveform
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo3_waveform");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo3_waveform_index] = (int)propertyTag;
    // Waveform 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_1_index] = (int)propertyTag;
    // Waveform 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_2_index] = (int)propertyTag;
    // Waveform 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_3_index] = (int)propertyTag;
    // Waveform 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_4_index] = (int)propertyTag;
    // Waveform 5
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_5_index] = (int)propertyTag;
    // Waveform 6
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_6_index] = (int)propertyTag;
    // Waveform 7
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_7_index] = (int)propertyTag;
    // Waveform 8
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_8_index] = (int)propertyTag;
    // Waveform 9
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_9");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_9_index] = (int)propertyTag;
    // Waveform 10
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_10");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_10_index] = (int)propertyTag;
    // Waveform 11
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_11");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_11_index] = (int)propertyTag;
    // Waveform 12
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_12");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_12_index] = (int)propertyTag;
    // Waveform 13
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_13");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_13_index] = (int)propertyTag;
    // Waveform 14
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_14");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_14_index] = (int)propertyTag;
    // Waveform 15
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_15");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_15_index] = (int)propertyTag;
    // Waveform 16
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_16");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_16_index] = (int)propertyTag;
    // Waveform 17
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_17");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_17_index] = (int)propertyTag;
    // Waveform 18
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_18");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_18_index] = (int)propertyTag;
    // Waveform 19
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_19");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_19_index] = (int)propertyTag;
    // Waveform 20
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_20");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_20_index] = (int)propertyTag;
    // Waveform 21
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_21");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_21_index] = (int)propertyTag;
    // Waveform 22
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_22");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_22_index] = (int)propertyTag;
    // Waveform 23
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_23");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_23_index] = (int)propertyTag;
    // Waveform 24
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_24");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_24_index] = (int)propertyTag;
    // Waveform 25
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_25");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_25_index] = (int)propertyTag;
    // Waveform 26
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_26");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_26_index] = (int)propertyTag;
    // Waveform 27
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_27");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_27_index] = (int)propertyTag;
    // Waveform 28
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_28");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_28_index] = (int)propertyTag;
    // Waveform 29
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_29");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_29_index] = (int)propertyTag;
    // Waveform 30
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_30");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_30_index] = (int)propertyTag;
    // Waveform 31
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_31");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_31_index] = (int)propertyTag;
    // Waveform 32
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_32");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_32_index] = (int)propertyTag;
    // Waveform 33
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_33");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_33_index] = (int)propertyTag;
    // Waveform 34
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_34");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_34_index] = (int)propertyTag;
    // Waveform 35
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_35");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_35_index] = (int)propertyTag;
    // Waveform 36
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_36");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_36_index] = (int)propertyTag;
    // Waveform 37
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_37");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_37_index] = (int)propertyTag;
    // Waveform 38
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_38");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_38_index] = (int)propertyTag;
    // Waveform 39
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_39");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_39_index] = (int)propertyTag;
    // Waveform 40
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_40");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_40_index] = (int)propertyTag;
    // Waveform 41
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_41");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_41_index] = (int)propertyTag;
    // Waveform 42
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_42");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_42_index] = (int)propertyTag;
    // Waveform 43
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_43");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_43_index] = (int)propertyTag;
    // Waveform 44
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_44");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_44_index] = (int)propertyTag;
    // Waveform 45
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_45");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_45_index] = (int)propertyTag;
    // Waveform 46
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_46");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_46_index] = (int)propertyTag;
    // Waveform 47
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_47");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_47_index] = (int)propertyTag;
    // Waveform 48
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_48");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_48_index] = (int)propertyTag;
    // Waveform 49
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_49");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_49_index] = (int)propertyTag;
    // Waveform 50
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_50");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_50_index] = (int)propertyTag;
    // Waveform 51
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_51");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_51_index] = (int)propertyTag;
    // Waveform 52
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_52");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_52_index] = (int)propertyTag;
    // Waveform 53
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_53");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_53_index] = (int)propertyTag;
    // Waveform 54
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_54");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_54_index] = (int)propertyTag;
    // Waveform 55
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_55");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_55_index] = (int)propertyTag;
    // Waveform 56
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_waveform_56");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_waveform_56_index] = (int)propertyTag;
    // Mod Envelope Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env_select_index] = (int)propertyTag;
    // Envelope Updating String
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "env_updating_string");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[env_updating_string_index] = (int)propertyTag;
    // Mod Envelope 1 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_mode_index] = (int)propertyTag;
    // Mod Envelope 2 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_mode_index] = (int)propertyTag;
    // Mod Envelope 3 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_mode_index] = (int)propertyTag;
    // Mod Envelope 1 Units
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_units");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_units_index] = (int)propertyTag;
    // Mod Envelope 2 Units
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_units");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_units_index] = (int)propertyTag;
    // Mod Envelope 3 Units
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_units");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_units_index] = (int)propertyTag;
    // Mod Envelope 1 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_loop");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_loop_index] = (int)propertyTag;
    // Mod Envelope 2 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_loop");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_loop_index] = (int)propertyTag;
    // Mod Envelope 3 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_loop");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_loop_index] = (int)propertyTag;
    // Mod Envelope 1 Scale
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_scale_index] = (int)propertyTag;
    // Mod Envelope 2 Scale
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_scale_index] = (int)propertyTag;
    // Mod Envelope 3 Scale
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_scale_index] = (int)propertyTag;
    // Mod Envelope 1 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_scale_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_scale_amount_index] = (int)propertyTag;
    // Mod Envelope 2 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_scale_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_scale_amount_index] = (int)propertyTag;
    // Mod Envelope 3 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_scale_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_scale_amount_index] = (int)propertyTag;
    // Mod Envelope 1 Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_loop_start_index] = (int)propertyTag;
    // Mod Envelope 1 Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_loop_end_index] = (int)propertyTag;
    // Mod Envelope 2 Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_loop_start_index] = (int)propertyTag;
    // Mod Envelope 2 Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_loop_end_index] = (int)propertyTag;
    // Mod Envelope 3 Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_loop_start_index] = (int)propertyTag;
    // Mod Envelope 3 Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_loop_end_index] = (int)propertyTag;
    // Mod Envelope 1 Editor Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_draw_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_draw_loop_start_index] = (int)propertyTag;
    // Mod Envelope 1 Editor Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_draw_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_draw_loop_end_index] = (int)propertyTag;
    // Mod Envelope 1 Editor Sustain Stage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_draw_sustain_stage");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_draw_sustain_stage_index] = (int)propertyTag;
    // Mod Envelope 2 Editor Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_draw_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_draw_loop_start_index] = (int)propertyTag;
    // Mod Envelope 2 Editor Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_draw_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_draw_loop_end_index] = (int)propertyTag;
    // Mod Envelope 2 Editor Sustain Stage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_draw_sustain_stage");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_draw_sustain_stage_index] = (int)propertyTag;
    // Mod Envelope 3 Editor Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_draw_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_draw_loop_start_index] = (int)propertyTag;
    // Mod Envelope 3 Editor Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_draw_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_draw_loop_end_index] = (int)propertyTag;
    // Mod Envelope 3 Editor Sustain Stage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_draw_sustain_stage");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_draw_sustain_stage_index] = (int)propertyTag;
    // Mod Envelope 1 Level 0
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_level0");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_level0_index] = (int)propertyTag;
    // Mod Envelope 1 Time 1 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time1_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time1_sec_index] = (int)propertyTag;
    // Mod Envelope 1 Time 1 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time1_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time1_div_index] = (int)propertyTag;
    // Mod Envelope 1 Curve 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_curve1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_curve1_index] = (int)propertyTag;
    // Mod Envelope 1 Level 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_level1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_level1_index] = (int)propertyTag;
    // Mod Envelope 1 Time 2 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time2_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time2_sec_index] = (int)propertyTag;
    // Mod Envelope 1 Time 2 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time2_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time2_div_index] = (int)propertyTag;
    // Mod Envelope 1 Curve 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_curve2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_curve2_index] = (int)propertyTag;
    // Mod Envelope 1 Level 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_level2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_level2_index] = (int)propertyTag;
    // Mod Envelope 1 Time 3 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time3_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time3_sec_index] = (int)propertyTag;
    // Mod Envelope 1 Time 3 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time3_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time3_div_index] = (int)propertyTag;
    // Mod Envelope 1 Curve 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_curve3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_curve3_index] = (int)propertyTag;
    // Mod Envelope 1 Level 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_level3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_level3_index] = (int)propertyTag;
    // Mod Envelope 1 Time 4 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time4_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time4_sec_index] = (int)propertyTag;
    // Mod Envelope 1 Curve 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_curve4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_curve4_index] = (int)propertyTag;
    // Mod Envelope 1 Time 4 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_time4_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_time4_div_index] = (int)propertyTag;
    // Mod Envelope 1 Level 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_level4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_level4_index] = (int)propertyTag;
    // Mod Envelope 1 Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_draw_points_index] = (int)propertyTag;
    // Mod Envelope 1 Editor Time Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_draw_time_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_draw_time_sec_index] = (int)propertyTag;
    // Mod Envelope 1 Editor Time Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env1_draw_time_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env1_draw_time_div_index] = (int)propertyTag;
    // Mod Envelope 2 Level 0
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_level0");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_level0_index] = (int)propertyTag;
    // Mod Envelope 2 Time 1 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time1_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time1_sec_index] = (int)propertyTag;
    // Mod Envelope 2 Time 1 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time1_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time1_div_index] = (int)propertyTag;
    // Mod Envelope 2 Curve 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_curve1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_curve1_index] = (int)propertyTag;
    // Mod Envelope 2 Level 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_level1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_level1_index] = (int)propertyTag;
    // Mod Envelope 2 Time 2 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time2_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time2_sec_index] = (int)propertyTag;
    // Mod Envelope 2 Time 2 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time2_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time2_div_index] = (int)propertyTag;
    // Mod Envelope 2 Curve 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_curve2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_curve2_index] = (int)propertyTag;
    // Mod Envelope 2 Level 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_level2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_level2_index] = (int)propertyTag;
    // Mod Envelope 2 Time 3 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time3_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time3_sec_index] = (int)propertyTag;
    // Mod Envelope 2 Time 3 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time3_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time3_div_index] = (int)propertyTag;
    // Mod Envelope 2 Curve 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_curve3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_curve3_index] = (int)propertyTag;
    // Mod Envelope 2 Level 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_level3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_level3_index] = (int)propertyTag;
    // Mod Envelope 2 Time 4 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time4_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time4_sec_index] = (int)propertyTag;
    // Mod Envelope 2 Time 4 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_time4_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_time4_div_index] = (int)propertyTag;
    // Mod Envelope 2 Curve 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_curve4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_curve4_index] = (int)propertyTag;
    // Mod Envelope 2 Level 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_level4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_level4_index] = (int)propertyTag;
    // Mod Envelope 2 Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_draw_points_index] = (int)propertyTag;
    // Mod Envelope 2 Editor Time Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_draw_time_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_draw_time_sec_index] = (int)propertyTag;
    // Mod Envelope 2 Editor Time Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env2_draw_time_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env2_draw_time_div_index] = (int)propertyTag;
    // Mod Envelope 3 Level 0
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_level0");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_level0_index] = (int)propertyTag;
    // Mod Envelope 3 Time 1 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time1_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time1_sec_index] = (int)propertyTag;
    // Mod Envelope 3 Time 1 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time1_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time1_div_index] = (int)propertyTag;
    // Mod Envelope 3 Curve 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_curve1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_curve1_index] = (int)propertyTag;
    // Mod Envelope 3 Level 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_level1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_level1_index] = (int)propertyTag;
    // Mod Envelope 3 Time 2 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time2_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time2_sec_index] = (int)propertyTag;
    // Mod Envelope 3 Time 2 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time2_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time2_div_index] = (int)propertyTag;
    // Mod Envelope 3 Curve 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_curve2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_curve2_index] = (int)propertyTag;
    // Mod Envelope 3 Level 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_level2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_level2_index] = (int)propertyTag;
    // Mod Envelope 3 Time 3 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time3_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time3_sec_index] = (int)propertyTag;
    // Mod Envelope 3 Time 3 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time3_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time3_div_index] = (int)propertyTag;
    // Mod Envelope 3 Curve 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_curve3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_curve3_index] = (int)propertyTag;
    // Mod Envelope 3 Level 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_level3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_level3_index] = (int)propertyTag;
    // Mod Envelope 3 Time 4 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time4_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time4_sec_index] = (int)propertyTag;
    // Mod Envelope 3 Time 4 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_time4_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_time4_div_index] = (int)propertyTag;
    // Mod Envelope 3 Curve 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_curve4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_curve4_index] = (int)propertyTag;
    // Mod Envelope 3 Level 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_level4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_level4_index] = (int)propertyTag;
    // Mod Envelope 3 Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_draw_points_index] = (int)propertyTag;
    // Mod Envelope 3 Editor Time Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_draw_time_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_draw_time_sec_index] = (int)propertyTag;
    // Mod Envelope 3 Editor Time Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env3_draw_time_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env3_draw_time_div_index] = (int)propertyTag;
    // Amp Envelope Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env_select_index] = (int)propertyTag;
    // Amp Envelope 1 to Amp 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env_1_2_connect");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env_1_2_connect_index] = (int)propertyTag;
    // Amp Envelope 1 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_mode_index] = (int)propertyTag;
    // Amp Envelope 2 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_mode_index] = (int)propertyTag;
    // Amp Envelope 1 Units
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_units");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_units_index] = (int)propertyTag;
    // Amp Envelope 2 Units
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_units");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_units_index] = (int)propertyTag;
    // Amp Envelope 1 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_loop");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_loop_index] = (int)propertyTag;
    // Amp Envelope 2 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_loop");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_loop_index] = (int)propertyTag;
    // Amp Envelope 1 Scale
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_scale_index] = (int)propertyTag;
    // Amp Envelope 2 Scale
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_scale");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_scale_index] = (int)propertyTag;
    // Amp Envelope 1 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_scale_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_scale_amount_index] = (int)propertyTag;
    // Amp Envelope 2 Scale Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_scale_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_scale_amount_index] = (int)propertyTag;
    // Amp Envelope 1 Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_loop_start_index] = (int)propertyTag;
    // Amp Envelope 1 Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_loop_end_index] = (int)propertyTag;
    // Amp Envelope 2 Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_loop_start_index] = (int)propertyTag;
    // Amp Envelope 2 Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_loop_end_index] = (int)propertyTag;
    // Amp Envelope 1 Editor Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_draw_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_draw_loop_start_index] = (int)propertyTag;
    // Amp Envelope 1 Editor Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_draw_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_draw_loop_end_index] = (int)propertyTag;
    // Amp Envelope 1 Editor Sustain Stage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_draw_sustain_stage");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_draw_sustain_stage_index] = (int)propertyTag;
    // Amp Envelope 2 Editor Loop Start
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_draw_loop_start");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_draw_loop_start_index] = (int)propertyTag;
    // Amp Envelope 2 Editor Loop End
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_draw_loop_end");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_draw_loop_end_index] = (int)propertyTag;
    // Amp Envelope 2 Editor Sustain Stage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_draw_sustain_stage");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_draw_sustain_stage_index] = (int)propertyTag;
    // Amp Envelope 1 Level 0
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_level0");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_level0_index] = (int)propertyTag;
    // Amp Envelope 1 Time 1 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time1_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time1_sec_index] = (int)propertyTag;
    // Amp Envelope 1 Time 1 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time1_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time1_div_index] = (int)propertyTag;
    // Amp Envelope 1 Curve 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_curve1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_curve1_index] = (int)propertyTag;
    // Amp Envelope 1 Level 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_level1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_level1_index] = (int)propertyTag;
    // Amp Envelope 1 Time 2 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time2_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time2_sec_index] = (int)propertyTag;
    // Amp Envelope 1 Time 2 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time2_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time2_div_index] = (int)propertyTag;
    // Amp Envelope 1 Curve 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_curve2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_curve2_index] = (int)propertyTag;
    // Amp Envelope 1 Level 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_level2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_level2_index] = (int)propertyTag;
    // Amp Envelope 1 Time 3 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time3_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time3_sec_index] = (int)propertyTag;
    // Amp Envelope 1 Time 3 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time3_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time3_div_index] = (int)propertyTag;
    // Amp Envelope 1 Curve 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_curve3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_curve3_index] = (int)propertyTag;
    // Amp Envelope 1 Level 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_level3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_level3_index] = (int)propertyTag;
    // Amp Envelope 1 Time 4 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time4_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time4_sec_index] = (int)propertyTag;
    // Amp Envelope 1 Curve 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_curve4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_curve4_index] = (int)propertyTag;
    // Amp Envelope 1 Time 4 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_time4_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_time4_div_index] = (int)propertyTag;
    // Amp Envelope 1 Level 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_level4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_level4_index] = (int)propertyTag;
    // Amp Envelope 1 Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_draw_points_index] = (int)propertyTag;
    // Amp Envelope 1 Editor Time Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_draw_time_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_draw_time_sec_index] = (int)propertyTag;
    // Amp Envelope 1 Editor Time Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env1_draw_time_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env1_draw_time_div_index] = (int)propertyTag;
    // Amp Envelope 2 Level 0
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_level0");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_level0_index] = (int)propertyTag;
    // Amp Envelope 2 Time 1 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time1_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time1_sec_index] = (int)propertyTag;
    // Amp Envelope 2 Time 1 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time1_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time1_div_index] = (int)propertyTag;
    // Amp Envelope 2 Curve 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_curve1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_curve1_index] = (int)propertyTag;
    // Amp Envelope 2 Level 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_level1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_level1_index] = (int)propertyTag;
    // Amp Envelope 2 Time 2 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time2_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time2_sec_index] = (int)propertyTag;
    // Amp Envelope 2 Time 2 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time2_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time2_div_index] = (int)propertyTag;
    // Amp Envelope 2 Curve 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_curve2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_curve2_index] = (int)propertyTag;
    // Amp Envelope 2 Level 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_level2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_level2_index] = (int)propertyTag;
    // Amp Envelope 2 Time 3 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time3_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time3_sec_index] = (int)propertyTag;
    // Amp Envelope 2 Time 3 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time3_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time3_div_index] = (int)propertyTag;
    // Amp Envelope 2 Curve 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_curve3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_curve3_index] = (int)propertyTag;
    // Amp Envelope 2 Level 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_level3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_level3_index] = (int)propertyTag;
    // Amp Envelope 2 Time 4 Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time4_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time4_sec_index] = (int)propertyTag;
    // Amp Envelope 2 Time 4 Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_time4_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_time4_div_index] = (int)propertyTag;
    // Amp Envelope 2 Curve 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_curve4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_curve4_index] = (int)propertyTag;
    // Amp Envelope 2 Level 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_level4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_level4_index] = (int)propertyTag;
    // Amp Envelope 2 Editor Points
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_draw_points");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_draw_points_index] = (int)propertyTag;
    // Amp Envelope 2 Editor Time Sec
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_draw_time_sec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_draw_time_sec_index] = (int)propertyTag;
    // Amp Envelope 2 Editor Time Div
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env2_draw_time_div");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env2_draw_time_div_index] = (int)propertyTag;
    // Double Click Timer
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "double_click_timer");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[double_click_timer_index] = (int)propertyTag;
    // Double Click Snapshot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "double_click_snapshot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[double_click_snapshot_index] = (int)propertyTag;
    // Effects Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "effects_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[effects_select_index] = (int)propertyTag;
    // Compressor Input Gain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_input_gain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_input_gain_index] = (int)propertyTag;
    // EQ Low Shelf Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_low_freq");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_low_freq_index] = (int)propertyTag;
    // Distortion 1 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_mode_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_mode_1_index] = (int)propertyTag;
    // Phaser Number of Stages
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_num_stages");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_num_stages_index] = (int)propertyTag;
    // Delay Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mode_index] = (int)propertyTag;
    // Reverb Low Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_low_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_low_time_index] = (int)propertyTag;
    // Compressor Threshold
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_threshold");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_threshold_index] = (int)propertyTag;
    // EQ Midrange Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_mid_freq");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_mid_freq_index] = (int)propertyTag;
    // Distortion 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_amount_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_amount_1_index] = (int)propertyTag;
    // Phaser Modulation Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_rate_index] = (int)propertyTag;
    // Delay Left Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_left_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_left_time_index] = (int)propertyTag;
    // Reverb Mid Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mid_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mid_time_index] = (int)propertyTag;
    // Compressor Knee
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_knee");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_knee_index] = (int)propertyTag;
    // EQ High Shelf Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_high_freq");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_high_freq_index] = (int)propertyTag;
    // Distortion 1 Tone
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_tone_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_tone_1_index] = (int)propertyTag;
    // Phaser Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_freq");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_freq_index] = (int)propertyTag;
    // Delay Right Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_right_time");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_right_time_index] = (int)propertyTag;
    // Reverb Low-Mid Crossover
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_crossover");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_crossover_index] = (int)propertyTag;
    // Compressor Ratio
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_ratio");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_ratio_index] = (int)propertyTag;
    // EQ Midrange Q
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_mid_q");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_mid_q_index] = (int)propertyTag;
    // Distortion 1-2 Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_balance");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_balance_index] = (int)propertyTag;
    // Phaser Feedback
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_feedback");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_feedback_index] = (int)propertyTag;
    // Delay Feedback
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_feedback");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_feedback_index] = (int)propertyTag;
    // Reverb Damping
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_damping");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_damping_index] = (int)propertyTag;
    // Compressor Attack
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_attack");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_attack_index] = (int)propertyTag;
    // EQ Low Shelf Gain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_low_gain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_low_gain_index] = (int)propertyTag;
    // Distortion 2 Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_mode_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_mode_2_index] = (int)propertyTag;
    // Phaser Modulation Shape
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_shape");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_shape_index] = (int)propertyTag;
    // Delay Tone
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_tone");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_tone_index] = (int)propertyTag;
    // Reverb Input Delay
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_delay");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_delay_index] = (int)propertyTag;
    // Compressor Release
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_release");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_release_index] = (int)propertyTag;
    // EQ Midrange Gain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_mid_gain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_mid_gain_index] = (int)propertyTag;
    // Distortion 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_amount_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_amount_2_index] = (int)propertyTag;
    // Phaser Modulation Stereo Offset
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_offset");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_offset_index] = (int)propertyTag;
    // Delay Modulation Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mod_amt");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mod_amt_index] = (int)propertyTag;
    // Reverb Modulation Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mod_amt");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mod_amt_index] = (int)propertyTag;
    // Compressor Output Gain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_output_gain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_output_gain_index] = (int)propertyTag;
    // EQ High Shelf Gain
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_high_gain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_high_gain_index] = (int)propertyTag;
    // Distortion 2 Tone
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_tone_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_tone_2_index] = (int)propertyTag;
    // Phaser Stereo Spread
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_spread");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_spread_index] = (int)propertyTag;
    // Delay Modulation Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mod_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mod_rate_index] = (int)propertyTag;
    // Reverb Modulation Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mod_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mod_rate_index] = (int)propertyTag;
    // Compressor Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_mix_index] = (int)propertyTag;
    // EQ Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_mix_index] = (int)propertyTag;
    // Distortion Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_mix_index] = (int)propertyTag;
    // Phaser Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_mix_index] = (int)propertyTag;
    // Delay Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_mix_index] = (int)propertyTag;
    // Reverb Mix
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_mix");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_mix_index] = (int)propertyTag;
    // Compressor Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_enable_index] = (int)propertyTag;
    // EQ Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_enable_index] = (int)propertyTag;
    // Distortion Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_enable_index] = (int)propertyTag;
    // Phaser Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_enable_index] = (int)propertyTag;
    // Delay Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_enable_index] = (int)propertyTag;
    // Reverb Enable
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_enable");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_enable_index] = (int)propertyTag;
    // Compressor Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_comp_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_comp_slot_index] = (int)propertyTag;
    // EQ Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_eq_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_eq_slot_index] = (int)propertyTag;
    // Distortion Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_dist_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_dist_slot_index] = (int)propertyTag;
    // Phaser Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_phaser_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_phaser_slot_index] = (int)propertyTag;
    // Delay Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_delay_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_delay_slot_index] = (int)propertyTag;
    // Reverb Slot
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fx_reverb_slot");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fx_reverb_slot_index] = (int)propertyTag;
    // Row 1 Unipolar
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_unipolar");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_unipolar_index] = (int)propertyTag;
    // Row 2 Unipolar
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_unipolar");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_unipolar_index] = (int)propertyTag;
    // Row 3 Unipolar
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_unipolar");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_unipolar_index] = (int)propertyTag;
    // Row 4 Unipolar
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_unipolar");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_unipolar_index] = (int)propertyTag;
    // Row 5 Unipolar
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_unipolar");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_unipolar_index] = (int)propertyTag;
    // Row 6 Unipolar
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_unipolar");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_unipolar_index] = (int)propertyTag;
    // Row 1 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_source_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_source_select_index] = (int)propertyTag;
    // Row 2 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_source_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_source_select_index] = (int)propertyTag;
    // Row 3 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_source_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_source_select_index] = (int)propertyTag;
    // Row 4 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_source_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_source_select_index] = (int)propertyTag;
    // Row 5 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_source_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_source_select_index] = (int)propertyTag;
    // Row 6 Source Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_source_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_source_select_index] = (int)propertyTag;
    // Row 1 Destination 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_destination1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_destination1_amount_index] = (int)propertyTag;
    // Row 2 Destination 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_destination1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_destination1_amount_index] = (int)propertyTag;
    // Row 3 Destination 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_destination1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_destination1_amount_index] = (int)propertyTag;
    // Row 4 Destination 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_destination1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_destination1_amount_index] = (int)propertyTag;
    // Row 5 Destination 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_destination1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_destination1_amount_index] = (int)propertyTag;
    // Row 6 Destination 1 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_destination1_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_destination1_amount_index] = (int)propertyTag;
    // Row 1 Destination 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_destination1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_destination1_select_index] = (int)propertyTag;
    // Row 2 Destination 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_destination1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_destination1_select_index] = (int)propertyTag;
    // Row 3 Destination 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_destination1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_destination1_select_index] = (int)propertyTag;
    // Row 4 Destination 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_destination1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_destination1_select_index] = (int)propertyTag;
    // Row 5 Destination 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_destination1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_destination1_select_index] = (int)propertyTag;
    // Row 6 Destination 1 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_destination1_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_destination1_select_index] = (int)propertyTag;
    // Drag Selection Row
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "drag_select_row");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[drag_select_row_index] = (int)propertyTag;
    // Drag Selection Destination
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "drag_select_dest");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[drag_select_dest_index] = (int)propertyTag;
    // Row 1 Destination 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_destination2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_destination2_amount_index] = (int)propertyTag;
    // Row 2 Destination 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_destination2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_destination2_amount_index] = (int)propertyTag;
    // Row 3 Destination 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_destination2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_destination2_amount_index] = (int)propertyTag;
    // Row 4 Destination 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_destination2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_destination2_amount_index] = (int)propertyTag;
    // Row 5 Destination 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_destination2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_destination2_amount_index] = (int)propertyTag;
    // Row 6 Destination 2 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_destination2_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_destination2_amount_index] = (int)propertyTag;
    // Row 1 Destination 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_destination2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_destination2_select_index] = (int)propertyTag;
    // Row 2 Destination 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_destination2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_destination2_select_index] = (int)propertyTag;
    // Row 3 Destination 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_destination2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_destination2_select_index] = (int)propertyTag;
    // Row 4 Destination 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_destination2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_destination2_select_index] = (int)propertyTag;
    // Row 5 Destination 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_destination2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_destination2_select_index] = (int)propertyTag;
    // Row 6 Destination 2 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_destination2_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_destination2_select_index] = (int)propertyTag;
    // Row 1 Destination 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_destination3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_destination3_amount_index] = (int)propertyTag;
    // Row 2 Destination 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_destination3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_destination3_amount_index] = (int)propertyTag;
    // Row 3 Destination 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_destination3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_destination3_amount_index] = (int)propertyTag;
    // Row 4 Destination 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_destination3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_destination3_amount_index] = (int)propertyTag;
    // Row 5 Destination 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_destination3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_destination3_amount_index] = (int)propertyTag;
    // Row 6 Destination 3 Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_destination3_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_destination3_amount_index] = (int)propertyTag;
    // Row 1 Destination 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row1_destination3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row1_destination3_select_index] = (int)propertyTag;
    // Row 2 Destination 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row2_destination3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row2_destination3_select_index] = (int)propertyTag;
    // Row 3 Destination 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row3_destination3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row3_destination3_select_index] = (int)propertyTag;
    // Row 4 Destination 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row4_destination3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row4_destination3_select_index] = (int)propertyTag;
    // Row 5 Destination 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row5_destination3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row5_destination3_select_index] = (int)propertyTag;
    // Row 6 Destination 3 Selection
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "row6_destination3_select");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[row6_destination3_select_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc3_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc3_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc4_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc4_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_sample");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_sample_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "lfo_native_object");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[lfo_native_object_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "user_sample_native_object_osc1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[user_sample_native_object_osc1_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "user_sample_native_object_osc2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[user_sample_native_object_osc2_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "user_sample_native_object_osc3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[user_sample_native_object_osc3_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "user_sample_native_object_osc4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[user_sample_native_object_osc4_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env12_native_object_morph_off");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env12_native_object_morph_off_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env12_native_object_morph_fade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env12_native_object_morph_fade_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env12_native_object_morph_spec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env12_native_object_morph_spec_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env23_native_object_morph_off");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env23_native_object_morph_off_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env23_native_object_morph_fade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env23_native_object_morph_fade_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env23_native_object_morph_spec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env23_native_object_morph_spec_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env123_native_object_morph_off");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env123_native_object_morph_off_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env123_native_object_morph_fade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env123_native_object_morph_fade_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mod_env123_native_object_morph_spec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mod_env123_native_object_morph_spec_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env12_native_object_morph_off");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env12_native_object_morph_off_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env12_native_object_morph_fade");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env12_native_object_morph_fade_index] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_env12_native_object_morph_spec");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_env12_native_object_morph_spec_index] = (int)propertyTag;
    // Oversampling
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "oversampling");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[oversampling_index] = (int)propertyTag;
    // Version
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "version");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[version_index] = (int)propertyTag;
    // Wavetable CPU Usage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "table_size");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[table_size_index] = (int)propertyTag;
    // Filter CPU Usage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "filter_oversampling");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[filter_oversampling_index] = (int)propertyTag;
    // Distortion CPU Usage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "distortion_oversampling");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[distortion_oversampling_index] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
    TJBox_AudioSample *audio_in_l_samples;
    TJBox_AudioSample *audio_in_l_samples_prev;
    TJBox_AudioSample *audio_in_r_samples;
    TJBox_AudioSample *audio_in_r_samples_prev;
    TJBox_AudioSample *sidechain_in_l_samples;
    TJBox_AudioSample *sidechain_in_l_samples_prev;
    TJBox_AudioSample *sidechain_in_r_samples;
    TJBox_AudioSample *sidechain_in_r_samples_prev;
    TJBox_AudioSample *audio_out_l_samples;
    TJBox_AudioSample *audio_out_l_samples_prev;
    TJBox_AudioSample *audio_out_r_samples;
    TJBox_AudioSample *audio_out_r_samples_prev;
    TJBox_Value audio_in_l_buffer;
    TJBox_Value audio_in_r_buffer;
    TJBox_Value sidechain_in_l_buffer;
    TJBox_Value sidechain_in_r_buffer;
    TJBox_Value audio_out_l_buffer;
    TJBox_Value audio_out_r_buffer;
    int audio_in_l_sample_count;
    int audio_in_r_sample_count;
    int sidechain_in_l_sample_count;
    int sidechain_in_r_sample_count;
    int audio_out_l_sample_count;
    int audio_out_r_sample_count;
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    bool crossfade;
    TJBox_Float32 crossfade_counter;
    TJBox_Float32 crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    if (*iOperation == 'I' && iParamCount == 0) {
        SetupDebug();
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
        // instance
        instance_t *myInstance = NULL;
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->buffers->audio_in_l_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_l_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_l_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_l_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_r_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_r_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_in_r_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_r_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->sidechain_in_l_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->sidechain_in_l_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->sidechain_in_l_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->sidechain_in_l_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->sidechain_in_r_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->sidechain_in_r_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->sidechain_in_r_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->sidechain_in_r_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_l_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_l_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_l_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_l_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_r_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_r_samples, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->buffers->audio_out_r_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_r_samples_prev, 0, sizeof(TJBox_AudioSample)*BATCH_SIZE);
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->crossfade = false;
        //WriteDebug("Created instance! myInstance @ %x\n", myInstance);
        return myInstance;
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
        return dsp_t::create_native_object(iOperation, iParams, iParamCount);
        //return NULL;
    }
}

#if BLAM_DEBUG
const char *const bool_names[] = {
    "False",
    "True",
};
#endif

#if BLAM_DEBUG
const char* const pitch_wheel_range_names[] = {
    "  0",
    "  1",
    "  2",
    "  3",
    "  4",
    "  5",
    "  6",
    "  7",
    "  8",
    "  9",
    " 10",
    " 11",
    " 12",
    " 13",
    " 14",
    " 15",
    " 16",
    " 17",
    " 18",
    " 19",
    " 20",
    " 21",
    " 22",
    " 23",
    " 24",
};
#endif

#if BLAM_DEBUG
const char* const polyphony_names[] = {
    "  1",
    "  2",
    "  3",
    "  4",
    "  5",
    "  6",
    "  7",
    "  8",
    "  9",
    " 10",
    " 11",
    " 12",
};
#endif

#if BLAM_DEBUG
const char* const legato_names[] = {
    "Retrig",
    "Legato",
};
#endif

#if BLAM_DEBUG
const char* const portamento_mode_names[] = {
    "Auto",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const portamento_glide_mode_names[] = {
    "Gliss",
    "Glide",
};
#endif

#if BLAM_DEBUG
const char* const portamento_time_mode_names[] = {
    "Pitch",
    "Time",
};
#endif

#if BLAM_DEBUG
const char* const note_seq_mode_names[] = {
    "Off",
    "Rep",
    "Step",
    "Shot",
    "Mod",
    "Run",
};
#endif

#if BLAM_DEBUG
const char* const note_seq_rate_names[] = {
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const note_seq_direction_names[] = {
    "For",
    "Rev",
    "Pend 1",
    "Pend 2",
    "Rand",
};
#endif

#if BLAM_DEBUG
const char* const note_seq_select_names[] = {
    "1-8",
    "9-16",
};
#endif

#if BLAM_DEBUG
const char* const cc_seq_mode_names[] = {
    "Off",
    "Mono",
    "Poly",
    "Step",
    "Shot",
    "LFO",
};
#endif

#if BLAM_DEBUG
const char* const cc_seq_rate_names[] = {
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const cc_seq_direction_names[] = {
    "For",
    "Rev",
    "Pend 1",
    "Pend 2",
    "Rand",
};
#endif

#if BLAM_DEBUG
const char* const cc_seq_select_names[] = {
    "1-8",
    "9-16",
};
#endif

#if BLAM_DEBUG
const char* const osc1_morph_select_names[] = {
    "Off",
    "Crossfade - 2 Frames",
    "Crossfade - 3 Frames",
    "Crossfade - 4 Frames",
    "Crossfade - 5 Frames",
    "Crossfade - 6 Frames",
    "Crossfade - 7 Frames",
    "Crossfade - 8 Frames",
    "Crossfade - 9 Frames",
    "Crossfade - All Frames",
    "Spectral Morph - 2 Frames",
    "Spectral Morph - 3 Frames",
    "Spectral Morph - 4 Frames",
    "Spectral Morph - 5 Frames",
    "Spectral Morph - 6 Frames",
    "Spectral Morph - 7 Frames",
    "Spectral Morph - 8 Frames",
    "Spectral Morph - 9 Frames",
    "Spectral Morph - All Frames",
};
#endif

#if BLAM_DEBUG
const char* const osc2_morph_select_names[] = {
    "Off",
    "Crossfade - 2 Frames",
    "Crossfade - 3 Frames",
    "Crossfade - 4 Frames",
    "Crossfade - 5 Frames",
    "Crossfade - 6 Frames",
    "Crossfade - 7 Frames",
    "Crossfade - 8 Frames",
    "Crossfade - 9 Frames",
    "Crossfade - All Frames",
    "Spectral Morph - 2 Frames",
    "Spectral Morph - 3 Frames",
    "Spectral Morph - 4 Frames",
    "Spectral Morph - 5 Frames",
    "Spectral Morph - 6 Frames",
    "Spectral Morph - 7 Frames",
    "Spectral Morph - 8 Frames",
    "Spectral Morph - 9 Frames",
    "Spectral Morph - All Frames",
};
#endif

#if BLAM_DEBUG
const char* const osc3_morph_select_names[] = {
    "Off",
    "Crossfade - 2 Frames",
    "Crossfade - 3 Frames",
    "Crossfade - 4 Frames",
    "Crossfade - 5 Frames",
    "Crossfade - 6 Frames",
    "Crossfade - 7 Frames",
    "Crossfade - 8 Frames",
    "Crossfade - 9 Frames",
    "Crossfade - All Frames",
    "Spectral Morph - 2 Frames",
    "Spectral Morph - 3 Frames",
    "Spectral Morph - 4 Frames",
    "Spectral Morph - 5 Frames",
    "Spectral Morph - 6 Frames",
    "Spectral Morph - 7 Frames",
    "Spectral Morph - 8 Frames",
    "Spectral Morph - 9 Frames",
    "Spectral Morph - All Frames",
};
#endif

#if BLAM_DEBUG
const char* const osc4_morph_select_names[] = {
    "Off",
    "Crossfade - 2 Frames",
    "Crossfade - 3 Frames",
    "Crossfade - 4 Frames",
    "Crossfade - 5 Frames",
    "Crossfade - 6 Frames",
    "Crossfade - 7 Frames",
    "Crossfade - 8 Frames",
    "Crossfade - 9 Frames",
    "Crossfade - All Frames",
    "Spectral Morph - 2 Frames",
    "Spectral Morph - 3 Frames",
    "Spectral Morph - 4 Frames",
    "Spectral Morph - 5 Frames",
    "Spectral Morph - 6 Frames",
    "Spectral Morph - 7 Frames",
    "Spectral Morph - 8 Frames",
    "Spectral Morph - 9 Frames",
    "Spectral Morph - All Frames",
};
#endif

#if BLAM_DEBUG
const char* const osc1_env_morph_select_names[] = {
    "Off",
    "Crossfade",
    "Spectral Morph",
};
#endif

#if BLAM_DEBUG
const char* const osc2_env_morph_select_names[] = {
    "Off",
    "Crossfade",
    "Spectral Morph",
};
#endif

#if BLAM_DEBUG
const char* const osc3_env_morph_select_names[] = {
    "Off",
    "Crossfade",
    "Spectral Morph",
};
#endif

#if BLAM_DEBUG
const char* const osc4_env_morph_select_names[] = {
    "Off",
    "Crossfade",
    "Spectral Morph",
};
#endif

#if BLAM_DEBUG
const char* const osc1_mod1_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc2_mod1_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc3_mod1_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc4_mod1_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc1_mod2_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc2_mod2_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc3_mod2_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc4_mod2_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
};
#endif

#if BLAM_DEBUG
const char* const osc1_mod3_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
    "Pluck",
    "FM-1",
    "FM-2",
    "FM-3",
    "FM-4",
    "RM-1",
    "RM-2",
    "RM-3",
    "RM-4",
};
#endif

#if BLAM_DEBUG
const char* const osc2_mod3_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
    "Pluck",
    "FM-1",
    "FM-2",
    "FM-3",
    "FM-4",
    "RM-1",
    "RM-2",
    "RM-3",
    "RM-4",
};
#endif

#if BLAM_DEBUG
const char* const osc3_mod3_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
    "Pluck",
    "FM-1",
    "FM-2",
    "FM-3",
    "FM-4",
    "RM-1",
    "RM-2",
    "RM-3",
    "RM-4",
};
#endif

#if BLAM_DEBUG
const char* const osc4_mod3_select_names[] = {
    "Off",
    "FM",
    "PD",
    "RM",
    "Sync",
    "Inv",
    "Rev",
    "Dec",
    "Quan",
    "Clip",
    "Fold",
    "Sat",
    "Pinch",
    "Gate",
    "Juno",
    "Mirror",
    "Zoom",
    "Wrap",
    "LP",
    "HP",
    "Phase",
    "In",
    "Out",
    "Sine",
    "Even",
    "Odd",
    "Pluck",
    "FM-1",
    "FM-2",
    "FM-3",
    "FM-4",
    "RM-1",
    "RM-2",
    "RM-3",
    "RM-4",
};
#endif

#if BLAM_DEBUG
const char* const osc1_mod1_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc2_mod1_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc3_mod1_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc4_mod1_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc1_mod2_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc2_mod2_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc3_mod2_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc4_mod2_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc1_mod3_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc2_mod3_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc3_mod3_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const osc4_mod3_post_names[] = {
    "Pre Harmonics",
    "Post Harmonics",
};
#endif

#if BLAM_DEBUG
const char* const main_display_select_names[] = {
    "Oscillator",
    "Note Sequencer",
    "CC Sequencer",
    "EQ",
};
#endif

#if BLAM_DEBUG
const char* const osc1_unison_tuning_names[] = {
    "Cube",
    "Square",
    "Exp",
    "Linear",
    "Log",
    "Sqrt",
    "Fourth",
    "Fifth",
    "Oct Up",
    "Oct Up/Dn",
};
#endif

#if BLAM_DEBUG
const char* const osc2_unison_tuning_names[] = {
    "Cube",
    "Square",
    "Exp",
    "Linear",
    "Log",
    "Sqrt",
    "Fourth",
    "Fifth",
    "Oct Up",
    "Oct Up/Dn",
};
#endif

#if BLAM_DEBUG
const char* const osc3_unison_tuning_names[] = {
    "Cube",
    "Square",
    "Exp",
    "Linear",
    "Log",
    "Sqrt",
    "Fourth",
    "Fifth",
    "Oct Up",
    "Oct Up/Dn",
};
#endif

#if BLAM_DEBUG
const char* const osc4_unison_tuning_names[] = {
    "Cube",
    "Square",
    "Exp",
    "Linear",
    "Log",
    "Sqrt",
    "Fourth",
    "Fifth",
    "Oct Up",
    "Oct Up/Dn",
};
#endif

#if BLAM_DEBUG
const char* const osc1_solo_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const osc2_solo_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const osc3_solo_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const osc4_solo_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const osc1_eq_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const osc2_eq_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const osc3_eq_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const osc4_eq_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const filter1_type_names[] = {
    "Bypass",
    "Sallen-Key Lowpass 12",
    "Sallen-Key Highpass 6",
    "State Variable Lowpass 12",
    "State Variable Lowpass 24",
    "State Variable Bandpass 6",
    "State Variable Bandpass 12",
    "State Variable Highpass 12",
    "State Variable Highpass 24",
    "Ladder Lowpass 6",
    "Ladder Lowpass 12",
    "Ladder Lowpass 18",
    "Ladder Lowpass 24",
    "Ladder Bandpass 6",
    "Ladder Bandpass 12",
    "Ladder Highpass 6",
    "Ladder Highpass 12",
    "Ladder Highpass 18",
    "Ladder Highpass 24",
    "Ladder Highpass 12 + Lowpass 6",
    "Ladder Highpass 18 + Lowpass 6",
    "Ladder Notch",
    "Ladder Notch + Lowpass 6",
    "Ladder Phase",
    "Ladder Phase + Lowpass 6",
    "Dual Resonator 1",
    "Dual Resonator 2",
    "Dual Resonator 3",
    "Comb +",
    "Comb -",
    "State Variable Peak 12",
    "State Variable Peak 24",
    "AM",
};
#endif

#if BLAM_DEBUG
const char* const filter1_env_select_names[] = {
    "M1",
    "M2",
    "M3",
    "A1",
    "A2",
};
#endif

#if BLAM_DEBUG
const char* const filter_1_to_2_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const filter2_type_names[] = {
    "Bypass",
    "Sallen-Key Lowpass 12",
    "Sallen-Key Highpass 6",
    "State Variable Lowpass 12",
    "State Variable Lowpass 24",
    "State Variable Bandpass 6",
    "State Variable Bandpass 12",
    "State Variable Highpass 12",
    "State Variable Highpass 24",
    "Ladder Lowpass 6",
    "Ladder Lowpass 12",
    "Ladder Lowpass 18",
    "Ladder Lowpass 24",
    "Ladder Bandpass 6",
    "Ladder Bandpass 12",
    "Ladder Highpass 6",
    "Ladder Highpass 12",
    "Ladder Highpass 18",
    "Ladder Highpass 24",
    "Ladder Highpass 12 + Lowpass 6",
    "Ladder Highpass 18 + Lowpass 6",
    "Ladder Notch",
    "Ladder Notch + Lowpass 6",
    "Ladder Phase",
    "Ladder Phase + Lowpass 6",
    "Dual Resonator 1",
    "Dual Resonator 2",
    "Dual Resonator 3",
    "Comb +",
    "Comb -",
    "State Variable Peak 12",
    "State Variable Peak 24",
    "AM",
};
#endif

#if BLAM_DEBUG
const char* const filter2_env_select_names[] = {
    "M1",
    "M2",
    "M3",
    "A1",
    "A2",
};
#endif

#if BLAM_DEBUG
const char* const lfo1_sync_names[] = {
    "Free",
    "Key Res",
    "Poly",
    "Poly Res",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const lfo2_sync_names[] = {
    "Free",
    "Key Res",
    "Poly",
    "Poly Res",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const lfo3_sync_names[] = {
    "Free",
    "Key Res",
    "Poly",
    "Poly Res",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const lfo1_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M1 Env",
    "M2 Env",
    "M3 Env",
    "A1 Env",
    "A2 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const lfo2_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M1 Env",
    "M2 Env",
    "M3 Env",
    "A1 Env",
    "A2 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const lfo3_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M1 Env",
    "M2 Env",
    "M3 Env",
    "A1 Env",
    "A2 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_mode_names[] = {
    "Sus 0",
    "Sus 1",
    "Sus 2",
    "Sus 3",
    "Sus 4",
    "Sus Off",
    "Shot",
    "Editor",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_mode_names[] = {
    "Sus 0",
    "Sus 1",
    "Sus 2",
    "Sus 3",
    "Sus 4",
    "Sus Off",
    "Shot",
    "Editor",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_mode_names[] = {
    "Sus 0",
    "Sus 1",
    "Sus 2",
    "Sus 3",
    "Sus 4",
    "Sus Off",
    "Shot",
    "Editor",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_units_names[] = {
    "Sec",
    "Div",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_units_names[] = {
    "Sec",
    "Div",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_units_names[] = {
    "Sec",
    "Div",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_loop_names[] = {
    "Off",
    "Reset",
    "LFO",
    "ALR",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_loop_names[] = {
    "Off",
    "Reset",
    "LFO",
    "ALR",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_loop_names[] = {
    "Off",
    "Reset",
    "LFO",
    "ALR",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M2 Env",
    "M3 Env",
    "A1 Env",
    "A2 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M1 Env",
    "M3 Env",
    "A1 Env",
    "A2 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M1 Env",
    "M2 Env",
    "A1 Env",
    "A2 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_time1_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_time2_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_time3_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_time4_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env1_draw_time_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_time1_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_time2_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_time3_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_time4_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env2_draw_time_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_time1_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_time2_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_time3_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_time4_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const mod_env3_draw_time_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env_1_2_connect_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_mode_names[] = {
    "Sus 0",
    "Sus 1",
    "Sus 2",
    "Sus 3",
    "Sus 4",
    "Sus Off",
    "Shot",
    "Editor",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_mode_names[] = {
    "Sus 0",
    "Sus 1",
    "Sus 2",
    "Sus 3",
    "Sus 4",
    "Sus Off",
    "Shot",
    "Editor",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_units_names[] = {
    "Sec",
    "Div",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_units_names[] = {
    "Sec",
    "Div",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_loop_names[] = {
    "Off",
    "Reset",
    "LFO",
    "ALR",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_loop_names[] = {
    "Off",
    "Reset",
    "LFO",
    "ALR",
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M1 Env",
    "M2 Env",
    "M3 Env",
    "A2 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_scale_names[] = {
    "Off",
    "Mod Wheel",
    "Velocity",
    "A. Touch",
    "Keyboard",
    "Random",
    "M1 Env",
    "M2 Env",
    "M3 Env",
    "A1 Env",
    "CC 1",
    "CC 2",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_time1_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_time2_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_time3_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_time4_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env1_draw_time_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_time1_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_time2_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_time3_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_time4_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const amp_env2_draw_time_div_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/16T",
    "1/16",
    "1/8T",
    "3/32",
    "1/8",
    "1/4T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
    "32/4",
    "64/4",
};
#endif

#if BLAM_DEBUG
const char* const fx_dist_mode_1_names[] = {
    "Saturate",
    "Soft Clip",
    "Hard Clip",
    "Fold Back",
    "Sine",
    "Decimate",
    "Quantize",
};
#endif

#if BLAM_DEBUG
const char* const fx_delay_mode_names[] = {
    "Normal - 25% Spread",
    "Normal - 50% Spread",
    "Normal - 75% Spread",
    "Normal - 100% Spread",
    "Ping Pong Left - 25% Spread",
    "Ping Pong Left - 50% Spread",
    "Ping Pong Left - 75% Spread",
    "Ping Pong Left - 100% Spread",
    "Ping Pong Right - 25% Spread",
    "Ping Pong Right - 50% Spread",
    "Ping Pong Right - 75% Spread",
    "Ping Pong Right - 100% Spread",
    "Reverse - 25% Spread",
    "Reverse - 50% Spread",
    "Reverse - 75% Spread",
    "Reverse - 100% Spread",
};
#endif

#if BLAM_DEBUG
const char* const fx_phaser_rate_names[] = {
    "32/4",
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
};
#endif

#if BLAM_DEBUG
const char* const fx_delay_left_time_names[] = {
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "12.1 ms",
    "8.0 ms",
    "6.4 ms",
};
#endif

#if BLAM_DEBUG
const char* const fx_delay_right_time_names[] = {
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/4T",
    "1/8",
    "3/32",
    "1/8T",
    "1/16",
    "1/16T",
    "1/32",
    "1/64",
    "1/128",
    "12.1 ms",
    "8.0 ms",
    "6.4 ms",
};
#endif

#if BLAM_DEBUG
const char* const fx_dist_mode_2_names[] = {
    "Saturate",
    "Soft Clip",
    "Hard Clip",
    "Fold Back",
    "Sine",
    "Decimate",
    "Quantize",
};
#endif

#if BLAM_DEBUG
const char* const fx_phaser_shape_names[] = {
    "Off",
    "Sine",
    "Tri",
    "Saw",
    "Square",
    "Random",
};
#endif

#if BLAM_DEBUG
const char* const fx_phaser_offset_names[] = {
    "0 degrees",
    "90 degrees",
    "180 degrees",
    "270 degrees",
};
#endif

#if BLAM_DEBUG
const char* const fx_comp_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_eq_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_dist_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_phaser_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_delay_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const fx_reverb_enable_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const row1_unipolar_names[] = {
    "Bipolar",
    "Unipolar",
};
#endif

#if BLAM_DEBUG
const char* const row2_unipolar_names[] = {
    "Bipolar",
    "Unipolar",
};
#endif

#if BLAM_DEBUG
const char* const row3_unipolar_names[] = {
    "Bipolar",
    "Unipolar",
};
#endif

#if BLAM_DEBUG
const char* const row4_unipolar_names[] = {
    "Bipolar",
    "Unipolar",
};
#endif

#if BLAM_DEBUG
const char* const row5_unipolar_names[] = {
    "Bipolar",
    "Unipolar",
};
#endif

#if BLAM_DEBUG
const char* const row6_unipolar_names[] = {
    "Bipolar",
    "Unipolar",
};
#endif

#if BLAM_DEBUG
const char* const row1_source_select_names[] = {
    "                                        Off",
    "Mod Wheel",
    "Pitch Bend",
    "Aftertouch",
    "Keyboard",
    "Velocity",
    "Random",
    "Noise",
    "LFO 1",
    "LFO 1 Scaled",
    "LFO 1*MW",
    "LFO 1*AT",
    "LFO 1*Vel",
    "LFO 2",
    "LFO 2 Scaled",
    "LFO 2*MW",
    "LFO 2*AT",
    "LFO 2*Vel",
    "LFO 3",
    "LFO 3 Scaled",
    "LFO 3*MW",
    "LFO 3*AT",
    "LFO 3*Vel",
    "Mod Env 1",
    "Mod Env 1 Scaled",
    "Mod Env 1*MW",
    "Mod Env 1*AT",
    "Mod Env 1*Vel",
    "Mod Env 2",
    "Mod Env 2 Scaled",
    "Mod Env 2*MW",
    "Mod Env 2*AT",
    "Mod Env 2*Vel",
    "Mod Env 3",
    "Mod Env 3 Scaled",
    "Mod Env 3*MW",
    "Mod Env 3*AT",
    "Mod Env 3*Vel",
    "Amp Env 1",
    "Amp Env 1 Scaled",
    "Amp Env 1*MW",
    "Amp Env 1*AT",
    "Amp Env 1*Vel",
    "Amp Env 2",
    "Amp Env 2 Scaled",
    "Amp Env 2*MW",
    "Amp Env 2*AT",
    "Amp Env 2*Vel",
    "Amp Level",
    "Seq Note",
    "Seq Gate*Vel",
    "CC 1",
    "CC 2",
    "CV In 1",
    "CV In 2",
    "CV In 3",
};
#endif

#if BLAM_DEBUG
const char* const row2_source_select_names[] = {
    "                                        Off",
    "Mod Wheel",
    "Pitch Bend",
    "Aftertouch",
    "Keyboard",
    "Velocity",
    "Random",
    "Noise",
    "LFO 1",
    "LFO 1 Scaled",
    "LFO 1*MW",
    "LFO 1*AT",
    "LFO 1*Vel",
    "LFO 2",
    "LFO 2 Scaled",
    "LFO 2*MW",
    "LFO 2*AT",
    "LFO 2*Vel",
    "LFO 3",
    "LFO 3 Scaled",
    "LFO 3*MW",
    "LFO 3*AT",
    "LFO 3*Vel",
    "Mod Env 1",
    "Mod Env 1 Scaled",
    "Mod Env 1*MW",
    "Mod Env 1*AT",
    "Mod Env 1*Vel",
    "Mod Env 2",
    "Mod Env 2 Scaled",
    "Mod Env 2*MW",
    "Mod Env 2*AT",
    "Mod Env 2*Vel",
    "Mod Env 3",
    "Mod Env 3 Scaled",
    "Mod Env 3*MW",
    "Mod Env 3*AT",
    "Mod Env 3*Vel",
    "Amp Env 1",
    "Amp Env 1 Scaled",
    "Amp Env 1*MW",
    "Amp Env 1*AT",
    "Amp Env 1*Vel",
    "Amp Env 2",
    "Amp Env 2 Scaled",
    "Amp Env 2*MW",
    "Amp Env 2*AT",
    "Amp Env 2*Vel",
    "Amp Level",
    "Seq Note",
    "Seq Gate*Vel",
    "CC 1",
    "CC 2",
    "CV In 1",
    "CV In 2",
    "CV In 3",
};
#endif

#if BLAM_DEBUG
const char* const row3_source_select_names[] = {
    "                                        Off",
    "Mod Wheel",
    "Pitch Bend",
    "Aftertouch",
    "Keyboard",
    "Velocity",
    "Random",
    "Noise",
    "LFO 1",
    "LFO 1 Scaled",
    "LFO 1*MW",
    "LFO 1*AT",
    "LFO 1*Vel",
    "LFO 2",
    "LFO 2 Scaled",
    "LFO 2*MW",
    "LFO 2*AT",
    "LFO 2*Vel",
    "LFO 3",
    "LFO 3 Scaled",
    "LFO 3*MW",
    "LFO 3*AT",
    "LFO 3*Vel",
    "Mod Env 1",
    "Mod Env 1 Scaled",
    "Mod Env 1*MW",
    "Mod Env 1*AT",
    "Mod Env 1*Vel",
    "Mod Env 2",
    "Mod Env 2 Scaled",
    "Mod Env 2*MW",
    "Mod Env 2*AT",
    "Mod Env 2*Vel",
    "Mod Env 3",
    "Mod Env 3 Scaled",
    "Mod Env 3*MW",
    "Mod Env 3*AT",
    "Mod Env 3*Vel",
    "Amp Env 1",
    "Amp Env 1 Scaled",
    "Amp Env 1*MW",
    "Amp Env 1*AT",
    "Amp Env 1*Vel",
    "Amp Env 2",
    "Amp Env 2 Scaled",
    "Amp Env 2*MW",
    "Amp Env 2*AT",
    "Amp Env 2*Vel",
    "Amp Level",
    "Seq Note",
    "Seq Gate*Vel",
    "CC 1",
    "CC 2",
    "CV In 1",
    "CV In 2",
    "CV In 3",
};
#endif

#if BLAM_DEBUG
const char* const row4_source_select_names[] = {
    "                                        Off",
    "Mod Wheel",
    "Pitch Bend",
    "Aftertouch",
    "Keyboard",
    "Velocity",
    "Random",
    "Noise",
    "LFO 1",
    "LFO 1 Scaled",
    "LFO 1*MW",
    "LFO 1*AT",
    "LFO 1*Vel",
    "LFO 2",
    "LFO 2 Scaled",
    "LFO 2*MW",
    "LFO 2*AT",
    "LFO 2*Vel",
    "LFO 3",
    "LFO 3 Scaled",
    "LFO 3*MW",
    "LFO 3*AT",
    "LFO 3*Vel",
    "Mod Env 1",
    "Mod Env 1 Scaled",
    "Mod Env 1*MW",
    "Mod Env 1*AT",
    "Mod Env 1*Vel",
    "Mod Env 2",
    "Mod Env 2 Scaled",
    "Mod Env 2*MW",
    "Mod Env 2*AT",
    "Mod Env 2*Vel",
    "Mod Env 3",
    "Mod Env 3 Scaled",
    "Mod Env 3*MW",
    "Mod Env 3*AT",
    "Mod Env 3*Vel",
    "Amp Env 1",
    "Amp Env 1 Scaled",
    "Amp Env 1*MW",
    "Amp Env 1*AT",
    "Amp Env 1*Vel",
    "Amp Env 2",
    "Amp Env 2 Scaled",
    "Amp Env 2*MW",
    "Amp Env 2*AT",
    "Amp Env 2*Vel",
    "Amp Level",
    "Seq Note",
    "Seq Gate*Vel",
    "CC 1",
    "CC 2",
    "CV In 1",
    "CV In 2",
    "CV In 3",
};
#endif

#if BLAM_DEBUG
const char* const row5_source_select_names[] = {
    "                                        Off",
    "Mod Wheel",
    "Pitch Bend",
    "Aftertouch",
    "Keyboard",
    "Velocity",
    "Random",
    "Noise",
    "LFO 1",
    "LFO 1 Scaled",
    "LFO 1*MW",
    "LFO 1*AT",
    "LFO 1*Vel",
    "LFO 2",
    "LFO 2 Scaled",
    "LFO 2*MW",
    "LFO 2*AT",
    "LFO 2*Vel",
    "LFO 3",
    "LFO 3 Scaled",
    "LFO 3*MW",
    "LFO 3*AT",
    "LFO 3*Vel",
    "Mod Env 1",
    "Mod Env 1 Scaled",
    "Mod Env 1*MW",
    "Mod Env 1*AT",
    "Mod Env 1*Vel",
    "Mod Env 2",
    "Mod Env 2 Scaled",
    "Mod Env 2*MW",
    "Mod Env 2*AT",
    "Mod Env 2*Vel",
    "Mod Env 3",
    "Mod Env 3 Scaled",
    "Mod Env 3*MW",
    "Mod Env 3*AT",
    "Mod Env 3*Vel",
    "Amp Env 1",
    "Amp Env 1 Scaled",
    "Amp Env 1*MW",
    "Amp Env 1*AT",
    "Amp Env 1*Vel",
    "Amp Env 2",
    "Amp Env 2 Scaled",
    "Amp Env 2*MW",
    "Amp Env 2*AT",
    "Amp Env 2*Vel",
    "Amp Level",
    "Seq Note",
    "Seq Gate*Vel",
    "CC 1",
    "CC 2",
    "CV In 1",
    "CV In 2",
    "CV In 3",
};
#endif

#if BLAM_DEBUG
const char* const row6_source_select_names[] = {
    "                                        Off",
    "Mod Wheel",
    "Pitch Bend",
    "Aftertouch",
    "Keyboard",
    "Velocity",
    "Random",
    "Noise",
    "LFO 1",
    "LFO 1 Scaled",
    "LFO 1*MW",
    "LFO 1*AT",
    "LFO 1*Vel",
    "LFO 2",
    "LFO 2 Scaled",
    "LFO 2*MW",
    "LFO 2*AT",
    "LFO 2*Vel",
    "LFO 3",
    "LFO 3 Scaled",
    "LFO 3*MW",
    "LFO 3*AT",
    "LFO 3*Vel",
    "Mod Env 1",
    "Mod Env 1 Scaled",
    "Mod Env 1*MW",
    "Mod Env 1*AT",
    "Mod Env 1*Vel",
    "Mod Env 2",
    "Mod Env 2 Scaled",
    "Mod Env 2*MW",
    "Mod Env 2*AT",
    "Mod Env 2*Vel",
    "Mod Env 3",
    "Mod Env 3 Scaled",
    "Mod Env 3*MW",
    "Mod Env 3*AT",
    "Mod Env 3*Vel",
    "Amp Env 1",
    "Amp Env 1 Scaled",
    "Amp Env 1*MW",
    "Amp Env 1*AT",
    "Amp Env 1*Vel",
    "Amp Env 2",
    "Amp Env 2 Scaled",
    "Amp Env 2*MW",
    "Amp Env 2*AT",
    "Amp Env 2*Vel",
    "Amp Level",
    "Seq Note",
    "Seq Gate*Vel",
    "CC 1",
    "CC 2",
    "CV In 1",
    "CV In 2",
    "CV In 3",
};
#endif

#if BLAM_DEBUG
const char* const row1_destination1_select_names[] = {
    "                                        Off",
    "Pitch",
    "Fine",
    "Cutoff",
    "Res",
    "Amp",
    "Pan",
    "Filt 1 Cutoff",
    "Filt 1 Res",
    "Filt 1 Env Amt",
    "Filt 2 Cutoff",
    "Filt 2 Res",
    "Filt 2 Env Amt",
    "OSC1 Pitch",
    "OSC1 Fine",
    "OSC1 Pos",
    "OSC1 Noise Amt",
    "OSC1 Mod 1 Amt",
    "OSC1 Mod 2 Amt",
    "OSC1 Mod 3 Amt",
    "OSC1 Detune",
    "OSC1 Spread",
    "OSC1 Blend",
    "OSC1 Pan",
    "OSC1 Level",
    "OSC1 Filt Bal",
    "OSC2 Pitch",
    "OSC2 Fine",
    "OSC2 Pos",
    "OSC2 Noise Amt",
    "OSC2 Mod 1 Amt",
    "OSC2 Mod 2 Amt",
    "OSC2 Mod 3 Amt",
    "OSC2 Detune",
    "OSC2 Spread",
    "OSC2 Blend",
    "OSC2 Pan",
    "OSC2 Level",
    "OSC2 Filt Bal",
    "OSC3 Pitch",
    "OSC3 Fine",
    "OSC3 Pos",
    "OSC3 Noise Amt",
    "OSC3 Mod 1 Amt",
    "OSC3 Mod 2 Amt",
    "OSC3 Mod 3 Amt",
    "OSC3 Detune",
    "OSC3 Spread",
    "OSC3 Blend",
    "OSC3 Pan",
    "OSC3 Level",
    "OSC3 Filt Bal",
    "OSC4 Pitch",
    "OSC4 Fine",
    "OSC4 Pos",
    "OSC4 Noise Amt",
    "OSC4 Mod 1 Amt",
    "OSC4 Mod 2 Amt",
    "OSC4 Mod 3 Amt",
    "OSC4 Detune",
    "OSC4 Spread",
    "OSC4 Blend",
    "OSC4 Pan",
    "OSC4 Level",
    "OSC4 Filt Bal",
    "LFO1 Rate",
    "LFO2 Rate",
    "LFO3 Rate",
    "Mod Env 1 Rate",
    "Mod Env 2 Rate",
    "Mod Env 3 Rate",
    "Amp Env 1 Rate",
    "Amp Env 2 Rate",
    "Seq Rate",
    "CC Rate",
    "Comp In Gain",
    "Comp Threshold",
    "Comp Knee",
    "Comp Ratio",
    "Comp Attack",
    "Comp Release",
    "Comp Out Gain",
    "Comp Mix",
    "EQ Low Freq",
    "EQ Low Gain",
    "EQ Mid Freq",
    "EQ Mid Q",
    "EQ Mid Gain",
    "EQ High Freq",
    "EQ High Gain",
    "EQ Mix",
    "Dist Amt 1",
    "Dist Tone 1",
    "Dist Amt 2",
    "Dist Tone 2",
    "Dist Balance",
    "Dist Mix",
    "Phaser Rate",
    "Phaser Freq",
    "Phaser Feedbk",
    "Phaser Offset",
    "Phaser Spread",
    "Phaser Mix",
    "Delay L Time",
    "Delay R Time",
    "Delay Feedbk",
    "Delay Tone",
    "Delay Spread",
    "Delay M. Amt",
    "Delay M. Rate",
    "Delay Mix",
    "Reverb Lo Time",
    "Reverb Mid Time",
    "Reverb X-Over",
    "Reverb Damping",
    "Reverb In Delay",
    "Reverb M. Amt",
    "Reverb M. Rate",
    "Reverb Mix",
    "Matrix 1 Amt 1",
    "Matrix 1 Amt 2",
    "Matrix 1 Amt 3",
    "Matrix 2 Amt 1",
    "Matrix 2 Amt 2",
    "Matrix 2 Amt 3",
    "Matrix 3 Amt 1",
    "Matrix 3 Amt 2",
    "Matrix 3 Amt 3",
    "Matrix 4 Amt 1",
    "Matrix 4 Amt 2",
    "Matrix 4 Amt 3",
    "Matrix 5 Amt 1",
    "Matrix 5 Amt 2",
    "Matrix 5 Amt 3",
    "Matrix 6 Amt 1",
    "Matrix 6 Amt 2",
    "Matrix 6 Amt 3",
    "CV Out 1",
    "CV Out 2",
    "CV Out 3",
    "OSC1 EQ Offset",
    "OSC1 EQ Depth",
    "OSC2 EQ Offset",
    "OSC2 EQ Depth",
    "OSC3 EQ Offset",
    "OSC3 EQ Depth",
    "OSC4 EQ Offset",
    "OSC4 EQ Depth",
};
#endif

#if BLAM_DEBUG
const char* const oversampling_names[] = {
    "Off",
    "On",
};
#endif

#if BLAM_DEBUG
const char* const version_names[] = {
    "1",
    "2",
};
#endif

#if BLAM_DEBUG
const char* const table_size_names[] = {
    "Low",
    "Medium",
    "High",
};
#endif

#if BLAM_DEBUG
const char* const filter_oversampling_names[] = {
    "Low",
    "Medium",
    "High",
};
#endif

#if BLAM_DEBUG
const char* const distortion_oversampling_names[] = {
    "Low",
    "Medium",
    "High",
};
#endif

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    buffers_t *myBuffers = myInstance->buffers;
    dsp_t *curDSP = myInstance->dsp_cur;
    // Get Native Objects
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    TJBox_Value noValue;
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[osc1_native_object_index]);
    curData->osc1_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[osc2_native_object_index]);
    curData->osc2_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[osc3_native_object_index]);
    curData->osc3_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[osc4_native_object_index]);
    curData->osc4_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[lfo_native_object_index]);
    curData->lfo_native_object = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[user_sample_native_object_osc1_index]);
    curData->user_sample_native_object_osc1 = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[user_sample_native_object_osc2_index]);
    curData->user_sample_native_object_osc2 = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[user_sample_native_object_osc3_index]);
    curData->user_sample_native_object_osc3 = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[user_sample_native_object_osc4_index]);
    curData->user_sample_native_object_osc4 = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env12_native_object_morph_off_index]);
    curData->mod_env12_native_object_morph_off = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env12_native_object_morph_fade_index]);
    curData->mod_env12_native_object_morph_fade = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env12_native_object_morph_spec_index]);
    curData->mod_env12_native_object_morph_spec = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env23_native_object_morph_off_index]);
    curData->mod_env23_native_object_morph_off = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env23_native_object_morph_fade_index]);
    curData->mod_env23_native_object_morph_fade = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env23_native_object_morph_spec_index]);
    curData->mod_env23_native_object_morph_spec = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env123_native_object_morph_off_index]);
    curData->mod_env123_native_object_morph_off = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env123_native_object_morph_fade_index]);
    curData->mod_env123_native_object_morph_fade = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[mod_env123_native_object_morph_spec_index]);
    curData->mod_env123_native_object_morph_spec = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[amp_env12_native_object_morph_off_index]);
    curData->amp_env12_native_object_morph_off = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[amp_env12_native_object_morph_fade_index]);
    curData->amp_env12_native_object_morph_fade = JBox_GetNativeObjectRO(noValue);
    noValue = JBox_LoadMOMPropertyByTag(customPropertiesRef, (TJBox_Tag)myInstance->tags[amp_env12_native_object_morph_spec_index]);
    curData->amp_env12_native_object_morph_spec = JBox_GetNativeObjectRO(noValue);
    bool play_pos_updated = false;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                int velocity = (int)JBox_GetNumber(value);
                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);
                //WriteDebug("Note %d, Velocity %d\n", (int)iPropertyDiffs[i].fPropertyTag, velocity);
                continue;
            }
            // update curData
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/custom_properties")) {
                if (myInstance->tags[instance_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    WriteDebug("Instance! myInstance @ %x\n", (unsigned int)(unsigned long int)myInstance);
                    continue;
                }
                if (myInstance->tags[note_on_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[pitch_bend_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value pitch_bend = iPropertyDiffs[i].fCurrentValue;
                    curData->pitch_bend = (TJBox_Float32)JBox_GetNumber(pitch_bend);
                    //WriteDebug("Pitch Wheel: %f\n", curData->pitch_bend);
                    continue;
                }
                if (myInstance->tags[mod_wheel_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_wheel = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_wheel = (TJBox_Float32)JBox_GetNumber(mod_wheel);
                    //WriteDebug("Mod Wheel: %f\n", curData->mod_wheel);
                    continue;
                }
                if (myInstance->tags[expression_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value expression = iPropertyDiffs[i].fCurrentValue;
                    curData->expression = (TJBox_Float32)JBox_GetNumber(expression);
                    //WriteDebug("Expression: %f\n", curData->expression);
                    continue;
                }
                if (myInstance->tags[aftertouch_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value aftertouch = iPropertyDiffs[i].fCurrentValue;
                    curData->aftertouch = (TJBox_Float32)JBox_GetNumber(aftertouch);
                    //WriteDebug("Aftertouch: %f\n", curData->aftertouch);
                    continue;
                }
                if (myInstance->tags[breath_control_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value breath_control = iPropertyDiffs[i].fCurrentValue;
                    curData->breath_control = (TJBox_Float32)JBox_GetNumber(breath_control);
                    //WriteDebug("Breath_control: %f\n", curData->breath_control);
                    continue;
                }
                if (myInstance->tags[sustain_pedal_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value sustain_pedal = iPropertyDiffs[i].fCurrentValue;
                    curData->sustain_pedal = (TJBox_Float32)JBox_GetNumber(sustain_pedal);
                    //WriteDebug("Sustain_pedal: %f\n", curData->sustain_pedal);
                    continue;
                }
                if (myInstance->tags[pitch_wheel_range_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value pitch_wheel_range = iPropertyDiffs[i].fCurrentValue;
                    curData->pitch_wheel_range = (int)JBox_GetNumber(pitch_wheel_range);
                    //WriteDebug("Pitch Wheel Range: %s\n", pitch_wheel_range_names[curData->pitch_wheel_range]);
                    continue;
                }
                if (myInstance->tags[polyphony_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value polyphony = iPropertyDiffs[i].fCurrentValue;
                    curData->polyphony = (int)JBox_GetNumber(polyphony);
                    //WriteDebug("Polyphony: %s\n", polyphony_names[curData->polyphony]);
                    continue;
                }
                if (myInstance->tags[legato_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value legato = iPropertyDiffs[i].fCurrentValue;
                    curData->legato = (int)JBox_GetNumber(legato);
                    //WriteDebug("Keyboard Mode: %s\n", legato_names[curData->legato]);
                    continue;
                }
                if (myInstance->tags[portamento_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value portamento_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->portamento_amount = (TJBox_Float32)JBox_GetNumber(portamento_amount);
                    //WriteDebug("Portamento: %f\n", curData->portamento_amount);
                    continue;
                }
                if (myInstance->tags[portamento_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value portamento_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->portamento_mode = (int)JBox_GetNumber(portamento_mode);
                    //WriteDebug("Portamento Mode: %s\n", portamento_mode_names[curData->portamento_mode]);
                    continue;
                }
                if (myInstance->tags[portamento_glide_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value portamento_glide_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->portamento_glide_mode = (int)JBox_GetNumber(portamento_glide_mode);
                    //WriteDebug("Glide Mode: %s\n", portamento_glide_mode_names[curData->portamento_glide_mode]);
                    continue;
                }
                if (myInstance->tags[portamento_time_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value portamento_time_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->portamento_time_mode = (int)JBox_GetNumber(portamento_time_mode);
                    //WriteDebug("Time Mode: %s\n", portamento_time_mode_names[curData->portamento_time_mode]);
                    continue;
                }
                if (myInstance->tags[volume_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value volume = iPropertyDiffs[i].fCurrentValue;
                    curData->volume = (TJBox_Float32)JBox_GetNumber(volume);
                    //WriteDebug("Volume: %f\n", curData->volume);
                    continue;
                }
                if (myInstance->tags[waveform_1_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_2_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_3_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_4_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_5_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_6_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_7_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_8_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_9_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_10_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_11_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_12_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_13_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_14_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_15_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_16_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_17_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_18_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_19_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_20_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_21_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_22_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_23_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_24_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_25_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_26_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_27_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_28_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_29_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_30_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_31_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_32_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_33_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_34_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_35_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_36_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_37_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_38_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_39_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_40_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_41_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_42_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_43_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_44_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_45_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_46_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_47_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_48_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_49_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_50_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_51_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_52_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_53_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_54_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_55_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[waveform_56_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[note_seq_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->note_seq_mode = (int)JBox_GetNumber(note_seq_mode);
                    //WriteDebug("Note Sequencer Mode: %s\n", note_seq_mode_names[curData->note_seq_mode]);
                    continue;
                }
                if (myInstance->tags[note_seq_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->note_seq_rate = (int)JBox_GetNumber(note_seq_rate);
                    //WriteDebug("Note Sequencer Rate: %s\n", note_seq_rate_names[curData->note_seq_rate]);
                    continue;
                }
                if (myInstance->tags[note_seq_swing_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_swing = iPropertyDiffs[i].fCurrentValue;
                    curData->note_seq_swing = (TJBox_Float32)JBox_GetNumber(note_seq_swing);
                    //WriteDebug("Note Sequencer Swing: %f\n", curData->note_seq_swing);
                    continue;
                }
                if (myInstance->tags[note_seq_direction_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_direction = iPropertyDiffs[i].fCurrentValue;
                    curData->note_seq_direction = (int)JBox_GetNumber(note_seq_direction);
                    //WriteDebug("Note Sequencer Direction: %s\n", note_seq_direction_names[curData->note_seq_direction]);
                    continue;
                }
                if (myInstance->tags[note_seq_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_select = iPropertyDiffs[i].fCurrentValue;
                    curData->note_seq_select = (int)JBox_GetNumber(note_seq_select);
                    //WriteDebug("Note Sequencer Steps Range: %s\n", note_seq_select_names[curData->note_seq_select]);
                    continue;
                }
                if (myInstance->tags[note_seq_num_steps_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_num_steps = iPropertyDiffs[i].fCurrentValue;
                    curData->note_seq_num_steps = (int)JBox_GetNumber(note_seq_num_steps);
                    //WriteDebug("Note Sequencer Number of Steps: %d\n", curData->note_seq_num_steps);
                    continue;
                }
                if (myInstance->tags[note_seq_cur_step_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[note_seq_notes_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_notes = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->note_seq_notes, 0, 2048);
                    unsigned int length = JBox_GetStringLength(note_seq_notes);
                    if (length > 0) {
                        JBox_GetSubstring(note_seq_notes, 0, length, curData->note_seq_notes);
                        //WriteDebug("Note Sequencer Notes: %d, %s\n", length, curData->note_seq_notes);
                    }
                    curData->changes[note_seq_notes_index] = true;
                    continue;
                }
                if (myInstance->tags[note_seq_gates_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_gates = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->note_seq_gates, 0, 2048);
                    unsigned int length = JBox_GetStringLength(note_seq_gates);
                    if (length > 0) {
                        JBox_GetSubstring(note_seq_gates, 0, length, curData->note_seq_gates);
                        //WriteDebug("Note Sequencer Gates: %d, %s\n", length, curData->note_seq_gates);
                    }
                    curData->changes[note_seq_gates_index] = true;
                    continue;
                }
                if (myInstance->tags[note_seq_velocities_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value note_seq_velocities = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->note_seq_velocities, 0, 2048);
                    unsigned int length = JBox_GetStringLength(note_seq_velocities);
                    if (length > 0) {
                        JBox_GetSubstring(note_seq_velocities, 0, length, curData->note_seq_velocities);
                        //WriteDebug("Note Sequencer Velocities: %d, %s\n", length, curData->note_seq_velocities);
                    }
                    curData->changes[note_seq_velocities_index] = true;
                    continue;
                }
                if (myInstance->tags[cc_seq_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_mode = (int)JBox_GetNumber(cc_seq_mode);
                    //WriteDebug("CC Sequencer Mode: %s\n", cc_seq_mode_names[curData->cc_seq_mode]);
                    continue;
                }
                if (myInstance->tags[cc_seq_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_rate = (int)JBox_GetNumber(cc_seq_rate);
                    //WriteDebug("CC Sequencer Rate: %s\n", cc_seq_rate_names[curData->cc_seq_rate]);
                    continue;
                }
                if (myInstance->tags[cc_seq_swing_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_swing = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_swing = (TJBox_Float32)JBox_GetNumber(cc_seq_swing);
                    //WriteDebug("CC Sequencer Swing: %f\n", curData->cc_seq_swing);
                    continue;
                }
                if (myInstance->tags[cc_seq_direction_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_direction = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_direction = (int)JBox_GetNumber(cc_seq_direction);
                    //WriteDebug("CC Sequencer Direction: %s\n", cc_seq_direction_names[curData->cc_seq_direction]);
                    continue;
                }
                if (myInstance->tags[cc_seq_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_select = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_select = (int)JBox_GetNumber(cc_seq_select);
                    //WriteDebug("CC Sequencer Steps Range: %s\n", cc_seq_select_names[curData->cc_seq_select]);
                    continue;
                }
                if (myInstance->tags[cc_seq_num_steps_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_num_steps = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_num_steps = (int)JBox_GetNumber(cc_seq_num_steps);
                    //WriteDebug("CC Sequencer Number of Steps: %d\n", curData->cc_seq_num_steps);
                    continue;
                }
                if (myInstance->tags[cc_seq_cur_step_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[cc_seq_cc1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_cc1 = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->cc_seq_cc1, 0, 2048);
                    unsigned int length = JBox_GetStringLength(cc_seq_cc1);
                    if (length > 0) {
                        JBox_GetSubstring(cc_seq_cc1, 0, length, curData->cc_seq_cc1);
                        //WriteDebug("CC Sequencer CC 1: %d, %s\n", length, curData->cc_seq_cc1);
                    }
                    curData->changes[cc_seq_cc1_index] = true;
                    continue;
                }
                if (myInstance->tags[cc_seq_cc2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_cc2 = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->cc_seq_cc2, 0, 2048);
                    unsigned int length = JBox_GetStringLength(cc_seq_cc2);
                    if (length > 0) {
                        JBox_GetSubstring(cc_seq_cc2, 0, length, curData->cc_seq_cc2);
                        //WriteDebug("CC Sequencer CC 2: %d, %s\n", length, curData->cc_seq_cc2);
                    }
                    curData->changes[cc_seq_cc2_index] = true;
                    continue;
                }
                if (myInstance->tags[cc_seq_cc1_lag_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_cc1_lag = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_cc1_lag = (TJBox_Float32)JBox_GetNumber(cc_seq_cc1_lag);
                    //WriteDebug("CC Sequencer CC 1 Lag: %f\n", curData->cc_seq_cc1_lag);
                    continue;
                }
                if (myInstance->tags[cc_seq_cc2_lag_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value cc_seq_cc2_lag = iPropertyDiffs[i].fCurrentValue;
                    curData->cc_seq_cc2_lag = (TJBox_Float32)JBox_GetNumber(cc_seq_cc2_lag);
                    //WriteDebug("CC Sequencer CC 2 Lag: %f\n", curData->cc_seq_cc2_lag);
                    continue;
                }
                if (myInstance->tags[osc_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc_select = (int)JBox_GetNumber(osc_select);
                    //WriteDebug("OSC Selection: %d\n", curData->osc_select);
                    continue;
                }
                if (myInstance->tags[osc1_wavetable_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_wavetable_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_wavetable_select = (int)JBox_GetNumber(osc1_wavetable_select);
                    //WriteDebug("OSC 1 Waveform: %d\n", curData->osc1_wavetable_select);
                    curData->changes[osc1_wavetable_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_wavetable_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_wavetable_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_wavetable_select = (int)JBox_GetNumber(osc2_wavetable_select);
                    //WriteDebug("OSC 2 Waveform: %d\n", curData->osc2_wavetable_select);
                    curData->changes[osc2_wavetable_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_wavetable_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_wavetable_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_wavetable_select = (int)JBox_GetNumber(osc3_wavetable_select);
                    //WriteDebug("OSC 3 Waveform: %d\n", curData->osc3_wavetable_select);
                    curData->changes[osc3_wavetable_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_wavetable_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_wavetable_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_wavetable_select = (int)JBox_GetNumber(osc4_wavetable_select);
                    //WriteDebug("OSC 4 Waveform: %d\n", curData->osc4_wavetable_select);
                    curData->changes[osc4_wavetable_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_wavetable_position_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_wavetable_position = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_wavetable_position = (TJBox_Float32)JBox_GetNumber(osc1_wavetable_position);
                    //WriteDebug("OSC 1 Wavetable Position: %f\n", curData->osc1_wavetable_position);
                    curData->changes[osc1_wavetable_position_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_wavetable_position_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_wavetable_position = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_wavetable_position = (TJBox_Float32)JBox_GetNumber(osc2_wavetable_position);
                    //WriteDebug("OSC 2 Wavetable Position: %f\n", curData->osc2_wavetable_position);
                    curData->changes[osc2_wavetable_position_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_wavetable_position_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_wavetable_position = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_wavetable_position = (TJBox_Float32)JBox_GetNumber(osc3_wavetable_position);
                    //WriteDebug("OSC 3 Wavetable Position: %f\n", curData->osc3_wavetable_position);
                    curData->changes[osc3_wavetable_position_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_wavetable_position_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_wavetable_position = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_wavetable_position = (TJBox_Float32)JBox_GetNumber(osc4_wavetable_position);
                    //WriteDebug("OSC 4 Wavetable Position: %f\n", curData->osc4_wavetable_position);
                    curData->changes[osc4_wavetable_position_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_morph_select = (int)JBox_GetNumber(osc1_morph_select);
                    //WriteDebug("OSC 1 Morph Selection: %s\n", osc1_morph_select_names[curData->osc1_morph_select]);
                    continue;
                }
                if (myInstance->tags[osc2_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_morph_select = (int)JBox_GetNumber(osc2_morph_select);
                    //WriteDebug("OSC 2 Morph Selection: %s\n", osc2_morph_select_names[curData->osc2_morph_select]);
                    continue;
                }
                if (myInstance->tags[osc3_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_morph_select = (int)JBox_GetNumber(osc3_morph_select);
                    //WriteDebug("OSC 3 Morph Selection: %s\n", osc3_morph_select_names[curData->osc3_morph_select]);
                    continue;
                }
                if (myInstance->tags[osc4_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_morph_select = (int)JBox_GetNumber(osc4_morph_select);
                    //WriteDebug("OSC 4 Morph Selection: %s\n", osc4_morph_select_names[curData->osc4_morph_select]);
                    continue;
                }
                if (myInstance->tags[osc1_env_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_env_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_env_morph_select = (int)JBox_GetNumber(osc1_env_morph_select);
                    //WriteDebug("OSC 1 Envelope Morph Selection: %s\n", osc1_env_morph_select_names[curData->osc1_env_morph_select]);
                    curData->changes[osc1_env_morph_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_env_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_env_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_env_morph_select = (int)JBox_GetNumber(osc2_env_morph_select);
                    //WriteDebug("OSC 2 Envelope Morph Selection: %s\n", osc2_env_morph_select_names[curData->osc2_env_morph_select]);
                    curData->changes[osc2_env_morph_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_env_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_env_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_env_morph_select = (int)JBox_GetNumber(osc3_env_morph_select);
                    //WriteDebug("OSC 3 Envelope Morph Selection: %s\n", osc3_env_morph_select_names[curData->osc3_env_morph_select]);
                    curData->changes[osc3_env_morph_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_env_morph_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_env_morph_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_env_morph_select = (int)JBox_GetNumber(osc4_env_morph_select);
                    //WriteDebug("OSC 4 Envelope Morph Selection: %s\n", osc4_env_morph_select_names[curData->osc4_env_morph_select]);
                    curData->changes[osc4_env_morph_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_random_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_random = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_random = (TJBox_Float32)JBox_GetNumber(osc1_random);
                    //WriteDebug("OSC 1 Random Phase: %f\n", curData->osc1_random);
                    continue;
                }
                if (myInstance->tags[osc2_random_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_random = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_random = (TJBox_Float32)JBox_GetNumber(osc2_random);
                    //WriteDebug("OSC 2 Random Phase: %f\n", curData->osc2_random);
                    continue;
                }
                if (myInstance->tags[osc3_random_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_random = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_random = (TJBox_Float32)JBox_GetNumber(osc3_random);
                    //WriteDebug("OSC 3 Random Phase: %f\n", curData->osc3_random);
                    continue;
                }
                if (myInstance->tags[osc4_random_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_random = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_random = (TJBox_Float32)JBox_GetNumber(osc4_random);
                    //WriteDebug("OSC 4 Random Phase: %f\n", curData->osc4_random);
                    continue;
                }
                if (myInstance->tags[osc1_noise_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_noise = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_noise = (TJBox_Float32)JBox_GetNumber(osc1_noise);
                    //WriteDebug("OSC 1 Noise Amount: %f\n", curData->osc1_noise);
                    continue;
                }
                if (myInstance->tags[osc2_noise_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_noise = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_noise = (TJBox_Float32)JBox_GetNumber(osc2_noise);
                    //WriteDebug("OSC 2 Noise Amount: %f\n", curData->osc2_noise);
                    continue;
                }
                if (myInstance->tags[osc3_noise_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_noise = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_noise = (TJBox_Float32)JBox_GetNumber(osc3_noise);
                    //WriteDebug("OSC 3 Noise Amount: %f\n", curData->osc3_noise);
                    continue;
                }
                if (myInstance->tags[osc4_noise_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_noise = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_noise = (TJBox_Float32)JBox_GetNumber(osc4_noise);
                    //WriteDebug("OSC 4 Noise Amount: %f\n", curData->osc4_noise);
                    continue;
                }
                if (myInstance->tags[osc1_mod1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod1_select = (int)JBox_GetNumber(osc1_mod1_select);
                    //WriteDebug("OSC 1 Mod 1 Selection: %s\n", osc1_mod1_select_names[curData->osc1_mod1_select]);
                    curData->changes[osc1_mod1_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod1_select = (int)JBox_GetNumber(osc2_mod1_select);
                    //WriteDebug("OSC 2 Mod 1 Selection: %s\n", osc2_mod1_select_names[curData->osc2_mod1_select]);
                    curData->changes[osc2_mod1_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod1_select = (int)JBox_GetNumber(osc3_mod1_select);
                    //WriteDebug("OSC 3 Mod 1 Selection: %s\n", osc3_mod1_select_names[curData->osc3_mod1_select]);
                    curData->changes[osc3_mod1_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod1_select = (int)JBox_GetNumber(osc4_mod1_select);
                    //WriteDebug("OSC 4 Mod 1 Selection: %s\n", osc4_mod1_select_names[curData->osc4_mod1_select]);
                    curData->changes[osc4_mod1_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod2_select = (int)JBox_GetNumber(osc1_mod2_select);
                    //WriteDebug("OSC 1 Mod 2 Selection: %s\n", osc1_mod2_select_names[curData->osc1_mod2_select]);
                    curData->changes[osc1_mod2_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod2_select = (int)JBox_GetNumber(osc2_mod2_select);
                    //WriteDebug("OSC 2 Mod 2 Selection: %s\n", osc2_mod2_select_names[curData->osc2_mod2_select]);
                    curData->changes[osc2_mod2_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod2_select = (int)JBox_GetNumber(osc3_mod2_select);
                    //WriteDebug("OSC 3 Mod 2 Selection: %s\n", osc3_mod2_select_names[curData->osc3_mod2_select]);
                    curData->changes[osc3_mod2_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod2_select = (int)JBox_GetNumber(osc4_mod2_select);
                    //WriteDebug("OSC 4 Mod 2 Selection: %s\n", osc4_mod2_select_names[curData->osc4_mod2_select]);
                    curData->changes[osc4_mod2_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod3_select = (int)JBox_GetNumber(osc1_mod3_select);
                    //WriteDebug("OSC 1 Mod 3 Selection: %s\n", osc1_mod3_select_names[curData->osc1_mod3_select]);
                    curData->changes[osc1_mod3_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod3_select = (int)JBox_GetNumber(osc2_mod3_select);
                    //WriteDebug("OSC 2 Mod 3 Selection: %s\n", osc2_mod3_select_names[curData->osc2_mod3_select]);
                    curData->changes[osc2_mod3_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod3_select = (int)JBox_GetNumber(osc3_mod3_select);
                    //WriteDebug("OSC 3 Mod 3 Selection: %s\n", osc3_mod3_select_names[curData->osc3_mod3_select]);
                    curData->changes[osc3_mod3_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod3_select = (int)JBox_GetNumber(osc4_mod3_select);
                    //WriteDebug("OSC 4 Mod 3 Selection: %s\n", osc4_mod3_select_names[curData->osc4_mod3_select]);
                    curData->changes[osc4_mod3_select_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod1_amount = (TJBox_Float32)JBox_GetNumber(osc1_mod1_amount);
                    //WriteDebug("OSC 1 Mod 1 Amount: %f\n", curData->osc1_mod1_amount);
                    curData->changes[osc1_mod1_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod1_amount = (TJBox_Float32)JBox_GetNumber(osc2_mod1_amount);
                    //WriteDebug("OSC 2 Mod 1 Amount: %f\n", curData->osc2_mod1_amount);
                    curData->changes[osc2_mod1_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod1_amount = (TJBox_Float32)JBox_GetNumber(osc3_mod1_amount);
                    //WriteDebug("OSC 3 Mod 1 Amount: %f\n", curData->osc3_mod1_amount);
                    curData->changes[osc3_mod1_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod1_amount = (TJBox_Float32)JBox_GetNumber(osc4_mod1_amount);
                    //WriteDebug("OSC 4 Mod 1 Amount: %f\n", curData->osc4_mod1_amount);
                    curData->changes[osc4_mod1_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod2_amount = (TJBox_Float32)JBox_GetNumber(osc1_mod2_amount);
                    //WriteDebug("OSC 1 Mod 2 Amount: %f\n", curData->osc1_mod2_amount);
                    curData->changes[osc1_mod2_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod2_amount = (TJBox_Float32)JBox_GetNumber(osc2_mod2_amount);
                    //WriteDebug("OSC 2 Mod 2 Amount: %f\n", curData->osc2_mod2_amount);
                    curData->changes[osc2_mod2_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod2_amount = (TJBox_Float32)JBox_GetNumber(osc3_mod2_amount);
                    //WriteDebug("OSC 3 Mod 2 Amount: %f\n", curData->osc3_mod2_amount);
                    curData->changes[osc3_mod2_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod2_amount = (TJBox_Float32)JBox_GetNumber(osc4_mod2_amount);
                    //WriteDebug("OSC 4 Mod 2 Amount: %f\n", curData->osc4_mod2_amount);
                    curData->changes[osc4_mod2_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod3_amount = (TJBox_Float32)JBox_GetNumber(osc1_mod3_amount);
                    //WriteDebug("OSC 1 Mod 3 Amount: %f\n", curData->osc1_mod3_amount);
                    curData->changes[osc1_mod3_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod3_amount = (TJBox_Float32)JBox_GetNumber(osc2_mod3_amount);
                    //WriteDebug("OSC 2 Mod 3 Amount: %f\n", curData->osc2_mod3_amount);
                    curData->changes[osc2_mod3_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod3_amount = (TJBox_Float32)JBox_GetNumber(osc3_mod3_amount);
                    //WriteDebug("OSC 3 Mod 3 Amount: %f\n", curData->osc3_mod3_amount);
                    curData->changes[osc3_mod3_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod3_amount = (TJBox_Float32)JBox_GetNumber(osc4_mod3_amount);
                    //WriteDebug("OSC 4 Mod 3 Amount: %f\n", curData->osc4_mod3_amount);
                    curData->changes[osc4_mod3_amount_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod1_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod1_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod1_post = (int)JBox_GetNumber(osc1_mod1_post);
                    //WriteDebug("OSC 1 Mod 1 Routing: %s\n", osc1_mod1_post_names[curData->osc1_mod1_post]);
                    curData->changes[osc1_mod1_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod1_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod1_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod1_post = (int)JBox_GetNumber(osc2_mod1_post);
                    //WriteDebug("OSC 2 Mod 1 Routing: %s\n", osc2_mod1_post_names[curData->osc2_mod1_post]);
                    curData->changes[osc2_mod1_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod1_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod1_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod1_post = (int)JBox_GetNumber(osc3_mod1_post);
                    //WriteDebug("OSC 3 Mod 1 Routing: %s\n", osc3_mod1_post_names[curData->osc3_mod1_post]);
                    curData->changes[osc3_mod1_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod1_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod1_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod1_post = (int)JBox_GetNumber(osc4_mod1_post);
                    //WriteDebug("OSC 4 Mod 1 Routing: %s\n", osc4_mod1_post_names[curData->osc4_mod1_post]);
                    curData->changes[osc4_mod1_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod2_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod2_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod2_post = (int)JBox_GetNumber(osc1_mod2_post);
                    //WriteDebug("OSC 1 Mod 2 Routing: %s\n", osc1_mod2_post_names[curData->osc1_mod2_post]);
                    curData->changes[osc1_mod2_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod2_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod2_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod2_post = (int)JBox_GetNumber(osc2_mod2_post);
                    //WriteDebug("OSC 2 Mod 2 Routing: %s\n", osc2_mod2_post_names[curData->osc2_mod2_post]);
                    curData->changes[osc2_mod2_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod2_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod2_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod2_post = (int)JBox_GetNumber(osc3_mod2_post);
                    //WriteDebug("OSC 3 Mod 2 Routing: %s\n", osc3_mod2_post_names[curData->osc3_mod2_post]);
                    curData->changes[osc3_mod2_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod2_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod2_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod2_post = (int)JBox_GetNumber(osc4_mod2_post);
                    //WriteDebug("OSC 4 Mod 2 Routing: %s\n", osc4_mod2_post_names[curData->osc4_mod2_post]);
                    curData->changes[osc4_mod2_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_mod3_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mod3_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mod3_post = (int)JBox_GetNumber(osc1_mod3_post);
                    //WriteDebug("OSC 1 Mod 3 Routing: %s\n", osc1_mod3_post_names[curData->osc1_mod3_post]);
                    curData->changes[osc1_mod3_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_mod3_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mod3_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mod3_post = (int)JBox_GetNumber(osc2_mod3_post);
                    //WriteDebug("OSC 2 Mod 3 Routing: %s\n", osc2_mod3_post_names[curData->osc2_mod3_post]);
                    curData->changes[osc2_mod3_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_mod3_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mod3_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mod3_post = (int)JBox_GetNumber(osc3_mod3_post);
                    //WriteDebug("OSC 3 Mod 3 Routing: %s\n", osc3_mod3_post_names[curData->osc3_mod3_post]);
                    curData->changes[osc3_mod3_post_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_mod3_post_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mod3_post = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mod3_post = (int)JBox_GetNumber(osc4_mod3_post);
                    //WriteDebug("OSC 4 Mod 3 Routing: %s\n", osc4_mod3_post_names[curData->osc4_mod3_post]);
                    curData->changes[osc4_mod3_post_index] = true;
                    continue;
                }
                if (myInstance->tags[main_display_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value main_display_select = iPropertyDiffs[i].fCurrentValue;
                    curData->main_display_select = (int)JBox_GetNumber(main_display_select);
                    //WriteDebug("Main Display Page: %s\n", main_display_select_names[curData->main_display_select]);
                    continue;
                }
                if (myInstance->tags[osc_copy_buffer_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc_copy_buffer = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc_copy_buffer, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc_copy_buffer);
                    if (length > 0) {
                        JBox_GetSubstring(osc_copy_buffer, 0, length, curData->osc_copy_buffer);
                        //WriteDebug("Oscillator Copy Buffer: %d, %s\n", length, curData->osc_copy_buffer);
                    }
                    continue;
                }
                if (myInstance->tags[harmonics_copy_buffer_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value harmonics_copy_buffer = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->harmonics_copy_buffer, 0, 2048);
                    unsigned int length = JBox_GetStringLength(harmonics_copy_buffer);
                    if (length > 0) {
                        JBox_GetSubstring(harmonics_copy_buffer, 0, length, curData->harmonics_copy_buffer);
                        //WriteDebug("Oscillator Harmonics Copy Buffer: %d, %s\n", length, curData->harmonics_copy_buffer);
                    }
                    continue;
                }
                if (myInstance->tags[eq_copy_buffer_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value eq_copy_buffer = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->eq_copy_buffer, 0, 2048);
                    unsigned int length = JBox_GetStringLength(eq_copy_buffer);
                    if (length > 0) {
                        JBox_GetSubstring(eq_copy_buffer, 0, length, curData->eq_copy_buffer);
                        //WriteDebug("Oscillator EQ Copy Buffer: %d, %s\n", length, curData->eq_copy_buffer);
                    }
                    continue;
                }
                if (myInstance->tags[env_copy_buffer_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env_copy_buffer = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->env_copy_buffer, 0, 2048);
                    unsigned int length = JBox_GetStringLength(env_copy_buffer);
                    if (length > 0) {
                        JBox_GetSubstring(env_copy_buffer, 0, length, curData->env_copy_buffer);
                        //WriteDebug("Envelope Copy Buffer: %d, %s\n", length, curData->env_copy_buffer);
                    }
                    continue;
                }
                if (myInstance->tags[editor_copy_buffer_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value editor_copy_buffer = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->editor_copy_buffer, 0, 2048);
                    unsigned int length = JBox_GetStringLength(editor_copy_buffer);
                    if (length > 0) {
                        JBox_GetSubstring(editor_copy_buffer, 0, length, curData->editor_copy_buffer);
                        //WriteDebug("Editor Copy Buffer: %d, %s\n", length, curData->editor_copy_buffer);
                    }
                    continue;
                }
                if (myInstance->tags[osc1_magnitudes_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_magnitudes = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc1_magnitudes, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc1_magnitudes);
                    if (length > 0) {
                        JBox_GetSubstring(osc1_magnitudes, 0, length, curData->osc1_magnitudes);
                        //WriteDebug("OSC 1 Magnitudes: %d, %s\n", length, curData->osc1_magnitudes);
                    }
                    curData->changes[osc1_magnitudes_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_phases_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_phases = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc1_phases, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc1_phases);
                    if (length > 0) {
                        JBox_GetSubstring(osc1_phases, 0, length, curData->osc1_phases);
                        //WriteDebug("OSC 1 Phases: %d, %s\n", length, curData->osc1_phases);
                    }
                    curData->changes[osc1_phases_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_magnitudes_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_magnitudes = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc2_magnitudes, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc2_magnitudes);
                    if (length > 0) {
                        JBox_GetSubstring(osc2_magnitudes, 0, length, curData->osc2_magnitudes);
                        //WriteDebug("OSC 2 Magnitudes: %d, %s\n", length, curData->osc2_magnitudes);
                    }
                    curData->changes[osc2_magnitudes_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_phases_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_phases = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc2_phases, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc2_phases);
                    if (length > 0) {
                        JBox_GetSubstring(osc2_phases, 0, length, curData->osc2_phases);
                        //WriteDebug("OSC 2 Phases: %d, %s\n", length, curData->osc2_phases);
                    }
                    curData->changes[osc2_phases_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_magnitudes_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_magnitudes = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc3_magnitudes, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc3_magnitudes);
                    if (length > 0) {
                        JBox_GetSubstring(osc3_magnitudes, 0, length, curData->osc3_magnitudes);
                        //WriteDebug("OSC 3 Magnitudes: %d, %s\n", length, curData->osc3_magnitudes);
                    }
                    curData->changes[osc3_magnitudes_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_phases_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_phases = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc3_phases, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc3_phases);
                    if (length > 0) {
                        JBox_GetSubstring(osc3_phases, 0, length, curData->osc3_phases);
                        //WriteDebug("OSC 3 Phases: %d, %s\n", length, curData->osc3_phases);
                    }
                    curData->changes[osc3_phases_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_magnitudes_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_magnitudes = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc4_magnitudes, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc4_magnitudes);
                    if (length > 0) {
                        JBox_GetSubstring(osc4_magnitudes, 0, length, curData->osc4_magnitudes);
                        //WriteDebug("OSC 4 Magnitudes: %d, %s\n", length, curData->osc4_magnitudes);
                    }
                    curData->changes[osc4_magnitudes_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_phases_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_phases = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc4_phases, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc4_phases);
                    if (length > 0) {
                        JBox_GetSubstring(osc4_phases, 0, length, curData->osc4_phases);
                        //WriteDebug("OSC 4 Phases: %d, %s\n", length, curData->osc4_phases);
                    }
                    curData->changes[osc4_phases_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_kbd_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_kbd = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_kbd = (TJBox_Float32)JBox_GetNumber(osc1_kbd);
                    //WriteDebug("OSC 1 Keyboard Tracking: %f\n", curData->osc1_kbd);
                    continue;
                }
                if (myInstance->tags[osc2_kbd_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_kbd = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_kbd = (TJBox_Float32)JBox_GetNumber(osc2_kbd);
                    //WriteDebug("OSC 2 Keyboard Tracking: %f\n", curData->osc2_kbd);
                    continue;
                }
                if (myInstance->tags[osc3_kbd_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_kbd = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_kbd = (TJBox_Float32)JBox_GetNumber(osc3_kbd);
                    //WriteDebug("OSC 3 Keyboard Tracking: %f\n", curData->osc3_kbd);
                    continue;
                }
                if (myInstance->tags[osc4_kbd_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_kbd = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_kbd = (TJBox_Float32)JBox_GetNumber(osc4_kbd);
                    //WriteDebug("OSC 4 Keyboard Tracking: %f\n", curData->osc4_kbd);
                    continue;
                }
                if (myInstance->tags[osc1_drift_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_drift = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_drift = (TJBox_Float32)JBox_GetNumber(osc1_drift);
                    //WriteDebug("OSC 1 Drift: %f\n", curData->osc1_drift);
                    continue;
                }
                if (myInstance->tags[osc2_drift_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_drift = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_drift = (TJBox_Float32)JBox_GetNumber(osc2_drift);
                    //WriteDebug("OSC 2 Drift: %f\n", curData->osc2_drift);
                    continue;
                }
                if (myInstance->tags[osc3_drift_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_drift = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_drift = (TJBox_Float32)JBox_GetNumber(osc3_drift);
                    //WriteDebug("OSC 3 Drift: %f\n", curData->osc3_drift);
                    continue;
                }
                if (myInstance->tags[osc4_drift_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_drift = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_drift = (TJBox_Float32)JBox_GetNumber(osc4_drift);
                    //WriteDebug("OSC 4 Drift: %f\n", curData->osc4_drift);
                    continue;
                }
                if (myInstance->tags[harmonics_updating_string_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value harmonics_updating_string = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->harmonics_updating_string, 0, 2048);
                    unsigned int length = JBox_GetStringLength(harmonics_updating_string);
                    if (length > 0) {
                        JBox_GetSubstring(harmonics_updating_string, 0, length, curData->harmonics_updating_string);
                        //WriteDebug("Harmonics Updating String: %d, %s\n", length, curData->harmonics_updating_string);
                    }
                    continue;
                }
                if (myInstance->tags[osc1_octave_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_octave = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_octave = (int)JBox_GetNumber(osc1_octave);
                    //WriteDebug("OSC 1 Octave: %d\n", curData->osc1_octave);
                    continue;
                }
                if (myInstance->tags[osc2_octave_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_octave = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_octave = (int)JBox_GetNumber(osc2_octave);
                    //WriteDebug("OSC 2 Octave: %d\n", curData->osc2_octave);
                    continue;
                }
                if (myInstance->tags[osc3_octave_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_octave = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_octave = (int)JBox_GetNumber(osc3_octave);
                    //WriteDebug("OSC 3 Octave: %d\n", curData->osc3_octave);
                    continue;
                }
                if (myInstance->tags[osc4_octave_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_octave = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_octave = (int)JBox_GetNumber(osc4_octave);
                    //WriteDebug("OSC 4 Octave: %d\n", curData->osc4_octave);
                    continue;
                }
                if (myInstance->tags[osc1_semi_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_semi = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_semi = (int)JBox_GetNumber(osc1_semi);
                    //WriteDebug("OSC 1 Semitones: %d\n", curData->osc1_semi);
                    continue;
                }
                if (myInstance->tags[osc2_semi_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_semi = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_semi = (int)JBox_GetNumber(osc2_semi);
                    //WriteDebug("OSC 2 Semitones: %d\n", curData->osc2_semi);
                    continue;
                }
                if (myInstance->tags[osc3_semi_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_semi = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_semi = (int)JBox_GetNumber(osc3_semi);
                    //WriteDebug("OSC 3 Semitones: %d\n", curData->osc3_semi);
                    continue;
                }
                if (myInstance->tags[osc4_semi_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_semi = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_semi = (int)JBox_GetNumber(osc4_semi);
                    //WriteDebug("OSC 4 Semitones: %d\n", curData->osc4_semi);
                    continue;
                }
                if (myInstance->tags[osc1_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_fine = (TJBox_Float32)JBox_GetNumber(osc1_fine);
                    //WriteDebug("OSC 1 Fine Tune: %f\n", curData->osc1_fine);
                    continue;
                }
                if (myInstance->tags[osc2_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_fine = (TJBox_Float32)JBox_GetNumber(osc2_fine);
                    //WriteDebug("OSC 2 Fine Tune: %f\n", curData->osc2_fine);
                    continue;
                }
                if (myInstance->tags[osc3_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_fine = (TJBox_Float32)JBox_GetNumber(osc3_fine);
                    //WriteDebug("OSC 3 Fine Tune: %f\n", curData->osc3_fine);
                    continue;
                }
                if (myInstance->tags[osc4_fine_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_fine = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_fine = (TJBox_Float32)JBox_GetNumber(osc4_fine);
                    //WriteDebug("OSC 4 Fine Tune: %f\n", curData->osc4_fine);
                    continue;
                }
                if (myInstance->tags[osc1_unison_tuning_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_unison_tuning = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_unison_tuning = (int)JBox_GetNumber(osc1_unison_tuning);
                    //WriteDebug("OSC 1 Unison Tuning: %s\n", osc1_unison_tuning_names[curData->osc1_unison_tuning]);
                    continue;
                }
                if (myInstance->tags[osc2_unison_tuning_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_unison_tuning = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_unison_tuning = (int)JBox_GetNumber(osc2_unison_tuning);
                    //WriteDebug("OSC 2 Unison Tuning: %s\n", osc2_unison_tuning_names[curData->osc2_unison_tuning]);
                    continue;
                }
                if (myInstance->tags[osc3_unison_tuning_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_unison_tuning = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_unison_tuning = (int)JBox_GetNumber(osc3_unison_tuning);
                    //WriteDebug("OSC 3 Unison Tuning: %s\n", osc3_unison_tuning_names[curData->osc3_unison_tuning]);
                    continue;
                }
                if (myInstance->tags[osc4_unison_tuning_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_unison_tuning = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_unison_tuning = (int)JBox_GetNumber(osc4_unison_tuning);
                    //WriteDebug("OSC 4 Unison Tuning: %s\n", osc4_unison_tuning_names[curData->osc4_unison_tuning]);
                    continue;
                }
                if (myInstance->tags[osc1_unison_density_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_unison_density = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_unison_density = (int)JBox_GetNumber(osc1_unison_density);
                    //WriteDebug("OSC 1 Unison Density: %d\n", curData->osc1_unison_density);
                    continue;
                }
                if (myInstance->tags[osc2_unison_density_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_unison_density = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_unison_density = (int)JBox_GetNumber(osc2_unison_density);
                    //WriteDebug("OSC 2 Unison Density: %d\n", curData->osc2_unison_density);
                    continue;
                }
                if (myInstance->tags[osc3_unison_density_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_unison_density = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_unison_density = (int)JBox_GetNumber(osc3_unison_density);
                    //WriteDebug("OSC 3 Unison Density: %d\n", curData->osc3_unison_density);
                    continue;
                }
                if (myInstance->tags[osc4_unison_density_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_unison_density = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_unison_density = (int)JBox_GetNumber(osc4_unison_density);
                    //WriteDebug("OSC 4 Unison Density: %d\n", curData->osc4_unison_density);
                    continue;
                }
                if (myInstance->tags[osc1_unison_blend_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_unison_blend = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_unison_blend = (TJBox_Float32)JBox_GetNumber(osc1_unison_blend);
                    //WriteDebug("OSC 1 Unison Blend: %f\n", curData->osc1_unison_blend);
                    continue;
                }
                if (myInstance->tags[osc2_unison_blend_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_unison_blend = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_unison_blend = (TJBox_Float32)JBox_GetNumber(osc2_unison_blend);
                    //WriteDebug("OSC 2 Unison Blend: %f\n", curData->osc2_unison_blend);
                    continue;
                }
                if (myInstance->tags[osc3_unison_blend_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_unison_blend = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_unison_blend = (TJBox_Float32)JBox_GetNumber(osc3_unison_blend);
                    //WriteDebug("OSC 3 Unison Blend: %f\n", curData->osc3_unison_blend);
                    continue;
                }
                if (myInstance->tags[osc4_unison_blend_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_unison_blend = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_unison_blend = (TJBox_Float32)JBox_GetNumber(osc4_unison_blend);
                    //WriteDebug("OSC 4 Unison Blend: %f\n", curData->osc4_unison_blend);
                    continue;
                }
                if (myInstance->tags[osc1_unison_detune_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_unison_detune = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_unison_detune = (TJBox_Float32)JBox_GetNumber(osc1_unison_detune);
                    //WriteDebug("OSC 1 Unison Detune: %f\n", curData->osc1_unison_detune);
                    continue;
                }
                if (myInstance->tags[osc2_unison_detune_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_unison_detune = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_unison_detune = (TJBox_Float32)JBox_GetNumber(osc2_unison_detune);
                    //WriteDebug("OSC 2 Unison Detune: %f\n", curData->osc2_unison_detune);
                    continue;
                }
                if (myInstance->tags[osc3_unison_detune_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_unison_detune = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_unison_detune = (TJBox_Float32)JBox_GetNumber(osc3_unison_detune);
                    //WriteDebug("OSC 3 Unison Detune: %f\n", curData->osc3_unison_detune);
                    continue;
                }
                if (myInstance->tags[osc4_unison_detune_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_unison_detune = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_unison_detune = (TJBox_Float32)JBox_GetNumber(osc4_unison_detune);
                    //WriteDebug("OSC 4 Unison Detune: %f\n", curData->osc4_unison_detune);
                    continue;
                }
                if (myInstance->tags[osc1_unison_spread_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_unison_spread = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_unison_spread = (TJBox_Float32)JBox_GetNumber(osc1_unison_spread);
                    //WriteDebug("OSC 1 Unison Spread: %f\n", curData->osc1_unison_spread);
                    continue;
                }
                if (myInstance->tags[osc2_unison_spread_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_unison_spread = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_unison_spread = (TJBox_Float32)JBox_GetNumber(osc2_unison_spread);
                    //WriteDebug("OSC 2 Unison Spread: %f\n", curData->osc2_unison_spread);
                    continue;
                }
                if (myInstance->tags[osc3_unison_spread_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_unison_spread = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_unison_spread = (TJBox_Float32)JBox_GetNumber(osc3_unison_spread);
                    //WriteDebug("OSC 3 Unison Spread: %f\n", curData->osc3_unison_spread);
                    continue;
                }
                if (myInstance->tags[osc4_unison_spread_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_unison_spread = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_unison_spread = (TJBox_Float32)JBox_GetNumber(osc4_unison_spread);
                    //WriteDebug("OSC 4 Unison Spread: %f\n", curData->osc4_unison_spread);
                    continue;
                }
                if (myInstance->tags[osc1_pan_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_pan = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_pan = (TJBox_Float32)JBox_GetNumber(osc1_pan);
                    //WriteDebug("OSC 1 Pan: %f\n", curData->osc1_pan);
                    continue;
                }
                if (myInstance->tags[osc2_pan_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_pan = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_pan = (TJBox_Float32)JBox_GetNumber(osc2_pan);
                    //WriteDebug("OSC 2 Pan: %f\n", curData->osc2_pan);
                    continue;
                }
                if (myInstance->tags[osc3_pan_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_pan = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_pan = (TJBox_Float32)JBox_GetNumber(osc3_pan);
                    //WriteDebug("OSC 3 Pan: %f\n", curData->osc3_pan);
                    continue;
                }
                if (myInstance->tags[osc4_pan_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_pan = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_pan = (TJBox_Float32)JBox_GetNumber(osc4_pan);
                    //WriteDebug("OSC 4 Pan: %f\n", curData->osc4_pan);
                    continue;
                }
                if (myInstance->tags[osc1_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_mix = (TJBox_Float32)JBox_GetNumber(osc1_mix);
                    //WriteDebug("OSC 1 Level: %f\n", curData->osc1_mix);
                    continue;
                }
                if (myInstance->tags[osc2_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_mix = (TJBox_Float32)JBox_GetNumber(osc2_mix);
                    //WriteDebug("OSC 2 Level: %f\n", curData->osc2_mix);
                    continue;
                }
                if (myInstance->tags[osc3_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_mix = (TJBox_Float32)JBox_GetNumber(osc3_mix);
                    //WriteDebug("OSC 3 Level: %f\n", curData->osc3_mix);
                    continue;
                }
                if (myInstance->tags[osc4_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_mix = (TJBox_Float32)JBox_GetNumber(osc4_mix);
                    //WriteDebug("OSC 4 Level: %f\n", curData->osc4_mix);
                    continue;
                }
                if (myInstance->tags[osc1_filter12_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_filter12_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_filter12_mix = (TJBox_Float32)JBox_GetNumber(osc1_filter12_mix);
                    //WriteDebug("OSC 1 Filter 1-2 Mix: %f\n", curData->osc1_filter12_mix);
                    continue;
                }
                if (myInstance->tags[osc2_filter12_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_filter12_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_filter12_mix = (TJBox_Float32)JBox_GetNumber(osc2_filter12_mix);
                    //WriteDebug("OSC 2 Filter 1-2 Mix: %f\n", curData->osc2_filter12_mix);
                    continue;
                }
                if (myInstance->tags[osc3_filter12_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_filter12_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_filter12_mix = (TJBox_Float32)JBox_GetNumber(osc3_filter12_mix);
                    //WriteDebug("OSC 3 Filter 1-2 Mix: %f\n", curData->osc3_filter12_mix);
                    continue;
                }
                if (myInstance->tags[osc4_filter12_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_filter12_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_filter12_mix = (TJBox_Float32)JBox_GetNumber(osc4_filter12_mix);
                    //WriteDebug("OSC 4 Filter 1-2 Mix: %f\n", curData->osc4_filter12_mix);
                    continue;
                }
                if (myInstance->tags[osc1_solo_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_solo = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_solo = JBox_GetBoolean(osc1_solo) != 0;
                    //WriteDebug("OSC 1 Solo: %s\n", bool_names[curData->osc1_solo]);
                    continue;
                }
                if (myInstance->tags[osc2_solo_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_solo = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_solo = JBox_GetBoolean(osc2_solo) != 0;
                    //WriteDebug("OSC 2 Solo: %s\n", bool_names[curData->osc2_solo]);
                    continue;
                }
                if (myInstance->tags[osc3_solo_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_solo = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_solo = JBox_GetBoolean(osc3_solo) != 0;
                    //WriteDebug("OSC 3 Solo: %s\n", bool_names[curData->osc3_solo]);
                    continue;
                }
                if (myInstance->tags[osc4_solo_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_solo = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_solo = JBox_GetBoolean(osc4_solo) != 0;
                    //WriteDebug("OSC 4 Solo: %s\n", bool_names[curData->osc4_solo]);
                    continue;
                }
                if (myInstance->tags[osc1_eq_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_eq_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc1_eq_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc1_eq_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(osc1_eq_draw_points, 0, length, curData->osc1_eq_draw_points);
                        //WriteDebug("OSC 1 EQ Editor Points: %d, %s\n", length, curData->osc1_eq_draw_points);
                    }
                    curData->changes[osc1_eq_draw_points_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_eq_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_eq_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc2_eq_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc2_eq_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(osc2_eq_draw_points, 0, length, curData->osc2_eq_draw_points);
                        //WriteDebug("OSC 2 EQ Editor Points: %d, %s\n", length, curData->osc2_eq_draw_points);
                    }
                    curData->changes[osc2_eq_draw_points_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_eq_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_eq_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc3_eq_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc3_eq_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(osc3_eq_draw_points, 0, length, curData->osc3_eq_draw_points);
                        //WriteDebug("OSC 3 EQ Editor Points: %d, %s\n", length, curData->osc3_eq_draw_points);
                    }
                    curData->changes[osc3_eq_draw_points_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_eq_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_eq_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->osc4_eq_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(osc4_eq_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(osc4_eq_draw_points, 0, length, curData->osc4_eq_draw_points);
                        //WriteDebug("OSC 4 EQ Editor Points: %d, %s\n", length, curData->osc4_eq_draw_points);
                    }
                    curData->changes[osc4_eq_draw_points_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_eq_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_eq_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_eq_enable = (int)JBox_GetNumber(osc1_eq_enable);
                    //WriteDebug("OSC 1 EQ Enable: %s\n", osc1_eq_enable_names[curData->osc1_eq_enable]);
                    curData->changes[osc1_eq_enable_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_eq_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_eq_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_eq_enable = (int)JBox_GetNumber(osc2_eq_enable);
                    //WriteDebug("OSC 2 EQ Enable: %s\n", osc2_eq_enable_names[curData->osc2_eq_enable]);
                    curData->changes[osc2_eq_enable_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_eq_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_eq_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_eq_enable = (int)JBox_GetNumber(osc3_eq_enable);
                    //WriteDebug("OSC 3 EQ Enable: %s\n", osc3_eq_enable_names[curData->osc3_eq_enable]);
                    curData->changes[osc3_eq_enable_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_eq_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_eq_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_eq_enable = (int)JBox_GetNumber(osc4_eq_enable);
                    //WriteDebug("OSC 4 EQ Enable: %s\n", osc4_eq_enable_names[curData->osc4_eq_enable]);
                    curData->changes[osc4_eq_enable_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_eq_offset_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_eq_offset = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_eq_offset = (TJBox_Float32)JBox_GetNumber(osc1_eq_offset);
                    //WriteDebug("OSC 1 EQ Octave Offset: %f\n", curData->osc1_eq_offset);
                    curData->changes[osc1_eq_offset_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_eq_offset_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_eq_offset = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_eq_offset = (TJBox_Float32)JBox_GetNumber(osc2_eq_offset);
                    //WriteDebug("OSC 2 EQ Octave Offset: %f\n", curData->osc2_eq_offset);
                    curData->changes[osc2_eq_offset_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_eq_offset_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_eq_offset = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_eq_offset = (TJBox_Float32)JBox_GetNumber(osc3_eq_offset);
                    //WriteDebug("OSC 3 EQ Octave Offset: %f\n", curData->osc3_eq_offset);
                    curData->changes[osc3_eq_offset_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_eq_offset_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_eq_offset = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_eq_offset = (TJBox_Float32)JBox_GetNumber(osc4_eq_offset);
                    //WriteDebug("OSC 4 EQ Octave Offset: %f\n", curData->osc4_eq_offset);
                    curData->changes[osc4_eq_offset_index] = true;
                    continue;
                }
                if (myInstance->tags[osc1_eq_depth_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc1_eq_depth = iPropertyDiffs[i].fCurrentValue;
                    curData->osc1_eq_depth = (TJBox_Float32)JBox_GetNumber(osc1_eq_depth);
                    //WriteDebug("OSC 1 EQ Depth: %f\n", curData->osc1_eq_depth);
                    curData->changes[osc1_eq_depth_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_eq_depth_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc2_eq_depth = iPropertyDiffs[i].fCurrentValue;
                    curData->osc2_eq_depth = (TJBox_Float32)JBox_GetNumber(osc2_eq_depth);
                    //WriteDebug("OSC 2 EQ Depth: %f\n", curData->osc2_eq_depth);
                    curData->changes[osc2_eq_depth_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_eq_depth_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc3_eq_depth = iPropertyDiffs[i].fCurrentValue;
                    curData->osc3_eq_depth = (TJBox_Float32)JBox_GetNumber(osc3_eq_depth);
                    //WriteDebug("OSC 3 EQ Depth: %f\n", curData->osc3_eq_depth);
                    curData->changes[osc3_eq_depth_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_eq_depth_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value osc4_eq_depth = iPropertyDiffs[i].fCurrentValue;
                    curData->osc4_eq_depth = (TJBox_Float32)JBox_GetNumber(osc4_eq_depth);
                    //WriteDebug("OSC 4 EQ Depth: %f\n", curData->osc4_eq_depth);
                    curData->changes[osc4_eq_depth_index] = true;
                    continue;
                }
                if (myInstance->tags[filter1_type_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter1_type = iPropertyDiffs[i].fCurrentValue;
                    curData->filter1_type = (int)JBox_GetNumber(filter1_type);
                    //WriteDebug("Filter 1 Type: %s\n", filter1_type_names[curData->filter1_type]);
                    continue;
                }
                if (myInstance->tags[filter1_frequency_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter1_frequency = iPropertyDiffs[i].fCurrentValue;
                    curData->filter1_frequency = (TJBox_Float32)JBox_GetNumber(filter1_frequency);
                    //WriteDebug("Filter 1 Cutoff: %f\n", curData->filter1_frequency);
                    continue;
                }
                if (myInstance->tags[filter1_resonance_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter1_resonance = iPropertyDiffs[i].fCurrentValue;
                    curData->filter1_resonance = (TJBox_Float32)JBox_GetNumber(filter1_resonance);
                    //WriteDebug("Filter 1 Resonance: %f\n", curData->filter1_resonance);
                    continue;
                }
                if (myInstance->tags[filter1_kbd_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter1_kbd_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->filter1_kbd_amount = (TJBox_Float32)JBox_GetNumber(filter1_kbd_amount);
                    //WriteDebug("Filter 1 Keyboard Tracking: %f\n", curData->filter1_kbd_amount);
                    continue;
                }
                if (myInstance->tags[filter1_env_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter1_env_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->filter1_env_amount = (TJBox_Float32)JBox_GetNumber(filter1_env_amount);
                    //WriteDebug("Filter 1 Envelope Amount: %f\n", curData->filter1_env_amount);
                    continue;
                }
                if (myInstance->tags[filter1_env_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter1_env_select = iPropertyDiffs[i].fCurrentValue;
                    curData->filter1_env_select = (int)JBox_GetNumber(filter1_env_select);
                    //WriteDebug("Filter 1 Envelope Selection: %s\n", filter1_env_select_names[curData->filter1_env_select]);
                    continue;
                }
                if (myInstance->tags[filter_1_to_2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter_1_to_2 = iPropertyDiffs[i].fCurrentValue;
                    curData->filter_1_to_2 = JBox_GetBoolean(filter_1_to_2) != 0;
                    //WriteDebug("Filter 1 to Filter 2: %s\n", bool_names[curData->filter_1_to_2]);
                    continue;
                }
                if (myInstance->tags[filter2_type_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter2_type = iPropertyDiffs[i].fCurrentValue;
                    curData->filter2_type = (int)JBox_GetNumber(filter2_type);
                    //WriteDebug("Filter 2 Type: %s\n", filter2_type_names[curData->filter2_type]);
                    continue;
                }
                if (myInstance->tags[filter2_frequency_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter2_frequency = iPropertyDiffs[i].fCurrentValue;
                    curData->filter2_frequency = (TJBox_Float32)JBox_GetNumber(filter2_frequency);
                    //WriteDebug("Filter 2 Cutoff: %f\n", curData->filter2_frequency);
                    continue;
                }
                if (myInstance->tags[filter2_resonance_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter2_resonance = iPropertyDiffs[i].fCurrentValue;
                    curData->filter2_resonance = (TJBox_Float32)JBox_GetNumber(filter2_resonance);
                    //WriteDebug("Filter 2 Resonance: %f\n", curData->filter2_resonance);
                    continue;
                }
                if (myInstance->tags[filter2_kbd_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter2_kbd_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->filter2_kbd_amount = (TJBox_Float32)JBox_GetNumber(filter2_kbd_amount);
                    //WriteDebug("Filter 2 Keyboard Tracking: %f\n", curData->filter2_kbd_amount);
                    continue;
                }
                if (myInstance->tags[filter2_env_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter2_env_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->filter2_env_amount = (TJBox_Float32)JBox_GetNumber(filter2_env_amount);
                    //WriteDebug("Filter 2 Envelope Amount: %f\n", curData->filter2_env_amount);
                    continue;
                }
                if (myInstance->tags[filter2_env_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter2_env_select = iPropertyDiffs[i].fCurrentValue;
                    curData->filter2_env_select = (int)JBox_GetNumber(filter2_env_select);
                    //WriteDebug("Filter 2 Envelope Selection: %s\n", filter2_env_select_names[curData->filter2_env_select]);
                    continue;
                }
                if (myInstance->tags[lfo_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo_select = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo_select = (int)JBox_GetNumber(lfo_select);
                    //WriteDebug("LFO Selection: %d\n", curData->lfo_select);
                    curData->changes[lfo_select_index] = true;
                    continue;
                }
                if (myInstance->tags[lfo1_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_rate = (TJBox_Float32)JBox_GetNumber(lfo1_rate);
                    //WriteDebug("LFO 1 Rate: %f\n", curData->lfo1_rate);
                    continue;
                }
                if (myInstance->tags[lfo2_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_rate = (TJBox_Float32)JBox_GetNumber(lfo2_rate);
                    //WriteDebug("LFO 2 Rate: %f\n", curData->lfo2_rate);
                    continue;
                }
                if (myInstance->tags[lfo3_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_rate = (TJBox_Float32)JBox_GetNumber(lfo3_rate);
                    //WriteDebug("LFO 3 Rate: %f\n", curData->lfo3_rate);
                    continue;
                }
                if (myInstance->tags[lfo1_fade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_fade = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_fade = (TJBox_Float32)JBox_GetNumber(lfo1_fade);
                    //WriteDebug("LFO 1 Fade: %f\n", curData->lfo1_fade);
                    continue;
                }
                if (myInstance->tags[lfo2_fade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_fade = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_fade = (TJBox_Float32)JBox_GetNumber(lfo2_fade);
                    //WriteDebug("LFO 2 Fade: %f\n", curData->lfo2_fade);
                    continue;
                }
                if (myInstance->tags[lfo3_fade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_fade = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_fade = (TJBox_Float32)JBox_GetNumber(lfo3_fade);
                    //WriteDebug("LFO 3 Fade: %f\n", curData->lfo3_fade);
                    continue;
                }
                if (myInstance->tags[lfo1_lag_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_lag = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_lag = (TJBox_Float32)JBox_GetNumber(lfo1_lag);
                    //WriteDebug("LFO 1 Lag: %f\n", curData->lfo1_lag);
                    continue;
                }
                if (myInstance->tags[lfo2_lag_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_lag = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_lag = (TJBox_Float32)JBox_GetNumber(lfo2_lag);
                    //WriteDebug("LFO 2 Lag: %f\n", curData->lfo2_lag);
                    continue;
                }
                if (myInstance->tags[lfo3_lag_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_lag = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_lag = (TJBox_Float32)JBox_GetNumber(lfo3_lag);
                    //WriteDebug("LFO 3 Lag: %f\n", curData->lfo3_lag);
                    continue;
                }
                if (myInstance->tags[lfo1_sync_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_sync = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_sync = (int)JBox_GetNumber(lfo1_sync);
                    //WriteDebug("LFO 1 Sync: %s\n", lfo1_sync_names[curData->lfo1_sync]);
                    continue;
                }
                if (myInstance->tags[lfo2_sync_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_sync = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_sync = (int)JBox_GetNumber(lfo2_sync);
                    //WriteDebug("LFO 2 Sync: %s\n", lfo2_sync_names[curData->lfo2_sync]);
                    continue;
                }
                if (myInstance->tags[lfo3_sync_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_sync = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_sync = (int)JBox_GetNumber(lfo3_sync);
                    //WriteDebug("LFO 3 Sync: %s\n", lfo3_sync_names[curData->lfo3_sync]);
                    continue;
                }
                if (myInstance->tags[lfo1_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_scale = (int)JBox_GetNumber(lfo1_scale);
                    //WriteDebug("LFO 1 Scale Source: %s\n", lfo1_scale_names[curData->lfo1_scale]);
                    continue;
                }
                if (myInstance->tags[lfo2_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_scale = (int)JBox_GetNumber(lfo2_scale);
                    //WriteDebug("LFO 2 Scale Source: %s\n", lfo2_scale_names[curData->lfo2_scale]);
                    continue;
                }
                if (myInstance->tags[lfo3_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_scale = (int)JBox_GetNumber(lfo3_scale);
                    //WriteDebug("LFO 3 Scale Source: %s\n", lfo3_scale_names[curData->lfo3_scale]);
                    continue;
                }
                if (myInstance->tags[lfo1_scale_amt_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_scale_amt = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_scale_amt = (TJBox_Float32)JBox_GetNumber(lfo1_scale_amt);
                    //WriteDebug("LFO 1 Scale Amount: %f\n", curData->lfo1_scale_amt);
                    continue;
                }
                if (myInstance->tags[lfo2_scale_amt_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_scale_amt = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_scale_amt = (TJBox_Float32)JBox_GetNumber(lfo2_scale_amt);
                    //WriteDebug("LFO 2 Scale Amount: %f\n", curData->lfo2_scale_amt);
                    continue;
                }
                if (myInstance->tags[lfo3_scale_amt_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_scale_amt = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_scale_amt = (TJBox_Float32)JBox_GetNumber(lfo3_scale_amt);
                    //WriteDebug("LFO 3 Scale Amount: %f\n", curData->lfo3_scale_amt);
                    continue;
                }
                if (myInstance->tags[lfo1_target_1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_target_1 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_target_1 = (TJBox_Float32)JBox_GetNumber(lfo1_target_1);
                    //WriteDebug("LFO 1 Target 1 Amount: %f\n", curData->lfo1_target_1);
                    continue;
                }
                if (myInstance->tags[lfo2_target_1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_target_1 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_target_1 = (TJBox_Float32)JBox_GetNumber(lfo2_target_1);
                    //WriteDebug("LFO 2 Target 1 Amount: %f\n", curData->lfo2_target_1);
                    continue;
                }
                if (myInstance->tags[lfo3_target_1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_target_1 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_target_1 = (TJBox_Float32)JBox_GetNumber(lfo3_target_1);
                    //WriteDebug("LFO 3 Target 1 Amount: %f\n", curData->lfo3_target_1);
                    continue;
                }
                if (myInstance->tags[lfo1_target_2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_target_2 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_target_2 = (TJBox_Float32)JBox_GetNumber(lfo1_target_2);
                    //WriteDebug("LFO 1 Target 2 Amount: %f\n", curData->lfo1_target_2);
                    continue;
                }
                if (myInstance->tags[lfo2_target_2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_target_2 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_target_2 = (TJBox_Float32)JBox_GetNumber(lfo2_target_2);
                    //WriteDebug("LFO 2 Target 2 Amount: %f\n", curData->lfo2_target_2);
                    continue;
                }
                if (myInstance->tags[lfo3_target_2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_target_2 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_target_2 = (TJBox_Float32)JBox_GetNumber(lfo3_target_2);
                    //WriteDebug("LFO 3 Target 2 Amount: %f\n", curData->lfo3_target_2);
                    continue;
                }
                if (myInstance->tags[lfo1_target_3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_target_3 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_target_3 = (TJBox_Float32)JBox_GetNumber(lfo1_target_3);
                    //WriteDebug("LFO 1 Target 3 Amount: %f\n", curData->lfo1_target_3);
                    continue;
                }
                if (myInstance->tags[lfo2_target_3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_target_3 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_target_3 = (TJBox_Float32)JBox_GetNumber(lfo2_target_3);
                    //WriteDebug("LFO 2 Target 3 Amount: %f\n", curData->lfo2_target_3);
                    continue;
                }
                if (myInstance->tags[lfo3_target_3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_target_3 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_target_3 = (TJBox_Float32)JBox_GetNumber(lfo3_target_3);
                    //WriteDebug("LFO 3 Target 3 Amount: %f\n", curData->lfo3_target_3);
                    continue;
                }
                if (myInstance->tags[lfo1_target_4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_target_4 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_target_4 = (TJBox_Float32)JBox_GetNumber(lfo1_target_4);
                    //WriteDebug("LFO 1 Target 4 Amount: %f\n", curData->lfo1_target_4);
                    continue;
                }
                if (myInstance->tags[lfo2_target_4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_target_4 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_target_4 = (TJBox_Float32)JBox_GetNumber(lfo2_target_4);
                    //WriteDebug("LFO 2 Target 4 Amount: %f\n", curData->lfo2_target_4);
                    continue;
                }
                if (myInstance->tags[lfo3_target_4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_target_4 = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_target_4 = (TJBox_Float32)JBox_GetNumber(lfo3_target_4);
                    //WriteDebug("LFO 3 Target 4 Amount: %f\n", curData->lfo3_target_4);
                    continue;
                }
                if (myInstance->tags[lfo1_waveform_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo1_waveform = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo1_waveform = (int)JBox_GetNumber(lfo1_waveform);
                    //WriteDebug("LFO 1 Waveform: %d\n", curData->lfo1_waveform);
                    curData->changes[lfo1_waveform_index] = true;
                    continue;
                }
                if (myInstance->tags[lfo2_waveform_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo2_waveform = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo2_waveform = (int)JBox_GetNumber(lfo2_waveform);
                    //WriteDebug("LFO 2 Waveform: %d\n", curData->lfo2_waveform);
                    curData->changes[lfo2_waveform_index] = true;
                    continue;
                }
                if (myInstance->tags[lfo3_waveform_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value lfo3_waveform = iPropertyDiffs[i].fCurrentValue;
                    curData->lfo3_waveform = (int)JBox_GetNumber(lfo3_waveform);
                    //WriteDebug("LFO 3 Waveform: %d\n", curData->lfo3_waveform);
                    curData->changes[lfo3_waveform_index] = true;
                    continue;
                }
                if (myInstance->tags[lfo_waveform_1_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_2_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_3_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_4_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_5_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_6_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_7_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_8_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_9_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_10_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_11_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_12_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_13_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_14_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_15_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_16_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_17_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_18_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_19_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_20_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_21_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_22_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_23_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_24_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_25_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_26_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_27_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_28_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_29_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_30_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_31_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_32_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_33_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_34_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_35_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_36_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_37_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_38_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_39_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_40_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_41_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_42_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_43_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_44_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_45_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_46_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_47_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_48_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_49_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_50_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_51_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_52_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_53_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_54_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_55_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[lfo_waveform_56_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[mod_env_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env_select = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env_select = (int)JBox_GetNumber(mod_env_select);
                    //WriteDebug("Mod Envelope Selection: %d\n", curData->mod_env_select);
                    continue;
                }
                if (myInstance->tags[env_updating_string_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value env_updating_string = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->env_updating_string, 0, 2048);
                    unsigned int length = JBox_GetStringLength(env_updating_string);
                    if (length > 0) {
                        JBox_GetSubstring(env_updating_string, 0, length, curData->env_updating_string);
                        //WriteDebug("Envelope Updating String: %d, %s\n", length, curData->env_updating_string);
                    }
                    continue;
                }
                if (myInstance->tags[mod_env1_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_mode = (int)JBox_GetNumber(mod_env1_mode);
                    //WriteDebug("Mod Envelope 1 Mode: %s\n", mod_env1_mode_names[curData->mod_env1_mode]);
                    continue;
                }
                if (myInstance->tags[mod_env2_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_mode = (int)JBox_GetNumber(mod_env2_mode);
                    //WriteDebug("Mod Envelope 2 Mode: %s\n", mod_env2_mode_names[curData->mod_env2_mode]);
                    continue;
                }
                if (myInstance->tags[mod_env3_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_mode = (int)JBox_GetNumber(mod_env3_mode);
                    //WriteDebug("Mod Envelope 3 Mode: %s\n", mod_env3_mode_names[curData->mod_env3_mode]);
                    continue;
                }
                if (myInstance->tags[mod_env1_units_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_units = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_units = (int)JBox_GetNumber(mod_env1_units);
                    //WriteDebug("Mod Envelope 1 Units: %s\n", mod_env1_units_names[curData->mod_env1_units]);
                    continue;
                }
                if (myInstance->tags[mod_env2_units_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_units = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_units = (int)JBox_GetNumber(mod_env2_units);
                    //WriteDebug("Mod Envelope 2 Units: %s\n", mod_env2_units_names[curData->mod_env2_units]);
                    continue;
                }
                if (myInstance->tags[mod_env3_units_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_units = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_units = (int)JBox_GetNumber(mod_env3_units);
                    //WriteDebug("Mod Envelope 3 Units: %s\n", mod_env3_units_names[curData->mod_env3_units]);
                    continue;
                }
                if (myInstance->tags[mod_env1_loop_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_loop = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_loop = (int)JBox_GetNumber(mod_env1_loop);
                    //WriteDebug("Mod Envelope 1 Loop: %s\n", mod_env1_loop_names[curData->mod_env1_loop]);
                    continue;
                }
                if (myInstance->tags[mod_env2_loop_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_loop = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_loop = (int)JBox_GetNumber(mod_env2_loop);
                    //WriteDebug("Mod Envelope 2 Loop: %s\n", mod_env2_loop_names[curData->mod_env2_loop]);
                    continue;
                }
                if (myInstance->tags[mod_env3_loop_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_loop = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_loop = (int)JBox_GetNumber(mod_env3_loop);
                    //WriteDebug("Mod Envelope 3 Loop: %s\n", mod_env3_loop_names[curData->mod_env3_loop]);
                    continue;
                }
                if (myInstance->tags[mod_env1_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_scale = (int)JBox_GetNumber(mod_env1_scale);
                    //WriteDebug("Mod Envelope 1 Scale: %s\n", mod_env1_scale_names[curData->mod_env1_scale]);
                    continue;
                }
                if (myInstance->tags[mod_env2_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_scale = (int)JBox_GetNumber(mod_env2_scale);
                    //WriteDebug("Mod Envelope 2 Scale: %s\n", mod_env2_scale_names[curData->mod_env2_scale]);
                    continue;
                }
                if (myInstance->tags[mod_env3_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_scale = (int)JBox_GetNumber(mod_env3_scale);
                    //WriteDebug("Mod Envelope 3 Scale: %s\n", mod_env3_scale_names[curData->mod_env3_scale]);
                    continue;
                }
                if (myInstance->tags[mod_env1_scale_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_scale_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_scale_amount = (TJBox_Float32)JBox_GetNumber(mod_env1_scale_amount);
                    //WriteDebug("Mod Envelope 1 Scale Amount: %f\n", curData->mod_env1_scale_amount);
                    continue;
                }
                if (myInstance->tags[mod_env2_scale_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_scale_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_scale_amount = (TJBox_Float32)JBox_GetNumber(mod_env2_scale_amount);
                    //WriteDebug("Mod Envelope 2 Scale Amount: %f\n", curData->mod_env2_scale_amount);
                    continue;
                }
                if (myInstance->tags[mod_env3_scale_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_scale_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_scale_amount = (TJBox_Float32)JBox_GetNumber(mod_env3_scale_amount);
                    //WriteDebug("Mod Envelope 3 Scale Amount: %f\n", curData->mod_env3_scale_amount);
                    continue;
                }
                if (myInstance->tags[mod_env1_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_loop_start = (int)JBox_GetNumber(mod_env1_loop_start);
                    //WriteDebug("Mod Envelope 1 Loop Start: %d\n", curData->mod_env1_loop_start);
                    continue;
                }
                if (myInstance->tags[mod_env1_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_loop_end = (int)JBox_GetNumber(mod_env1_loop_end);
                    //WriteDebug("Mod Envelope 1 Loop End: %d\n", curData->mod_env1_loop_end);
                    continue;
                }
                if (myInstance->tags[mod_env2_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_loop_start = (int)JBox_GetNumber(mod_env2_loop_start);
                    //WriteDebug("Mod Envelope 2 Loop Start: %d\n", curData->mod_env2_loop_start);
                    continue;
                }
                if (myInstance->tags[mod_env2_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_loop_end = (int)JBox_GetNumber(mod_env2_loop_end);
                    //WriteDebug("Mod Envelope 2 Loop End: %d\n", curData->mod_env2_loop_end);
                    continue;
                }
                if (myInstance->tags[mod_env3_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_loop_start = (int)JBox_GetNumber(mod_env3_loop_start);
                    //WriteDebug("Mod Envelope 3 Loop Start: %d\n", curData->mod_env3_loop_start);
                    continue;
                }
                if (myInstance->tags[mod_env3_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_loop_end = (int)JBox_GetNumber(mod_env3_loop_end);
                    //WriteDebug("Mod Envelope 3 Loop End: %d\n", curData->mod_env3_loop_end);
                    continue;
                }
                if (myInstance->tags[mod_env1_draw_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_draw_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_draw_loop_start = (int)JBox_GetNumber(mod_env1_draw_loop_start);
                    //WriteDebug("Mod Envelope 1 Editor Loop Start: %d\n", curData->mod_env1_draw_loop_start);
                    continue;
                }
                if (myInstance->tags[mod_env1_draw_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_draw_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_draw_loop_end = (int)JBox_GetNumber(mod_env1_draw_loop_end);
                    //WriteDebug("Mod Envelope 1 Editor Loop End: %d\n", curData->mod_env1_draw_loop_end);
                    continue;
                }
                if (myInstance->tags[mod_env1_draw_sustain_stage_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_draw_sustain_stage = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_draw_sustain_stage = (int)JBox_GetNumber(mod_env1_draw_sustain_stage);
                    //WriteDebug("Mod Envelope 1 Editor Sustain Stage: %d\n", curData->mod_env1_draw_sustain_stage);
                    continue;
                }
                if (myInstance->tags[mod_env2_draw_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_draw_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_draw_loop_start = (int)JBox_GetNumber(mod_env2_draw_loop_start);
                    //WriteDebug("Mod Envelope 2 Editor Loop Start: %d\n", curData->mod_env2_draw_loop_start);
                    continue;
                }
                if (myInstance->tags[mod_env2_draw_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_draw_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_draw_loop_end = (int)JBox_GetNumber(mod_env2_draw_loop_end);
                    //WriteDebug("Mod Envelope 2 Editor Loop End: %d\n", curData->mod_env2_draw_loop_end);
                    continue;
                }
                if (myInstance->tags[mod_env2_draw_sustain_stage_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_draw_sustain_stage = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_draw_sustain_stage = (int)JBox_GetNumber(mod_env2_draw_sustain_stage);
                    //WriteDebug("Mod Envelope 2 Editor Sustain Stage: %d\n", curData->mod_env2_draw_sustain_stage);
                    continue;
                }
                if (myInstance->tags[mod_env3_draw_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_draw_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_draw_loop_start = (int)JBox_GetNumber(mod_env3_draw_loop_start);
                    //WriteDebug("Mod Envelope 3 Editor Loop Start: %d\n", curData->mod_env3_draw_loop_start);
                    continue;
                }
                if (myInstance->tags[mod_env3_draw_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_draw_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_draw_loop_end = (int)JBox_GetNumber(mod_env3_draw_loop_end);
                    //WriteDebug("Mod Envelope 3 Editor Loop End: %d\n", curData->mod_env3_draw_loop_end);
                    continue;
                }
                if (myInstance->tags[mod_env3_draw_sustain_stage_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_draw_sustain_stage = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_draw_sustain_stage = (int)JBox_GetNumber(mod_env3_draw_sustain_stage);
                    //WriteDebug("Mod Envelope 3 Editor Sustain Stage: %d\n", curData->mod_env3_draw_sustain_stage);
                    continue;
                }
                if (myInstance->tags[mod_env1_level0_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_level0 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_level0 = (TJBox_Float32)JBox_GetNumber(mod_env1_level0);
                    //WriteDebug("Mod Envelope 1 Level 0: %f\n", curData->mod_env1_level0);
                    continue;
                }
                if (myInstance->tags[mod_env1_time1_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time1_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time1_sec = (TJBox_Float32)JBox_GetNumber(mod_env1_time1_sec);
                    //WriteDebug("Mod Envelope 1 Time 1 Sec: %f\n", curData->mod_env1_time1_sec);
                    continue;
                }
                if (myInstance->tags[mod_env1_time1_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time1_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time1_div = (int)JBox_GetNumber(mod_env1_time1_div);
                    //WriteDebug("Mod Envelope 1 Time 1 Div: %s\n", mod_env1_time1_div_names[curData->mod_env1_time1_div]);
                    continue;
                }
                if (myInstance->tags[mod_env1_curve1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_curve1 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_curve1 = (TJBox_Float32)JBox_GetNumber(mod_env1_curve1);
                    //WriteDebug("Mod Envelope 1 Curve 1: %f\n", curData->mod_env1_curve1);
                    continue;
                }
                if (myInstance->tags[mod_env1_level1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_level1 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_level1 = (TJBox_Float32)JBox_GetNumber(mod_env1_level1);
                    //WriteDebug("Mod Envelope 1 Level 1: %f\n", curData->mod_env1_level1);
                    continue;
                }
                if (myInstance->tags[mod_env1_time2_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time2_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time2_sec = (TJBox_Float32)JBox_GetNumber(mod_env1_time2_sec);
                    //WriteDebug("Mod Envelope 1 Time 2 Sec: %f\n", curData->mod_env1_time2_sec);
                    continue;
                }
                if (myInstance->tags[mod_env1_time2_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time2_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time2_div = (int)JBox_GetNumber(mod_env1_time2_div);
                    //WriteDebug("Mod Envelope 1 Time 2 Div: %s\n", mod_env1_time2_div_names[curData->mod_env1_time2_div]);
                    continue;
                }
                if (myInstance->tags[mod_env1_curve2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_curve2 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_curve2 = (TJBox_Float32)JBox_GetNumber(mod_env1_curve2);
                    //WriteDebug("Mod Envelope 1 Curve 2: %f\n", curData->mod_env1_curve2);
                    continue;
                }
                if (myInstance->tags[mod_env1_level2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_level2 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_level2 = (TJBox_Float32)JBox_GetNumber(mod_env1_level2);
                    //WriteDebug("Mod Envelope 1 Level 2: %f\n", curData->mod_env1_level2);
                    continue;
                }
                if (myInstance->tags[mod_env1_time3_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time3_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time3_sec = (TJBox_Float32)JBox_GetNumber(mod_env1_time3_sec);
                    //WriteDebug("Mod Envelope 1 Time 3 Sec: %f\n", curData->mod_env1_time3_sec);
                    continue;
                }
                if (myInstance->tags[mod_env1_time3_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time3_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time3_div = (int)JBox_GetNumber(mod_env1_time3_div);
                    //WriteDebug("Mod Envelope 1 Time 3 Div: %s\n", mod_env1_time3_div_names[curData->mod_env1_time3_div]);
                    continue;
                }
                if (myInstance->tags[mod_env1_curve3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_curve3 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_curve3 = (TJBox_Float32)JBox_GetNumber(mod_env1_curve3);
                    //WriteDebug("Mod Envelope 1 Curve 3: %f\n", curData->mod_env1_curve3);
                    continue;
                }
                if (myInstance->tags[mod_env1_level3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_level3 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_level3 = (TJBox_Float32)JBox_GetNumber(mod_env1_level3);
                    //WriteDebug("Mod Envelope 1 Level 3: %f\n", curData->mod_env1_level3);
                    continue;
                }
                if (myInstance->tags[mod_env1_time4_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time4_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time4_sec = (TJBox_Float32)JBox_GetNumber(mod_env1_time4_sec);
                    //WriteDebug("Mod Envelope 1 Time 4 Sec: %f\n", curData->mod_env1_time4_sec);
                    continue;
                }
                if (myInstance->tags[mod_env1_curve4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_curve4 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_curve4 = (TJBox_Float32)JBox_GetNumber(mod_env1_curve4);
                    //WriteDebug("Mod Envelope 1 Curve 4: %f\n", curData->mod_env1_curve4);
                    continue;
                }
                if (myInstance->tags[mod_env1_time4_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_time4_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_time4_div = (int)JBox_GetNumber(mod_env1_time4_div);
                    //WriteDebug("Mod Envelope 1 Time 4 Div: %s\n", mod_env1_time4_div_names[curData->mod_env1_time4_div]);
                    continue;
                }
                if (myInstance->tags[mod_env1_level4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_level4 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_level4 = (TJBox_Float32)JBox_GetNumber(mod_env1_level4);
                    //WriteDebug("Mod Envelope 1 Level 4: %f\n", curData->mod_env1_level4);
                    continue;
                }
                if (myInstance->tags[mod_env1_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->mod_env1_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(mod_env1_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(mod_env1_draw_points, 0, length, curData->mod_env1_draw_points);
                        //WriteDebug("Mod Envelope 1 Editor Points: %d, %s\n", length, curData->mod_env1_draw_points);
                    }
                    continue;
                }
                if (myInstance->tags[mod_env1_draw_time_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_draw_time_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_draw_time_sec = (TJBox_Float32)JBox_GetNumber(mod_env1_draw_time_sec);
                    //WriteDebug("Mod Envelope 1 Editor Time Sec: %f\n", curData->mod_env1_draw_time_sec);
                    continue;
                }
                if (myInstance->tags[mod_env1_draw_time_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env1_draw_time_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env1_draw_time_div = (int)JBox_GetNumber(mod_env1_draw_time_div);
                    //WriteDebug("Mod Envelope 1 Editor Time Div: %s\n", mod_env1_draw_time_div_names[curData->mod_env1_draw_time_div]);
                    continue;
                }
                if (myInstance->tags[mod_env2_level0_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_level0 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_level0 = (TJBox_Float32)JBox_GetNumber(mod_env2_level0);
                    //WriteDebug("Mod Envelope 2 Level 0: %f\n", curData->mod_env2_level0);
                    continue;
                }
                if (myInstance->tags[mod_env2_time1_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time1_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time1_sec = (TJBox_Float32)JBox_GetNumber(mod_env2_time1_sec);
                    //WriteDebug("Mod Envelope 2 Time 1 Sec: %f\n", curData->mod_env2_time1_sec);
                    continue;
                }
                if (myInstance->tags[mod_env2_time1_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time1_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time1_div = (int)JBox_GetNumber(mod_env2_time1_div);
                    //WriteDebug("Mod Envelope 2 Time 1 Div: %s\n", mod_env2_time1_div_names[curData->mod_env2_time1_div]);
                    continue;
                }
                if (myInstance->tags[mod_env2_curve1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_curve1 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_curve1 = (TJBox_Float32)JBox_GetNumber(mod_env2_curve1);
                    //WriteDebug("Mod Envelope 2 Curve 1: %f\n", curData->mod_env2_curve1);
                    continue;
                }
                if (myInstance->tags[mod_env2_level1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_level1 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_level1 = (TJBox_Float32)JBox_GetNumber(mod_env2_level1);
                    //WriteDebug("Mod Envelope 2 Level 1: %f\n", curData->mod_env2_level1);
                    continue;
                }
                if (myInstance->tags[mod_env2_time2_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time2_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time2_sec = (TJBox_Float32)JBox_GetNumber(mod_env2_time2_sec);
                    //WriteDebug("Mod Envelope 2 Time 2 Sec: %f\n", curData->mod_env2_time2_sec);
                    continue;
                }
                if (myInstance->tags[mod_env2_time2_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time2_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time2_div = (int)JBox_GetNumber(mod_env2_time2_div);
                    //WriteDebug("Mod Envelope 2 Time 2 Div: %s\n", mod_env2_time2_div_names[curData->mod_env2_time2_div]);
                    continue;
                }
                if (myInstance->tags[mod_env2_curve2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_curve2 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_curve2 = (TJBox_Float32)JBox_GetNumber(mod_env2_curve2);
                    //WriteDebug("Mod Envelope 2 Curve 2: %f\n", curData->mod_env2_curve2);
                    continue;
                }
                if (myInstance->tags[mod_env2_level2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_level2 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_level2 = (TJBox_Float32)JBox_GetNumber(mod_env2_level2);
                    //WriteDebug("Mod Envelope 2 Level 2: %f\n", curData->mod_env2_level2);
                    continue;
                }
                if (myInstance->tags[mod_env2_time3_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time3_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time3_sec = (TJBox_Float32)JBox_GetNumber(mod_env2_time3_sec);
                    //WriteDebug("Mod Envelope 2 Time 3 Sec: %f\n", curData->mod_env2_time3_sec);
                    continue;
                }
                if (myInstance->tags[mod_env2_time3_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time3_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time3_div = (int)JBox_GetNumber(mod_env2_time3_div);
                    //WriteDebug("Mod Envelope 2 Time 3 Div: %s\n", mod_env2_time3_div_names[curData->mod_env2_time3_div]);
                    continue;
                }
                if (myInstance->tags[mod_env2_curve3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_curve3 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_curve3 = (TJBox_Float32)JBox_GetNumber(mod_env2_curve3);
                    //WriteDebug("Mod Envelope 2 Curve 3: %f\n", curData->mod_env2_curve3);
                    continue;
                }
                if (myInstance->tags[mod_env2_level3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_level3 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_level3 = (TJBox_Float32)JBox_GetNumber(mod_env2_level3);
                    //WriteDebug("Mod Envelope 2 Level 3: %f\n", curData->mod_env2_level3);
                    continue;
                }
                if (myInstance->tags[mod_env2_time4_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time4_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time4_sec = (TJBox_Float32)JBox_GetNumber(mod_env2_time4_sec);
                    //WriteDebug("Mod Envelope 2 Time 4 Sec: %f\n", curData->mod_env2_time4_sec);
                    continue;
                }
                if (myInstance->tags[mod_env2_time4_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_time4_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_time4_div = (int)JBox_GetNumber(mod_env2_time4_div);
                    //WriteDebug("Mod Envelope 2 Time 4 Div: %s\n", mod_env2_time4_div_names[curData->mod_env2_time4_div]);
                    continue;
                }
                if (myInstance->tags[mod_env2_curve4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_curve4 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_curve4 = (TJBox_Float32)JBox_GetNumber(mod_env2_curve4);
                    //WriteDebug("Mod Envelope 2 Curve 4: %f\n", curData->mod_env2_curve4);
                    continue;
                }
                if (myInstance->tags[mod_env2_level4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_level4 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_level4 = (TJBox_Float32)JBox_GetNumber(mod_env2_level4);
                    //WriteDebug("Mod Envelope 2 Level 4: %f\n", curData->mod_env2_level4);
                    continue;
                }
                if (myInstance->tags[mod_env2_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->mod_env2_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(mod_env2_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(mod_env2_draw_points, 0, length, curData->mod_env2_draw_points);
                        //WriteDebug("Mod Envelope 2 Editor Points: %d, %s\n", length, curData->mod_env2_draw_points);
                    }
                    continue;
                }
                if (myInstance->tags[mod_env2_draw_time_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_draw_time_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_draw_time_sec = (TJBox_Float32)JBox_GetNumber(mod_env2_draw_time_sec);
                    //WriteDebug("Mod Envelope 2 Editor Time Sec: %f\n", curData->mod_env2_draw_time_sec);
                    continue;
                }
                if (myInstance->tags[mod_env2_draw_time_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env2_draw_time_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env2_draw_time_div = (int)JBox_GetNumber(mod_env2_draw_time_div);
                    //WriteDebug("Mod Envelope 2 Editor Time Div: %s\n", mod_env2_draw_time_div_names[curData->mod_env2_draw_time_div]);
                    continue;
                }
                if (myInstance->tags[mod_env3_level0_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_level0 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_level0 = (TJBox_Float32)JBox_GetNumber(mod_env3_level0);
                    //WriteDebug("Mod Envelope 3 Level 0: %f\n", curData->mod_env3_level0);
                    continue;
                }
                if (myInstance->tags[mod_env3_time1_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time1_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time1_sec = (TJBox_Float32)JBox_GetNumber(mod_env3_time1_sec);
                    //WriteDebug("Mod Envelope 3 Time 1 Sec: %f\n", curData->mod_env3_time1_sec);
                    continue;
                }
                if (myInstance->tags[mod_env3_time1_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time1_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time1_div = (int)JBox_GetNumber(mod_env3_time1_div);
                    //WriteDebug("Mod Envelope 3 Time 1 Div: %s\n", mod_env3_time1_div_names[curData->mod_env3_time1_div]);
                    continue;
                }
                if (myInstance->tags[mod_env3_curve1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_curve1 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_curve1 = (TJBox_Float32)JBox_GetNumber(mod_env3_curve1);
                    //WriteDebug("Mod Envelope 3 Curve 1: %f\n", curData->mod_env3_curve1);
                    continue;
                }
                if (myInstance->tags[mod_env3_level1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_level1 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_level1 = (TJBox_Float32)JBox_GetNumber(mod_env3_level1);
                    //WriteDebug("Mod Envelope 3 Level 1: %f\n", curData->mod_env3_level1);
                    continue;
                }
                if (myInstance->tags[mod_env3_time2_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time2_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time2_sec = (TJBox_Float32)JBox_GetNumber(mod_env3_time2_sec);
                    //WriteDebug("Mod Envelope 3 Time 2 Sec: %f\n", curData->mod_env3_time2_sec);
                    continue;
                }
                if (myInstance->tags[mod_env3_time2_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time2_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time2_div = (int)JBox_GetNumber(mod_env3_time2_div);
                    //WriteDebug("Mod Envelope 3 Time 2 Div: %s\n", mod_env3_time2_div_names[curData->mod_env3_time2_div]);
                    continue;
                }
                if (myInstance->tags[mod_env3_curve2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_curve2 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_curve2 = (TJBox_Float32)JBox_GetNumber(mod_env3_curve2);
                    //WriteDebug("Mod Envelope 3 Curve 2: %f\n", curData->mod_env3_curve2);
                    continue;
                }
                if (myInstance->tags[mod_env3_level2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_level2 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_level2 = (TJBox_Float32)JBox_GetNumber(mod_env3_level2);
                    //WriteDebug("Mod Envelope 3 Level 2: %f\n", curData->mod_env3_level2);
                    continue;
                }
                if (myInstance->tags[mod_env3_time3_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time3_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time3_sec = (TJBox_Float32)JBox_GetNumber(mod_env3_time3_sec);
                    //WriteDebug("Mod Envelope 3 Time 3 Sec: %f\n", curData->mod_env3_time3_sec);
                    continue;
                }
                if (myInstance->tags[mod_env3_time3_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time3_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time3_div = (int)JBox_GetNumber(mod_env3_time3_div);
                    //WriteDebug("Mod Envelope 3 Time 3 Div: %s\n", mod_env3_time3_div_names[curData->mod_env3_time3_div]);
                    continue;
                }
                if (myInstance->tags[mod_env3_curve3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_curve3 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_curve3 = (TJBox_Float32)JBox_GetNumber(mod_env3_curve3);
                    //WriteDebug("Mod Envelope 3 Curve 3: %f\n", curData->mod_env3_curve3);
                    continue;
                }
                if (myInstance->tags[mod_env3_level3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_level3 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_level3 = (TJBox_Float32)JBox_GetNumber(mod_env3_level3);
                    //WriteDebug("Mod Envelope 3 Level 3: %f\n", curData->mod_env3_level3);
                    continue;
                }
                if (myInstance->tags[mod_env3_time4_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time4_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time4_sec = (TJBox_Float32)JBox_GetNumber(mod_env3_time4_sec);
                    //WriteDebug("Mod Envelope 3 Time 4 Sec: %f\n", curData->mod_env3_time4_sec);
                    continue;
                }
                if (myInstance->tags[mod_env3_time4_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_time4_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_time4_div = (int)JBox_GetNumber(mod_env3_time4_div);
                    //WriteDebug("Mod Envelope 3 Time 4 Div: %s\n", mod_env3_time4_div_names[curData->mod_env3_time4_div]);
                    continue;
                }
                if (myInstance->tags[mod_env3_curve4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_curve4 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_curve4 = (TJBox_Float32)JBox_GetNumber(mod_env3_curve4);
                    //WriteDebug("Mod Envelope 3 Curve 4: %f\n", curData->mod_env3_curve4);
                    continue;
                }
                if (myInstance->tags[mod_env3_level4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_level4 = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_level4 = (TJBox_Float32)JBox_GetNumber(mod_env3_level4);
                    //WriteDebug("Mod Envelope 3 Level 4: %f\n", curData->mod_env3_level4);
                    continue;
                }
                if (myInstance->tags[mod_env3_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->mod_env3_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(mod_env3_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(mod_env3_draw_points, 0, length, curData->mod_env3_draw_points);
                        //WriteDebug("Mod Envelope 3 Editor Points: %d, %s\n", length, curData->mod_env3_draw_points);
                    }
                    continue;
                }
                if (myInstance->tags[mod_env3_draw_time_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_draw_time_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_draw_time_sec = (TJBox_Float32)JBox_GetNumber(mod_env3_draw_time_sec);
                    //WriteDebug("Mod Envelope 3 Editor Time Sec: %f\n", curData->mod_env3_draw_time_sec);
                    continue;
                }
                if (myInstance->tags[mod_env3_draw_time_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value mod_env3_draw_time_div = iPropertyDiffs[i].fCurrentValue;
                    curData->mod_env3_draw_time_div = (int)JBox_GetNumber(mod_env3_draw_time_div);
                    //WriteDebug("Mod Envelope 3 Editor Time Div: %s\n", mod_env3_draw_time_div_names[curData->mod_env3_draw_time_div]);
                    continue;
                }
                if (myInstance->tags[amp_env_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env_select = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env_select = (int)JBox_GetNumber(amp_env_select);
                    //WriteDebug("Amp Envelope Selection: %d\n", curData->amp_env_select);
                    continue;
                }
                if (myInstance->tags[amp_env_1_2_connect_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env_1_2_connect = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env_1_2_connect = JBox_GetBoolean(amp_env_1_2_connect) != 0;
                    //WriteDebug("Amp Envelope 1 to Amp 2: %s\n", bool_names[curData->amp_env_1_2_connect]);
                    continue;
                }
                if (myInstance->tags[amp_env1_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_mode = (int)JBox_GetNumber(amp_env1_mode);
                    //WriteDebug("Amp Envelope 1 Mode: %s\n", amp_env1_mode_names[curData->amp_env1_mode]);
                    continue;
                }
                if (myInstance->tags[amp_env2_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_mode = (int)JBox_GetNumber(amp_env2_mode);
                    //WriteDebug("Amp Envelope 2 Mode: %s\n", amp_env2_mode_names[curData->amp_env2_mode]);
                    continue;
                }
                if (myInstance->tags[amp_env1_units_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_units = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_units = (int)JBox_GetNumber(amp_env1_units);
                    //WriteDebug("Amp Envelope 1 Units: %s\n", amp_env1_units_names[curData->amp_env1_units]);
                    continue;
                }
                if (myInstance->tags[amp_env2_units_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_units = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_units = (int)JBox_GetNumber(amp_env2_units);
                    //WriteDebug("Amp Envelope 2 Units: %s\n", amp_env2_units_names[curData->amp_env2_units]);
                    continue;
                }
                if (myInstance->tags[amp_env1_loop_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_loop = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_loop = (int)JBox_GetNumber(amp_env1_loop);
                    //WriteDebug("Amp Envelope 1 Loop: %s\n", amp_env1_loop_names[curData->amp_env1_loop]);
                    continue;
                }
                if (myInstance->tags[amp_env2_loop_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_loop = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_loop = (int)JBox_GetNumber(amp_env2_loop);
                    //WriteDebug("Amp Envelope 2 Loop: %s\n", amp_env2_loop_names[curData->amp_env2_loop]);
                    continue;
                }
                if (myInstance->tags[amp_env1_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_scale = (int)JBox_GetNumber(amp_env1_scale);
                    //WriteDebug("Amp Envelope 1 Scale: %s\n", amp_env1_scale_names[curData->amp_env1_scale]);
                    continue;
                }
                if (myInstance->tags[amp_env2_scale_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_scale = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_scale = (int)JBox_GetNumber(amp_env2_scale);
                    //WriteDebug("Amp Envelope 2 Scale: %s\n", amp_env2_scale_names[curData->amp_env2_scale]);
                    continue;
                }
                if (myInstance->tags[amp_env1_scale_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_scale_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_scale_amount = (TJBox_Float32)JBox_GetNumber(amp_env1_scale_amount);
                    //WriteDebug("Amp Envelope 1 Scale Amount: %f\n", curData->amp_env1_scale_amount);
                    continue;
                }
                if (myInstance->tags[amp_env2_scale_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_scale_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_scale_amount = (TJBox_Float32)JBox_GetNumber(amp_env2_scale_amount);
                    //WriteDebug("Amp Envelope 2 Scale Amount: %f\n", curData->amp_env2_scale_amount);
                    continue;
                }
                if (myInstance->tags[amp_env1_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_loop_start = (int)JBox_GetNumber(amp_env1_loop_start);
                    //WriteDebug("Amp Envelope 1 Loop Start: %d\n", curData->amp_env1_loop_start);
                    continue;
                }
                if (myInstance->tags[amp_env1_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_loop_end = (int)JBox_GetNumber(amp_env1_loop_end);
                    //WriteDebug("Amp Envelope 1 Loop End: %d\n", curData->amp_env1_loop_end);
                    continue;
                }
                if (myInstance->tags[amp_env2_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_loop_start = (int)JBox_GetNumber(amp_env2_loop_start);
                    //WriteDebug("Amp Envelope 2 Loop Start: %d\n", curData->amp_env2_loop_start);
                    continue;
                }
                if (myInstance->tags[amp_env2_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_loop_end = (int)JBox_GetNumber(amp_env2_loop_end);
                    //WriteDebug("Amp Envelope 2 Loop End: %d\n", curData->amp_env2_loop_end);
                    continue;
                }
                if (myInstance->tags[amp_env1_draw_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_draw_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_draw_loop_start = (int)JBox_GetNumber(amp_env1_draw_loop_start);
                    //WriteDebug("Amp Envelope 1 Editor Loop Start: %d\n", curData->amp_env1_draw_loop_start);
                    continue;
                }
                if (myInstance->tags[amp_env1_draw_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_draw_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_draw_loop_end = (int)JBox_GetNumber(amp_env1_draw_loop_end);
                    //WriteDebug("Amp Envelope 1 Editor Loop End: %d\n", curData->amp_env1_draw_loop_end);
                    continue;
                }
                if (myInstance->tags[amp_env1_draw_sustain_stage_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_draw_sustain_stage = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_draw_sustain_stage = (int)JBox_GetNumber(amp_env1_draw_sustain_stage);
                    //WriteDebug("Amp Envelope 1 Editor Sustain Stage: %d\n", curData->amp_env1_draw_sustain_stage);
                    continue;
                }
                if (myInstance->tags[amp_env2_draw_loop_start_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_draw_loop_start = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_draw_loop_start = (int)JBox_GetNumber(amp_env2_draw_loop_start);
                    //WriteDebug("Amp Envelope 2 Editor Loop Start: %d\n", curData->amp_env2_draw_loop_start);
                    continue;
                }
                if (myInstance->tags[amp_env2_draw_loop_end_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_draw_loop_end = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_draw_loop_end = (int)JBox_GetNumber(amp_env2_draw_loop_end);
                    //WriteDebug("Amp Envelope 2 Editor Loop End: %d\n", curData->amp_env2_draw_loop_end);
                    continue;
                }
                if (myInstance->tags[amp_env2_draw_sustain_stage_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_draw_sustain_stage = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_draw_sustain_stage = (int)JBox_GetNumber(amp_env2_draw_sustain_stage);
                    //WriteDebug("Amp Envelope 2 Editor Sustain Stage: %d\n", curData->amp_env2_draw_sustain_stage);
                    continue;
                }
                if (myInstance->tags[amp_env1_level0_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_level0 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_level0 = (TJBox_Float32)JBox_GetNumber(amp_env1_level0);
                    //WriteDebug("Amp Envelope 1 Level 0: %f\n", curData->amp_env1_level0);
                    continue;
                }
                if (myInstance->tags[amp_env1_time1_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time1_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time1_sec = (TJBox_Float32)JBox_GetNumber(amp_env1_time1_sec);
                    //WriteDebug("Amp Envelope 1 Time 1 Sec: %f\n", curData->amp_env1_time1_sec);
                    continue;
                }
                if (myInstance->tags[amp_env1_time1_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time1_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time1_div = (int)JBox_GetNumber(amp_env1_time1_div);
                    //WriteDebug("Amp Envelope 1 Time 1 Div: %s\n", amp_env1_time1_div_names[curData->amp_env1_time1_div]);
                    continue;
                }
                if (myInstance->tags[amp_env1_curve1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_curve1 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_curve1 = (TJBox_Float32)JBox_GetNumber(amp_env1_curve1);
                    //WriteDebug("Amp Envelope 1 Curve 1: %f\n", curData->amp_env1_curve1);
                    continue;
                }
                if (myInstance->tags[amp_env1_level1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_level1 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_level1 = (TJBox_Float32)JBox_GetNumber(amp_env1_level1);
                    //WriteDebug("Amp Envelope 1 Level 1: %f\n", curData->amp_env1_level1);
                    continue;
                }
                if (myInstance->tags[amp_env1_time2_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time2_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time2_sec = (TJBox_Float32)JBox_GetNumber(amp_env1_time2_sec);
                    //WriteDebug("Amp Envelope 1 Time 2 Sec: %f\n", curData->amp_env1_time2_sec);
                    continue;
                }
                if (myInstance->tags[amp_env1_time2_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time2_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time2_div = (int)JBox_GetNumber(amp_env1_time2_div);
                    //WriteDebug("Amp Envelope 1 Time 2 Div: %s\n", amp_env1_time2_div_names[curData->amp_env1_time2_div]);
                    continue;
                }
                if (myInstance->tags[amp_env1_curve2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_curve2 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_curve2 = (TJBox_Float32)JBox_GetNumber(amp_env1_curve2);
                    //WriteDebug("Amp Envelope 1 Curve 2: %f\n", curData->amp_env1_curve2);
                    continue;
                }
                if (myInstance->tags[amp_env1_level2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_level2 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_level2 = (TJBox_Float32)JBox_GetNumber(amp_env1_level2);
                    //WriteDebug("Amp Envelope 1 Level 2: %f\n", curData->amp_env1_level2);
                    continue;
                }
                if (myInstance->tags[amp_env1_time3_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time3_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time3_sec = (TJBox_Float32)JBox_GetNumber(amp_env1_time3_sec);
                    //WriteDebug("Amp Envelope 1 Time 3 Sec: %f\n", curData->amp_env1_time3_sec);
                    continue;
                }
                if (myInstance->tags[amp_env1_time3_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time3_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time3_div = (int)JBox_GetNumber(amp_env1_time3_div);
                    //WriteDebug("Amp Envelope 1 Time 3 Div: %s\n", amp_env1_time3_div_names[curData->amp_env1_time3_div]);
                    continue;
                }
                if (myInstance->tags[amp_env1_curve3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_curve3 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_curve3 = (TJBox_Float32)JBox_GetNumber(amp_env1_curve3);
                    //WriteDebug("Amp Envelope 1 Curve 3: %f\n", curData->amp_env1_curve3);
                    continue;
                }
                if (myInstance->tags[amp_env1_level3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_level3 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_level3 = (TJBox_Float32)JBox_GetNumber(amp_env1_level3);
                    //WriteDebug("Amp Envelope 1 Level 3: %f\n", curData->amp_env1_level3);
                    continue;
                }
                if (myInstance->tags[amp_env1_time4_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time4_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time4_sec = (TJBox_Float32)JBox_GetNumber(amp_env1_time4_sec);
                    //WriteDebug("Amp Envelope 1 Time 4 Sec: %f\n", curData->amp_env1_time4_sec);
                    continue;
                }
                if (myInstance->tags[amp_env1_curve4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_curve4 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_curve4 = (TJBox_Float32)JBox_GetNumber(amp_env1_curve4);
                    //WriteDebug("Amp Envelope 1 Curve 4: %f\n", curData->amp_env1_curve4);
                    continue;
                }
                if (myInstance->tags[amp_env1_time4_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_time4_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_time4_div = (int)JBox_GetNumber(amp_env1_time4_div);
                    //WriteDebug("Amp Envelope 1 Time 4 Div: %s\n", amp_env1_time4_div_names[curData->amp_env1_time4_div]);
                    continue;
                }
                if (myInstance->tags[amp_env1_level4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_level4 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_level4 = (TJBox_Float32)JBox_GetNumber(amp_env1_level4);
                    //WriteDebug("Amp Envelope 1 Level 4: %f\n", curData->amp_env1_level4);
                    continue;
                }
                if (myInstance->tags[amp_env1_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->amp_env1_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(amp_env1_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(amp_env1_draw_points, 0, length, curData->amp_env1_draw_points);
                        //WriteDebug("Amp Envelope 1 Editor Points: %d, %s\n", length, curData->amp_env1_draw_points);
                    }
                    continue;
                }
                if (myInstance->tags[amp_env1_draw_time_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_draw_time_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_draw_time_sec = (TJBox_Float32)JBox_GetNumber(amp_env1_draw_time_sec);
                    //WriteDebug("Amp Envelope 1 Editor Time Sec: %f\n", curData->amp_env1_draw_time_sec);
                    continue;
                }
                if (myInstance->tags[amp_env1_draw_time_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env1_draw_time_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env1_draw_time_div = (int)JBox_GetNumber(amp_env1_draw_time_div);
                    //WriteDebug("Amp Envelope 1 Editor Time Div: %s\n", amp_env1_draw_time_div_names[curData->amp_env1_draw_time_div]);
                    continue;
                }
                if (myInstance->tags[amp_env2_level0_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_level0 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_level0 = (TJBox_Float32)JBox_GetNumber(amp_env2_level0);
                    //WriteDebug("Amp Envelope 2 Level 0: %f\n", curData->amp_env2_level0);
                    continue;
                }
                if (myInstance->tags[amp_env2_time1_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time1_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time1_sec = (TJBox_Float32)JBox_GetNumber(amp_env2_time1_sec);
                    //WriteDebug("Amp Envelope 2 Time 1 Sec: %f\n", curData->amp_env2_time1_sec);
                    continue;
                }
                if (myInstance->tags[amp_env2_time1_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time1_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time1_div = (int)JBox_GetNumber(amp_env2_time1_div);
                    //WriteDebug("Amp Envelope 2 Time 1 Div: %s\n", amp_env2_time1_div_names[curData->amp_env2_time1_div]);
                    continue;
                }
                if (myInstance->tags[amp_env2_curve1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_curve1 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_curve1 = (TJBox_Float32)JBox_GetNumber(amp_env2_curve1);
                    //WriteDebug("Amp Envelope 2 Curve 1: %f\n", curData->amp_env2_curve1);
                    continue;
                }
                if (myInstance->tags[amp_env2_level1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_level1 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_level1 = (TJBox_Float32)JBox_GetNumber(amp_env2_level1);
                    //WriteDebug("Amp Envelope 2 Level 1: %f\n", curData->amp_env2_level1);
                    continue;
                }
                if (myInstance->tags[amp_env2_time2_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time2_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time2_sec = (TJBox_Float32)JBox_GetNumber(amp_env2_time2_sec);
                    //WriteDebug("Amp Envelope 2 Time 2 Sec: %f\n", curData->amp_env2_time2_sec);
                    continue;
                }
                if (myInstance->tags[amp_env2_time2_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time2_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time2_div = (int)JBox_GetNumber(amp_env2_time2_div);
                    //WriteDebug("Amp Envelope 2 Time 2 Div: %s\n", amp_env2_time2_div_names[curData->amp_env2_time2_div]);
                    continue;
                }
                if (myInstance->tags[amp_env2_curve2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_curve2 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_curve2 = (TJBox_Float32)JBox_GetNumber(amp_env2_curve2);
                    //WriteDebug("Amp Envelope 2 Curve 2: %f\n", curData->amp_env2_curve2);
                    continue;
                }
                if (myInstance->tags[amp_env2_level2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_level2 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_level2 = (TJBox_Float32)JBox_GetNumber(amp_env2_level2);
                    //WriteDebug("Amp Envelope 2 Level 2: %f\n", curData->amp_env2_level2);
                    continue;
                }
                if (myInstance->tags[amp_env2_time3_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time3_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time3_sec = (TJBox_Float32)JBox_GetNumber(amp_env2_time3_sec);
                    //WriteDebug("Amp Envelope 2 Time 3 Sec: %f\n", curData->amp_env2_time3_sec);
                    continue;
                }
                if (myInstance->tags[amp_env2_time3_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time3_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time3_div = (int)JBox_GetNumber(amp_env2_time3_div);
                    //WriteDebug("Amp Envelope 2 Time 3 Div: %s\n", amp_env2_time3_div_names[curData->amp_env2_time3_div]);
                    continue;
                }
                if (myInstance->tags[amp_env2_curve3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_curve3 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_curve3 = (TJBox_Float32)JBox_GetNumber(amp_env2_curve3);
                    //WriteDebug("Amp Envelope 2 Curve 3: %f\n", curData->amp_env2_curve3);
                    continue;
                }
                if (myInstance->tags[amp_env2_level3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_level3 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_level3 = (TJBox_Float32)JBox_GetNumber(amp_env2_level3);
                    //WriteDebug("Amp Envelope 2 Level 3: %f\n", curData->amp_env2_level3);
                    continue;
                }
                if (myInstance->tags[amp_env2_time4_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time4_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time4_sec = (TJBox_Float32)JBox_GetNumber(amp_env2_time4_sec);
                    //WriteDebug("Amp Envelope 2 Time 4 Sec: %f\n", curData->amp_env2_time4_sec);
                    continue;
                }
                if (myInstance->tags[amp_env2_time4_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_time4_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_time4_div = (int)JBox_GetNumber(amp_env2_time4_div);
                    //WriteDebug("Amp Envelope 2 Time 4 Div: %s\n", amp_env2_time4_div_names[curData->amp_env2_time4_div]);
                    continue;
                }
                if (myInstance->tags[amp_env2_curve4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_curve4 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_curve4 = (TJBox_Float32)JBox_GetNumber(amp_env2_curve4);
                    //WriteDebug("Amp Envelope 2 Curve 4: %f\n", curData->amp_env2_curve4);
                    continue;
                }
                if (myInstance->tags[amp_env2_level4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_level4 = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_level4 = (TJBox_Float32)JBox_GetNumber(amp_env2_level4);
                    //WriteDebug("Amp Envelope 2 Level 4: %f\n", curData->amp_env2_level4);
                    continue;
                }
                if (myInstance->tags[amp_env2_draw_points_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_draw_points = iPropertyDiffs[i].fCurrentValue;
                    memset(curData->amp_env2_draw_points, 0, 2048);
                    unsigned int length = JBox_GetStringLength(amp_env2_draw_points);
                    if (length > 0) {
                        JBox_GetSubstring(amp_env2_draw_points, 0, length, curData->amp_env2_draw_points);
                        //WriteDebug("Amp Envelope 2 Editor Points: %d, %s\n", length, curData->amp_env2_draw_points);
                    }
                    continue;
                }
                if (myInstance->tags[amp_env2_draw_time_sec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_draw_time_sec = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_draw_time_sec = (TJBox_Float32)JBox_GetNumber(amp_env2_draw_time_sec);
                    //WriteDebug("Amp Envelope 2 Editor Time Sec: %f\n", curData->amp_env2_draw_time_sec);
                    continue;
                }
                if (myInstance->tags[amp_env2_draw_time_div_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value amp_env2_draw_time_div = iPropertyDiffs[i].fCurrentValue;
                    curData->amp_env2_draw_time_div = (int)JBox_GetNumber(amp_env2_draw_time_div);
                    //WriteDebug("Amp Envelope 2 Editor Time Div: %s\n", amp_env2_draw_time_div_names[curData->amp_env2_draw_time_div]);
                    continue;
                }
                if (myInstance->tags[double_click_timer_index] == (int)iPropertyDiffs[i].fPropertyTag) { continue; }
                if (myInstance->tags[double_click_snapshot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value double_click_snapshot = iPropertyDiffs[i].fCurrentValue;
                    curData->double_click_snapshot = (TJBox_Float32)JBox_GetNumber(double_click_snapshot);
                    //WriteDebug("Double Click Snapshot: %f\n", curData->double_click_snapshot);
                    continue;
                }
                if (myInstance->tags[effects_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value effects_select = iPropertyDiffs[i].fCurrentValue;
                    curData->effects_select = (int)JBox_GetNumber(effects_select);
                    //WriteDebug("Effects Selection: %d\n", curData->effects_select);
                    continue;
                }
                if (myInstance->tags[fx_comp_input_gain_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_input_gain = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_input_gain = (TJBox_Float32)JBox_GetNumber(fx_comp_input_gain);
                    //WriteDebug("Compressor Input Gain: %f\n", curData->fx_comp_input_gain);
                    continue;
                }
                if (myInstance->tags[fx_eq_low_freq_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_low_freq = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_low_freq = (TJBox_Float32)JBox_GetNumber(fx_eq_low_freq);
                    //WriteDebug("EQ Low Shelf Frequency: %f\n", curData->fx_eq_low_freq);
                    continue;
                }
                if (myInstance->tags[fx_dist_mode_1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_mode_1 = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_mode_1 = (int)JBox_GetNumber(fx_dist_mode_1);
                    //WriteDebug("Distortion 1 Mode: %s\n", fx_dist_mode_1_names[curData->fx_dist_mode_1]);
                    continue;
                }
                if (myInstance->tags[fx_phaser_num_stages_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_num_stages = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_num_stages = (int)JBox_GetNumber(fx_phaser_num_stages);
                    //WriteDebug("Phaser Number of Stages: %d\n", curData->fx_phaser_num_stages);
                    continue;
                }
                if (myInstance->tags[fx_delay_mode_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mode = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mode = (int)JBox_GetNumber(fx_delay_mode);
                    //WriteDebug("Delay Mode: %s\n", fx_delay_mode_names[curData->fx_delay_mode]);
                    continue;
                }
                if (myInstance->tags[fx_reverb_low_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_low_time = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_low_time = (TJBox_Float32)JBox_GetNumber(fx_reverb_low_time);
                    //WriteDebug("Reverb Low Time: %f\n", curData->fx_reverb_low_time);
                    continue;
                }
                if (myInstance->tags[fx_comp_threshold_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_threshold = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_threshold = (TJBox_Float32)JBox_GetNumber(fx_comp_threshold);
                    //WriteDebug("Compressor Threshold: %f\n", curData->fx_comp_threshold);
                    continue;
                }
                if (myInstance->tags[fx_eq_mid_freq_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_mid_freq = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_mid_freq = (TJBox_Float32)JBox_GetNumber(fx_eq_mid_freq);
                    //WriteDebug("EQ Midrange Frequency: %f\n", curData->fx_eq_mid_freq);
                    continue;
                }
                if (myInstance->tags[fx_dist_amount_1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_amount_1 = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_amount_1 = (TJBox_Float32)JBox_GetNumber(fx_dist_amount_1);
                    //WriteDebug("Distortion 1 Amount: %f\n", curData->fx_dist_amount_1);
                    continue;
                }
                if (myInstance->tags[fx_phaser_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_rate = (int)JBox_GetNumber(fx_phaser_rate);
                    //WriteDebug("Phaser Modulation Rate: %s\n", fx_phaser_rate_names[curData->fx_phaser_rate]);
                    continue;
                }
                if (myInstance->tags[fx_delay_left_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_left_time = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_left_time = (int)JBox_GetNumber(fx_delay_left_time);
                    //WriteDebug("Delay Left Time: %s\n", fx_delay_left_time_names[curData->fx_delay_left_time]);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mid_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mid_time = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mid_time = (TJBox_Float32)JBox_GetNumber(fx_reverb_mid_time);
                    //WriteDebug("Reverb Mid Time: %f\n", curData->fx_reverb_mid_time);
                    continue;
                }
                if (myInstance->tags[fx_comp_knee_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_knee = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_knee = (TJBox_Float32)JBox_GetNumber(fx_comp_knee);
                    //WriteDebug("Compressor Knee: %f\n", curData->fx_comp_knee);
                    continue;
                }
                if (myInstance->tags[fx_eq_high_freq_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_high_freq = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_high_freq = (TJBox_Float32)JBox_GetNumber(fx_eq_high_freq);
                    //WriteDebug("EQ High Shelf Frequency: %f\n", curData->fx_eq_high_freq);
                    continue;
                }
                if (myInstance->tags[fx_dist_tone_1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_tone_1 = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_tone_1 = (TJBox_Float32)JBox_GetNumber(fx_dist_tone_1);
                    //WriteDebug("Distortion 1 Tone: %f\n", curData->fx_dist_tone_1);
                    continue;
                }
                if (myInstance->tags[fx_phaser_freq_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_freq = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_freq = (TJBox_Float32)JBox_GetNumber(fx_phaser_freq);
                    //WriteDebug("Phaser Frequency: %f\n", curData->fx_phaser_freq);
                    continue;
                }
                if (myInstance->tags[fx_delay_right_time_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_right_time = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_right_time = (int)JBox_GetNumber(fx_delay_right_time);
                    //WriteDebug("Delay Right Time: %s\n", fx_delay_right_time_names[curData->fx_delay_right_time]);
                    continue;
                }
                if (myInstance->tags[fx_reverb_crossover_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_crossover = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_crossover = (TJBox_Float32)JBox_GetNumber(fx_reverb_crossover);
                    //WriteDebug("Reverb Low-Mid Crossover: %f\n", curData->fx_reverb_crossover);
                    continue;
                }
                if (myInstance->tags[fx_comp_ratio_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_ratio = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_ratio = (TJBox_Float32)JBox_GetNumber(fx_comp_ratio);
                    //WriteDebug("Compressor Ratio: %f\n", curData->fx_comp_ratio);
                    continue;
                }
                if (myInstance->tags[fx_eq_mid_q_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_mid_q = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_mid_q = (TJBox_Float32)JBox_GetNumber(fx_eq_mid_q);
                    //WriteDebug("EQ Midrange Q: %f\n", curData->fx_eq_mid_q);
                    continue;
                }
                if (myInstance->tags[fx_dist_balance_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_balance = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_balance = (TJBox_Float32)JBox_GetNumber(fx_dist_balance);
                    //WriteDebug("Distortion 1-2 Mix: %f\n", curData->fx_dist_balance);
                    continue;
                }
                if (myInstance->tags[fx_phaser_feedback_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_feedback = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_feedback = (TJBox_Float32)JBox_GetNumber(fx_phaser_feedback);
                    //WriteDebug("Phaser Feedback: %f\n", curData->fx_phaser_feedback);
                    continue;
                }
                if (myInstance->tags[fx_delay_feedback_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_feedback = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_feedback = (TJBox_Float32)JBox_GetNumber(fx_delay_feedback);
                    //WriteDebug("Delay Feedback: %f\n", curData->fx_delay_feedback);
                    continue;
                }
                if (myInstance->tags[fx_reverb_damping_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_damping = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_damping = (TJBox_Float32)JBox_GetNumber(fx_reverb_damping);
                    //WriteDebug("Reverb Damping: %f\n", curData->fx_reverb_damping);
                    continue;
                }
                if (myInstance->tags[fx_comp_attack_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_attack = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_attack = (TJBox_Float32)JBox_GetNumber(fx_comp_attack);
                    //WriteDebug("Compressor Attack: %f\n", curData->fx_comp_attack);
                    continue;
                }
                if (myInstance->tags[fx_eq_low_gain_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_low_gain = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_low_gain = (TJBox_Float32)JBox_GetNumber(fx_eq_low_gain);
                    //WriteDebug("EQ Low Shelf Gain: %f\n", curData->fx_eq_low_gain);
                    continue;
                }
                if (myInstance->tags[fx_dist_mode_2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_mode_2 = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_mode_2 = (int)JBox_GetNumber(fx_dist_mode_2);
                    //WriteDebug("Distortion 2 Mode: %s\n", fx_dist_mode_2_names[curData->fx_dist_mode_2]);
                    continue;
                }
                if (myInstance->tags[fx_phaser_shape_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_shape = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_shape = (int)JBox_GetNumber(fx_phaser_shape);
                    //WriteDebug("Phaser Modulation Shape: %s\n", fx_phaser_shape_names[curData->fx_phaser_shape]);
                    continue;
                }
                if (myInstance->tags[fx_delay_tone_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_tone = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_tone = (TJBox_Float32)JBox_GetNumber(fx_delay_tone);
                    //WriteDebug("Delay Tone: %f\n", curData->fx_delay_tone);
                    continue;
                }
                if (myInstance->tags[fx_reverb_delay_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_delay = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_delay = (TJBox_Float32)JBox_GetNumber(fx_reverb_delay);
                    //WriteDebug("Reverb Input Delay: %f\n", curData->fx_reverb_delay);
                    continue;
                }
                if (myInstance->tags[fx_comp_release_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_release = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_release = (TJBox_Float32)JBox_GetNumber(fx_comp_release);
                    //WriteDebug("Compressor Release: %f\n", curData->fx_comp_release);
                    continue;
                }
                if (myInstance->tags[fx_eq_mid_gain_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_mid_gain = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_mid_gain = (TJBox_Float32)JBox_GetNumber(fx_eq_mid_gain);
                    //WriteDebug("EQ Midrange Gain: %f\n", curData->fx_eq_mid_gain);
                    continue;
                }
                if (myInstance->tags[fx_dist_amount_2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_amount_2 = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_amount_2 = (TJBox_Float32)JBox_GetNumber(fx_dist_amount_2);
                    //WriteDebug("Distortion 2 Amount: %f\n", curData->fx_dist_amount_2);
                    continue;
                }
                if (myInstance->tags[fx_phaser_offset_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_offset = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_offset = (int)JBox_GetNumber(fx_phaser_offset);
                    //WriteDebug("Phaser Modulation Stereo Offset: %s\n", fx_phaser_offset_names[curData->fx_phaser_offset]);
                    continue;
                }
                if (myInstance->tags[fx_delay_mod_amt_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mod_amt = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mod_amt = (TJBox_Float32)JBox_GetNumber(fx_delay_mod_amt);
                    //WriteDebug("Delay Modulation Amount: %f\n", curData->fx_delay_mod_amt);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mod_amt_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mod_amt = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mod_amt = (TJBox_Float32)JBox_GetNumber(fx_reverb_mod_amt);
                    //WriteDebug("Reverb Modulation Amount: %f\n", curData->fx_reverb_mod_amt);
                    continue;
                }
                if (myInstance->tags[fx_comp_output_gain_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_output_gain = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_output_gain = (TJBox_Float32)JBox_GetNumber(fx_comp_output_gain);
                    //WriteDebug("Compressor Output Gain: %f\n", curData->fx_comp_output_gain);
                    continue;
                }
                if (myInstance->tags[fx_eq_high_gain_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_high_gain = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_high_gain = (TJBox_Float32)JBox_GetNumber(fx_eq_high_gain);
                    //WriteDebug("EQ High Shelf Gain: %f\n", curData->fx_eq_high_gain);
                    continue;
                }
                if (myInstance->tags[fx_dist_tone_2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_tone_2 = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_tone_2 = (TJBox_Float32)JBox_GetNumber(fx_dist_tone_2);
                    //WriteDebug("Distortion 2 Tone: %f\n", curData->fx_dist_tone_2);
                    continue;
                }
                if (myInstance->tags[fx_phaser_spread_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_spread = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_spread = (TJBox_Float32)JBox_GetNumber(fx_phaser_spread);
                    //WriteDebug("Phaser Stereo Spread: %f\n", curData->fx_phaser_spread);
                    continue;
                }
                if (myInstance->tags[fx_delay_mod_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mod_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mod_rate = (TJBox_Float32)JBox_GetNumber(fx_delay_mod_rate);
                    //WriteDebug("Delay Modulation Rate: %f\n", curData->fx_delay_mod_rate);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mod_rate_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mod_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mod_rate = (TJBox_Float32)JBox_GetNumber(fx_reverb_mod_rate);
                    //WriteDebug("Reverb Modulation Rate: %f\n", curData->fx_reverb_mod_rate);
                    continue;
                }
                if (myInstance->tags[fx_comp_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_mix = (TJBox_Float32)JBox_GetNumber(fx_comp_mix);
                    //WriteDebug("Compressor Mix: %f\n", curData->fx_comp_mix);
                    continue;
                }
                if (myInstance->tags[fx_eq_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_mix = (TJBox_Float32)JBox_GetNumber(fx_eq_mix);
                    //WriteDebug("EQ Mix: %f\n", curData->fx_eq_mix);
                    continue;
                }
                if (myInstance->tags[fx_dist_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_mix = (TJBox_Float32)JBox_GetNumber(fx_dist_mix);
                    //WriteDebug("Distortion Mix: %f\n", curData->fx_dist_mix);
                    continue;
                }
                if (myInstance->tags[fx_phaser_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_mix = (TJBox_Float32)JBox_GetNumber(fx_phaser_mix);
                    //WriteDebug("Phaser Mix: %f\n", curData->fx_phaser_mix);
                    continue;
                }
                if (myInstance->tags[fx_delay_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_mix = (TJBox_Float32)JBox_GetNumber(fx_delay_mix);
                    //WriteDebug("Delay Mix: %f\n", curData->fx_delay_mix);
                    continue;
                }
                if (myInstance->tags[fx_reverb_mix_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_mix = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_mix = (TJBox_Float32)JBox_GetNumber(fx_reverb_mix);
                    //WriteDebug("Reverb Mix: %f\n", curData->fx_reverb_mix);
                    continue;
                }
                if (myInstance->tags[fx_comp_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_enable = (int)JBox_GetNumber(fx_comp_enable);
                    //WriteDebug("Compressor Enable: %s\n", fx_comp_enable_names[curData->fx_comp_enable]);
                    continue;
                }
                if (myInstance->tags[fx_eq_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_enable = (int)JBox_GetNumber(fx_eq_enable);
                    //WriteDebug("EQ Enable: %s\n", fx_eq_enable_names[curData->fx_eq_enable]);
                    continue;
                }
                if (myInstance->tags[fx_dist_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_enable = (int)JBox_GetNumber(fx_dist_enable);
                    //WriteDebug("Distortion Enable: %s\n", fx_dist_enable_names[curData->fx_dist_enable]);
                    continue;
                }
                if (myInstance->tags[fx_phaser_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_enable = (int)JBox_GetNumber(fx_phaser_enable);
                    //WriteDebug("Phaser Enable: %s\n", fx_phaser_enable_names[curData->fx_phaser_enable]);
                    continue;
                }
                if (myInstance->tags[fx_delay_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_enable = (int)JBox_GetNumber(fx_delay_enable);
                    //WriteDebug("Delay Enable: %s\n", fx_delay_enable_names[curData->fx_delay_enable]);
                    continue;
                }
                if (myInstance->tags[fx_reverb_enable_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_enable = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_enable = (int)JBox_GetNumber(fx_reverb_enable);
                    //WriteDebug("Reverb Enable: %s\n", fx_reverb_enable_names[curData->fx_reverb_enable]);
                    continue;
                }
                if (myInstance->tags[fx_comp_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_comp_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_comp_slot = (int)JBox_GetNumber(fx_comp_slot);
                    //WriteDebug("Compressor Slot: %d\n", curData->fx_comp_slot);
                    continue;
                }
                if (myInstance->tags[fx_eq_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_eq_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_eq_slot = (int)JBox_GetNumber(fx_eq_slot);
                    //WriteDebug("EQ Slot: %d\n", curData->fx_eq_slot);
                    continue;
                }
                if (myInstance->tags[fx_dist_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_dist_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_dist_slot = (int)JBox_GetNumber(fx_dist_slot);
                    //WriteDebug("Distortion Slot: %d\n", curData->fx_dist_slot);
                    continue;
                }
                if (myInstance->tags[fx_phaser_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_phaser_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_phaser_slot = (int)JBox_GetNumber(fx_phaser_slot);
                    //WriteDebug("Phaser Slot: %d\n", curData->fx_phaser_slot);
                    continue;
                }
                if (myInstance->tags[fx_delay_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_delay_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_delay_slot = (int)JBox_GetNumber(fx_delay_slot);
                    //WriteDebug("Delay Slot: %d\n", curData->fx_delay_slot);
                    continue;
                }
                if (myInstance->tags[fx_reverb_slot_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value fx_reverb_slot = iPropertyDiffs[i].fCurrentValue;
                    curData->fx_reverb_slot = (int)JBox_GetNumber(fx_reverb_slot);
                    //WriteDebug("Reverb Slot: %d\n", curData->fx_reverb_slot);
                    continue;
                }
                if (myInstance->tags[row1_unipolar_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_unipolar = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_unipolar = JBox_GetBoolean(row1_unipolar) != 0;
                    //WriteDebug("Row 1 Unipolar: %s\n", bool_names[curData->row1_unipolar]);
                    continue;
                }
                if (myInstance->tags[row2_unipolar_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_unipolar = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_unipolar = JBox_GetBoolean(row2_unipolar) != 0;
                    //WriteDebug("Row 2 Unipolar: %s\n", bool_names[curData->row2_unipolar]);
                    continue;
                }
                if (myInstance->tags[row3_unipolar_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_unipolar = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_unipolar = JBox_GetBoolean(row3_unipolar) != 0;
                    //WriteDebug("Row 3 Unipolar: %s\n", bool_names[curData->row3_unipolar]);
                    continue;
                }
                if (myInstance->tags[row4_unipolar_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_unipolar = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_unipolar = JBox_GetBoolean(row4_unipolar) != 0;
                    //WriteDebug("Row 4 Unipolar: %s\n", bool_names[curData->row4_unipolar]);
                    continue;
                }
                if (myInstance->tags[row5_unipolar_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_unipolar = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_unipolar = JBox_GetBoolean(row5_unipolar) != 0;
                    //WriteDebug("Row 5 Unipolar: %s\n", bool_names[curData->row5_unipolar]);
                    continue;
                }
                if (myInstance->tags[row6_unipolar_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_unipolar = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_unipolar = JBox_GetBoolean(row6_unipolar) != 0;
                    //WriteDebug("Row 6 Unipolar: %s\n", bool_names[curData->row6_unipolar]);
                    continue;
                }
                if (myInstance->tags[row1_source_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_source_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_source_select = (int)JBox_GetNumber(row1_source_select);
                    //WriteDebug("Row 1 Source Selection: %s\n", row1_source_select_names[curData->row1_source_select]);
                    continue;
                }
                if (myInstance->tags[row2_source_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_source_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_source_select = (int)JBox_GetNumber(row2_source_select);
                    //WriteDebug("Row 2 Source Selection: %s\n", row2_source_select_names[curData->row2_source_select]);
                    continue;
                }
                if (myInstance->tags[row3_source_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_source_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_source_select = (int)JBox_GetNumber(row3_source_select);
                    //WriteDebug("Row 3 Source Selection: %s\n", row3_source_select_names[curData->row3_source_select]);
                    continue;
                }
                if (myInstance->tags[row4_source_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_source_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_source_select = (int)JBox_GetNumber(row4_source_select);
                    //WriteDebug("Row 4 Source Selection: %s\n", row4_source_select_names[curData->row4_source_select]);
                    continue;
                }
                if (myInstance->tags[row5_source_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_source_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_source_select = (int)JBox_GetNumber(row5_source_select);
                    //WriteDebug("Row 5 Source Selection: %s\n", row5_source_select_names[curData->row5_source_select]);
                    continue;
                }
                if (myInstance->tags[row6_source_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_source_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_source_select = (int)JBox_GetNumber(row6_source_select);
                    //WriteDebug("Row 6 Source Selection: %s\n", row6_source_select_names[curData->row6_source_select]);
                    continue;
                }
                if (myInstance->tags[row1_destination1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_destination1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_destination1_amount = (TJBox_Float32)JBox_GetNumber(row1_destination1_amount);
                    //WriteDebug("Row 1 Destination 1 Amount: %f\n", curData->row1_destination1_amount);
                    continue;
                }
                if (myInstance->tags[row2_destination1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_destination1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_destination1_amount = (TJBox_Float32)JBox_GetNumber(row2_destination1_amount);
                    //WriteDebug("Row 2 Destination 1 Amount: %f\n", curData->row2_destination1_amount);
                    continue;
                }
                if (myInstance->tags[row3_destination1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_destination1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_destination1_amount = (TJBox_Float32)JBox_GetNumber(row3_destination1_amount);
                    //WriteDebug("Row 3 Destination 1 Amount: %f\n", curData->row3_destination1_amount);
                    continue;
                }
                if (myInstance->tags[row4_destination1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_destination1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_destination1_amount = (TJBox_Float32)JBox_GetNumber(row4_destination1_amount);
                    //WriteDebug("Row 4 Destination 1 Amount: %f\n", curData->row4_destination1_amount);
                    continue;
                }
                if (myInstance->tags[row5_destination1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_destination1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_destination1_amount = (TJBox_Float32)JBox_GetNumber(row5_destination1_amount);
                    //WriteDebug("Row 5 Destination 1 Amount: %f\n", curData->row5_destination1_amount);
                    continue;
                }
                if (myInstance->tags[row6_destination1_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_destination1_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_destination1_amount = (TJBox_Float32)JBox_GetNumber(row6_destination1_amount);
                    //WriteDebug("Row 6 Destination 1 Amount: %f\n", curData->row6_destination1_amount);
                    continue;
                }
                if (myInstance->tags[row1_destination1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_destination1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_destination1_select = (int)JBox_GetNumber(row1_destination1_select);
                    //WriteDebug("Row 1 Destination 1 Selection: %s\n", row1_destination1_select_names[curData->row1_destination1_select]);
                    continue;
                }
                if (myInstance->tags[row2_destination1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_destination1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_destination1_select = (int)JBox_GetNumber(row2_destination1_select);
                    //WriteDebug("Row 2 Destination 1 Selection: %d\n", curData->row2_destination1_select);
                    continue;
                }
                if (myInstance->tags[row3_destination1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_destination1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_destination1_select = (int)JBox_GetNumber(row3_destination1_select);
                    //WriteDebug("Row 3 Destination 1 Selection: %d\n", curData->row3_destination1_select);
                    continue;
                }
                if (myInstance->tags[row4_destination1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_destination1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_destination1_select = (int)JBox_GetNumber(row4_destination1_select);
                    //WriteDebug("Row 4 Destination 1 Selection: %d\n", curData->row4_destination1_select);
                    continue;
                }
                if (myInstance->tags[row5_destination1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_destination1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_destination1_select = (int)JBox_GetNumber(row5_destination1_select);
                    //WriteDebug("Row 5 Destination 1 Selection: %d\n", curData->row5_destination1_select);
                    continue;
                }
                if (myInstance->tags[row6_destination1_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_destination1_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_destination1_select = (int)JBox_GetNumber(row6_destination1_select);
                    //WriteDebug("Row 6 Destination 1 Selection: %d\n", curData->row6_destination1_select);
                    continue;
                }
                if (myInstance->tags[drag_select_row_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value drag_select_row = iPropertyDiffs[i].fCurrentValue;
                    curData->drag_select_row = (int)JBox_GetNumber(drag_select_row);
                    //WriteDebug("Drag Selection Row: %d\n", curData->drag_select_row);
                    continue;
                }
                if (myInstance->tags[drag_select_dest_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value drag_select_dest = iPropertyDiffs[i].fCurrentValue;
                    curData->drag_select_dest = (int)JBox_GetNumber(drag_select_dest);
                    //WriteDebug("Drag Selection Destination: %d\n", curData->drag_select_dest);
                    continue;
                }
                if (myInstance->tags[row1_destination2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_destination2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_destination2_amount = (TJBox_Float32)JBox_GetNumber(row1_destination2_amount);
                    //WriteDebug("Row 1 Destination 2 Amount: %f\n", curData->row1_destination2_amount);
                    continue;
                }
                if (myInstance->tags[row2_destination2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_destination2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_destination2_amount = (TJBox_Float32)JBox_GetNumber(row2_destination2_amount);
                    //WriteDebug("Row 2 Destination 2 Amount: %f\n", curData->row2_destination2_amount);
                    continue;
                }
                if (myInstance->tags[row3_destination2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_destination2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_destination2_amount = (TJBox_Float32)JBox_GetNumber(row3_destination2_amount);
                    //WriteDebug("Row 3 Destination 2 Amount: %f\n", curData->row3_destination2_amount);
                    continue;
                }
                if (myInstance->tags[row4_destination2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_destination2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_destination2_amount = (TJBox_Float32)JBox_GetNumber(row4_destination2_amount);
                    //WriteDebug("Row 4 Destination 2 Amount: %f\n", curData->row4_destination2_amount);
                    continue;
                }
                if (myInstance->tags[row5_destination2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_destination2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_destination2_amount = (TJBox_Float32)JBox_GetNumber(row5_destination2_amount);
                    //WriteDebug("Row 5 Destination 2 Amount: %f\n", curData->row5_destination2_amount);
                    continue;
                }
                if (myInstance->tags[row6_destination2_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_destination2_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_destination2_amount = (TJBox_Float32)JBox_GetNumber(row6_destination2_amount);
                    //WriteDebug("Row 6 Destination 2 Amount: %f\n", curData->row6_destination2_amount);
                    continue;
                }
                if (myInstance->tags[row1_destination2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_destination2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_destination2_select = (int)JBox_GetNumber(row1_destination2_select);
                    //WriteDebug("Row 1 Destination 2 Selection: %d\n", curData->row1_destination2_select);
                    continue;
                }
                if (myInstance->tags[row2_destination2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_destination2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_destination2_select = (int)JBox_GetNumber(row2_destination2_select);
                    //WriteDebug("Row 2 Destination 2 Selection: %d\n", curData->row2_destination2_select);
                    continue;
                }
                if (myInstance->tags[row3_destination2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_destination2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_destination2_select = (int)JBox_GetNumber(row3_destination2_select);
                    //WriteDebug("Row 3 Destination 2 Selection: %d\n", curData->row3_destination2_select);
                    continue;
                }
                if (myInstance->tags[row4_destination2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_destination2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_destination2_select = (int)JBox_GetNumber(row4_destination2_select);
                    //WriteDebug("Row 4 Destination 2 Selection: %d\n", curData->row4_destination2_select);
                    continue;
                }
                if (myInstance->tags[row5_destination2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_destination2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_destination2_select = (int)JBox_GetNumber(row5_destination2_select);
                    //WriteDebug("Row 5 Destination 2 Selection: %d\n", curData->row5_destination2_select);
                    continue;
                }
                if (myInstance->tags[row6_destination2_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_destination2_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_destination2_select = (int)JBox_GetNumber(row6_destination2_select);
                    //WriteDebug("Row 6 Destination 2 Selection: %d\n", curData->row6_destination2_select);
                    continue;
                }
                if (myInstance->tags[row1_destination3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_destination3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_destination3_amount = (TJBox_Float32)JBox_GetNumber(row1_destination3_amount);
                    //WriteDebug("Row 1 Destination 3 Amount: %f\n", curData->row1_destination3_amount);
                    continue;
                }
                if (myInstance->tags[row2_destination3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_destination3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_destination3_amount = (TJBox_Float32)JBox_GetNumber(row2_destination3_amount);
                    //WriteDebug("Row 2 Destination 3 Amount: %f\n", curData->row2_destination3_amount);
                    continue;
                }
                if (myInstance->tags[row3_destination3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_destination3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_destination3_amount = (TJBox_Float32)JBox_GetNumber(row3_destination3_amount);
                    //WriteDebug("Row 3 Destination 3 Amount: %f\n", curData->row3_destination3_amount);
                    continue;
                }
                if (myInstance->tags[row4_destination3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_destination3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_destination3_amount = (TJBox_Float32)JBox_GetNumber(row4_destination3_amount);
                    //WriteDebug("Row 4 Destination 3 Amount: %f\n", curData->row4_destination3_amount);
                    continue;
                }
                if (myInstance->tags[row5_destination3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_destination3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_destination3_amount = (TJBox_Float32)JBox_GetNumber(row5_destination3_amount);
                    //WriteDebug("Row 5 Destination 3 Amount: %f\n", curData->row5_destination3_amount);
                    continue;
                }
                if (myInstance->tags[row6_destination3_amount_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_destination3_amount = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_destination3_amount = (TJBox_Float32)JBox_GetNumber(row6_destination3_amount);
                    //WriteDebug("Row 6 Destination 3 Amount: %f\n", curData->row6_destination3_amount);
                    continue;
                }
                if (myInstance->tags[row1_destination3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row1_destination3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row1_destination3_select = (int)JBox_GetNumber(row1_destination3_select);
                    //WriteDebug("Row 1 Destination 3 Selection: %d\n", curData->row1_destination3_select);
                    continue;
                }
                if (myInstance->tags[row2_destination3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row2_destination3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row2_destination3_select = (int)JBox_GetNumber(row2_destination3_select);
                    //WriteDebug("Row 2 Destination 3 Selection: %d\n", curData->row2_destination3_select);
                    continue;
                }
                if (myInstance->tags[row3_destination3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row3_destination3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row3_destination3_select = (int)JBox_GetNumber(row3_destination3_select);
                    //WriteDebug("Row 3 Destination 3 Selection: %d\n", curData->row3_destination3_select);
                    continue;
                }
                if (myInstance->tags[row4_destination3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row4_destination3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row4_destination3_select = (int)JBox_GetNumber(row4_destination3_select);
                    //WriteDebug("Row 4 Destination 3 Selection: %d\n", curData->row4_destination3_select);
                    continue;
                }
                if (myInstance->tags[row5_destination3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row5_destination3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row5_destination3_select = (int)JBox_GetNumber(row5_destination3_select);
                    //WriteDebug("Row 5 Destination 3 Selection: %d\n", curData->row5_destination3_select);
                    continue;
                }
                if (myInstance->tags[row6_destination3_select_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value row6_destination3_select = iPropertyDiffs[i].fCurrentValue;
                    curData->row6_destination3_select = (int)JBox_GetNumber(row6_destination3_select);
                    //WriteDebug("Row 6 Destination 3 Selection: %d\n", curData->row6_destination3_select);
                    continue;
                }
                if (myInstance->tags[osc1_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[osc1_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[osc1_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[osc2_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[osc2_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[osc2_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[osc3_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[osc3_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[osc3_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[osc4_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[osc4_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[osc4_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[lfo_sample_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[lfo_native_object_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[lfo_native_object_index] = true;
                    continue;
                }
                if (myInstance->tags[user_samples_0_item_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[user_samples_1_item_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[user_samples_2_item_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[user_samples_3_item_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[user_sample_native_object_osc1_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[user_sample_native_object_osc2_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[user_sample_native_object_osc3_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[user_sample_native_object_osc4_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    continue;
                }
                if (myInstance->tags[mod_env12_native_object_morph_off_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env12_native_object_morph_off_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env12_native_object_morph_fade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env12_native_object_morph_fade_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env12_native_object_morph_spec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env12_native_object_morph_spec_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env23_native_object_morph_off_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env23_native_object_morph_off_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env23_native_object_morph_fade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env23_native_object_morph_fade_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env23_native_object_morph_spec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env23_native_object_morph_spec_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env123_native_object_morph_off_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env123_native_object_morph_off_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env123_native_object_morph_fade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env123_native_object_morph_fade_index] = true;
                    continue;
                }
                if (myInstance->tags[mod_env123_native_object_morph_spec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[mod_env123_native_object_morph_spec_index] = true;
                    continue;
                }
                if (myInstance->tags[amp_env12_native_object_morph_off_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[amp_env12_native_object_morph_off_index] = true;
                    continue;
                }
                if (myInstance->tags[amp_env12_native_object_morph_fade_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[amp_env12_native_object_morph_fade_index] = true;
                    continue;
                }
                if (myInstance->tags[amp_env12_native_object_morph_spec_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    curData->changes[amp_env12_native_object_morph_spec_index] = true;
                    continue;
                }
                if (myInstance->tags[oversampling_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value oversampling = iPropertyDiffs[i].fCurrentValue;
                    curData->oversampling = (int)JBox_GetNumber(oversampling);
                    //WriteDebug("Oversampling: %s\n", oversampling_names[curData->oversampling]);
                    continue;
                }
                if (myInstance->tags[version_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value version = iPropertyDiffs[i].fCurrentValue;
                    curData->version = (int)JBox_GetNumber(version);
                    //WriteDebug("Version: %s\n", version_names[curData->version]);
                    continue;
                }
                if (myInstance->tags[table_size_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value table_size = iPropertyDiffs[i].fCurrentValue;
                    curData->table_size = (int)JBox_GetNumber(table_size);
                    //WriteDebug("Wavetable CPU Usage: %s\n", table_size_names[curData->table_size]);
                    continue;
                }
                if (myInstance->tags[filter_oversampling_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value filter_oversampling = iPropertyDiffs[i].fCurrentValue;
                    curData->filter_oversampling = (int)JBox_GetNumber(filter_oversampling);
                    //WriteDebug("Filter CPU Usage: %s\n", filter_oversampling_names[curData->filter_oversampling]);
                    continue;
                }
                if (myInstance->tags[distortion_oversampling_index] == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value distortion_oversampling = iPropertyDiffs[i].fCurrentValue;
                    curData->distortion_oversampling = (int)JBox_GetNumber(distortion_oversampling);
                    //WriteDebug("Distortion CPU Usage: %s\n", distortion_oversampling_names[curData->distortion_oversampling]);
                    continue;
                }
            }
            // update environment
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/environment")) {
                if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                    curData->master_tune = (int)JBox_GetNumber(master_tune);
                    curData->master_tune_value = 440*powf(2, curData->master_tune/1200.0f);
                    //WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
                    continue;
                }
                if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                    curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                    //WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
                    continue;
                }
                if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                    //WriteDebug("Instance ID!\n");
                    continue;
                }
            }
            // update transport
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/transport")) {
                if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                    TJBox_Float32 play_pos = (TJBox_Float32)JBox_GetNumber(value);
                    curData->play_pos = play_pos;
                    curDSP->transport(play_pos);
                    play_pos_updated = true;
                    continue;
                }
                if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                    TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                    curData->tempo = (TJBox_Float32)JBox_GetNumber(tempo);
                    //WriteDebug("Tempo: %f\n", curData->tempo);
                    continue;
                }
                if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                    curDSP->reset();
                    continue;
                }
            }
            if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_l");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    //WriteDebug("Audio Input Left Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_l_buffer = value;
                    myBuffers->audio_in_l_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_r");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    //WriteDebug("Audio Input Right Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_in_r_buffer = value;
                    myBuffers->audio_in_r_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/sidechain_in_l");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    //WriteDebug("Sidechain Input Left Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->sidechain_in_l_buffer = value;
                    myBuffers->sidechain_in_l_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/sidechain_in_r");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    //WriteDebug("Sidechain Input Right Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->sidechain_in_r_buffer = value;
                    myBuffers->sidechain_in_r_sample_count = (int)info.fSampleCount;
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_l");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_l_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_l_connected = JBox_GetBoolean(audio_in_l_connected) != 0;
                    //WriteDebug("Audio Input Left Connected: %s\n", bool_names[curData->audio_in_l_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_r");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_r_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_r_connected = JBox_GetBoolean(audio_in_r_connected) != 0;
                    //WriteDebug("Audio Input Right Connected: %s\n", bool_names[curData->audio_in_r_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/sidechain_in_l");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value sidechain_in_l_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->sidechain_in_l_connected = JBox_GetBoolean(sidechain_in_l_connected) != 0;
                    //WriteDebug("Sidechain Input Left Connected: %s\n", bool_names[curData->sidechain_in_l_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/sidechain_in_r");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value sidechain_in_r_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->sidechain_in_r_connected = JBox_GetBoolean(sidechain_in_r_connected) != 0;
                    //WriteDebug("Sidechain Input Right Connected: %s\n", bool_names[curData->sidechain_in_r_connected]);
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_l");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    //WriteDebug("Audio Output Left Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_l_buffer = value;
                    myBuffers->audio_out_l_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_r");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    //WriteDebug("Audio Output Right Buffer! %d samples\n", (int)info.fSampleCount);
                    myBuffers->audio_out_r_buffer = value;
                    myBuffers->audio_out_r_sample_count = (int)info.fSampleCount;
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_l");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_l_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_l_connected = JBox_GetBoolean(audio_out_l_connected) != 0;
                    //WriteDebug("Audio Output Left Connected: %s\n", bool_names[curData->audio_out_l_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_r");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_r_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_r_connected = JBox_GetBoolean(audio_out_r_connected) != 0;
                    //WriteDebug("Audio Output Right Connected: %s\n", bool_names[curData->audio_out_r_connected]);
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_l");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("Audio Output Left DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_r");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("Audio Output Right DSP Latency!\n");
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_value = (TJBox_Float32)JBox_GetNumber(cv_in_gate_value);
                    if (curData->cv_in_gate_value > 1.0) curData->cv_in_gate_value = 1.0;
                    if (curData->cv_in_gate_value < -1.0) curData->cv_in_gate_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_value = (TJBox_Float32)JBox_GetNumber(cv_in_note_value);
                    if (curData->cv_in_note_value > 1.0) curData->cv_in_note_value = 1.0;
                    if (curData->cv_in_note_value < -1.0) curData->cv_in_note_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pw_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pw_value = (TJBox_Float32)JBox_GetNumber(cv_in_pw_value);
                    if (curData->cv_in_pw_value > 1.0) curData->cv_in_pw_value = 1.0;
                    if (curData->cv_in_pw_value < -1.0) curData->cv_in_pw_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_value = (TJBox_Float32)JBox_GetNumber(cv_in_mw_value);
                    if (curData->cv_in_mw_value > 1.0) curData->cv_in_mw_value = 1.0;
                    if (curData->cv_in_mw_value < -1.0) curData->cv_in_mw_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_at");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_at_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_at_value = (TJBox_Float32)JBox_GetNumber(cv_in_at_value);
                    if (curData->cv_in_at_value > 1.0) curData->cv_in_at_value = 1.0;
                    if (curData->cv_in_at_value < -1.0) curData->cv_in_at_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sust");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sust_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sust_value = (TJBox_Float32)JBox_GetNumber(cv_in_sust_value);
                    if (curData->cv_in_sust_value > 1.0) curData->cv_in_sust_value = 1.0;
                    if (curData->cv_in_sust_value < -1.0) curData->cv_in_sust_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_value = (TJBox_Float32)JBox_GetNumber(cv_in_pitch_value);
                    if (curData->cv_in_pitch_value > 1.0) curData->cv_in_pitch_value = 1.0;
                    if (curData->cv_in_pitch_value < -1.0) curData->cv_in_pitch_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pan_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pan_value = (TJBox_Float32)JBox_GetNumber(cv_in_pan_value);
                    if (curData->cv_in_pan_value > 1.0) curData->cv_in_pan_value = 1.0;
                    if (curData->cv_in_pan_value < -1.0) curData->cv_in_pan_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_value = (TJBox_Float32)JBox_GetNumber(cv_in_amp_value);
                    if (curData->cv_in_amp_value > 1.0) curData->cv_in_amp_value = 1.0;
                    if (curData->cv_in_amp_value < -1.0) curData->cv_in_amp_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_1_value);
                    if (curData->cv_in_1_value > 1.0) curData->cv_in_1_value = 1.0;
                    if (curData->cv_in_1_value < -1.0) curData->cv_in_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_2_value);
                    if (curData->cv_in_2_value > 1.0) curData->cv_in_2_value = 1.0;
                    if (curData->cv_in_2_value < -1.0) curData->cv_in_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_3_value = (TJBox_Float32)JBox_GetNumber(cv_in_3_value);
                    if (curData->cv_in_3_value > 1.0) curData->cv_in_3_value = 1.0;
                    if (curData->cv_in_3_value < -1.0) curData->cv_in_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_freq");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_freq_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_freq_value = (TJBox_Float32)JBox_GetNumber(cv_in_freq_value);
                    if (curData->cv_in_freq_value > 1.0) curData->cv_in_freq_value = 1.0;
                    if (curData->cv_in_freq_value < -1.0) curData->cv_in_freq_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_freq_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_freq_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_freq_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_freq_1_value);
                    if (curData->cv_in_freq_1_value > 1.0) curData->cv_in_freq_1_value = 1.0;
                    if (curData->cv_in_freq_1_value < -1.0) curData->cv_in_freq_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_freq_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_freq_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_freq_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_freq_2_value);
                    if (curData->cv_in_freq_2_value > 1.0) curData->cv_in_freq_2_value = 1.0;
                    if (curData->cv_in_freq_2_value < -1.0) curData->cv_in_freq_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_res");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_res_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_res_value = (TJBox_Float32)JBox_GetNumber(cv_in_res_value);
                    if (curData->cv_in_res_value > 1.0) curData->cv_in_res_value = 1.0;
                    if (curData->cv_in_res_value < -1.0) curData->cv_in_res_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_res_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_res_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_res_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_res_1_value);
                    if (curData->cv_in_res_1_value > 1.0) curData->cv_in_res_1_value = 1.0;
                    if (curData->cv_in_res_1_value < -1.0) curData->cv_in_res_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_res_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_res_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_res_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_res_2_value);
                    if (curData->cv_in_res_2_value > 1.0) curData->cv_in_res_2_value = 1.0;
                    if (curData->cv_in_res_2_value < -1.0) curData->cv_in_res_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_pitch_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_pitch_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_pitch_value);
                    if (curData->cv_in_osc1_pitch_value > 1.0) curData->cv_in_osc1_pitch_value = 1.0;
                    if (curData->cv_in_osc1_pitch_value < -1.0) curData->cv_in_osc1_pitch_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_position_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_position_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_position_value);
                    if (curData->cv_in_osc1_position_value > 1.0) curData->cv_in_osc1_position_value = 1.0;
                    if (curData->cv_in_osc1_position_value < -1.0) curData->cv_in_osc1_position_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_mod_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_mod_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_mod_1_value);
                    if (curData->cv_in_osc1_mod_1_value > 1.0) curData->cv_in_osc1_mod_1_value = 1.0;
                    if (curData->cv_in_osc1_mod_1_value < -1.0) curData->cv_in_osc1_mod_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_mod_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_mod_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_mod_2_value);
                    if (curData->cv_in_osc1_mod_2_value > 1.0) curData->cv_in_osc1_mod_2_value = 1.0;
                    if (curData->cv_in_osc1_mod_2_value < -1.0) curData->cv_in_osc1_mod_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_mod_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_mod_3_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc1_mod_3_value);
                    if (curData->cv_in_osc1_mod_3_value > 1.0) curData->cv_in_osc1_mod_3_value = 1.0;
                    if (curData->cv_in_osc1_mod_3_value < -1.0) curData->cv_in_osc1_mod_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_pitch_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_pitch_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_pitch_value);
                    if (curData->cv_in_osc2_pitch_value > 1.0) curData->cv_in_osc2_pitch_value = 1.0;
                    if (curData->cv_in_osc2_pitch_value < -1.0) curData->cv_in_osc2_pitch_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_position_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_position_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_position_value);
                    if (curData->cv_in_osc2_position_value > 1.0) curData->cv_in_osc2_position_value = 1.0;
                    if (curData->cv_in_osc2_position_value < -1.0) curData->cv_in_osc2_position_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_mod_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_mod_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_mod_1_value);
                    if (curData->cv_in_osc2_mod_1_value > 1.0) curData->cv_in_osc2_mod_1_value = 1.0;
                    if (curData->cv_in_osc2_mod_1_value < -1.0) curData->cv_in_osc2_mod_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_mod_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_mod_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_mod_2_value);
                    if (curData->cv_in_osc2_mod_2_value > 1.0) curData->cv_in_osc2_mod_2_value = 1.0;
                    if (curData->cv_in_osc2_mod_2_value < -1.0) curData->cv_in_osc2_mod_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_mod_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_mod_3_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc2_mod_3_value);
                    if (curData->cv_in_osc2_mod_3_value > 1.0) curData->cv_in_osc2_mod_3_value = 1.0;
                    if (curData->cv_in_osc2_mod_3_value < -1.0) curData->cv_in_osc2_mod_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_pitch_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_pitch_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_pitch_value);
                    if (curData->cv_in_osc3_pitch_value > 1.0) curData->cv_in_osc3_pitch_value = 1.0;
                    if (curData->cv_in_osc3_pitch_value < -1.0) curData->cv_in_osc3_pitch_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_position_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_position_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_position_value);
                    if (curData->cv_in_osc3_position_value > 1.0) curData->cv_in_osc3_position_value = 1.0;
                    if (curData->cv_in_osc3_position_value < -1.0) curData->cv_in_osc3_position_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_mod_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_mod_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_mod_1_value);
                    if (curData->cv_in_osc3_mod_1_value > 1.0) curData->cv_in_osc3_mod_1_value = 1.0;
                    if (curData->cv_in_osc3_mod_1_value < -1.0) curData->cv_in_osc3_mod_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_mod_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_mod_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_mod_2_value);
                    if (curData->cv_in_osc3_mod_2_value > 1.0) curData->cv_in_osc3_mod_2_value = 1.0;
                    if (curData->cv_in_osc3_mod_2_value < -1.0) curData->cv_in_osc3_mod_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_mod_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_mod_3_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc3_mod_3_value);
                    if (curData->cv_in_osc3_mod_3_value > 1.0) curData->cv_in_osc3_mod_3_value = 1.0;
                    if (curData->cv_in_osc3_mod_3_value < -1.0) curData->cv_in_osc3_mod_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_pitch_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_pitch_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc4_pitch_value);
                    if (curData->cv_in_osc4_pitch_value > 1.0) curData->cv_in_osc4_pitch_value = 1.0;
                    if (curData->cv_in_osc4_pitch_value < -1.0) curData->cv_in_osc4_pitch_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_position_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_position_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc4_position_value);
                    if (curData->cv_in_osc4_position_value > 1.0) curData->cv_in_osc4_position_value = 1.0;
                    if (curData->cv_in_osc4_position_value < -1.0) curData->cv_in_osc4_position_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_mod_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_mod_1_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc4_mod_1_value);
                    if (curData->cv_in_osc4_mod_1_value > 1.0) curData->cv_in_osc4_mod_1_value = 1.0;
                    if (curData->cv_in_osc4_mod_1_value < -1.0) curData->cv_in_osc4_mod_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_mod_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_mod_2_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc4_mod_2_value);
                    if (curData->cv_in_osc4_mod_2_value > 1.0) curData->cv_in_osc4_mod_2_value = 1.0;
                    if (curData->cv_in_osc4_mod_2_value < -1.0) curData->cv_in_osc4_mod_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_mod_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_mod_3_value = (TJBox_Float32)JBox_GetNumber(cv_in_osc4_mod_3_value);
                    if (curData->cv_in_osc4_mod_3_value > 1.0) curData->cv_in_osc4_mod_3_value = 1.0;
                    if (curData->cv_in_osc4_mod_3_value < -1.0) curData->cv_in_osc4_mod_3_value = -1.0;
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_connected = JBox_GetBoolean(cv_in_gate_connected) != 0;
                    //WriteDebug("CV Input Gate Connected: %s\n", bool_names[curData->cv_in_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_connected = JBox_GetBoolean(cv_in_note_connected) != 0;
                    //WriteDebug("CV Input Note Connected: %s\n", bool_names[curData->cv_in_note_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pw_connected = JBox_GetBoolean(cv_in_pw_connected) != 0;
                    //WriteDebug("CV Input Pitch Bend Connected: %s\n", bool_names[curData->cv_in_pw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_mw");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_mw_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_mw_connected = JBox_GetBoolean(cv_in_mw_connected) != 0;
                    //WriteDebug("CV Input Mod Wheel Connected: %s\n", bool_names[curData->cv_in_mw_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_at");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_at_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_at_connected = JBox_GetBoolean(cv_in_at_connected) != 0;
                    //WriteDebug("CV Input Aftertouch Connected: %s\n", bool_names[curData->cv_in_at_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_sust");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_sust_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_sust_connected = JBox_GetBoolean(cv_in_sust_connected) != 0;
                    //WriteDebug("CV Input Sustain Pedal Connected: %s\n", bool_names[curData->cv_in_sust_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_connected = JBox_GetBoolean(cv_in_pitch_connected) != 0;
                    //WriteDebug("CV Input Pitch Connected: %s\n", bool_names[curData->cv_in_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pan");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pan_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pan_connected = JBox_GetBoolean(cv_in_pan_connected) != 0;
                    //WriteDebug("CV Input Pan Connected: %s\n", bool_names[curData->cv_in_pan_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_connected = JBox_GetBoolean(cv_in_amp_connected) != 0;
                    //WriteDebug("CV Input Amp Connected: %s\n", bool_names[curData->cv_in_amp_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_1_connected = JBox_GetBoolean(cv_in_1_connected) != 0;
                    //WriteDebug("CV Input 1 Connected: %s\n", bool_names[curData->cv_in_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_2_connected = JBox_GetBoolean(cv_in_2_connected) != 0;
                    //WriteDebug("CV Input 2 Connected: %s\n", bool_names[curData->cv_in_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_3_connected = JBox_GetBoolean(cv_in_3_connected) != 0;
                    //WriteDebug("CV Input 3 Connected: %s\n", bool_names[curData->cv_in_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_freq");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_freq_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_freq_connected = JBox_GetBoolean(cv_in_freq_connected) != 0;
                    //WriteDebug("CV Input Cutoff Connected: %s\n", bool_names[curData->cv_in_freq_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_freq_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_freq_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_freq_1_connected = JBox_GetBoolean(cv_in_freq_1_connected) != 0;
                    //WriteDebug("CV Input Cutoff 1 Connected: %s\n", bool_names[curData->cv_in_freq_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_freq_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_freq_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_freq_2_connected = JBox_GetBoolean(cv_in_freq_2_connected) != 0;
                    //WriteDebug("CV Input Cutoff 2 Connected: %s\n", bool_names[curData->cv_in_freq_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_res");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_res_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_res_connected = JBox_GetBoolean(cv_in_res_connected) != 0;
                    //WriteDebug("CV Input Resonance Connected: %s\n", bool_names[curData->cv_in_res_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_res_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_res_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_res_1_connected = JBox_GetBoolean(cv_in_res_1_connected) != 0;
                    //WriteDebug("CV Input Resonance 1 Connected: %s\n", bool_names[curData->cv_in_res_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_res_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_res_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_res_2_connected = JBox_GetBoolean(cv_in_res_2_connected) != 0;
                    //WriteDebug("CV Input Cutoff 2 Connected: %s\n", bool_names[curData->cv_in_res_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_pitch_connected = JBox_GetBoolean(cv_in_osc1_pitch_connected) != 0;
                    //WriteDebug("CV Input Oscillator 1 Pitch Connected: %s\n", bool_names[curData->cv_in_osc1_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_position_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_position_connected = JBox_GetBoolean(cv_in_osc1_position_connected) != 0;
                    //WriteDebug("CV Input Oscillator 1 Wavetable Position Connected: %s\n", bool_names[curData->cv_in_osc1_position_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_mod_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_mod_1_connected = JBox_GetBoolean(cv_in_osc1_mod_1_connected) != 0;
                    //WriteDebug("CV Input Oscillator 1 Mod 1 Amount Connected: %s\n", bool_names[curData->cv_in_osc1_mod_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_mod_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_mod_2_connected = JBox_GetBoolean(cv_in_osc1_mod_2_connected) != 0;
                    //WriteDebug("CV Input Oscillator 1 Mod 2 Amount Connected: %s\n", bool_names[curData->cv_in_osc1_mod_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc1_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc1_mod_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc1_mod_3_connected = JBox_GetBoolean(cv_in_osc1_mod_3_connected) != 0;
                    //WriteDebug("CV Input Oscillator 1 Mod 3 Amount Connected: %s\n", bool_names[curData->cv_in_osc1_mod_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_pitch_connected = JBox_GetBoolean(cv_in_osc2_pitch_connected) != 0;
                    //WriteDebug("CV Input Oscillator 2 Pitch Connected: %s\n", bool_names[curData->cv_in_osc2_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_position_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_position_connected = JBox_GetBoolean(cv_in_osc2_position_connected) != 0;
                    //WriteDebug("CV Input Oscillator 2 Wavetable Position Connected: %s\n", bool_names[curData->cv_in_osc2_position_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_mod_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_mod_1_connected = JBox_GetBoolean(cv_in_osc2_mod_1_connected) != 0;
                    //WriteDebug("CV Input Oscillator 2 Mod 1 Amount Connected: %s\n", bool_names[curData->cv_in_osc2_mod_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_mod_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_mod_2_connected = JBox_GetBoolean(cv_in_osc2_mod_2_connected) != 0;
                    //WriteDebug("CV Input Oscillator 2 Mod 2 Amount Connected: %s\n", bool_names[curData->cv_in_osc2_mod_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc2_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc2_mod_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc2_mod_3_connected = JBox_GetBoolean(cv_in_osc2_mod_3_connected) != 0;
                    //WriteDebug("CV Input Oscillator 2 Mod 3 Amount Connected: %s\n", bool_names[curData->cv_in_osc2_mod_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_pitch_connected = JBox_GetBoolean(cv_in_osc3_pitch_connected) != 0;
                    //WriteDebug("CV Input Oscillator 3 Pitch Connected: %s\n", bool_names[curData->cv_in_osc3_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_position_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_position_connected = JBox_GetBoolean(cv_in_osc3_position_connected) != 0;
                    //WriteDebug("CV Input Oscillator 3 Wavetable Position Connected: %s\n", bool_names[curData->cv_in_osc3_position_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_mod_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_mod_1_connected = JBox_GetBoolean(cv_in_osc3_mod_1_connected) != 0;
                    //WriteDebug("CV Input Oscillator 3 Mod 1 Amount Connected: %s\n", bool_names[curData->cv_in_osc3_mod_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_mod_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_mod_2_connected = JBox_GetBoolean(cv_in_osc3_mod_2_connected) != 0;
                    //WriteDebug("CV Input Oscillator 3 Mod 2 Amount Connected: %s\n", bool_names[curData->cv_in_osc3_mod_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc3_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc3_mod_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc3_mod_3_connected = JBox_GetBoolean(cv_in_osc3_mod_3_connected) != 0;
                    //WriteDebug("CV Input Oscillator 3 Mod 3 Amount Connected: %s\n", bool_names[curData->cv_in_osc3_mod_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_pitch");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_pitch_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_pitch_connected = JBox_GetBoolean(cv_in_osc4_pitch_connected) != 0;
                    //WriteDebug("CV Input Oscillator 4 Pitch Connected: %s\n", bool_names[curData->cv_in_osc4_pitch_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_position");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_position_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_position_connected = JBox_GetBoolean(cv_in_osc4_position_connected) != 0;
                    //WriteDebug("CV Input Oscillator 4 Wavetable Position Connected: %s\n", bool_names[curData->cv_in_osc4_position_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_mod_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_mod_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_mod_1_connected = JBox_GetBoolean(cv_in_osc4_mod_1_connected) != 0;
                    //WriteDebug("CV Input Oscillator 4 Mod 1 Amount Connected: %s\n", bool_names[curData->cv_in_osc4_mod_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_mod_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_mod_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_mod_2_connected = JBox_GetBoolean(cv_in_osc4_mod_2_connected) != 0;
                    //WriteDebug("CV Input Oscillator 4 Mod 2 Amount Connected: %s\n", bool_names[curData->cv_in_osc4_mod_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_osc4_mod_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_osc4_mod_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_osc4_mod_3_connected = JBox_GetBoolean(cv_in_osc4_mod_3_connected) != 0;
                    //WriteDebug("CV Input Oscillator 4 Mod 3 Amount Connected: %s\n", bool_names[curData->cv_in_osc4_mod_3_connected]);
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Mod 1 Envelope Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Mod 2 Envelope Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Mod 3 Envelope Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Amp 1 Envelope Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Amp 2 Envelope Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut LFO 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut LFO 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut LFO 3 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Sequencer Gate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Sequencer Note Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut CC 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut CC 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut 3 Value!\n");
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mod_env1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mod_env1_connected = JBox_GetBoolean(cv_out_mod_env1_connected) != 0;
                    //WriteDebug("CV Ouptut Mod 1 Envelope Connected: %s\n", bool_names[curData->cv_out_mod_env1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mod_env2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mod_env2_connected = JBox_GetBoolean(cv_out_mod_env2_connected) != 0;
                    //WriteDebug("CV Ouptut Mod 2 Envelope Connected: %s\n", bool_names[curData->cv_out_mod_env2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mod_env3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mod_env3_connected = JBox_GetBoolean(cv_out_mod_env3_connected) != 0;
                    //WriteDebug("CV Ouptut Mod 3 Envelope Connected: %s\n", bool_names[curData->cv_out_mod_env3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_amp_env1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_amp_env1_connected = JBox_GetBoolean(cv_out_amp_env1_connected) != 0;
                    //WriteDebug("CV Ouptut Amp 1 Envelope Connected: %s\n", bool_names[curData->cv_out_amp_env1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_amp_env2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_amp_env2_connected = JBox_GetBoolean(cv_out_amp_env2_connected) != 0;
                    //WriteDebug("CV Ouptut Amp 2 Envelope Connected: %s\n", bool_names[curData->cv_out_amp_env2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_1_connected = JBox_GetBoolean(cv_out_lfo_1_connected) != 0;
                    //WriteDebug("CV Ouptut LFO 1 Connected: %s\n", bool_names[curData->cv_out_lfo_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_2_connected = JBox_GetBoolean(cv_out_lfo_2_connected) != 0;
                    //WriteDebug("CV Ouptut LFO 2 Connected: %s\n", bool_names[curData->cv_out_lfo_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_lfo_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_lfo_3_connected = JBox_GetBoolean(cv_out_lfo_3_connected) != 0;
                    //WriteDebug("CV Ouptut LFO 3 Connected: %s\n", bool_names[curData->cv_out_lfo_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_seq_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_seq_gate_connected = JBox_GetBoolean(cv_out_seq_gate_connected) != 0;
                    //WriteDebug("CV Ouptut Sequencer Gate Connected: %s\n", bool_names[curData->cv_out_seq_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_seq_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_seq_note_connected = JBox_GetBoolean(cv_out_seq_note_connected) != 0;
                    //WriteDebug("CV Ouptut Sequencer Note Connected: %s\n", bool_names[curData->cv_out_seq_note_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_cc1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_cc1_connected = JBox_GetBoolean(cv_out_cc1_connected) != 0;
                    //WriteDebug("CV Ouptut CC 1 Connected: %s\n", bool_names[curData->cv_out_cc1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_cc2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_cc2_connected = JBox_GetBoolean(cv_out_cc2_connected) != 0;
                    //WriteDebug("CV Ouptut CC 2 Connected: %s\n", bool_names[curData->cv_out_cc2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_1_connected = JBox_GetBoolean(cv_out_1_connected) != 0;
                    //WriteDebug("CV Ouptut 1 Connected: %s\n", bool_names[curData->cv_out_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_2_connected = JBox_GetBoolean(cv_out_2_connected) != 0;
                    //WriteDebug("CV Ouptut 2 Connected: %s\n", bool_names[curData->cv_out_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_3_connected = JBox_GetBoolean(cv_out_3_connected) != 0;
                    //WriteDebug("CV Ouptut 3 Connected: %s\n", bool_names[curData->cv_out_3_connected]);
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Mod 1 Envelope DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Mod 2 Envelope DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Mod 3 Envelope DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Amp 1 Envelope DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Amp 2 Envelope DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut LFO 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut LFO 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut LFO 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Sequencer Gate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut Sequencer Note DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut CC 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut CC 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    //WriteDebug("CV Ouptut 3 DSP Latency!\n");
                    continue;
                }
                //WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (strcmp(iPropertyDiffs[i].fPropertyRef.fKey, "devicevisible") == 0) { continue; }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
        curData->pitch_bend_with_cv = curData->pitch_bend;
        curData->mod_wheel_with_cv = curData->mod_wheel;
        curData->aftertouch_with_cv = curData->aftertouch;
        curData->sustain_pedal_with_cv = curData->sustain_pedal;
        curData->osc1_wavetable_position_with_cv = curData->osc1_wavetable_position;
        curData->osc2_wavetable_position_with_cv = curData->osc2_wavetable_position;
        curData->osc3_wavetable_position_with_cv = curData->osc3_wavetable_position;
        curData->osc4_wavetable_position_with_cv = curData->osc4_wavetable_position;
        curData->osc1_mod1_amount_with_cv = curData->osc1_mod1_amount;
        curData->osc2_mod1_amount_with_cv = curData->osc2_mod1_amount;
        curData->osc3_mod1_amount_with_cv = curData->osc3_mod1_amount;
        curData->osc4_mod1_amount_with_cv = curData->osc4_mod1_amount;
        curData->osc1_mod2_amount_with_cv = curData->osc1_mod2_amount;
        curData->osc2_mod2_amount_with_cv = curData->osc2_mod2_amount;
        curData->osc3_mod2_amount_with_cv = curData->osc3_mod2_amount;
        curData->osc4_mod2_amount_with_cv = curData->osc4_mod2_amount;
        curData->osc1_mod3_amount_with_cv = curData->osc1_mod3_amount;
        curData->osc2_mod3_amount_with_cv = curData->osc2_mod3_amount;
        curData->osc3_mod3_amount_with_cv = curData->osc3_mod3_amount;
        curData->osc4_mod3_amount_with_cv = curData->osc4_mod3_amount;
        curData->filter1_frequency_with_cv = curData->filter1_frequency;
        curData->filter1_resonance_with_cv = curData->filter1_resonance;
        curData->filter2_frequency_with_cv = curData->filter2_frequency;
        curData->filter2_resonance_with_cv = curData->filter2_resonance;
        // Apply CV In
        if (curData->cv_in_pw_connected) {
            curData->pitch_bend_with_cv = clip(curData->pitch_bend_with_cv + curData->cv_in_pw_value);
        }
        if (curData->cv_in_mw_connected) {
            curData->mod_wheel_with_cv = clip(curData->mod_wheel_with_cv + curData->cv_in_mw_value);
        }
        if (curData->cv_in_at_connected) {
            curData->aftertouch_with_cv = clip(curData->aftertouch_with_cv + curData->cv_in_at_value);
        }
        if (curData->cv_in_sust_connected) {
            curData->sustain_pedal_with_cv = clip(curData->sustain_pedal_with_cv + curData->cv_in_sust_value);
        }
        if (curData->cv_in_freq_connected) {
            curData->filter1_frequency_with_cv = clip(curData->filter1_frequency_with_cv + curData->cv_in_freq_value);
        }
        if (curData->cv_in_freq_connected) {
            curData->filter2_frequency_with_cv = clip(curData->filter2_frequency_with_cv + curData->cv_in_freq_value);
        }
        if (curData->cv_in_freq_1_connected) {
            curData->filter1_frequency_with_cv = clip(curData->filter1_frequency_with_cv + curData->cv_in_freq_1_value);
        }
        if (curData->cv_in_freq_2_connected) {
            curData->filter2_frequency_with_cv = clip(curData->filter2_frequency_with_cv + curData->cv_in_freq_2_value);
        }
        if (curData->cv_in_res_connected) {
            curData->filter1_resonance_with_cv = clip(curData->filter1_resonance_with_cv + curData->cv_in_res_value);
        }
        if (curData->cv_in_res_connected) {
            curData->filter2_resonance_with_cv = clip(curData->filter2_resonance_with_cv + curData->cv_in_res_value);
        }
        if (curData->cv_in_res_1_connected) {
            curData->filter1_resonance_with_cv = clip(curData->filter1_resonance_with_cv + curData->cv_in_res_1_value);
        }
        if (curData->cv_in_res_2_connected) {
            curData->filter2_resonance_with_cv = clip(curData->filter2_resonance_with_cv + curData->cv_in_res_2_value);
        }
        if (curData->cv_in_osc1_position_connected) {
            if (curData->cv_in_osc1_position_value > 0) {
                curData->osc1_wavetable_position_with_cv += curData->cv_in_osc1_position_value*(1 - curData->osc1_wavetable_position_with_cv);
            }
            else {
                curData->osc1_wavetable_position_with_cv += curData->cv_in_osc1_position_value*curData->osc1_wavetable_position_with_cv;
            }
        }
        if (curData->cv_in_osc1_mod_1_connected) {
            if (curData->cv_in_osc1_mod_1_value > 0) {
                curData->osc1_mod1_amount_with_cv += curData->cv_in_osc1_mod_1_value*(1 - curData->osc1_mod1_amount_with_cv);
            }
            else {
                curData->osc1_mod1_amount_with_cv += curData->cv_in_osc1_mod_1_value*curData->osc1_mod1_amount_with_cv;
            }
        }
        if (curData->cv_in_osc1_mod_2_connected) {
            if (curData->cv_in_osc1_mod_2_value > 0) {
                curData->osc1_mod2_amount_with_cv += curData->cv_in_osc1_mod_2_value*(1 - curData->osc1_mod2_amount_with_cv);
            }
            else {
                curData->osc1_mod2_amount_with_cv += curData->cv_in_osc1_mod_2_value*curData->osc1_mod2_amount_with_cv;
            }
        }
        if (curData->cv_in_osc1_mod_3_connected) {
            if (curData->cv_in_osc1_mod_3_value > 0) {
                curData->osc1_mod3_amount_with_cv += curData->cv_in_osc1_mod_3_value*(1 - curData->osc1_mod3_amount_with_cv);
            }
            else {
                curData->osc1_mod3_amount_with_cv += curData->cv_in_osc1_mod_3_value*curData->osc1_mod3_amount_with_cv;
            }
        }
        if (curData->cv_in_osc2_position_connected) {
            if (curData->cv_in_osc2_position_value > 0) {
                curData->osc2_wavetable_position_with_cv += curData->cv_in_osc2_position_value*(1 - curData->osc2_wavetable_position_with_cv);
            }
            else {
                curData->osc2_wavetable_position_with_cv += curData->cv_in_osc2_position_value*curData->osc2_wavetable_position_with_cv;
            }
        }
        if (curData->cv_in_osc2_mod_1_connected) {
            if (curData->cv_in_osc2_mod_1_value > 0) {
                curData->osc2_mod1_amount_with_cv += curData->cv_in_osc2_mod_1_value*(1 - curData->osc2_mod1_amount_with_cv);
            }
            else {
                curData->osc2_mod1_amount_with_cv += curData->cv_in_osc2_mod_1_value*curData->osc2_mod1_amount_with_cv;
            }
        }
        if (curData->cv_in_osc2_mod_2_connected) {
            if (curData->cv_in_osc2_mod_2_value > 0) {
                curData->osc2_mod2_amount_with_cv += curData->cv_in_osc2_mod_2_value*(1 - curData->osc2_mod2_amount_with_cv);
            }
            else {
                curData->osc2_mod2_amount_with_cv += curData->cv_in_osc2_mod_2_value*curData->osc2_mod2_amount_with_cv;
            }
        }
        if (curData->cv_in_osc2_mod_3_connected) {
            if (curData->cv_in_osc2_mod_3_value > 0) {
                curData->osc2_mod3_amount_with_cv += curData->cv_in_osc2_mod_3_value*(1 - curData->osc2_mod3_amount_with_cv);
            }
            else {
                curData->osc2_mod3_amount_with_cv += curData->cv_in_osc2_mod_3_value*curData->osc2_mod3_amount_with_cv;
            }
        }
        if (curData->cv_in_osc3_position_connected) {
            if (curData->cv_in_osc3_position_value > 0) {
                curData->osc3_wavetable_position_with_cv += curData->cv_in_osc3_position_value*(1 - curData->osc3_wavetable_position_with_cv);
            }
            else {
                curData->osc3_wavetable_position_with_cv += curData->cv_in_osc3_position_value*curData->osc3_wavetable_position_with_cv;
            }
        }
        if (curData->cv_in_osc3_mod_1_connected) {
            if (curData->cv_in_osc3_mod_1_value > 0) {
                curData->osc3_mod1_amount_with_cv += curData->cv_in_osc3_mod_1_value*(1 - curData->osc3_mod1_amount_with_cv);
            }
            else {
                curData->osc3_mod1_amount_with_cv += curData->cv_in_osc3_mod_1_value*curData->osc3_mod1_amount_with_cv;
            }
        }
        if (curData->cv_in_osc3_mod_2_connected) {
            if (curData->cv_in_osc3_mod_2_value > 0) {
                curData->osc3_mod2_amount_with_cv += curData->cv_in_osc3_mod_2_value*(1 - curData->osc3_mod2_amount_with_cv);
            }
            else {
                curData->osc3_mod2_amount_with_cv += curData->cv_in_osc3_mod_2_value*curData->osc3_mod2_amount_with_cv;
            }
        }
        if (curData->cv_in_osc3_mod_3_connected) {
            if (curData->cv_in_osc3_mod_3_value > 0) {
                curData->osc3_mod3_amount_with_cv += curData->cv_in_osc3_mod_3_value*(1 - curData->osc3_mod3_amount_with_cv);
            }
            else {
                curData->osc3_mod3_amount_with_cv += curData->cv_in_osc3_mod_3_value*curData->osc3_mod3_amount_with_cv;
            }
        }
        if (curData->cv_in_osc4_position_connected) {
            if (curData->cv_in_osc4_position_value > 0) {
                curData->osc4_wavetable_position_with_cv += curData->cv_in_osc4_position_value*(1 - curData->osc4_wavetable_position_with_cv);
            }
            else {
                curData->osc4_wavetable_position_with_cv += curData->cv_in_osc4_position_value*curData->osc4_wavetable_position_with_cv;
            }
        }
        if (curData->cv_in_osc4_mod_1_connected) {
            if (curData->cv_in_osc4_mod_1_value > 0) {
                curData->osc4_mod1_amount_with_cv += curData->cv_in_osc4_mod_1_value*(1 - curData->osc4_mod1_amount_with_cv);
            }
            else {
                curData->osc4_mod1_amount_with_cv += curData->cv_in_osc4_mod_1_value*curData->osc4_mod1_amount_with_cv;
            }
        }
        if (curData->cv_in_osc4_mod_2_connected) {
            if (curData->cv_in_osc4_mod_2_value > 0) {
                curData->osc4_mod2_amount_with_cv += curData->cv_in_osc4_mod_2_value*(1 - curData->osc4_mod2_amount_with_cv);
            }
            else {
                curData->osc4_mod2_amount_with_cv += curData->cv_in_osc4_mod_2_value*curData->osc4_mod2_amount_with_cv;
            }
        }
        if (curData->cv_in_osc4_mod_3_connected) {
            if (curData->cv_in_osc4_mod_3_value > 0) {
                curData->osc4_mod3_amount_with_cv += curData->cv_in_osc4_mod_3_value*(1 - curData->osc4_mod3_amount_with_cv);
            }
            else {
                curData->osc4_mod3_amount_with_cv += curData->cv_in_osc4_mod_3_value*curData->osc4_mod3_amount_with_cv;
            }
        }
        // Unfiltered Values
        curData->note_seq_swing_value = 25 + 50*curData->note_seq_swing;
        curData->note_seq_num_steps_value = curData->note_seq_num_steps + 1;
        curData->cc_seq_swing_value = 25 + 50*curData->cc_seq_swing;
        curData->cc_seq_num_steps_value = curData->cc_seq_num_steps + 1;
        curData->cc_seq_cc1_lag_value = 0 + 250*curData->cc_seq_cc1_lag;
        curData->cc_seq_cc2_lag_value = 0 + 250*curData->cc_seq_cc2_lag;
        curData->osc_select_value = curData->osc_select + 0;
        curData->osc1_wavetable_select_value = curData->osc1_wavetable_select + 1;
        curData->osc2_wavetable_select_value = curData->osc2_wavetable_select + 1;
        curData->osc3_wavetable_select_value = curData->osc3_wavetable_select + 1;
        curData->osc4_wavetable_select_value = curData->osc4_wavetable_select + 1;
        curData->osc1_random_value = 0 + 100*curData->osc1_random;
        curData->osc2_random_value = 0 + 100*curData->osc2_random;
        curData->osc3_random_value = 0 + 100*curData->osc3_random;
        curData->osc4_random_value = 0 + 100*curData->osc4_random;
        curData->osc1_kbd_value = 0 + 100*curData->osc1_kbd;
        curData->osc2_kbd_value = 0 + 100*curData->osc2_kbd;
        curData->osc3_kbd_value = 0 + 100*curData->osc3_kbd;
        curData->osc4_kbd_value = 0 + 100*curData->osc4_kbd;
        curData->osc1_drift_value = 0 + 100*curData->osc1_drift;
        curData->osc2_drift_value = 0 + 100*curData->osc2_drift;
        curData->osc3_drift_value = 0 + 100*curData->osc3_drift;
        curData->osc4_drift_value = 0 + 100*curData->osc4_drift;
        curData->osc1_octave_value = curData->osc1_octave + -3;
        curData->osc2_octave_value = curData->osc2_octave + -3;
        curData->osc3_octave_value = curData->osc3_octave + -3;
        curData->osc4_octave_value = curData->osc4_octave + -3;
        curData->osc1_semi_value = curData->osc1_semi + -11;
        curData->osc2_semi_value = curData->osc2_semi + -11;
        curData->osc3_semi_value = curData->osc3_semi + -11;
        curData->osc4_semi_value = curData->osc4_semi + -11;
        curData->osc1_fine_value = -0.5f + 1*curData->osc1_fine;
        curData->osc2_fine_value = -0.5f + 1*curData->osc2_fine;
        curData->osc3_fine_value = -0.5f + 1*curData->osc3_fine;
        curData->osc4_fine_value = -0.5f + 1*curData->osc4_fine;
        curData->osc1_unison_density_value = curData->osc1_unison_density + 1;
        curData->osc2_unison_density_value = curData->osc2_unison_density + 1;
        curData->osc3_unison_density_value = curData->osc3_unison_density + 1;
        curData->osc4_unison_density_value = curData->osc4_unison_density + 1;
        curData->osc1_unison_detune_value = 0 + 100*curData->osc1_unison_detune;
        curData->osc2_unison_detune_value = 0 + 100*curData->osc2_unison_detune;
        curData->osc3_unison_detune_value = 0 + 100*curData->osc3_unison_detune;
        curData->osc4_unison_detune_value = 0 + 100*curData->osc4_unison_detune;
        curData->lfo_select_value = curData->lfo_select + 0;
        curData->lfo1_fade_value = 0 + 5000*curData->lfo1_fade;
        curData->lfo2_fade_value = 0 + 5000*curData->lfo2_fade;
        curData->lfo3_fade_value = 0 + 5000*curData->lfo3_fade;
        curData->lfo1_lag_value = 0 + 250*curData->lfo1_lag;
        curData->lfo2_lag_value = 0 + 250*curData->lfo2_lag;
        curData->lfo3_lag_value = 0 + 250*curData->lfo3_lag;
        curData->lfo1_waveform_value = curData->lfo1_waveform + 0;
        curData->lfo2_waveform_value = curData->lfo2_waveform + 0;
        curData->lfo3_waveform_value = curData->lfo3_waveform + 0;
        curData->mod_env_select_value = curData->mod_env_select + 0;
        curData->mod_env1_loop_start_value = curData->mod_env1_loop_start + 0;
        curData->mod_env1_loop_end_value = curData->mod_env1_loop_end + 1;
        curData->mod_env2_loop_start_value = curData->mod_env2_loop_start + 0;
        curData->mod_env2_loop_end_value = curData->mod_env2_loop_end + 1;
        curData->mod_env3_loop_start_value = curData->mod_env3_loop_start + 0;
        curData->mod_env3_loop_end_value = curData->mod_env3_loop_end + 1;
        curData->mod_env1_draw_loop_start_value = curData->mod_env1_draw_loop_start + 0;
        curData->mod_env1_draw_loop_end_value = curData->mod_env1_draw_loop_end + 1;
        curData->mod_env1_draw_sustain_stage_value = curData->mod_env1_draw_sustain_stage + 0;
        curData->mod_env2_draw_loop_start_value = curData->mod_env2_draw_loop_start + 0;
        curData->mod_env2_draw_loop_end_value = curData->mod_env2_draw_loop_end + 1;
        curData->mod_env2_draw_sustain_stage_value = curData->mod_env2_draw_sustain_stage + 0;
        curData->mod_env3_draw_loop_start_value = curData->mod_env3_draw_loop_start + 0;
        curData->mod_env3_draw_loop_end_value = curData->mod_env3_draw_loop_end + 1;
        curData->mod_env3_draw_sustain_stage_value = curData->mod_env3_draw_sustain_stage + 0;
        curData->mod_env1_level0_value = 0 + 10*curData->mod_env1_level0;
        if (curData->mod_env1_time1_sec != curData->mod_env1_time1_sec_prev) {
            curData->mod_env1_time1_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env1_time1_sec) - 0.001f);
            curData->mod_env1_time1_sec_prev = curData->mod_env1_time1_sec;
        }
        curData->mod_env1_curve1_value = -10 + 20*curData->mod_env1_curve1;
        curData->mod_env1_level1_value = 0 + 10*curData->mod_env1_level1;
        if (curData->mod_env1_time2_sec != curData->mod_env1_time2_sec_prev) {
            curData->mod_env1_time2_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env1_time2_sec) - 0.001f);
            curData->mod_env1_time2_sec_prev = curData->mod_env1_time2_sec;
        }
        curData->mod_env1_curve2_value = -10 + 20*curData->mod_env1_curve2;
        curData->mod_env1_level2_value = 0 + 10*curData->mod_env1_level2;
        if (curData->mod_env1_time3_sec != curData->mod_env1_time3_sec_prev) {
            curData->mod_env1_time3_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env1_time3_sec) - 0.001f);
            curData->mod_env1_time3_sec_prev = curData->mod_env1_time3_sec;
        }
        curData->mod_env1_curve3_value = -10 + 20*curData->mod_env1_curve3;
        curData->mod_env1_level3_value = 0 + 10*curData->mod_env1_level3;
        if (curData->mod_env1_time4_sec != curData->mod_env1_time4_sec_prev) {
            curData->mod_env1_time4_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env1_time4_sec) - 0.001f);
            curData->mod_env1_time4_sec_prev = curData->mod_env1_time4_sec;
        }
        curData->mod_env1_curve4_value = -10 + 20*curData->mod_env1_curve4;
        curData->mod_env1_level4_value = 0 + 10*curData->mod_env1_level4;
        if (curData->mod_env1_draw_time_sec != curData->mod_env1_draw_time_sec_prev) {
            curData->mod_env1_draw_time_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env1_draw_time_sec) - 0.001f);
            curData->mod_env1_draw_time_sec_prev = curData->mod_env1_draw_time_sec;
        }
        curData->mod_env2_level0_value = 0 + 10*curData->mod_env2_level0;
        if (curData->mod_env2_time1_sec != curData->mod_env2_time1_sec_prev) {
            curData->mod_env2_time1_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env2_time1_sec) - 0.001f);
            curData->mod_env2_time1_sec_prev = curData->mod_env2_time1_sec;
        }
        curData->mod_env2_curve1_value = -10 + 20*curData->mod_env2_curve1;
        curData->mod_env2_level1_value = 0 + 10*curData->mod_env2_level1;
        if (curData->mod_env2_time2_sec != curData->mod_env2_time2_sec_prev) {
            curData->mod_env2_time2_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env2_time2_sec) - 0.001f);
            curData->mod_env2_time2_sec_prev = curData->mod_env2_time2_sec;
        }
        curData->mod_env2_curve2_value = -10 + 20*curData->mod_env2_curve2;
        curData->mod_env2_level2_value = 0 + 10*curData->mod_env2_level2;
        if (curData->mod_env2_time3_sec != curData->mod_env2_time3_sec_prev) {
            curData->mod_env2_time3_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env2_time3_sec) - 0.001f);
            curData->mod_env2_time3_sec_prev = curData->mod_env2_time3_sec;
        }
        curData->mod_env2_curve3_value = -10 + 20*curData->mod_env2_curve3;
        curData->mod_env2_level3_value = 0 + 10*curData->mod_env2_level3;
        if (curData->mod_env2_time4_sec != curData->mod_env2_time4_sec_prev) {
            curData->mod_env2_time4_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env2_time4_sec) - 0.001f);
            curData->mod_env2_time4_sec_prev = curData->mod_env2_time4_sec;
        }
        curData->mod_env2_curve4_value = -10 + 20*curData->mod_env2_curve4;
        curData->mod_env2_level4_value = 0 + 10*curData->mod_env2_level4;
        if (curData->mod_env2_draw_time_sec != curData->mod_env2_draw_time_sec_prev) {
            curData->mod_env2_draw_time_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env2_draw_time_sec) - 0.001f);
            curData->mod_env2_draw_time_sec_prev = curData->mod_env2_draw_time_sec;
        }
        curData->mod_env3_level0_value = 0 + 10*curData->mod_env3_level0;
        if (curData->mod_env3_time1_sec != curData->mod_env3_time1_sec_prev) {
            curData->mod_env3_time1_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env3_time1_sec) - 0.001f);
            curData->mod_env3_time1_sec_prev = curData->mod_env3_time1_sec;
        }
        curData->mod_env3_curve1_value = -10 + 20*curData->mod_env3_curve1;
        curData->mod_env3_level1_value = 0 + 10*curData->mod_env3_level1;
        if (curData->mod_env3_time2_sec != curData->mod_env3_time2_sec_prev) {
            curData->mod_env3_time2_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env3_time2_sec) - 0.001f);
            curData->mod_env3_time2_sec_prev = curData->mod_env3_time2_sec;
        }
        curData->mod_env3_curve2_value = -10 + 20*curData->mod_env3_curve2;
        curData->mod_env3_level2_value = 0 + 10*curData->mod_env3_level2;
        if (curData->mod_env3_time3_sec != curData->mod_env3_time3_sec_prev) {
            curData->mod_env3_time3_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env3_time3_sec) - 0.001f);
            curData->mod_env3_time3_sec_prev = curData->mod_env3_time3_sec;
        }
        curData->mod_env3_curve3_value = -10 + 20*curData->mod_env3_curve3;
        curData->mod_env3_level3_value = 0 + 10*curData->mod_env3_level3;
        if (curData->mod_env3_time4_sec != curData->mod_env3_time4_sec_prev) {
            curData->mod_env3_time4_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env3_time4_sec) - 0.001f);
            curData->mod_env3_time4_sec_prev = curData->mod_env3_time4_sec;
        }
        curData->mod_env3_curve4_value = -10 + 20*curData->mod_env3_curve4;
        curData->mod_env3_level4_value = 0 + 10*curData->mod_env3_level4;
        if (curData->mod_env3_draw_time_sec != curData->mod_env3_draw_time_sec_prev) {
            curData->mod_env3_draw_time_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->mod_env3_draw_time_sec) - 0.001f);
            curData->mod_env3_draw_time_sec_prev = curData->mod_env3_draw_time_sec;
        }
        curData->amp_env_select_value = curData->amp_env_select + 0;
        curData->amp_env1_loop_start_value = curData->amp_env1_loop_start + 0;
        curData->amp_env1_loop_end_value = curData->amp_env1_loop_end + 1;
        curData->amp_env2_loop_start_value = curData->amp_env2_loop_start + 0;
        curData->amp_env2_loop_end_value = curData->amp_env2_loop_end + 1;
        curData->amp_env1_draw_loop_start_value = curData->amp_env1_draw_loop_start + 0;
        curData->amp_env1_draw_loop_end_value = curData->amp_env1_draw_loop_end + 1;
        curData->amp_env1_draw_sustain_stage_value = curData->amp_env1_draw_sustain_stage + 0;
        curData->amp_env2_draw_loop_start_value = curData->amp_env2_draw_loop_start + 0;
        curData->amp_env2_draw_loop_end_value = curData->amp_env2_draw_loop_end + 1;
        curData->amp_env2_draw_sustain_stage_value = curData->amp_env2_draw_sustain_stage + 0;
        curData->amp_env1_level0_value = 0 + 10*curData->amp_env1_level0;
        if (curData->amp_env1_time1_sec != curData->amp_env1_time1_sec_prev) {
            curData->amp_env1_time1_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env1_time1_sec) - 0.001f);
            curData->amp_env1_time1_sec_prev = curData->amp_env1_time1_sec;
        }
        curData->amp_env1_curve1_value = -10 + 20*curData->amp_env1_curve1;
        curData->amp_env1_level1_value = 0 + 10*curData->amp_env1_level1;
        if (curData->amp_env1_time2_sec != curData->amp_env1_time2_sec_prev) {
            curData->amp_env1_time2_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env1_time2_sec) - 0.001f);
            curData->amp_env1_time2_sec_prev = curData->amp_env1_time2_sec;
        }
        curData->amp_env1_curve2_value = -10 + 20*curData->amp_env1_curve2;
        curData->amp_env1_level2_value = 0 + 10*curData->amp_env1_level2;
        if (curData->amp_env1_time3_sec != curData->amp_env1_time3_sec_prev) {
            curData->amp_env1_time3_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env1_time3_sec) - 0.001f);
            curData->amp_env1_time3_sec_prev = curData->amp_env1_time3_sec;
        }
        curData->amp_env1_curve3_value = -10 + 20*curData->amp_env1_curve3;
        curData->amp_env1_level3_value = 0 + 10*curData->amp_env1_level3;
        if (curData->amp_env1_time4_sec != curData->amp_env1_time4_sec_prev) {
            curData->amp_env1_time4_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env1_time4_sec) - 0.001f);
            curData->amp_env1_time4_sec_prev = curData->amp_env1_time4_sec;
        }
        curData->amp_env1_curve4_value = -10 + 20*curData->amp_env1_curve4;
        curData->amp_env1_level4_value = 0 + 10*curData->amp_env1_level4;
        if (curData->amp_env1_draw_time_sec != curData->amp_env1_draw_time_sec_prev) {
            curData->amp_env1_draw_time_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env1_draw_time_sec) - 0.001f);
            curData->amp_env1_draw_time_sec_prev = curData->amp_env1_draw_time_sec;
        }
        curData->amp_env2_level0_value = 0 + 10*curData->amp_env2_level0;
        if (curData->amp_env2_time1_sec != curData->amp_env2_time1_sec_prev) {
            curData->amp_env2_time1_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env2_time1_sec) - 0.001f);
            curData->amp_env2_time1_sec_prev = curData->amp_env2_time1_sec;
        }
        curData->amp_env2_curve1_value = -10 + 20*curData->amp_env2_curve1;
        curData->amp_env2_level1_value = 0 + 10*curData->amp_env2_level1;
        if (curData->amp_env2_time2_sec != curData->amp_env2_time2_sec_prev) {
            curData->amp_env2_time2_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env2_time2_sec) - 0.001f);
            curData->amp_env2_time2_sec_prev = curData->amp_env2_time2_sec;
        }
        curData->amp_env2_curve2_value = -10 + 20*curData->amp_env2_curve2;
        curData->amp_env2_level2_value = 0 + 10*curData->amp_env2_level2;
        if (curData->amp_env2_time3_sec != curData->amp_env2_time3_sec_prev) {
            curData->amp_env2_time3_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env2_time3_sec) - 0.001f);
            curData->amp_env2_time3_sec_prev = curData->amp_env2_time3_sec;
        }
        curData->amp_env2_curve3_value = -10 + 20*curData->amp_env2_curve3;
        curData->amp_env2_level3_value = 0 + 10*curData->amp_env2_level3;
        if (curData->amp_env2_time4_sec != curData->amp_env2_time4_sec_prev) {
            curData->amp_env2_time4_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env2_time4_sec) - 0.001f);
            curData->amp_env2_time4_sec_prev = curData->amp_env2_time4_sec;
        }
        curData->amp_env2_curve4_value = -10 + 20*curData->amp_env2_curve4;
        curData->amp_env2_level4_value = 0 + 10*curData->amp_env2_level4;
        if (curData->amp_env2_draw_time_sec != curData->amp_env2_draw_time_sec_prev) {
            curData->amp_env2_draw_time_sec_value = 2*(powf(10, -3.0f + 4.0000434272768626696373135275851f*curData->amp_env2_draw_time_sec) - 0.001f);
            curData->amp_env2_draw_time_sec_prev = curData->amp_env2_draw_time_sec;
        }
        curData->double_click_snapshot_value = 0 + 1*curData->double_click_snapshot;
        curData->effects_select_value = curData->effects_select + 0;
        curData->fx_phaser_num_stages_value = curData->fx_phaser_num_stages + 1;
        curData->fx_comp_slot_value = curData->fx_comp_slot + 0;
        curData->fx_eq_slot_value = curData->fx_eq_slot + 0;
        curData->fx_dist_slot_value = curData->fx_dist_slot + 0;
        curData->fx_phaser_slot_value = curData->fx_phaser_slot + 0;
        curData->fx_delay_slot_value = curData->fx_delay_slot + 0;
        curData->fx_reverb_slot_value = curData->fx_reverb_slot + 0;
        curData->row2_destination1_select_value = curData->row2_destination1_select + 0;
        curData->row3_destination1_select_value = curData->row3_destination1_select + 0;
        curData->row4_destination1_select_value = curData->row4_destination1_select + 0;
        curData->row5_destination1_select_value = curData->row5_destination1_select + 0;
        curData->row6_destination1_select_value = curData->row6_destination1_select + 0;
        curData->drag_select_row_value = curData->drag_select_row + 0;
        curData->drag_select_dest_value = curData->drag_select_dest + 0;
        curData->row1_destination2_select_value = curData->row1_destination2_select + 0;
        curData->row2_destination2_select_value = curData->row2_destination2_select + 0;
        curData->row3_destination2_select_value = curData->row3_destination2_select + 0;
        curData->row4_destination2_select_value = curData->row4_destination2_select + 0;
        curData->row5_destination2_select_value = curData->row5_destination2_select + 0;
        curData->row6_destination2_select_value = curData->row6_destination2_select + 0;
        curData->row1_destination3_select_value = curData->row1_destination3_select + 0;
        curData->row2_destination3_select_value = curData->row2_destination3_select + 0;
        curData->row3_destination3_select_value = curData->row3_destination3_select + 0;
        curData->row4_destination3_select_value = curData->row4_destination3_select + 0;
        curData->row5_destination3_select_value = curData->row5_destination3_select + 0;
        curData->row6_destination3_select_value = curData->row6_destination3_select + 0;
        if (curData->changes[note_seq_notes_index]) {
            curDSP->note_seq_string_change();
            curData->changes[note_seq_notes_index] = false;
        }
        if (curData->changes[note_seq_gates_index]) {
            curDSP->note_seq_string_change();
            curData->changes[note_seq_gates_index] = false;
        }
        if (curData->changes[note_seq_velocities_index]) {
            curDSP->note_seq_string_change();
            curData->changes[note_seq_velocities_index] = false;
        }
        if (curData->changes[cc_seq_cc1_index]) {
            curDSP->cc_seq_string_change();
            curData->changes[cc_seq_cc1_index] = false;
        }
        if (curData->changes[cc_seq_cc2_index]) {
            curDSP->cc_seq_string_change();
            curData->changes[cc_seq_cc2_index] = false;
        }
        if (curData->changes[osc1_wavetable_select_index]) {
            curDSP->wavetable_select_change();
            curData->changes[osc1_wavetable_select_index] = false;
        }
        if (curData->changes[osc2_wavetable_select_index]) {
            curDSP->wavetable_select_change();
            curData->changes[osc2_wavetable_select_index] = false;
        }
        if (curData->changes[osc3_wavetable_select_index]) {
            curDSP->wavetable_select_change();
            curData->changes[osc3_wavetable_select_index] = false;
        }
        if (curData->changes[osc4_wavetable_select_index]) {
            curDSP->wavetable_select_change();
            curData->changes[osc4_wavetable_select_index] = false;
        }
        if (curData->changes[osc1_wavetable_position_index]) {
            curDSP->osc1_waveform_change();
            curData->changes[osc1_wavetable_position_index] = false;
        }
        if (curData->changes[osc2_wavetable_position_index]) {
            curDSP->osc2_waveform_change();
            curData->changes[osc2_wavetable_position_index] = false;
        }
        if (curData->changes[osc3_wavetable_position_index]) {
            curDSP->osc3_waveform_change();
            curData->changes[osc3_wavetable_position_index] = false;
        }
        if (curData->changes[osc4_wavetable_position_index]) {
            curDSP->osc4_waveform_change();
            curData->changes[osc4_wavetable_position_index] = false;
        }
        if (curData->changes[osc1_env_morph_select_index]) {
            curDSP->env_morph_select_change();
            curData->changes[osc1_env_morph_select_index] = false;
        }
        if (curData->changes[osc2_env_morph_select_index]) {
            curDSP->env_morph_select_change();
            curData->changes[osc2_env_morph_select_index] = false;
        }
        if (curData->changes[osc3_env_morph_select_index]) {
            curDSP->env_morph_select_change();
            curData->changes[osc3_env_morph_select_index] = false;
        }
        if (curData->changes[osc4_env_morph_select_index]) {
            curDSP->env_morph_select_change();
            curData->changes[osc4_env_morph_select_index] = false;
        }
        if (curData->changes[osc1_mod1_select_index]) {
            curDSP->osc1_mod_select_change();
            curData->changes[osc1_mod1_select_index] = false;
        }
        if (curData->changes[osc2_mod1_select_index]) {
            curDSP->osc2_mod_select_change();
            curData->changes[osc2_mod1_select_index] = false;
        }
        if (curData->changes[osc3_mod1_select_index]) {
            curDSP->osc3_mod_select_change();
            curData->changes[osc3_mod1_select_index] = false;
        }
        if (curData->changes[osc4_mod1_select_index]) {
            curDSP->osc4_mod_select_change();
            curData->changes[osc4_mod1_select_index] = false;
        }
        if (curData->changes[osc1_mod2_select_index]) {
            curDSP->osc1_mod_select_change();
            curData->changes[osc1_mod2_select_index] = false;
        }
        if (curData->changes[osc2_mod2_select_index]) {
            curDSP->osc2_mod_select_change();
            curData->changes[osc2_mod2_select_index] = false;
        }
        if (curData->changes[osc3_mod2_select_index]) {
            curDSP->osc3_mod_select_change();
            curData->changes[osc3_mod2_select_index] = false;
        }
        if (curData->changes[osc4_mod2_select_index]) {
            curDSP->osc4_mod_select_change();
            curData->changes[osc4_mod2_select_index] = false;
        }
        if (curData->changes[osc1_mod3_select_index]) {
            curDSP->osc1_mod_select_change();
            curData->changes[osc1_mod3_select_index] = false;
        }
        if (curData->changes[osc2_mod3_select_index]) {
            curDSP->osc2_mod_select_change();
            curData->changes[osc2_mod3_select_index] = false;
        }
        if (curData->changes[osc3_mod3_select_index]) {
            curDSP->osc3_mod_select_change();
            curData->changes[osc3_mod3_select_index] = false;
        }
        if (curData->changes[osc4_mod3_select_index]) {
            curDSP->osc4_mod_select_change();
            curData->changes[osc4_mod3_select_index] = false;
        }
        if (curData->changes[osc1_mod1_amount_index]) {
            curDSP->osc1_waveform_change();
            curData->changes[osc1_mod1_amount_index] = false;
        }
        if (curData->changes[osc2_mod1_amount_index]) {
            curDSP->osc2_waveform_change();
            curData->changes[osc2_mod1_amount_index] = false;
        }
        if (curData->changes[osc3_mod1_amount_index]) {
            curDSP->osc3_waveform_change();
            curData->changes[osc3_mod1_amount_index] = false;
        }
        if (curData->changes[osc4_mod1_amount_index]) {
            curDSP->osc4_waveform_change();
            curData->changes[osc4_mod1_amount_index] = false;
        }
        if (curData->changes[osc1_mod2_amount_index]) {
            curDSP->osc1_waveform_change();
            curData->changes[osc1_mod2_amount_index] = false;
        }
        if (curData->changes[osc2_mod2_amount_index]) {
            curDSP->osc2_waveform_change();
            curData->changes[osc2_mod2_amount_index] = false;
        }
        if (curData->changes[osc3_mod2_amount_index]) {
            curDSP->osc3_waveform_change();
            curData->changes[osc3_mod2_amount_index] = false;
        }
        if (curData->changes[osc4_mod2_amount_index]) {
            curDSP->osc4_waveform_change();
            curData->changes[osc4_mod2_amount_index] = false;
        }
        if (curData->changes[osc1_mod3_amount_index]) {
            curDSP->osc1_waveform_change();
            curData->changes[osc1_mod3_amount_index] = false;
        }
        if (curData->changes[osc2_mod3_amount_index]) {
            curDSP->osc2_waveform_change();
            curData->changes[osc2_mod3_amount_index] = false;
        }
        if (curData->changes[osc3_mod3_amount_index]) {
            curDSP->osc3_waveform_change();
            curData->changes[osc3_mod3_amount_index] = false;
        }
        if (curData->changes[osc4_mod3_amount_index]) {
            curDSP->osc4_waveform_change();
            curData->changes[osc4_mod3_amount_index] = false;
        }
        if (curData->changes[osc1_mod1_post_index]) {
            curDSP->osc1_waveform_change();
            curData->changes[osc1_mod1_post_index] = false;
        }
        if (curData->changes[osc2_mod1_post_index]) {
            curDSP->osc2_waveform_change();
            curData->changes[osc2_mod1_post_index] = false;
        }
        if (curData->changes[osc3_mod1_post_index]) {
            curDSP->osc3_waveform_change();
            curData->changes[osc3_mod1_post_index] = false;
        }
        if (curData->changes[osc4_mod1_post_index]) {
            curDSP->osc4_waveform_change();
            curData->changes[osc4_mod1_post_index] = false;
        }
        if (curData->changes[osc1_mod2_post_index]) {
            curDSP->osc1_waveform_change();
            curData->changes[osc1_mod2_post_index] = false;
        }
        if (curData->changes[osc2_mod2_post_index]) {
            curDSP->osc2_waveform_change();
            curData->changes[osc2_mod2_post_index] = false;
        }
        if (curData->changes[osc3_mod2_post_index]) {
            curDSP->osc3_waveform_change();
            curData->changes[osc3_mod2_post_index] = false;
        }
        if (curData->changes[osc4_mod2_post_index]) {
            curDSP->osc4_waveform_change();
            curData->changes[osc4_mod2_post_index] = false;
        }
        if (curData->changes[osc1_mod3_post_index]) {
            curDSP->osc1_waveform_change();
            curData->changes[osc1_mod3_post_index] = false;
        }
        if (curData->changes[osc2_mod3_post_index]) {
            curDSP->osc2_waveform_change();
            curData->changes[osc2_mod3_post_index] = false;
        }
        if (curData->changes[osc3_mod3_post_index]) {
            curDSP->osc3_waveform_change();
            curData->changes[osc3_mod3_post_index] = false;
        }
        if (curData->changes[osc4_mod3_post_index]) {
            curDSP->osc4_waveform_change();
            curData->changes[osc4_mod3_post_index] = false;
        }
        if (curData->changes[osc1_magnitudes_index]) {
            curDSP->osc1_harmonics_change();
            curData->changes[osc1_magnitudes_index] = false;
        }
        if (curData->changes[osc1_phases_index]) {
            curDSP->osc1_harmonics_change();
            curData->changes[osc1_phases_index] = false;
        }
        if (curData->changes[osc2_magnitudes_index]) {
            curDSP->osc2_harmonics_change();
            curData->changes[osc2_magnitudes_index] = false;
        }
        if (curData->changes[osc2_phases_index]) {
            curDSP->osc2_harmonics_change();
            curData->changes[osc2_phases_index] = false;
        }
        if (curData->changes[osc3_magnitudes_index]) {
            curDSP->osc3_harmonics_change();
            curData->changes[osc3_magnitudes_index] = false;
        }
        if (curData->changes[osc3_phases_index]) {
            curDSP->osc3_harmonics_change();
            curData->changes[osc3_phases_index] = false;
        }
        if (curData->changes[osc4_magnitudes_index]) {
            curDSP->osc4_harmonics_change();
            curData->changes[osc4_magnitudes_index] = false;
        }
        if (curData->changes[osc4_phases_index]) {
            curDSP->osc4_harmonics_change();
            curData->changes[osc4_phases_index] = false;
        }
        if (curData->changes[osc1_eq_draw_points_index]) {
            curDSP->osc1_eq_draw_points_change();
            curData->changes[osc1_eq_draw_points_index] = false;
        }
        if (curData->changes[osc2_eq_draw_points_index]) {
            curDSP->osc2_eq_draw_points_change();
            curData->changes[osc2_eq_draw_points_index] = false;
        }
        if (curData->changes[osc3_eq_draw_points_index]) {
            curDSP->osc3_eq_draw_points_change();
            curData->changes[osc3_eq_draw_points_index] = false;
        }
        if (curData->changes[osc4_eq_draw_points_index]) {
            curDSP->osc4_eq_draw_points_change();
            curData->changes[osc4_eq_draw_points_index] = false;
        }
        if (curData->changes[osc1_eq_enable_index]) {
            curDSP->osc1_eq_dirty();
            curData->changes[osc1_eq_enable_index] = false;
        }
        if (curData->changes[osc2_eq_enable_index]) {
            curDSP->osc2_eq_dirty();
            curData->changes[osc2_eq_enable_index] = false;
        }
        if (curData->changes[osc3_eq_enable_index]) {
            curDSP->osc3_eq_dirty();
            curData->changes[osc3_eq_enable_index] = false;
        }
        if (curData->changes[osc4_eq_enable_index]) {
            curDSP->osc4_eq_dirty();
            curData->changes[osc4_eq_enable_index] = false;
        }
        if (curData->changes[osc1_eq_offset_index]) {
            curDSP->osc1_eq_dirty();
            curData->changes[osc1_eq_offset_index] = false;
        }
        if (curData->changes[osc2_eq_offset_index]) {
            curDSP->osc2_eq_dirty();
            curData->changes[osc2_eq_offset_index] = false;
        }
        if (curData->changes[osc3_eq_offset_index]) {
            curDSP->osc3_eq_dirty();
            curData->changes[osc3_eq_offset_index] = false;
        }
        if (curData->changes[osc4_eq_offset_index]) {
            curDSP->osc4_eq_dirty();
            curData->changes[osc4_eq_offset_index] = false;
        }
        if (curData->changes[osc1_eq_depth_index]) {
            curDSP->osc1_eq_dirty();
            curData->changes[osc1_eq_depth_index] = false;
        }
        if (curData->changes[osc2_eq_depth_index]) {
            curDSP->osc2_eq_dirty();
            curData->changes[osc2_eq_depth_index] = false;
        }
        if (curData->changes[osc3_eq_depth_index]) {
            curDSP->osc3_eq_dirty();
            curData->changes[osc3_eq_depth_index] = false;
        }
        if (curData->changes[osc4_eq_depth_index]) {
            curDSP->osc4_eq_dirty();
            curData->changes[osc4_eq_depth_index] = false;
        }
        if (curData->changes[lfo_select_index]) {
            curDSP->lfo_waveform_change();
            curData->changes[lfo_select_index] = false;
        }
        if (curData->changes[lfo1_waveform_index]) {
            curDSP->lfo_waveform_change();
            curData->changes[lfo1_waveform_index] = false;
        }
        if (curData->changes[lfo2_waveform_index]) {
            curDSP->lfo_waveform_change();
            curData->changes[lfo2_waveform_index] = false;
        }
        if (curData->changes[lfo3_waveform_index]) {
            curDSP->lfo_waveform_change();
            curData->changes[lfo3_waveform_index] = false;
        }
        if (curData->changes[osc1_native_object_index]) {
            curDSP->osc1_native_object_change();
            curData->changes[osc1_native_object_index] = false;
        }
        if (curData->changes[osc2_native_object_index]) {
            curDSP->osc2_native_object_change();
            curData->changes[osc2_native_object_index] = false;
        }
        if (curData->changes[osc3_native_object_index]) {
            curDSP->osc3_native_object_change();
            curData->changes[osc3_native_object_index] = false;
        }
        if (curData->changes[osc4_native_object_index]) {
            curDSP->osc4_native_object_change();
            curData->changes[osc4_native_object_index] = false;
        }
        if (curData->changes[lfo_native_object_index]) {
            curDSP->lfo_native_object_change();
            curData->changes[lfo_native_object_index] = false;
        }
        if (curData->changes[mod_env12_native_object_morph_off_index]) {
            curDSP->mod_env12_native_object_change();
            curData->changes[mod_env12_native_object_morph_off_index] = false;
        }
        if (curData->changes[mod_env12_native_object_morph_fade_index]) {
            curDSP->mod_env12_native_object_change();
            curData->changes[mod_env12_native_object_morph_fade_index] = false;
        }
        if (curData->changes[mod_env12_native_object_morph_spec_index]) {
            curDSP->mod_env12_native_object_change();
            curData->changes[mod_env12_native_object_morph_spec_index] = false;
        }
        if (curData->changes[mod_env23_native_object_morph_off_index]) {
            curDSP->mod_env23_native_object_change();
            curData->changes[mod_env23_native_object_morph_off_index] = false;
        }
        if (curData->changes[mod_env23_native_object_morph_fade_index]) {
            curDSP->mod_env23_native_object_change();
            curData->changes[mod_env23_native_object_morph_fade_index] = false;
        }
        if (curData->changes[mod_env23_native_object_morph_spec_index]) {
            curDSP->mod_env23_native_object_change();
            curData->changes[mod_env23_native_object_morph_spec_index] = false;
        }
        if (curData->changes[mod_env123_native_object_morph_off_index]) {
            curDSP->mod_env123_native_object_change();
            curData->changes[mod_env123_native_object_morph_off_index] = false;
        }
        if (curData->changes[mod_env123_native_object_morph_fade_index]) {
            curDSP->mod_env123_native_object_change();
            curData->changes[mod_env123_native_object_morph_fade_index] = false;
        }
        if (curData->changes[mod_env123_native_object_morph_spec_index]) {
            curDSP->mod_env123_native_object_change();
            curData->changes[mod_env123_native_object_morph_spec_index] = false;
        }
        if (curData->changes[amp_env12_native_object_morph_off_index]) {
            curDSP->amp_env12_native_object_change();
            curData->changes[amp_env12_native_object_morph_off_index] = false;
        }
        if (curData->changes[amp_env12_native_object_morph_fade_index]) {
            curDSP->amp_env12_native_object_change();
            curData->changes[amp_env12_native_object_morph_fade_index] = false;
        }
        if (curData->changes[amp_env12_native_object_morph_spec_index]) {
            curDSP->amp_env12_native_object_change();
            curData->changes[amp_env12_native_object_morph_spec_index] = false;
        }
    }
    // end if (iDiffCount > 0)
    curData->fx_comp_input_gain_with_mod = curData->fx_comp_input_gain;
    curData->fx_eq_low_freq_with_mod = curData->fx_eq_low_freq;
    curData->fx_reverb_low_time_with_mod = curData->fx_reverb_low_time;
    curData->fx_comp_threshold_with_mod = curData->fx_comp_threshold;
    curData->fx_eq_mid_freq_with_mod = curData->fx_eq_mid_freq;
    curData->fx_dist_amount_1_with_mod = curData->fx_dist_amount_1;
    curData->fx_reverb_mid_time_with_mod = curData->fx_reverb_mid_time;
    curData->fx_comp_knee_with_mod = curData->fx_comp_knee;
    curData->fx_eq_high_freq_with_mod = curData->fx_eq_high_freq;
    curData->fx_dist_tone_1_with_mod = curData->fx_dist_tone_1;
    curData->fx_phaser_freq_with_mod = curData->fx_phaser_freq;
    curData->fx_reverb_crossover_with_mod = curData->fx_reverb_crossover;
    curData->fx_comp_ratio_with_mod = curData->fx_comp_ratio;
    curData->fx_eq_mid_q_with_mod = curData->fx_eq_mid_q;
    curData->fx_dist_balance_with_mod = curData->fx_dist_balance;
    curData->fx_phaser_feedback_with_mod = curData->fx_phaser_feedback;
    curData->fx_delay_feedback_with_mod = curData->fx_delay_feedback;
    curData->fx_reverb_damping_with_mod = curData->fx_reverb_damping;
    curData->fx_comp_attack_with_mod = curData->fx_comp_attack;
    curData->fx_eq_low_gain_with_mod = curData->fx_eq_low_gain;
    curData->fx_delay_tone_with_mod = curData->fx_delay_tone;
    curData->fx_reverb_delay_with_mod = curData->fx_reverb_delay;
    curData->fx_comp_release_with_mod = curData->fx_comp_release;
    curData->fx_eq_mid_gain_with_mod = curData->fx_eq_mid_gain;
    curData->fx_dist_amount_2_with_mod = curData->fx_dist_amount_2;
    curData->fx_delay_mod_amt_with_mod = curData->fx_delay_mod_amt;
    curData->fx_reverb_mod_amt_with_mod = curData->fx_reverb_mod_amt;
    curData->fx_comp_output_gain_with_mod = curData->fx_comp_output_gain;
    curData->fx_eq_high_gain_with_mod = curData->fx_eq_high_gain;
    curData->fx_dist_tone_2_with_mod = curData->fx_dist_tone_2;
    curData->fx_phaser_spread_with_mod = curData->fx_phaser_spread;
    curData->fx_delay_mod_rate_with_mod = curData->fx_delay_mod_rate;
    curData->fx_reverb_mod_rate_with_mod = curData->fx_reverb_mod_rate;
    curData->fx_comp_mix_with_mod = curData->fx_comp_mix;
    curData->fx_eq_mix_with_mod = curData->fx_eq_mix;
    curData->fx_dist_mix_with_mod = curData->fx_dist_mix;
    curData->fx_phaser_mix_with_mod = curData->fx_phaser_mix;
    curData->fx_delay_mix_with_mod = curData->fx_delay_mix;
    curData->fx_reverb_mix_with_mod = curData->fx_reverb_mix;
    // Apply Modulation
    curData->fx_comp_input_gain_with_mod = clip(curData->fx_comp_input_gain_with_mod + curDSP->routing->destination_comp_in_gain_value(curDSP->routing->cur_voice));
    curData->fx_eq_low_freq_with_mod = clip(curData->fx_eq_low_freq_with_mod + curDSP->routing->destination_eq_low_freq_value(curDSP->routing->cur_voice));
    curData->fx_reverb_low_time_with_mod = clip(curData->fx_reverb_low_time_with_mod + curDSP->routing->destination_reverb_lo_time_value(curDSP->routing->cur_voice));
    curData->fx_comp_threshold_with_mod = clip(curData->fx_comp_threshold_with_mod + curDSP->routing->destination_comp_threshold_value(curDSP->routing->cur_voice));
    curData->fx_eq_mid_freq_with_mod = clip(curData->fx_eq_mid_freq_with_mod + curDSP->routing->destination_eq_mid_freq_value(curDSP->routing->cur_voice));
    curData->fx_dist_amount_1_with_mod = clip(curData->fx_dist_amount_1_with_mod + curDSP->routing->destination_dist_amt_1_value(curDSP->routing->cur_voice));
    curData->fx_reverb_mid_time_with_mod = clip(curData->fx_reverb_mid_time_with_mod + curDSP->routing->destination_reverb_mid_time_value(curDSP->routing->cur_voice));
    curData->fx_comp_knee_with_mod = clip(curData->fx_comp_knee_with_mod + curDSP->routing->destination_comp_knee_value(curDSP->routing->cur_voice));
    curData->fx_eq_high_freq_with_mod = clip(curData->fx_eq_high_freq_with_mod + curDSP->routing->destination_eq_high_freq_value(curDSP->routing->cur_voice));
    curData->fx_dist_tone_1_with_mod = clip(curData->fx_dist_tone_1_with_mod + curDSP->routing->destination_dist_tone_1_value(curDSP->routing->cur_voice));
    curData->fx_phaser_freq_with_mod = clip(curData->fx_phaser_freq_with_mod + curDSP->routing->destination_phaser_freq_value(curDSP->routing->cur_voice));
    curData->fx_reverb_crossover_with_mod = clip(curData->fx_reverb_crossover_with_mod + curDSP->routing->destination_reverb_x_over_value(curDSP->routing->cur_voice));
    curData->fx_comp_ratio_with_mod = clip(curData->fx_comp_ratio_with_mod + curDSP->routing->destination_comp_ratio_value(curDSP->routing->cur_voice));
    curData->fx_eq_mid_q_with_mod = clip(curData->fx_eq_mid_q_with_mod + curDSP->routing->destination_eq_mid_q_value(curDSP->routing->cur_voice));
    curData->fx_dist_balance_with_mod = clip(curData->fx_dist_balance_with_mod + curDSP->routing->destination_dist_balance_value(curDSP->routing->cur_voice));
    curData->fx_phaser_feedback_with_mod = clip(curData->fx_phaser_feedback_with_mod + curDSP->routing->destination_phaser_feedbk_value(curDSP->routing->cur_voice));
    curData->fx_delay_feedback_with_mod = clip(curData->fx_delay_feedback_with_mod + curDSP->routing->destination_delay_feedbk_value(curDSP->routing->cur_voice));
    curData->fx_reverb_damping_with_mod = clip(curData->fx_reverb_damping_with_mod + curDSP->routing->destination_reverb_damping_value(curDSP->routing->cur_voice));
    curData->fx_comp_attack_with_mod = clip(curData->fx_comp_attack_with_mod + curDSP->routing->destination_comp_attack_value(curDSP->routing->cur_voice));
    curData->fx_eq_low_gain_with_mod = clip(curData->fx_eq_low_gain_with_mod + curDSP->routing->destination_eq_low_gain_value(curDSP->routing->cur_voice));
    curData->fx_delay_tone_with_mod = clip(curData->fx_delay_tone_with_mod + curDSP->routing->destination_delay_tone_value(curDSP->routing->cur_voice));
    curData->fx_reverb_delay_with_mod = clip(curData->fx_reverb_delay_with_mod + curDSP->routing->destination_reverb_in_delay_value(curDSP->routing->cur_voice));
    curData->fx_comp_release_with_mod = clip(curData->fx_comp_release_with_mod + curDSP->routing->destination_comp_release_value(curDSP->routing->cur_voice));
    curData->fx_eq_mid_gain_with_mod = clip(curData->fx_eq_mid_gain_with_mod + curDSP->routing->destination_eq_mid_gain_value(curDSP->routing->cur_voice));
    curData->fx_dist_amount_2_with_mod = clip(curData->fx_dist_amount_2_with_mod + curDSP->routing->destination_dist_amt_2_value(curDSP->routing->cur_voice));
    curData->fx_delay_mod_amt_with_mod = clip(curData->fx_delay_mod_amt_with_mod + curDSP->routing->destination_delay_m_amt_value(curDSP->routing->cur_voice));
    curData->fx_reverb_mod_amt_with_mod = clip(curData->fx_reverb_mod_amt_with_mod + curDSP->routing->destination_reverb_m_amt_value(curDSP->routing->cur_voice));
    curData->fx_comp_output_gain_with_mod = clip(curData->fx_comp_output_gain_with_mod + curDSP->routing->destination_comp_out_gain_value(curDSP->routing->cur_voice));
    curData->fx_eq_high_gain_with_mod = clip(curData->fx_eq_high_gain_with_mod + curDSP->routing->destination_eq_high_gain_value(curDSP->routing->cur_voice));
    curData->fx_dist_tone_2_with_mod = clip(curData->fx_dist_tone_2_with_mod + curDSP->routing->destination_dist_tone_2_value(curDSP->routing->cur_voice));
    curData->fx_phaser_spread_with_mod = clip(curData->fx_phaser_spread_with_mod + curDSP->routing->destination_phaser_spread_value(curDSP->routing->cur_voice));
    curData->fx_delay_mod_rate_with_mod = clip(curData->fx_delay_mod_rate_with_mod + curDSP->routing->destination_delay_m_rate_value(curDSP->routing->cur_voice));
    curData->fx_reverb_mod_rate_with_mod = clip(curData->fx_reverb_mod_rate_with_mod + curDSP->routing->destination_reverb_m_rate_value(curDSP->routing->cur_voice));
    curData->fx_comp_mix_with_mod = clip(curData->fx_comp_mix_with_mod + curDSP->routing->destination_comp_mix_value(curDSP->routing->cur_voice));
    curData->fx_eq_mix_with_mod = clip(curData->fx_eq_mix_with_mod + curDSP->routing->destination_eq_mix_value(curDSP->routing->cur_voice));
    curData->fx_dist_mix_with_mod = clip(curData->fx_dist_mix_with_mod + curDSP->routing->destination_dist_mix_value(curDSP->routing->cur_voice));
    curData->fx_phaser_mix_with_mod = clip(curData->fx_phaser_mix_with_mod + curDSP->routing->destination_phaser_mix_value(curDSP->routing->cur_voice));
    curData->fx_delay_mix_with_mod = clip(curData->fx_delay_mix_with_mod + curDSP->routing->destination_delay_mix_value(curDSP->routing->cur_voice));
    curData->fx_reverb_mix_with_mod = clip(curData->fx_reverb_mix_with_mod + curDSP->routing->destination_reverb_mix_value(curDSP->routing->cur_voice));
    // Unfiltered Values
    curData->fx_reverb_delay_with_mod_value = 0 + 250*curData->fx_reverb_delay_with_mod;
    curData->fx_phaser_spread_with_mod_value = 0 + 100*curData->fx_phaser_spread_with_mod;
    // Play Position
    if (!play_pos_updated) {
        TJBox_Float32 beat = curData->play_pos/4/240/16;
        if (beat > 128) {
            beat -= 128;
            curData->play_pos = beat*16*240*4;
        }
        curData->play_pos += BATCH_SIZE*16.0f*240.0f*4.0f*curData->tempo/60/curData->system_sample_rate;
        curDSP->transport(curData->play_pos);
    }
    // Get Buffer Data
    if (curData->audio_in_l_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_l_buffer, 0, myBuffers->audio_in_l_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_l_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_l_buffer, 0, myBuffers->audio_in_l_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_l_samples_prev);
        }
    }
    if (curData->audio_in_r_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_r_buffer, 0, myBuffers->audio_in_r_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_r_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_r_buffer, 0, myBuffers->audio_in_r_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_r_samples_prev);
        }
    }
    if (curData->sidechain_in_l_connected) {
        JBox_GetDSPBufferData(myBuffers->sidechain_in_l_buffer, 0, myBuffers->sidechain_in_l_sample_count, (TJBox_AudioSample *)myBuffers->sidechain_in_l_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->sidechain_in_l_buffer, 0, myBuffers->sidechain_in_l_sample_count, (TJBox_AudioSample *)myBuffers->sidechain_in_l_samples_prev);
        }
    }
    if (curData->sidechain_in_r_connected) {
        JBox_GetDSPBufferData(myBuffers->sidechain_in_r_buffer, 0, myBuffers->sidechain_in_r_sample_count, (TJBox_AudioSample *)myBuffers->sidechain_in_r_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->sidechain_in_r_buffer, 0, myBuffers->sidechain_in_r_sample_count, (TJBox_AudioSample *)myBuffers->sidechain_in_r_samples_prev);
        }
    }
    // DSP Processing
    TJBox_AudioSample *in_samples[] = {
        myBuffers->audio_in_l_samples,
        myBuffers->audio_in_r_samples,
        myBuffers->sidechain_in_l_samples,
        myBuffers->sidechain_in_r_samples,
    };
    TJBox_AudioSample *out_samples[] = {
        myBuffers->audio_out_l_samples,
        myBuffers->audio_out_r_samples,
    };
    curDSP->process(in_samples, out_samples, BATCH_SIZE);
    // Silence Detection
    bool audio_out_l_silent = true;
    for (int i = 0; i < myBuffers->audio_out_l_sample_count; i++) {
        if (myBuffers->audio_out_l_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_l_samples[i] > kJBox_SilentThreshold) {
            audio_out_l_silent = false;
            break;
        }
    }
    if (!audio_out_l_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_l_buffer, 0, myBuffers->audio_out_l_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_l_samples);
    }
    bool audio_out_r_silent = true;
    for (int i = 0; i < myBuffers->audio_out_r_sample_count; i++) {
        if (myBuffers->audio_out_r_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_r_samples[i] > kJBox_SilentThreshold) {
            audio_out_r_silent = false;
            break;
        }
    }
    if (!audio_out_r_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_r_buffer, 0, myBuffers->audio_out_r_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_r_samples);
    }
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->note_on != prevOutputs->note_on) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[note_on_index], curOutputs->note_on);
        outDiff = true;
    }
    if (curOutputs->waveform_1 != prevOutputs->waveform_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_1_index], curOutputs->waveform_1);
        outDiff = true;
    }
    if (curOutputs->waveform_2 != prevOutputs->waveform_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_2_index], curOutputs->waveform_2);
        outDiff = true;
    }
    if (curOutputs->waveform_3 != prevOutputs->waveform_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_3_index], curOutputs->waveform_3);
        outDiff = true;
    }
    if (curOutputs->waveform_4 != prevOutputs->waveform_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_4_index], curOutputs->waveform_4);
        outDiff = true;
    }
    if (curOutputs->waveform_5 != prevOutputs->waveform_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_5_index], curOutputs->waveform_5);
        outDiff = true;
    }
    if (curOutputs->waveform_6 != prevOutputs->waveform_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_6_index], curOutputs->waveform_6);
        outDiff = true;
    }
    if (curOutputs->waveform_7 != prevOutputs->waveform_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_7_index], curOutputs->waveform_7);
        outDiff = true;
    }
    if (curOutputs->waveform_8 != prevOutputs->waveform_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_8_index], curOutputs->waveform_8);
        outDiff = true;
    }
    if (curOutputs->waveform_9 != prevOutputs->waveform_9) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_9_index], curOutputs->waveform_9);
        outDiff = true;
    }
    if (curOutputs->waveform_10 != prevOutputs->waveform_10) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_10_index], curOutputs->waveform_10);
        outDiff = true;
    }
    if (curOutputs->waveform_11 != prevOutputs->waveform_11) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_11_index], curOutputs->waveform_11);
        outDiff = true;
    }
    if (curOutputs->waveform_12 != prevOutputs->waveform_12) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_12_index], curOutputs->waveform_12);
        outDiff = true;
    }
    if (curOutputs->waveform_13 != prevOutputs->waveform_13) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_13_index], curOutputs->waveform_13);
        outDiff = true;
    }
    if (curOutputs->waveform_14 != prevOutputs->waveform_14) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_14_index], curOutputs->waveform_14);
        outDiff = true;
    }
    if (curOutputs->waveform_15 != prevOutputs->waveform_15) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_15_index], curOutputs->waveform_15);
        outDiff = true;
    }
    if (curOutputs->waveform_16 != prevOutputs->waveform_16) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_16_index], curOutputs->waveform_16);
        outDiff = true;
    }
    if (curOutputs->waveform_17 != prevOutputs->waveform_17) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_17_index], curOutputs->waveform_17);
        outDiff = true;
    }
    if (curOutputs->waveform_18 != prevOutputs->waveform_18) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_18_index], curOutputs->waveform_18);
        outDiff = true;
    }
    if (curOutputs->waveform_19 != prevOutputs->waveform_19) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_19_index], curOutputs->waveform_19);
        outDiff = true;
    }
    if (curOutputs->waveform_20 != prevOutputs->waveform_20) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_20_index], curOutputs->waveform_20);
        outDiff = true;
    }
    if (curOutputs->waveform_21 != prevOutputs->waveform_21) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_21_index], curOutputs->waveform_21);
        outDiff = true;
    }
    if (curOutputs->waveform_22 != prevOutputs->waveform_22) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_22_index], curOutputs->waveform_22);
        outDiff = true;
    }
    if (curOutputs->waveform_23 != prevOutputs->waveform_23) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_23_index], curOutputs->waveform_23);
        outDiff = true;
    }
    if (curOutputs->waveform_24 != prevOutputs->waveform_24) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_24_index], curOutputs->waveform_24);
        outDiff = true;
    }
    if (curOutputs->waveform_25 != prevOutputs->waveform_25) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_25_index], curOutputs->waveform_25);
        outDiff = true;
    }
    if (curOutputs->waveform_26 != prevOutputs->waveform_26) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_26_index], curOutputs->waveform_26);
        outDiff = true;
    }
    if (curOutputs->waveform_27 != prevOutputs->waveform_27) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_27_index], curOutputs->waveform_27);
        outDiff = true;
    }
    if (curOutputs->waveform_28 != prevOutputs->waveform_28) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_28_index], curOutputs->waveform_28);
        outDiff = true;
    }
    if (curOutputs->waveform_29 != prevOutputs->waveform_29) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_29_index], curOutputs->waveform_29);
        outDiff = true;
    }
    if (curOutputs->waveform_30 != prevOutputs->waveform_30) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_30_index], curOutputs->waveform_30);
        outDiff = true;
    }
    if (curOutputs->waveform_31 != prevOutputs->waveform_31) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_31_index], curOutputs->waveform_31);
        outDiff = true;
    }
    if (curOutputs->waveform_32 != prevOutputs->waveform_32) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_32_index], curOutputs->waveform_32);
        outDiff = true;
    }
    if (curOutputs->waveform_33 != prevOutputs->waveform_33) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_33_index], curOutputs->waveform_33);
        outDiff = true;
    }
    if (curOutputs->waveform_34 != prevOutputs->waveform_34) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_34_index], curOutputs->waveform_34);
        outDiff = true;
    }
    if (curOutputs->waveform_35 != prevOutputs->waveform_35) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_35_index], curOutputs->waveform_35);
        outDiff = true;
    }
    if (curOutputs->waveform_36 != prevOutputs->waveform_36) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_36_index], curOutputs->waveform_36);
        outDiff = true;
    }
    if (curOutputs->waveform_37 != prevOutputs->waveform_37) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_37_index], curOutputs->waveform_37);
        outDiff = true;
    }
    if (curOutputs->waveform_38 != prevOutputs->waveform_38) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_38_index], curOutputs->waveform_38);
        outDiff = true;
    }
    if (curOutputs->waveform_39 != prevOutputs->waveform_39) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_39_index], curOutputs->waveform_39);
        outDiff = true;
    }
    if (curOutputs->waveform_40 != prevOutputs->waveform_40) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_40_index], curOutputs->waveform_40);
        outDiff = true;
    }
    if (curOutputs->waveform_41 != prevOutputs->waveform_41) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_41_index], curOutputs->waveform_41);
        outDiff = true;
    }
    if (curOutputs->waveform_42 != prevOutputs->waveform_42) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_42_index], curOutputs->waveform_42);
        outDiff = true;
    }
    if (curOutputs->waveform_43 != prevOutputs->waveform_43) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_43_index], curOutputs->waveform_43);
        outDiff = true;
    }
    if (curOutputs->waveform_44 != prevOutputs->waveform_44) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_44_index], curOutputs->waveform_44);
        outDiff = true;
    }
    if (curOutputs->waveform_45 != prevOutputs->waveform_45) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_45_index], curOutputs->waveform_45);
        outDiff = true;
    }
    if (curOutputs->waveform_46 != prevOutputs->waveform_46) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_46_index], curOutputs->waveform_46);
        outDiff = true;
    }
    if (curOutputs->waveform_47 != prevOutputs->waveform_47) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_47_index], curOutputs->waveform_47);
        outDiff = true;
    }
    if (curOutputs->waveform_48 != prevOutputs->waveform_48) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_48_index], curOutputs->waveform_48);
        outDiff = true;
    }
    if (curOutputs->waveform_49 != prevOutputs->waveform_49) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_49_index], curOutputs->waveform_49);
        outDiff = true;
    }
    if (curOutputs->waveform_50 != prevOutputs->waveform_50) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_50_index], curOutputs->waveform_50);
        outDiff = true;
    }
    if (curOutputs->waveform_51 != prevOutputs->waveform_51) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_51_index], curOutputs->waveform_51);
        outDiff = true;
    }
    if (curOutputs->waveform_52 != prevOutputs->waveform_52) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_52_index], curOutputs->waveform_52);
        outDiff = true;
    }
    if (curOutputs->waveform_53 != prevOutputs->waveform_53) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_53_index], curOutputs->waveform_53);
        outDiff = true;
    }
    if (curOutputs->waveform_54 != prevOutputs->waveform_54) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_54_index], curOutputs->waveform_54);
        outDiff = true;
    }
    if (curOutputs->waveform_55 != prevOutputs->waveform_55) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_55_index], curOutputs->waveform_55);
        outDiff = true;
    }
    if (curOutputs->waveform_56 != prevOutputs->waveform_56) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[waveform_56_index], curOutputs->waveform_56);
        outDiff = true;
    }
    if (curOutputs->note_seq_cur_step != prevOutputs->note_seq_cur_step) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[note_seq_cur_step_index], curOutputs->note_seq_cur_step);
        outDiff = true;
    }
    if (curOutputs->cc_seq_cur_step != prevOutputs->cc_seq_cur_step) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[cc_seq_cur_step_index], curOutputs->cc_seq_cur_step);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_1 != prevOutputs->lfo_waveform_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_1_index], curOutputs->lfo_waveform_1);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_2 != prevOutputs->lfo_waveform_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_2_index], curOutputs->lfo_waveform_2);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_3 != prevOutputs->lfo_waveform_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_3_index], curOutputs->lfo_waveform_3);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_4 != prevOutputs->lfo_waveform_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_4_index], curOutputs->lfo_waveform_4);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_5 != prevOutputs->lfo_waveform_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_5_index], curOutputs->lfo_waveform_5);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_6 != prevOutputs->lfo_waveform_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_6_index], curOutputs->lfo_waveform_6);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_7 != prevOutputs->lfo_waveform_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_7_index], curOutputs->lfo_waveform_7);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_8 != prevOutputs->lfo_waveform_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_8_index], curOutputs->lfo_waveform_8);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_9 != prevOutputs->lfo_waveform_9) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_9_index], curOutputs->lfo_waveform_9);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_10 != prevOutputs->lfo_waveform_10) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_10_index], curOutputs->lfo_waveform_10);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_11 != prevOutputs->lfo_waveform_11) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_11_index], curOutputs->lfo_waveform_11);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_12 != prevOutputs->lfo_waveform_12) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_12_index], curOutputs->lfo_waveform_12);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_13 != prevOutputs->lfo_waveform_13) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_13_index], curOutputs->lfo_waveform_13);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_14 != prevOutputs->lfo_waveform_14) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_14_index], curOutputs->lfo_waveform_14);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_15 != prevOutputs->lfo_waveform_15) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_15_index], curOutputs->lfo_waveform_15);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_16 != prevOutputs->lfo_waveform_16) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_16_index], curOutputs->lfo_waveform_16);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_17 != prevOutputs->lfo_waveform_17) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_17_index], curOutputs->lfo_waveform_17);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_18 != prevOutputs->lfo_waveform_18) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_18_index], curOutputs->lfo_waveform_18);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_19 != prevOutputs->lfo_waveform_19) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_19_index], curOutputs->lfo_waveform_19);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_20 != prevOutputs->lfo_waveform_20) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_20_index], curOutputs->lfo_waveform_20);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_21 != prevOutputs->lfo_waveform_21) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_21_index], curOutputs->lfo_waveform_21);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_22 != prevOutputs->lfo_waveform_22) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_22_index], curOutputs->lfo_waveform_22);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_23 != prevOutputs->lfo_waveform_23) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_23_index], curOutputs->lfo_waveform_23);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_24 != prevOutputs->lfo_waveform_24) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_24_index], curOutputs->lfo_waveform_24);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_25 != prevOutputs->lfo_waveform_25) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_25_index], curOutputs->lfo_waveform_25);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_26 != prevOutputs->lfo_waveform_26) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_26_index], curOutputs->lfo_waveform_26);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_27 != prevOutputs->lfo_waveform_27) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_27_index], curOutputs->lfo_waveform_27);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_28 != prevOutputs->lfo_waveform_28) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_28_index], curOutputs->lfo_waveform_28);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_29 != prevOutputs->lfo_waveform_29) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_29_index], curOutputs->lfo_waveform_29);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_30 != prevOutputs->lfo_waveform_30) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_30_index], curOutputs->lfo_waveform_30);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_31 != prevOutputs->lfo_waveform_31) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_31_index], curOutputs->lfo_waveform_31);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_32 != prevOutputs->lfo_waveform_32) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_32_index], curOutputs->lfo_waveform_32);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_33 != prevOutputs->lfo_waveform_33) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_33_index], curOutputs->lfo_waveform_33);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_34 != prevOutputs->lfo_waveform_34) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_34_index], curOutputs->lfo_waveform_34);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_35 != prevOutputs->lfo_waveform_35) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_35_index], curOutputs->lfo_waveform_35);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_36 != prevOutputs->lfo_waveform_36) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_36_index], curOutputs->lfo_waveform_36);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_37 != prevOutputs->lfo_waveform_37) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_37_index], curOutputs->lfo_waveform_37);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_38 != prevOutputs->lfo_waveform_38) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_38_index], curOutputs->lfo_waveform_38);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_39 != prevOutputs->lfo_waveform_39) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_39_index], curOutputs->lfo_waveform_39);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_40 != prevOutputs->lfo_waveform_40) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_40_index], curOutputs->lfo_waveform_40);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_41 != prevOutputs->lfo_waveform_41) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_41_index], curOutputs->lfo_waveform_41);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_42 != prevOutputs->lfo_waveform_42) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_42_index], curOutputs->lfo_waveform_42);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_43 != prevOutputs->lfo_waveform_43) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_43_index], curOutputs->lfo_waveform_43);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_44 != prevOutputs->lfo_waveform_44) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_44_index], curOutputs->lfo_waveform_44);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_45 != prevOutputs->lfo_waveform_45) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_45_index], curOutputs->lfo_waveform_45);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_46 != prevOutputs->lfo_waveform_46) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_46_index], curOutputs->lfo_waveform_46);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_47 != prevOutputs->lfo_waveform_47) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_47_index], curOutputs->lfo_waveform_47);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_48 != prevOutputs->lfo_waveform_48) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_48_index], curOutputs->lfo_waveform_48);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_49 != prevOutputs->lfo_waveform_49) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_49_index], curOutputs->lfo_waveform_49);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_50 != prevOutputs->lfo_waveform_50) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_50_index], curOutputs->lfo_waveform_50);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_51 != prevOutputs->lfo_waveform_51) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_51_index], curOutputs->lfo_waveform_51);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_52 != prevOutputs->lfo_waveform_52) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_52_index], curOutputs->lfo_waveform_52);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_53 != prevOutputs->lfo_waveform_53) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_53_index], curOutputs->lfo_waveform_53);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_54 != prevOutputs->lfo_waveform_54) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_54_index], curOutputs->lfo_waveform_54);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_55 != prevOutputs->lfo_waveform_55) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_55_index], curOutputs->lfo_waveform_55);
        outDiff = true;
    }
    if (curOutputs->lfo_waveform_56 != prevOutputs->lfo_waveform_56) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[lfo_waveform_56_index], curOutputs->lfo_waveform_56);
        outDiff = true;
    }
    if (curOutputs->double_click_timer != prevOutputs->double_click_timer) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[double_click_timer_index], curOutputs->double_click_timer);
        outDiff = true;
    }
    // Write CV Output
    if (curOutputs->cv_out_mod_env1 != prevOutputs->cv_out_mod_env1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mod_env1);
        outDiff = true;
    }
    if (curOutputs->cv_out_mod_env2 != prevOutputs->cv_out_mod_env2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mod_env2);
        outDiff = true;
    }
    if (curOutputs->cv_out_mod_env3 != prevOutputs->cv_out_mod_env3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mod_env3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mod_env3);
        outDiff = true;
    }
    if (curOutputs->cv_out_amp_env1 != prevOutputs->cv_out_amp_env1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_amp_env1);
        outDiff = true;
    }
    if (curOutputs->cv_out_amp_env2 != prevOutputs->cv_out_amp_env2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_amp_env2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_amp_env2);
        outDiff = true;
    }
    if (curOutputs->cv_out_lfo_1 != prevOutputs->cv_out_lfo_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_lfo_2 != prevOutputs->cv_out_lfo_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_lfo_3 != prevOutputs->cv_out_lfo_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_lfo_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_lfo_3);
        outDiff = true;
    }
    if (curOutputs->cv_out_seq_gate != prevOutputs->cv_out_seq_gate) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_gate");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_seq_gate);
        outDiff = true;
    }
    if (curOutputs->cv_out_seq_note != prevOutputs->cv_out_seq_note) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_seq_note");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_seq_note);
        outDiff = true;
    }
    if (curOutputs->cv_out_cc1 != prevOutputs->cv_out_cc1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_cc1);
        outDiff = true;
    }
    if (curOutputs->cv_out_cc2 != prevOutputs->cv_out_cc2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_cc2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_cc2);
        outDiff = true;
    }
    if (curOutputs->cv_out_1 != prevOutputs->cv_out_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_1);
        outDiff = true;
    }
    if (curOutputs->cv_out_2 != prevOutputs->cv_out_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_2);
        outDiff = true;
    }
    if (curOutputs->cv_out_3 != prevOutputs->cv_out_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
        JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_3);
        outDiff = true;
    }
    if (outDiff) {
        // Update previous outputs
        prevOutputs->copy(curOutputs);
    }
    // Release Native Objects
    curData->osc1_native_object = NULL;
    curData->osc2_native_object = NULL;
    curData->osc3_native_object = NULL;
    curData->osc4_native_object = NULL;
    curData->lfo_native_object = NULL;
    curData->user_sample_native_object_osc1 = NULL;
    curData->user_sample_native_object_osc2 = NULL;
    curData->user_sample_native_object_osc3 = NULL;
    curData->user_sample_native_object_osc4 = NULL;
    curData->mod_env12_native_object_morph_off = NULL;
    curData->mod_env12_native_object_morph_fade = NULL;
    curData->mod_env12_native_object_morph_spec = NULL;
    curData->mod_env23_native_object_morph_off = NULL;
    curData->mod_env23_native_object_morph_fade = NULL;
    curData->mod_env23_native_object_morph_spec = NULL;
    curData->mod_env123_native_object_morph_off = NULL;
    curData->mod_env123_native_object_morph_fade = NULL;
    curData->mod_env123_native_object_morph_spec = NULL;
    curData->amp_env12_native_object_morph_off = NULL;
    curData->amp_env12_native_object_morph_fade = NULL;
    curData->amp_env12_native_object_morph_spec = NULL;
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
}



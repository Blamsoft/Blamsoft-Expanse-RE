-- Expanse Hyperwave Synthesizer Properties Script
-- Copyright 2015 Blamsoft, Inc.
format_version = "2.0"

custom_properties = jbox.property_set{
    document_owner = {
        properties = {
            pitch_bend = jbox.performance_pitchbend{
                property_tag = 0,
                ui_name = jbox.ui_text("Pitch Wheel"),
            },
            mod_wheel = jbox.performance_modwheel{
                property_tag = 1,
                ui_name = jbox.ui_text("Mod Wheel"),
            },
            expression = jbox.performance_expression{
                property_tag = 2,
            },
            aftertouch = jbox.performance_aftertouch{
                property_tag = 3,
            },
            breath_control = jbox.performance_breathcontrol{
                property_tag = 4,
            },
            sustain_pedal = jbox.performance_sustainpedal{
                property_tag = 5,
            },
            pitch_wheel_range = jbox.number{
                property_tag = 6,
                default = 2,
                steps = 25,
                ui_name = jbox.ui_text("Pitch Wheel Range"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("  0"),
                    jbox.ui_text("  1"),
                    jbox.ui_text("  2"),
                    jbox.ui_text("  3"),
                    jbox.ui_text("  4"),
                    jbox.ui_text("  5"),
                    jbox.ui_text("  6"),
                    jbox.ui_text("  7"),
                    jbox.ui_text("  8"),
                    jbox.ui_text("  9"),
                    jbox.ui_text(" 10"),
                    jbox.ui_text(" 11"),
                    jbox.ui_text(" 12"),
                    jbox.ui_text(" 13"),
                    jbox.ui_text(" 14"),
                    jbox.ui_text(" 15"),
                    jbox.ui_text(" 16"),
                    jbox.ui_text(" 17"),
                    jbox.ui_text(" 18"),
                    jbox.ui_text(" 19"),
                    jbox.ui_text(" 20"),
                    jbox.ui_text(" 21"),
                    jbox.ui_text(" 22"),
                    jbox.ui_text(" 23"),
                    jbox.ui_text(" 24"),
                },
            },
            polyphony = jbox.number{
                property_tag = 7,
                default = 7,
                steps = 12,
                ui_name = jbox.ui_text("Polyphony"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("  1"),
                    jbox.ui_text("  2"),
                    jbox.ui_text("  3"),
                    jbox.ui_text("  4"),
                    jbox.ui_text("  5"),
                    jbox.ui_text("  6"),
                    jbox.ui_text("  7"),
                    jbox.ui_text("  8"),
                    jbox.ui_text("  9"),
                    jbox.ui_text(" 10"),
                    jbox.ui_text(" 11"),
                    jbox.ui_text(" 12"),
                },
            },
            legato = jbox.number{
                property_tag = 8,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Keyboard Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Retrig"),
                    jbox.ui_text("Legato"),
                },
            },
            portamento_amount = jbox.number{
                property_tag = 9,
                default = 0,
                ui_name = jbox.ui_text("Portamento"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            portamento_mode = jbox.number{
                property_tag = 10,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Portamento Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Auto"),
                    jbox.ui_text("On"),
                },
            },
            portamento_glide_mode = jbox.number{
                property_tag = 11,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Glide Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Gliss"),
                    jbox.ui_text("Glide"),
                },
            },
            portamento_time_mode = jbox.number{
                property_tag = 12,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Time Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pitch"),
                    jbox.ui_text("Time"),
                },
            },
            volume = jbox.number{
                property_tag = 13,
                default = 0.7,
                ui_name = jbox.ui_text("Volume"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 20*math.log10(math.pow(data_value, 3));
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(math.pow(10, (gui_value/20)), 1/3);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1}
                    },
                })
            },
            note_seq_mode = jbox.number{
                property_tag = 14,
                default = 0,
                steps = 6,
                ui_name = jbox.ui_text("Note Sequencer Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Rep"),
                    jbox.ui_text("Step"),
                    jbox.ui_text("Shot"),
                    jbox.ui_text("Mod"),
                    jbox.ui_text("Run"),
                },
            },
            note_seq_rate = jbox.number{
                property_tag = 15,
                default = 7,
                steps = 15,
                ui_name = jbox.ui_text("Note Sequencer Rate"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            note_seq_swing = jbox.number{
                property_tag = 16,
                default = 0.5,
                ui_name = jbox.ui_text("Note Sequencer Swing"),
                ui_type = jbox.ui_linear{
                    min = 25,
                    max = 75,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            note_seq_direction = jbox.number{
                property_tag = 17,
                default = 0,
                steps = 5,
                ui_name = jbox.ui_text("Note Sequencer Direction"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("For"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Pend 1"),
                    jbox.ui_text("Pend 2"),
                    jbox.ui_text("Rand"),
                },
            },
            note_seq_select = jbox.number{
                property_tag = 18,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Note Sequencer Steps Range"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1-8"),
                    jbox.ui_text("9-16"),
                },
            },
            note_seq_num_steps = jbox.number{
                property_tag = 19,
                default = 3,
                ui_name = jbox.ui_text("Note Sequencer Number of Steps"),
                steps = 16,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 16,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            note_seq_notes = jbox.string{
                property_tag = 20,
                default = "84100000841000008410000084100000841000008410000084100000841000008410000084100000841000008410000084100000841000008410000084100000",
                ui_name = jbox.ui_text("Note Sequencer Notes"),
            },
            note_seq_gates = jbox.string{
                property_tag = 21,
                default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000",
                ui_name = jbox.ui_text("Note Sequencer Gates"),
            },
            note_seq_velocities = jbox.string{
                property_tag = 22,
                default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000",
                ui_name = jbox.ui_text("Note Sequencer Velocities"),
            },
            cc_seq_mode = jbox.number{
                property_tag = 23,
                default = 0,
                steps = 6,
                ui_name = jbox.ui_text("CC Sequencer Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mono"),
                    jbox.ui_text("Poly"),
                    jbox.ui_text("Step"),
                    jbox.ui_text("Shot"),
                    jbox.ui_text("LFO"),
                },
            },
            cc_seq_rate = jbox.number{
                property_tag = 24,
                default = 7,
                steps = 15,
                ui_name = jbox.ui_text("CC Sequencer Rate"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            cc_seq_swing = jbox.number{
                property_tag = 25,
                default = 0.5,
                ui_name = jbox.ui_text("CC Sequencer Swing"),
                ui_type = jbox.ui_linear{
                    min = 25,
                    max = 75,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            cc_seq_direction = jbox.number{
                property_tag = 26,
                default = 0,
                steps = 5,
                ui_name = jbox.ui_text("CC Sequencer Direction"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("For"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Pend 1"),
                    jbox.ui_text("Pend 2"),
                    jbox.ui_text("Rand"),
                },
            },
            cc_seq_select = jbox.number{
                property_tag = 27,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("CC Sequencer Steps Range"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1-8"),
                    jbox.ui_text("9-16"),
                },
            },
            cc_seq_num_steps = jbox.number{
                property_tag = 28,
                default = 3,
                ui_name = jbox.ui_text("CC Sequencer Number of Steps"),
                steps = 16,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 16,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            cc_seq_cc1 = jbox.string{
                property_tag = 29,
                default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000",
                ui_name = jbox.ui_text("CC Sequencer CC 1"),
            },
            cc_seq_cc2 = jbox.string{
                property_tag = 30,
                default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000",
                ui_name = jbox.ui_text("CC Sequencer CC 2"),
            },
            cc_seq_cc1_lag = jbox.number{
                property_tag = 31,
                default = 0,
                ui_name = jbox.ui_text("CC Sequencer CC 1 Lag"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 250,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            cc_seq_cc2_lag = jbox.number{
                property_tag = 32,
                default = 0,
                ui_name = jbox.ui_text("CC Sequencer CC 2 Lag"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 250,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc_select = jbox.number{
                property_tag = 33,
                default = 0,
                ui_name = jbox.ui_text("OSC Selection"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc1_wavetable_select = jbox.number{
                property_tag = 34,
                default = 1000,
                ui_name = jbox.ui_text("OSC 1 Waveform"),
                steps = 1001,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 1001,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc2_wavetable_select = jbox.number{
                property_tag = 35,
                default = 1000,
                ui_name = jbox.ui_text("OSC 2 Waveform"),
                steps = 1001,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 1001,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc3_wavetable_select = jbox.number{
                property_tag = 36,
                default = 1000,
                ui_name = jbox.ui_text("OSC 3 Waveform"),
                steps = 1001,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 1001,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc4_wavetable_select = jbox.number{
                property_tag = 37,
                default = 1000,
                ui_name = jbox.ui_text("OSC 4 Waveform"),
                steps = 1001,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 1001,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc1_wavetable_position = jbox.number{
                property_tag = 38,
                default = 0.501960784313725,
                ui_name = jbox.ui_text("OSC 1 Wavetable Position"),
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 256,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc2_wavetable_position = jbox.number{
                property_tag = 39,
                default = 0.501960784313725,
                ui_name = jbox.ui_text("OSC 2 Wavetable Position"),
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 256,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc3_wavetable_position = jbox.number{
                property_tag = 40,
                default = 0.501960784313725,
                ui_name = jbox.ui_text("OSC 3 Wavetable Position"),
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 256,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc4_wavetable_position = jbox.number{
                property_tag = 41,
                default = 0.501960784313725,
                ui_name = jbox.ui_text("OSC 4 Wavetable Position"),
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 256,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc1_morph_select = jbox.number{
                property_tag = 42,
                default = 0,
                steps = 19,
                ui_name = jbox.ui_text("OSC 1 Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade - 2 Frames"),
                    jbox.ui_text("Crossfade - 3 Frames"),
                    jbox.ui_text("Crossfade - 4 Frames"),
                    jbox.ui_text("Crossfade - 5 Frames"),
                    jbox.ui_text("Crossfade - 6 Frames"),
                    jbox.ui_text("Crossfade - 7 Frames"),
                    jbox.ui_text("Crossfade - 8 Frames"),
                    jbox.ui_text("Crossfade - 9 Frames"),
                    jbox.ui_text("Crossfade - All Frames"),
                    jbox.ui_text("Spectral Morph - 2 Frames"),
                    jbox.ui_text("Spectral Morph - 3 Frames"),
                    jbox.ui_text("Spectral Morph - 4 Frames"),
                    jbox.ui_text("Spectral Morph - 5 Frames"),
                    jbox.ui_text("Spectral Morph - 6 Frames"),
                    jbox.ui_text("Spectral Morph - 7 Frames"),
                    jbox.ui_text("Spectral Morph - 8 Frames"),
                    jbox.ui_text("Spectral Morph - 9 Frames"),
                    jbox.ui_text("Spectral Morph - All Frames"),
                },
            },
            osc2_morph_select = jbox.number{
                property_tag = 43,
                default = 0,
                steps = 19,
                ui_name = jbox.ui_text("OSC 2 Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade - 2 Frames"),
                    jbox.ui_text("Crossfade - 3 Frames"),
                    jbox.ui_text("Crossfade - 4 Frames"),
                    jbox.ui_text("Crossfade - 5 Frames"),
                    jbox.ui_text("Crossfade - 6 Frames"),
                    jbox.ui_text("Crossfade - 7 Frames"),
                    jbox.ui_text("Crossfade - 8 Frames"),
                    jbox.ui_text("Crossfade - 9 Frames"),
                    jbox.ui_text("Crossfade - All Frames"),
                    jbox.ui_text("Spectral Morph - 2 Frames"),
                    jbox.ui_text("Spectral Morph - 3 Frames"),
                    jbox.ui_text("Spectral Morph - 4 Frames"),
                    jbox.ui_text("Spectral Morph - 5 Frames"),
                    jbox.ui_text("Spectral Morph - 6 Frames"),
                    jbox.ui_text("Spectral Morph - 7 Frames"),
                    jbox.ui_text("Spectral Morph - 8 Frames"),
                    jbox.ui_text("Spectral Morph - 9 Frames"),
                    jbox.ui_text("Spectral Morph - All Frames"),
                },
            },
            osc3_morph_select = jbox.number{
                property_tag = 44,
                default = 0,
                steps = 19,
                ui_name = jbox.ui_text("OSC 3 Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade - 2 Frames"),
                    jbox.ui_text("Crossfade - 3 Frames"),
                    jbox.ui_text("Crossfade - 4 Frames"),
                    jbox.ui_text("Crossfade - 5 Frames"),
                    jbox.ui_text("Crossfade - 6 Frames"),
                    jbox.ui_text("Crossfade - 7 Frames"),
                    jbox.ui_text("Crossfade - 8 Frames"),
                    jbox.ui_text("Crossfade - 9 Frames"),
                    jbox.ui_text("Crossfade - All Frames"),
                    jbox.ui_text("Spectral Morph - 2 Frames"),
                    jbox.ui_text("Spectral Morph - 3 Frames"),
                    jbox.ui_text("Spectral Morph - 4 Frames"),
                    jbox.ui_text("Spectral Morph - 5 Frames"),
                    jbox.ui_text("Spectral Morph - 6 Frames"),
                    jbox.ui_text("Spectral Morph - 7 Frames"),
                    jbox.ui_text("Spectral Morph - 8 Frames"),
                    jbox.ui_text("Spectral Morph - 9 Frames"),
                    jbox.ui_text("Spectral Morph - All Frames"),
                },
            },
            osc4_morph_select = jbox.number{
                property_tag = 45,
                default = 0,
                steps = 19,
                ui_name = jbox.ui_text("OSC 4 Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade - 2 Frames"),
                    jbox.ui_text("Crossfade - 3 Frames"),
                    jbox.ui_text("Crossfade - 4 Frames"),
                    jbox.ui_text("Crossfade - 5 Frames"),
                    jbox.ui_text("Crossfade - 6 Frames"),
                    jbox.ui_text("Crossfade - 7 Frames"),
                    jbox.ui_text("Crossfade - 8 Frames"),
                    jbox.ui_text("Crossfade - 9 Frames"),
                    jbox.ui_text("Crossfade - All Frames"),
                    jbox.ui_text("Spectral Morph - 2 Frames"),
                    jbox.ui_text("Spectral Morph - 3 Frames"),
                    jbox.ui_text("Spectral Morph - 4 Frames"),
                    jbox.ui_text("Spectral Morph - 5 Frames"),
                    jbox.ui_text("Spectral Morph - 6 Frames"),
                    jbox.ui_text("Spectral Morph - 7 Frames"),
                    jbox.ui_text("Spectral Morph - 8 Frames"),
                    jbox.ui_text("Spectral Morph - 9 Frames"),
                    jbox.ui_text("Spectral Morph - All Frames"),
                },
            },
            osc1_env_morph_select = jbox.number{
                property_tag = 46,
                default = 1,
                steps = 3,
                ui_name = jbox.ui_text("OSC 1 Envelope Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade"),
                    jbox.ui_text("Spectral Morph"),
                },
            },
            osc2_env_morph_select = jbox.number{
                property_tag = 47,
                default = 1,
                steps = 3,
                ui_name = jbox.ui_text("OSC 2 Envelope Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade"),
                    jbox.ui_text("Spectral Morph"),
                },
            },
            osc3_env_morph_select = jbox.number{
                property_tag = 48,
                default = 1,
                steps = 3,
                ui_name = jbox.ui_text("OSC 3 Envelope Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade"),
                    jbox.ui_text("Spectral Morph"),
                },
            },
            osc4_env_morph_select = jbox.number{
                property_tag = 49,
                default = 1,
                steps = 3,
                ui_name = jbox.ui_text("OSC 4 Envelope Morph Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Crossfade"),
                    jbox.ui_text("Spectral Morph"),
                },
            },
            osc1_random = jbox.number{
                property_tag = 50,
                default = 1,
                ui_name = jbox.ui_text("OSC 1 Random Phase"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_random = jbox.number{
                property_tag = 51,
                default = 1,
                ui_name = jbox.ui_text("OSC 2 Random Phase"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_random = jbox.number{
                property_tag = 52,
                default = 1,
                ui_name = jbox.ui_text("OSC 3 Random Phase"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_random = jbox.number{
                property_tag = 53,
                default = 1,
                ui_name = jbox.ui_text("OSC 4 Random Phase"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_noise = jbox.number{
                property_tag = 54,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Noise Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_noise = jbox.number{
                property_tag = 55,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Noise Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_noise = jbox.number{
                property_tag = 56,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Noise Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_noise = jbox.number{
                property_tag = 57,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Noise Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_mod1_select = jbox.number{
                property_tag = 58,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 1 Mod 1 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc2_mod1_select = jbox.number{
                property_tag = 59,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 2 Mod 1 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc3_mod1_select = jbox.number{
                property_tag = 60,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 3 Mod 1 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc4_mod1_select = jbox.number{
                property_tag = 61,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 4 Mod 1 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc1_mod2_select = jbox.number{
                property_tag = 62,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 1 Mod 2 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc2_mod2_select = jbox.number{
                property_tag = 63,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 2 Mod 2 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc3_mod2_select = jbox.number{
                property_tag = 64,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 3 Mod 2 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc4_mod2_select = jbox.number{
                property_tag = 65,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("OSC 4 Mod 2 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                },
            },
            osc1_mod3_select = jbox.number{
                property_tag = 66,
                default = 0,
                steps = 35,
                ui_name = jbox.ui_text("OSC 1 Mod 3 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                    jbox.ui_text("Pluck"),
                    jbox.ui_text("FM-1"),
                    jbox.ui_text("FM-2"),
                    jbox.ui_text("FM-3"),
                    jbox.ui_text("FM-4"),
                    jbox.ui_text("RM-1"),
                    jbox.ui_text("RM-2"),
                    jbox.ui_text("RM-3"),
                    jbox.ui_text("RM-4"),
                },
            },
            osc2_mod3_select = jbox.number{
                property_tag = 67,
                default = 0,
                steps = 35,
                ui_name = jbox.ui_text("OSC 2 Mod 3 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                    jbox.ui_text("Pluck"),
                    jbox.ui_text("FM-1"),
                    jbox.ui_text("FM-2"),
                    jbox.ui_text("FM-3"),
                    jbox.ui_text("FM-4"),
                    jbox.ui_text("RM-1"),
                    jbox.ui_text("RM-2"),
                    jbox.ui_text("RM-3"),
                    jbox.ui_text("RM-4"),
                },
            },
            osc3_mod3_select = jbox.number{
                property_tag = 68,
                default = 0,
                steps = 35,
                ui_name = jbox.ui_text("OSC 3 Mod 3 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                    jbox.ui_text("Pluck"),
                    jbox.ui_text("FM-1"),
                    jbox.ui_text("FM-2"),
                    jbox.ui_text("FM-3"),
                    jbox.ui_text("FM-4"),
                    jbox.ui_text("RM-1"),
                    jbox.ui_text("RM-2"),
                    jbox.ui_text("RM-3"),
                    jbox.ui_text("RM-4"),
                },
            },
            osc4_mod3_select = jbox.number{
                property_tag = 69,
                default = 0,
                steps = 35,
                ui_name = jbox.ui_text("OSC 4 Mod 3 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("FM"),
                    jbox.ui_text("PD"),
                    jbox.ui_text("RM"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Inv"),
                    jbox.ui_text("Rev"),
                    jbox.ui_text("Dec"),
                    jbox.ui_text("Quan"),
                    jbox.ui_text("Clip"),
                    jbox.ui_text("Fold"),
                    jbox.ui_text("Sat"),
                    jbox.ui_text("Pinch"),
                    jbox.ui_text("Gate"),
                    jbox.ui_text("Juno"),
                    jbox.ui_text("Mirror"),
                    jbox.ui_text("Zoom"),
                    jbox.ui_text("Wrap"),
                    jbox.ui_text("LP"),
                    jbox.ui_text("HP"),
                    jbox.ui_text("Phase"),
                    jbox.ui_text("In"),
                    jbox.ui_text("Out"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Even"),
                    jbox.ui_text("Odd"),
                    jbox.ui_text("Pluck"),
                    jbox.ui_text("FM-1"),
                    jbox.ui_text("FM-2"),
                    jbox.ui_text("FM-3"),
                    jbox.ui_text("FM-4"),
                    jbox.ui_text("RM-1"),
                    jbox.ui_text("RM-2"),
                    jbox.ui_text("RM-3"),
                    jbox.ui_text("RM-4"),
                },
            },
            osc1_mod1_amount = jbox.number{
                property_tag = 70,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Mod 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_mod1_amount = jbox.number{
                property_tag = 71,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Mod 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_mod1_amount = jbox.number{
                property_tag = 72,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Mod 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_mod1_amount = jbox.number{
                property_tag = 73,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Mod 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_mod2_amount = jbox.number{
                property_tag = 74,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Mod 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_mod2_amount = jbox.number{
                property_tag = 75,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Mod 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_mod2_amount = jbox.number{
                property_tag = 76,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Mod 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_mod2_amount = jbox.number{
                property_tag = 77,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Mod 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_mod3_amount = jbox.number{
                property_tag = 78,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Mod 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_mod3_amount = jbox.number{
                property_tag = 79,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Mod 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_mod3_amount = jbox.number{
                property_tag = 80,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Mod 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_mod3_amount = jbox.number{
                property_tag = 81,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Mod 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_mod1_post = jbox.number{
                property_tag = 82,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 1 Mod 1 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc2_mod1_post = jbox.number{
                property_tag = 83,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 2 Mod 1 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc3_mod1_post = jbox.number{
                property_tag = 84,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 3 Mod 1 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc4_mod1_post = jbox.number{
                property_tag = 85,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 4 Mod 1 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc1_mod2_post = jbox.number{
                property_tag = 86,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 1 Mod 2 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc2_mod2_post = jbox.number{
                property_tag = 87,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 2 Mod 2 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc3_mod2_post = jbox.number{
                property_tag = 88,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 3 Mod 2 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc4_mod2_post = jbox.number{
                property_tag = 89,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 4 Mod 2 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc1_mod3_post = jbox.number{
                property_tag = 90,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 1 Mod 3 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc2_mod3_post = jbox.number{
                property_tag = 91,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 2 Mod 3 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc3_mod3_post = jbox.number{
                property_tag = 92,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 3 Mod 3 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            osc4_mod3_post = jbox.number{
                property_tag = 93,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 4 Mod 3 Routing"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Pre Harmonics"),
                    jbox.ui_text("Post Harmonics"),
                },
            },
            main_display_select = jbox.number{
                property_tag = 94,
                default = 0,
                steps = 4,
                ui_name = jbox.ui_text("Main Display Page"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Oscillator"),
                    jbox.ui_text("Note Sequencer"),
                    jbox.ui_text("CC Sequencer"),
                    jbox.ui_text("EQ"),
                },
            },
            osc_copy_buffer = jbox.string{
                property_tag = 95,
                default = "",
                persistence = "none",
                ui_name = jbox.ui_text("Oscillator Copy Buffer"),
            },
            harmonics_copy_buffer = jbox.string{
                property_tag = 96,
                default = "",
                persistence = "none",
                ui_name = jbox.ui_text("Oscillator Harmonics Copy Buffer"),
            },
            eq_copy_buffer = jbox.string{
                property_tag = 97,
                default = "",
                persistence = "none",
                ui_name = jbox.ui_text("Oscillator EQ Copy Buffer"),
            },
            env_copy_buffer = jbox.string{
                property_tag = 98,
                default = "",
                persistence = "none",
                ui_name = jbox.ui_text("Envelope Copy Buffer"),
            },
            editor_copy_buffer = jbox.string{
                property_tag = 99,
                default = "",
                persistence = "none",
                ui_name = jbox.ui_text("Editor Copy Buffer"),
            },
            osc1_magnitudes = jbox.string{
                property_tag = 100,
                default = "7f000000",
                ui_name = jbox.ui_text("OSC 1 Magnitudes"),
            },
            osc1_phases = jbox.string{
                property_tag = 101,
                default = "00000000",
                ui_name = jbox.ui_text("OSC 1 Phases"),
            },
            osc2_magnitudes = jbox.string{
                property_tag = 102,
                default = "7f000000",
                ui_name = jbox.ui_text("OSC 2 Magnitudes"),
            },
            osc2_phases = jbox.string{
                property_tag = 103,
                default = "00000000",
                ui_name = jbox.ui_text("OSC 2 Phases"),
            },
            osc3_magnitudes = jbox.string{
                property_tag = 104,
                default = "7f000000",
                ui_name = jbox.ui_text("OSC 3 Magnitudes"),
            },
            osc3_phases = jbox.string{
                property_tag = 105,
                default = "00000000",
                ui_name = jbox.ui_text("OSC 3 Phases"),
            },
            osc4_magnitudes = jbox.string{
                property_tag = 106,
                default = "7f000000",
                ui_name = jbox.ui_text("OSC 4 Magnitudes"),
            },
            osc4_phases = jbox.string{
                property_tag = 107,
                default = "00000000",
                ui_name = jbox.ui_text("OSC 4 Phases"),
            },
            osc1_kbd = jbox.number{
                property_tag = 108,
                default = 1,
                ui_name = jbox.ui_text("OSC 1 Keyboard Tracking"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_kbd = jbox.number{
                property_tag = 109,
                default = 1,
                ui_name = jbox.ui_text("OSC 2 Keyboard Tracking"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_kbd = jbox.number{
                property_tag = 110,
                default = 1,
                ui_name = jbox.ui_text("OSC 3 Keyboard Tracking"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_kbd = jbox.number{
                property_tag = 111,
                default = 1,
                ui_name = jbox.ui_text("OSC 4 Keyboard Tracking"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_drift = jbox.number{
                property_tag = 112,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Drift"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_drift = jbox.number{
                property_tag = 113,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Drift"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_drift = jbox.number{
                property_tag = 114,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Drift"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_drift = jbox.number{
                property_tag = 115,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Drift"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            harmonics_updating_string = jbox.string{
                property_tag = 116,
                default = "",
                persistence = "none",
                ui_name = jbox.ui_text("Harmonics Updating String"),
            },
            osc1_octave = jbox.number{
                property_tag = 117,
                default = 3,
                ui_name = jbox.ui_text("OSC 1 Octave"),
                steps = 7,
                ui_type = jbox.ui_linear{
                    min = -3,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc2_octave = jbox.number{
                property_tag = 118,
                default = 3,
                ui_name = jbox.ui_text("OSC 2 Octave"),
                steps = 7,
                ui_type = jbox.ui_linear{
                    min = -3,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc3_octave = jbox.number{
                property_tag = 119,
                default = 3,
                ui_name = jbox.ui_text("OSC 3 Octave"),
                steps = 7,
                ui_type = jbox.ui_linear{
                    min = -3,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc4_octave = jbox.number{
                property_tag = 120,
                default = 3,
                ui_name = jbox.ui_text("OSC 4 Octave"),
                steps = 7,
                ui_type = jbox.ui_linear{
                    min = -3,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc1_semi = jbox.number{
                property_tag = 121,
                default = 11,
                ui_name = jbox.ui_text("OSC 1 Semitones"),
                steps = 23,
                ui_type = jbox.ui_linear{
                    min = -11,
                    max = 11,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc2_semi = jbox.number{
                property_tag = 122,
                default = 11,
                ui_name = jbox.ui_text("OSC 2 Semitones"),
                steps = 23,
                ui_type = jbox.ui_linear{
                    min = -11,
                    max = 11,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc3_semi = jbox.number{
                property_tag = 123,
                default = 11,
                ui_name = jbox.ui_text("OSC 3 Semitones"),
                steps = 23,
                ui_type = jbox.ui_linear{
                    min = -11,
                    max = 11,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc4_semi = jbox.number{
                property_tag = 124,
                default = 11,
                ui_name = jbox.ui_text("OSC 4 Semitones"),
                steps = 23,
                ui_type = jbox.ui_linear{
                    min = -11,
                    max = 11,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc1_fine = jbox.number{
                property_tag = 125,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 1 Fine Tune"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            osc2_fine = jbox.number{
                property_tag = 126,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 2 Fine Tune"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            osc3_fine = jbox.number{
                property_tag = 127,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 3 Fine Tune"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            osc4_fine = jbox.number{
                property_tag = 128,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 4 Fine Tune"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            osc1_unison_tuning = jbox.number{
                property_tag = 129,
                default = 3,
                steps = 10,
                ui_name = jbox.ui_text("OSC 1 Unison Tuning"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Cube"),
                    jbox.ui_text("Square"),
                    jbox.ui_text("Exp"),
                    jbox.ui_text("Linear"),
                    jbox.ui_text("Log"),
                    jbox.ui_text("Sqrt"),
                    jbox.ui_text("Fourth"),
                    jbox.ui_text("Fifth"),
                    jbox.ui_text("Oct Up"),
                    jbox.ui_text("Oct Up/Dn"),
                },
            },
            osc2_unison_tuning = jbox.number{
                property_tag = 130,
                default = 3,
                steps = 10,
                ui_name = jbox.ui_text("OSC 2 Unison Tuning"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Cube"),
                    jbox.ui_text("Square"),
                    jbox.ui_text("Exp"),
                    jbox.ui_text("Linear"),
                    jbox.ui_text("Log"),
                    jbox.ui_text("Sqrt"),
                    jbox.ui_text("Fourth"),
                    jbox.ui_text("Fifth"),
                    jbox.ui_text("Oct Up"),
                    jbox.ui_text("Oct Up/Dn"),
                },
            },
            osc3_unison_tuning = jbox.number{
                property_tag = 131,
                default = 3,
                steps = 10,
                ui_name = jbox.ui_text("OSC 3 Unison Tuning"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Cube"),
                    jbox.ui_text("Square"),
                    jbox.ui_text("Exp"),
                    jbox.ui_text("Linear"),
                    jbox.ui_text("Log"),
                    jbox.ui_text("Sqrt"),
                    jbox.ui_text("Fourth"),
                    jbox.ui_text("Fifth"),
                    jbox.ui_text("Oct Up"),
                    jbox.ui_text("Oct Up/Dn"),
                },
            },
            osc4_unison_tuning = jbox.number{
                property_tag = 132,
                default = 3,
                steps = 10,
                ui_name = jbox.ui_text("OSC 4 Unison Tuning"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Cube"),
                    jbox.ui_text("Square"),
                    jbox.ui_text("Exp"),
                    jbox.ui_text("Linear"),
                    jbox.ui_text("Log"),
                    jbox.ui_text("Sqrt"),
                    jbox.ui_text("Fourth"),
                    jbox.ui_text("Fifth"),
                    jbox.ui_text("Oct Up"),
                    jbox.ui_text("Oct Up/Dn"),
                },
            },
            osc1_unison_density = jbox.number{
                property_tag = 133,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Unison Density"),
                steps = 8,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 8,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc2_unison_density = jbox.number{
                property_tag = 134,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Unison Density"),
                steps = 8,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 8,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc3_unison_density = jbox.number{
                property_tag = 135,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Unison Density"),
                steps = 8,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 8,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc4_unison_density = jbox.number{
                property_tag = 136,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Unison Density"),
                steps = 8,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 8,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc1_unison_blend = jbox.number{
                property_tag = 137,
                default = 1,
                ui_name = jbox.ui_text("OSC 1 Unison Blend"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_unison_blend = jbox.number{
                property_tag = 138,
                default = 1,
                ui_name = jbox.ui_text("OSC 2 Unison Blend"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_unison_blend = jbox.number{
                property_tag = 139,
                default = 1,
                ui_name = jbox.ui_text("OSC 3 Unison Blend"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_unison_blend = jbox.number{
                property_tag = 140,
                default = 1,
                ui_name = jbox.ui_text("OSC 4 Unison Blend"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_unison_detune = jbox.number{
                property_tag = 141,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Unison Detune"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_unison_detune = jbox.number{
                property_tag = 142,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Unison Detune"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_unison_detune = jbox.number{
                property_tag = 143,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Unison Detune"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_unison_detune = jbox.number{
                property_tag = 144,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Unison Detune"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_unison_spread = jbox.number{
                property_tag = 145,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Unison Spread"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_unison_spread = jbox.number{
                property_tag = 146,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Unison Spread"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_unison_spread = jbox.number{
                property_tag = 147,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Unison Spread"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_unison_spread = jbox.number{
                property_tag = 148,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Unison Spread"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_pan = jbox.number{
                property_tag = 149,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 1 Pan"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_pan = jbox.number{
                property_tag = 150,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 2 Pan"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_pan = jbox.number{
                property_tag = 151,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 3 Pan"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_pan = jbox.number{
                property_tag = 152,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 4 Pan"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_mix = jbox.number{
                property_tag = 153,
                default = 1.0,
                ui_name = jbox.ui_text("OSC 1 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 20*math.log10(math.pow(data_value, 3));
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(math.pow(10, (gui_value/20)), 1/3);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1}
                    },
                })
            },
            osc2_mix = jbox.number{
                property_tag = 154,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 20*math.log10(math.pow(data_value, 3));
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(math.pow(10, (gui_value/20)), 1/3);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1}
                    },
                })
            },
            osc3_mix = jbox.number{
                property_tag = 155,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 20*math.log10(math.pow(data_value, 3));
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(math.pow(10, (gui_value/20)), 1/3);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1}
                    },
                })
            },
            osc4_mix = jbox.number{
                property_tag = 156,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 20*math.log10(math.pow(data_value, 3));
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(math.pow(10, (gui_value/20)), 1/3);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1}
                    },
                })
            },
            osc1_filter12_mix = jbox.number{
                property_tag = 157,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Filter 1-2 Mix"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_filter12_mix = jbox.number{
                property_tag = 158,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Filter 1-2 Mix"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_filter12_mix = jbox.number{
                property_tag = 159,
                default = 0,
                ui_name = jbox.ui_text("OSC 3 Filter 1-2 Mix"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_filter12_mix = jbox.number{
                property_tag = 160,
                default = 0,
                ui_name = jbox.ui_text("OSC 4 Filter 1-2 Mix"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_solo = jbox.boolean{
                property_tag = 161,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("OSC 1 Solo"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc2_solo = jbox.boolean{
                property_tag = 162,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("OSC 2 Solo"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc3_solo = jbox.boolean{
                property_tag = 163,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("OSC 3 Solo"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc4_solo = jbox.boolean{
                property_tag = 164,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("OSC 4 Solo"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc1_eq_draw_points = jbox.string{
                property_tag = 165,
                default = "000000007e0000007e0000007f0000007e0000007e000000",
                ui_name = jbox.ui_text("OSC 1 EQ Editor Points"),
            },
            osc2_eq_draw_points = jbox.string{
                property_tag = 166,
                default = "000000007e0000007e0000007f0000007e0000007e000000",
                ui_name = jbox.ui_text("OSC 2 EQ Editor Points"),
            },
            osc3_eq_draw_points = jbox.string{
                property_tag = 167,
                default = "000000007e0000007e0000007f0000007e0000007e000000",
                ui_name = jbox.ui_text("OSC 3 EQ Editor Points"),
            },
            osc4_eq_draw_points = jbox.string{
                property_tag = 168,
                default = "000000007e0000007e0000007f0000007e0000007e000000",
                ui_name = jbox.ui_text("OSC 4 EQ Editor Points"),
            },
            osc1_eq_enable = jbox.number{
                property_tag = 169,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 1 EQ Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc2_eq_enable = jbox.number{
                property_tag = 170,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 2 EQ Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc3_eq_enable = jbox.number{
                property_tag = 171,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 3 EQ Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc4_eq_enable = jbox.number{
                property_tag = 172,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC 4 EQ Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc1_eq_offset = jbox.number{
                property_tag = 173,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 1 EQ Octave Offset"),
                ui_type = jbox.ui_linear{
                    min = -5,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 Octaves"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_eq_offset = jbox.number{
                property_tag = 174,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 2 EQ Octave Offset"),
                ui_type = jbox.ui_linear{
                    min = -5,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 Octaves"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_eq_offset = jbox.number{
                property_tag = 175,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 3 EQ Octave Offset"),
                ui_type = jbox.ui_linear{
                    min = -5,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 Octaves"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_eq_offset = jbox.number{
                property_tag = 176,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 4 EQ Octave Offset"),
                ui_type = jbox.ui_linear{
                    min = -5,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 Octaves"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_eq_depth = jbox.number{
                property_tag = 177,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 1 EQ Depth"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_eq_depth = jbox.number{
                property_tag = 178,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 2 EQ Depth"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc3_eq_depth = jbox.number{
                property_tag = 179,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 3 EQ Depth"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc4_eq_depth = jbox.number{
                property_tag = 180,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 4 EQ Depth"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            filter1_type = jbox.number{
                property_tag = 181,
                default = 1,
                steps = 33,
                ui_name = jbox.ui_text("Filter 1 Type"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bypass"),
                    jbox.ui_text("Sallen-Key Lowpass 12"),
                    jbox.ui_text("Sallen-Key Highpass 6"),
                    jbox.ui_text("State Variable Lowpass 12"),
                    jbox.ui_text("State Variable Lowpass 24"),
                    jbox.ui_text("State Variable Bandpass 6"),
                    jbox.ui_text("State Variable Bandpass 12"),
                    jbox.ui_text("State Variable Highpass 12"),
                    jbox.ui_text("State Variable Highpass 24"),
                    jbox.ui_text("Ladder Lowpass 6"),
                    jbox.ui_text("Ladder Lowpass 12"),
                    jbox.ui_text("Ladder Lowpass 18"),
                    jbox.ui_text("Ladder Lowpass 24"),
                    jbox.ui_text("Ladder Bandpass 6"),
                    jbox.ui_text("Ladder Bandpass 12"),
                    jbox.ui_text("Ladder Highpass 6"),
                    jbox.ui_text("Ladder Highpass 12"),
                    jbox.ui_text("Ladder Highpass 18"),
                    jbox.ui_text("Ladder Highpass 24"),
                    jbox.ui_text("Ladder Highpass 12 + Lowpass 6"),
                    jbox.ui_text("Ladder Highpass 18 + Lowpass 6"),
                    jbox.ui_text("Ladder Notch"),
                    jbox.ui_text("Ladder Notch + Lowpass 6"),
                    jbox.ui_text("Ladder Phase"),
                    jbox.ui_text("Ladder Phase + Lowpass 6"),
                    jbox.ui_text("Dual Resonator 1"),
                    jbox.ui_text("Dual Resonator 2"),
                    jbox.ui_text("Dual Resonator 3"),
                    jbox.ui_text("Comb +"),
                    jbox.ui_text("Comb -"),
                    jbox.ui_text("State Variable Peak 12"),
                    jbox.ui_text("State Variable Peak 24"),
                    jbox.ui_text("AM"),
                },
            },
            filter1_frequency = jbox.number{
                property_tag = 182,
                default = 0.75,
                ui_name = jbox.ui_text("Filter 1 Cutoff"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*math.pow(10, 1 + 3*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/2) - 1)/3;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=0}
                    },
                })
            },
            filter1_resonance = jbox.number{
                property_tag = 183,
                default = 0,
                ui_name = jbox.ui_text("Filter 1 Resonance"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            filter1_kbd_amount = jbox.number{
                property_tag = 184,
                default = 0,
                ui_name = jbox.ui_text("Filter 1 Keyboard Tracking"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            filter1_env_amount = jbox.number{
                property_tag = 185,
                default = 0.5,
                ui_name = jbox.ui_text("Filter 1 Envelope Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            filter1_env_select = jbox.number{
                property_tag = 186,
                default = 0,
                steps = 5,
                ui_name = jbox.ui_text("Filter 1 Envelope Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("M1"),
                    jbox.ui_text("M2"),
                    jbox.ui_text("M3"),
                    jbox.ui_text("A1"),
                    jbox.ui_text("A2"),
                },
            },
            filter_1_to_2 = jbox.boolean{
                property_tag = 187,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Filter 1 to Filter 2"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            filter2_type = jbox.number{
                property_tag = 188,
                default = 0,
                steps = 33,
                ui_name = jbox.ui_text("Filter 2 Type"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bypass"),
                    jbox.ui_text("Sallen-Key Lowpass 12"),
                    jbox.ui_text("Sallen-Key Highpass 6"),
                    jbox.ui_text("State Variable Lowpass 12"),
                    jbox.ui_text("State Variable Lowpass 24"),
                    jbox.ui_text("State Variable Bandpass 6"),
                    jbox.ui_text("State Variable Bandpass 12"),
                    jbox.ui_text("State Variable Highpass 12"),
                    jbox.ui_text("State Variable Highpass 24"),
                    jbox.ui_text("Ladder Lowpass 6"),
                    jbox.ui_text("Ladder Lowpass 12"),
                    jbox.ui_text("Ladder Lowpass 18"),
                    jbox.ui_text("Ladder Lowpass 24"),
                    jbox.ui_text("Ladder Bandpass 6"),
                    jbox.ui_text("Ladder Bandpass 12"),
                    jbox.ui_text("Ladder Highpass 6"),
                    jbox.ui_text("Ladder Highpass 12"),
                    jbox.ui_text("Ladder Highpass 18"),
                    jbox.ui_text("Ladder Highpass 24"),
                    jbox.ui_text("Ladder Highpass 12 + Lowpass 6"),
                    jbox.ui_text("Ladder Highpass 18 + Lowpass 6"),
                    jbox.ui_text("Ladder Notch"),
                    jbox.ui_text("Ladder Notch + Lowpass 6"),
                    jbox.ui_text("Ladder Phase"),
                    jbox.ui_text("Ladder Phase + Lowpass 6"),
                    jbox.ui_text("Dual Resonator 1"),
                    jbox.ui_text("Dual Resonator 2"),
                    jbox.ui_text("Dual Resonator 3"),
                    jbox.ui_text("Comb +"),
                    jbox.ui_text("Comb -"),
                    jbox.ui_text("State Variable Peak 12"),
                    jbox.ui_text("State Variable Peak 24"),
                    jbox.ui_text("AM"),
                },
            },
            filter2_frequency = jbox.number{
                property_tag = 189,
                default = 0.75,
                ui_name = jbox.ui_text("Filter 2 Cutoff"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*math.pow(10, 1 + 3*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/2) - 1)/3;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=0}
                    },
                })
            },
            filter2_resonance = jbox.number{
                property_tag = 190,
                default = 0,
                ui_name = jbox.ui_text("Filter 2 Resonance"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            filter2_kbd_amount = jbox.number{
                property_tag = 191,
                default = 0,
                ui_name = jbox.ui_text("Filter 2 Keyboard Tracking"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            filter2_env_amount = jbox.number{
                property_tag = 192,
                default = 0.5,
                ui_name = jbox.ui_text("Filter 2 Envelope Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            filter2_env_select = jbox.number{
                property_tag = 193,
                default = 1,
                steps = 5,
                ui_name = jbox.ui_text("Filter 2 Envelope Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("M1"),
                    jbox.ui_text("M2"),
                    jbox.ui_text("M3"),
                    jbox.ui_text("A1"),
                    jbox.ui_text("A2"),
                },
            },
            lfo_select = jbox.number{
                property_tag = 194,
                default = 0,
                ui_name = jbox.ui_text("LFO Selection"),
                steps = 3,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 2,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo1_rate = jbox.number{
                property_tag = 195,
                default = 0.25,
                ui_name = jbox.ui_text("LFO 1 Rate"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 0.1*math.pow(10, 3*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (1/3)*math.log10(gui_value/0.1);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=2}
                    },
                })
            },
            lfo2_rate = jbox.number{
                property_tag = 196,
                default = 0.25,
                ui_name = jbox.ui_text("LFO 2 Rate"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 0.1*math.pow(10, 3*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (1/3)*math.log10(gui_value/0.1);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=2}
                    },
                })
            },
            lfo3_rate = jbox.number{
                property_tag = 197,
                default = 0.25,
                ui_name = jbox.ui_text("LFO 3 Rate"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 0.1*math.pow(10, 3*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (1/3)*math.log10(gui_value/0.1);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=2}
                    },
                })
            },
            lfo1_fade = jbox.number{
                property_tag = 198,
                default = 0,
                ui_name = jbox.ui_text("LFO 1 Fade"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5000,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo2_fade = jbox.number{
                property_tag = 199,
                default = 0,
                ui_name = jbox.ui_text("LFO 2 Fade"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5000,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo3_fade = jbox.number{
                property_tag = 200,
                default = 0,
                ui_name = jbox.ui_text("LFO 3 Fade"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5000,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo1_lag = jbox.number{
                property_tag = 201,
                default = 0,
                ui_name = jbox.ui_text("LFO 1 Lag"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 250,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo2_lag = jbox.number{
                property_tag = 202,
                default = 0,
                ui_name = jbox.ui_text("LFO 2 Lag"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 250,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo3_lag = jbox.number{
                property_tag = 203,
                default = 0,
                ui_name = jbox.ui_text("LFO 3 Lag"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 250,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo1_sync = jbox.number{
                property_tag = 204,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("LFO 1 Sync"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Free"),
                    jbox.ui_text("Key Res"),
                    jbox.ui_text("Poly"),
                    jbox.ui_text("Poly Res"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            lfo2_sync = jbox.number{
                property_tag = 205,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("LFO 2 Sync"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Free"),
                    jbox.ui_text("Key Res"),
                    jbox.ui_text("Poly"),
                    jbox.ui_text("Poly Res"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            lfo3_sync = jbox.number{
                property_tag = 206,
                default = 0,
                steps = 26,
                ui_name = jbox.ui_text("LFO 3 Sync"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Free"),
                    jbox.ui_text("Key Res"),
                    jbox.ui_text("Poly"),
                    jbox.ui_text("Poly Res"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            lfo1_scale = jbox.number{
                property_tag = 207,
                default = 0,
                steps = 13,
                ui_name = jbox.ui_text("LFO 1 Scale Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M1 Env"),
                    jbox.ui_text("M2 Env"),
                    jbox.ui_text("M3 Env"),
                    jbox.ui_text("A1 Env"),
                    jbox.ui_text("A2 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            lfo2_scale = jbox.number{
                property_tag = 208,
                default = 0,
                steps = 13,
                ui_name = jbox.ui_text("LFO 2 Scale Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M1 Env"),
                    jbox.ui_text("M2 Env"),
                    jbox.ui_text("M3 Env"),
                    jbox.ui_text("A1 Env"),
                    jbox.ui_text("A2 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            lfo3_scale = jbox.number{
                property_tag = 209,
                default = 0,
                steps = 13,
                ui_name = jbox.ui_text("LFO 3 Scale Source"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M1 Env"),
                    jbox.ui_text("M2 Env"),
                    jbox.ui_text("M3 Env"),
                    jbox.ui_text("A1 Env"),
                    jbox.ui_text("A2 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            lfo1_scale_amt = jbox.number{
                property_tag = 210,
                default = 1,
                ui_name = jbox.ui_text("LFO 1 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo2_scale_amt = jbox.number{
                property_tag = 211,
                default = 1,
                ui_name = jbox.ui_text("LFO 2 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo3_scale_amt = jbox.number{
                property_tag = 212,
                default = 1,
                ui_name = jbox.ui_text("LFO 3 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo1_target_1 = jbox.number{
                property_tag = 213,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 1 Target 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo2_target_1 = jbox.number{
                property_tag = 214,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 2 Target 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo3_target_1 = jbox.number{
                property_tag = 215,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 3 Target 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo1_target_2 = jbox.number{
                property_tag = 216,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 1 Target 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo2_target_2 = jbox.number{
                property_tag = 217,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 2 Target 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo3_target_2 = jbox.number{
                property_tag = 218,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 3 Target 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo1_target_3 = jbox.number{
                property_tag = 219,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 1 Target 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo2_target_3 = jbox.number{
                property_tag = 220,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 2 Target 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo3_target_3 = jbox.number{
                property_tag = 221,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 3 Target 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo1_target_4 = jbox.number{
                property_tag = 222,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 1 Target 4 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo2_target_4 = jbox.number{
                property_tag = 223,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 2 Target 4 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo3_target_4 = jbox.number{
                property_tag = 224,
                default = 0.5,
                ui_name = jbox.ui_text("LFO 3 Target 4 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            lfo1_waveform = jbox.number{
                property_tag = 225,
                default = 0,
                ui_name = jbox.ui_text("LFO 1 Waveform"),
                steps = 64,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 63,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo2_waveform = jbox.number{
                property_tag = 226,
                default = 0,
                ui_name = jbox.ui_text("LFO 2 Waveform"),
                steps = 64,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 63,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo3_waveform = jbox.number{
                property_tag = 227,
                default = 0,
                ui_name = jbox.ui_text("LFO 3 Waveform"),
                steps = 64,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 63,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env_select = jbox.number{
                property_tag = 228,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope Selection"),
                steps = 3,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 2,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            env_updating_string = jbox.string{
                property_tag = 229,
                default = "",
                persistence = "none",
                ui_name = jbox.ui_text("Envelope Updating String"),
            },
            mod_env1_mode = jbox.number{
                property_tag = 230,
                default = 2,
                steps = 8,
                ui_name = jbox.ui_text("Mod Envelope 1 Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sus 0"),
                    jbox.ui_text("Sus 1"),
                    jbox.ui_text("Sus 2"),
                    jbox.ui_text("Sus 3"),
                    jbox.ui_text("Sus 4"),
                    jbox.ui_text("Sus Off"),
                    jbox.ui_text("Shot"),
                    jbox.ui_text("Editor"),
                },
            },
            mod_env2_mode = jbox.number{
                property_tag = 231,
                default = 2,
                steps = 8,
                ui_name = jbox.ui_text("Mod Envelope 2 Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sus 0"),
                    jbox.ui_text("Sus 1"),
                    jbox.ui_text("Sus 2"),
                    jbox.ui_text("Sus 3"),
                    jbox.ui_text("Sus 4"),
                    jbox.ui_text("Sus Off"),
                    jbox.ui_text("Shot"),
                    jbox.ui_text("Editor"),
                },
            },
            mod_env3_mode = jbox.number{
                property_tag = 232,
                default = 2,
                steps = 8,
                ui_name = jbox.ui_text("Mod Envelope 3 Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sus 0"),
                    jbox.ui_text("Sus 1"),
                    jbox.ui_text("Sus 2"),
                    jbox.ui_text("Sus 3"),
                    jbox.ui_text("Sus 4"),
                    jbox.ui_text("Sus Off"),
                    jbox.ui_text("Shot"),
                    jbox.ui_text("Editor"),
                },
            },
            mod_env1_units = jbox.number{
                property_tag = 233,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Mod Envelope 1 Units"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sec"),
                    jbox.ui_text("Div"),
                },
            },
            mod_env2_units = jbox.number{
                property_tag = 234,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Mod Envelope 2 Units"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sec"),
                    jbox.ui_text("Div"),
                },
            },
            mod_env3_units = jbox.number{
                property_tag = 235,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Mod Envelope 3 Units"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sec"),
                    jbox.ui_text("Div"),
                },
            },
            mod_env1_loop = jbox.number{
                property_tag = 236,
                default = 0,
                steps = 27,
                ui_name = jbox.ui_text("Mod Envelope 1 Loop"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Reset"),
                    jbox.ui_text("LFO"),
                    jbox.ui_text("ALR"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env2_loop = jbox.number{
                property_tag = 237,
                default = 0,
                steps = 27,
                ui_name = jbox.ui_text("Mod Envelope 2 Loop"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Reset"),
                    jbox.ui_text("LFO"),
                    jbox.ui_text("ALR"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env3_loop = jbox.number{
                property_tag = 238,
                default = 0,
                steps = 27,
                ui_name = jbox.ui_text("Mod Envelope 3 Loop"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Reset"),
                    jbox.ui_text("LFO"),
                    jbox.ui_text("ALR"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env1_scale = jbox.number{
                property_tag = 239,
                default = 0,
                steps = 12,
                ui_name = jbox.ui_text("Mod Envelope 1 Scale"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M2 Env"),
                    jbox.ui_text("M3 Env"),
                    jbox.ui_text("A1 Env"),
                    jbox.ui_text("A2 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            mod_env2_scale = jbox.number{
                property_tag = 240,
                default = 0,
                steps = 12,
                ui_name = jbox.ui_text("Mod Envelope 2 Scale"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M1 Env"),
                    jbox.ui_text("M3 Env"),
                    jbox.ui_text("A1 Env"),
                    jbox.ui_text("A2 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            mod_env3_scale = jbox.number{
                property_tag = 241,
                default = 0,
                steps = 12,
                ui_name = jbox.ui_text("Mod Envelope 3 Scale"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M1 Env"),
                    jbox.ui_text("M2 Env"),
                    jbox.ui_text("A1 Env"),
                    jbox.ui_text("A2 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            mod_env1_scale_amount = jbox.number{
                property_tag = 242,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 1 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            mod_env2_scale_amount = jbox.number{
                property_tag = 243,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 2 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            mod_env3_scale_amount = jbox.number{
                property_tag = 244,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 3 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            mod_env1_loop_start = jbox.number{
                property_tag = 245,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 1 Loop Start"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env1_loop_end = jbox.number{
                property_tag = 246,
                default = 3,
                ui_name = jbox.ui_text("Mod Envelope 1 Loop End"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 4,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env2_loop_start = jbox.number{
                property_tag = 247,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 2 Loop Start"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env2_loop_end = jbox.number{
                property_tag = 248,
                default = 3,
                ui_name = jbox.ui_text("Mod Envelope 2 Loop End"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 4,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env3_loop_start = jbox.number{
                property_tag = 249,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 3 Loop Start"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env3_loop_end = jbox.number{
                property_tag = 250,
                default = 3,
                ui_name = jbox.ui_text("Mod Envelope 3 Loop End"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 4,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env1_draw_loop_start = jbox.number{
                property_tag = 251,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 1 Editor Loop Start"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env1_draw_loop_end = jbox.number{
                property_tag = 252,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 1 Editor Loop End"),
                steps = 100,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env1_draw_sustain_stage = jbox.number{
                property_tag = 253,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 1 Editor Sustain Stage"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env2_draw_loop_start = jbox.number{
                property_tag = 254,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 2 Editor Loop Start"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env2_draw_loop_end = jbox.number{
                property_tag = 255,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 2 Editor Loop End"),
                steps = 100,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env2_draw_sustain_stage = jbox.number{
                property_tag = 256,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 2 Editor Sustain Stage"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env3_draw_loop_start = jbox.number{
                property_tag = 257,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 3 Editor Loop Start"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env3_draw_loop_end = jbox.number{
                property_tag = 258,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 3 Editor Loop End"),
                steps = 100,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env3_draw_sustain_stage = jbox.number{
                property_tag = 259,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 3 Editor Sustain Stage"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            mod_env1_level0 = jbox.number{
                property_tag = 260,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 1 Level 0"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_time1_sec = jbox.number{
                property_tag = 261,
                default = 0.1,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 1 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env1_time1_div = jbox.number{
                property_tag = 262,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 1 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env1_curve1 = jbox.number{
                property_tag = 263,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 1 Curve 1"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_level1 = jbox.number{
                property_tag = 264,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 1 Level 1"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_time2_sec = jbox.number{
                property_tag = 265,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 2 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env1_time2_div = jbox.number{
                property_tag = 266,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 2 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env1_curve2 = jbox.number{
                property_tag = 267,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 1 Curve 2"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_level2 = jbox.number{
                property_tag = 268,
                default = 0.75,
                ui_name = jbox.ui_text("Mod Envelope 1 Level 2"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_time3_sec = jbox.number{
                property_tag = 269,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 3 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env1_time3_div = jbox.number{
                property_tag = 270,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 3 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env1_curve3 = jbox.number{
                property_tag = 271,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 1 Curve 3"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_level3 = jbox.number{
                property_tag = 272,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 1 Level 3"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_time4_sec = jbox.number{
                property_tag = 273,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 4 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env1_curve4 = jbox.number{
                property_tag = 274,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 1 Curve 4"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_time4_div = jbox.number{
                property_tag = 275,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 1 Time 4 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env1_level4 = jbox.number{
                property_tag = 276,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 1 Level 4"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env1_draw_points = jbox.string{
                property_tag = 277,
                default = "000000007f0000007e0000007f000000000000007e000000",
                ui_name = jbox.ui_text("Mod Envelope 1 Editor Points"),
            },
            mod_env1_draw_time_sec = jbox.number{
                property_tag = 278,
                default = 0.675,
                ui_name = jbox.ui_text("Mod Envelope 1 Editor Time Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env1_draw_time_div = jbox.number{
                property_tag = 279,
                default = 15,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 1 Editor Time Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env2_level0 = jbox.number{
                property_tag = 280,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 2 Level 0"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_time1_sec = jbox.number{
                property_tag = 281,
                default = 0.1,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 1 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env2_time1_div = jbox.number{
                property_tag = 282,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 1 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env2_curve1 = jbox.number{
                property_tag = 283,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 2 Curve 1"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_level1 = jbox.number{
                property_tag = 284,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 2 Level 1"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_time2_sec = jbox.number{
                property_tag = 285,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 2 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env2_time2_div = jbox.number{
                property_tag = 286,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 2 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env2_curve2 = jbox.number{
                property_tag = 287,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 2 Curve 2"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_level2 = jbox.number{
                property_tag = 288,
                default = 0.75,
                ui_name = jbox.ui_text("Mod Envelope 2 Level 2"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_time3_sec = jbox.number{
                property_tag = 289,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 3 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env2_time3_div = jbox.number{
                property_tag = 290,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 3 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env2_curve3 = jbox.number{
                property_tag = 291,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 2 Curve 3"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_level3 = jbox.number{
                property_tag = 292,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 2 Level 3"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_time4_sec = jbox.number{
                property_tag = 293,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 4 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env2_time4_div = jbox.number{
                property_tag = 294,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 2 Time 4 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env2_curve4 = jbox.number{
                property_tag = 295,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 2 Curve 4"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_level4 = jbox.number{
                property_tag = 296,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 2 Level 4"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env2_draw_points = jbox.string{
                property_tag = 297,
                default = "000000007f0000007e0000007f000000000000007e000000",
                ui_name = jbox.ui_text("Mod Envelope 2 Editor Points"),
            },
            mod_env2_draw_time_sec = jbox.number{
                property_tag = 298,
                default = 0.675,
                ui_name = jbox.ui_text("Mod Envelope 2 Editor Time Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env2_draw_time_div = jbox.number{
                property_tag = 299,
                default = 15,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 2 Editor Time Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env3_level0 = jbox.number{
                property_tag = 300,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 3 Level 0"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_time1_sec = jbox.number{
                property_tag = 301,
                default = 0.1,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 1 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env3_time1_div = jbox.number{
                property_tag = 302,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 1 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env3_curve1 = jbox.number{
                property_tag = 303,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 3 Curve 1"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_level1 = jbox.number{
                property_tag = 304,
                default = 1,
                ui_name = jbox.ui_text("Mod Envelope 3 Level 1"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_time2_sec = jbox.number{
                property_tag = 305,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 2 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env3_time2_div = jbox.number{
                property_tag = 306,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 2 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env3_curve2 = jbox.number{
                property_tag = 307,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 3 Curve 2"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_level2 = jbox.number{
                property_tag = 308,
                default = 0.75,
                ui_name = jbox.ui_text("Mod Envelope 3 Level 2"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_time3_sec = jbox.number{
                property_tag = 309,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 3 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env3_time3_div = jbox.number{
                property_tag = 310,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 3 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env3_curve3 = jbox.number{
                property_tag = 311,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 3 Curve 3"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_level3 = jbox.number{
                property_tag = 312,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 3 Level 3"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_time4_sec = jbox.number{
                property_tag = 313,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 4 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env3_time4_div = jbox.number{
                property_tag = 314,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 3 Time 4 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            mod_env3_curve4 = jbox.number{
                property_tag = 315,
                default = 0.5,
                ui_name = jbox.ui_text("Mod Envelope 3 Curve 4"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_level4 = jbox.number{
                property_tag = 316,
                default = 0,
                ui_name = jbox.ui_text("Mod Envelope 3 Level 4"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            mod_env3_draw_points = jbox.string{
                property_tag = 317,
                default = "000000007f0000007e0000007f000000000000007e000000",
                ui_name = jbox.ui_text("Mod Envelope 3 Editor Points"),
            },
            mod_env3_draw_time_sec = jbox.number{
                property_tag = 318,
                default = 0.675,
                ui_name = jbox.ui_text("Mod Envelope 3 Editor Time Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            mod_env3_draw_time_div = jbox.number{
                property_tag = 319,
                default = 15,
                steps = 24,
                ui_name = jbox.ui_text("Mod Envelope 3 Editor Time Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env_select = jbox.number{
                property_tag = 320,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope Selection"),
                steps = 2,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env_1_2_connect = jbox.boolean{
                property_tag = 321,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Amp Envelope 1 to Amp 2"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            amp_env1_mode = jbox.number{
                property_tag = 322,
                default = 2,
                steps = 8,
                ui_name = jbox.ui_text("Amp Envelope 1 Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sus 0"),
                    jbox.ui_text("Sus 1"),
                    jbox.ui_text("Sus 2"),
                    jbox.ui_text("Sus 3"),
                    jbox.ui_text("Sus 4"),
                    jbox.ui_text("Sus Off"),
                    jbox.ui_text("Shot"),
                    jbox.ui_text("Editor"),
                },
            },
            amp_env2_mode = jbox.number{
                property_tag = 323,
                default = 2,
                steps = 8,
                ui_name = jbox.ui_text("Amp Envelope 2 Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sus 0"),
                    jbox.ui_text("Sus 1"),
                    jbox.ui_text("Sus 2"),
                    jbox.ui_text("Sus 3"),
                    jbox.ui_text("Sus 4"),
                    jbox.ui_text("Sus Off"),
                    jbox.ui_text("Shot"),
                    jbox.ui_text("Editor"),
                },
            },
            amp_env1_units = jbox.number{
                property_tag = 324,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Amp Envelope 1 Units"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sec"),
                    jbox.ui_text("Div"),
                },
            },
            amp_env2_units = jbox.number{
                property_tag = 325,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Amp Envelope 2 Units"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Sec"),
                    jbox.ui_text("Div"),
                },
            },
            amp_env1_loop = jbox.number{
                property_tag = 326,
                default = 0,
                steps = 27,
                ui_name = jbox.ui_text("Amp Envelope 1 Loop"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Reset"),
                    jbox.ui_text("LFO"),
                    jbox.ui_text("ALR"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env2_loop = jbox.number{
                property_tag = 327,
                default = 0,
                steps = 27,
                ui_name = jbox.ui_text("Amp Envelope 2 Loop"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Reset"),
                    jbox.ui_text("LFO"),
                    jbox.ui_text("ALR"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env1_scale = jbox.number{
                property_tag = 328,
                default = 0,
                steps = 12,
                ui_name = jbox.ui_text("Amp Envelope 1 Scale"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M1 Env"),
                    jbox.ui_text("M2 Env"),
                    jbox.ui_text("M3 Env"),
                    jbox.ui_text("A2 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            amp_env2_scale = jbox.number{
                property_tag = 329,
                default = 0,
                steps = 12,
                ui_name = jbox.ui_text("Amp Envelope 2 Scale"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("A. Touch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("M1 Env"),
                    jbox.ui_text("M2 Env"),
                    jbox.ui_text("M3 Env"),
                    jbox.ui_text("A1 Env"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                },
            },
            amp_env1_scale_amount = jbox.number{
                property_tag = 330,
                default = 1,
                ui_name = jbox.ui_text("Amp Envelope 1 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            amp_env2_scale_amount = jbox.number{
                property_tag = 331,
                default = 1,
                ui_name = jbox.ui_text("Amp Envelope 2 Scale Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            amp_env1_loop_start = jbox.number{
                property_tag = 332,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 1 Loop Start"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env1_loop_end = jbox.number{
                property_tag = 333,
                default = 3,
                ui_name = jbox.ui_text("Amp Envelope 1 Loop End"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 4,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env2_loop_start = jbox.number{
                property_tag = 334,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 2 Loop Start"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env2_loop_end = jbox.number{
                property_tag = 335,
                default = 3,
                ui_name = jbox.ui_text("Amp Envelope 2 Loop End"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 4,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env1_draw_loop_start = jbox.number{
                property_tag = 336,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 1 Editor Loop Start"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env1_draw_loop_end = jbox.number{
                property_tag = 337,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 1 Editor Loop End"),
                steps = 100,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env1_draw_sustain_stage = jbox.number{
                property_tag = 338,
                default = 1,
                ui_name = jbox.ui_text("Amp Envelope 1 Editor Sustain Stage"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env2_draw_loop_start = jbox.number{
                property_tag = 339,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 2 Editor Loop Start"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env2_draw_loop_end = jbox.number{
                property_tag = 340,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 2 Editor Loop End"),
                steps = 100,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env2_draw_sustain_stage = jbox.number{
                property_tag = 341,
                default = 1,
                ui_name = jbox.ui_text("Amp Envelope 2 Editor Sustain Stage"),
                steps = 101,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_env1_level0 = jbox.number{
                property_tag = 342,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 1 Level 0"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_time1_sec = jbox.number{
                property_tag = 343,
                default = 0.1,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 1 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env1_time1_div = jbox.number{
                property_tag = 344,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 1 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env1_curve1 = jbox.number{
                property_tag = 345,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 1 Curve 1"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_level1 = jbox.number{
                property_tag = 346,
                default = 1,
                ui_name = jbox.ui_text("Amp Envelope 1 Level 1"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_time2_sec = jbox.number{
                property_tag = 347,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 2 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env1_time2_div = jbox.number{
                property_tag = 348,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 2 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env1_curve2 = jbox.number{
                property_tag = 349,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 1 Curve 2"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_level2 = jbox.number{
                property_tag = 350,
                default = 0.75,
                ui_name = jbox.ui_text("Amp Envelope 1 Level 2"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_time3_sec = jbox.number{
                property_tag = 351,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 3 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env1_time3_div = jbox.number{
                property_tag = 352,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 3 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env1_curve3 = jbox.number{
                property_tag = 353,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 1 Curve 3"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_level3 = jbox.number{
                property_tag = 354,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 1 Level 3"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_time4_sec = jbox.number{
                property_tag = 355,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 4 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env1_curve4 = jbox.number{
                property_tag = 356,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 1 Curve 4"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_time4_div = jbox.number{
                property_tag = 357,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 1 Time 4 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env1_level4 = jbox.number{
                property_tag = 358,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 1 Level 4"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env1_draw_points = jbox.string{
                property_tag = 359,
                default = "000000007f0000007e0000007f000000000000007e000000",
                ui_name = jbox.ui_text("Amp Envelope 1 Editor Points"),
            },
            amp_env1_draw_time_sec = jbox.number{
                property_tag = 360,
                default = 0.675,
                ui_name = jbox.ui_text("Amp Envelope 1 Editor Time Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env1_draw_time_div = jbox.number{
                property_tag = 361,
                default = 15,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 1 Editor Time Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env2_level0 = jbox.number{
                property_tag = 362,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 2 Level 0"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_time1_sec = jbox.number{
                property_tag = 363,
                default = 0.1,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 1 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env2_time1_div = jbox.number{
                property_tag = 364,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 1 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env2_curve1 = jbox.number{
                property_tag = 365,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 2 Curve 1"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_level1 = jbox.number{
                property_tag = 366,
                default = 1,
                ui_name = jbox.ui_text("Amp Envelope 2 Level 1"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_time2_sec = jbox.number{
                property_tag = 367,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 2 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env2_time2_div = jbox.number{
                property_tag = 368,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 2 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env2_curve2 = jbox.number{
                property_tag = 369,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 2 Curve 2"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_level2 = jbox.number{
                property_tag = 370,
                default = 0.75,
                ui_name = jbox.ui_text("Amp Envelope 2 Level 2"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_time3_sec = jbox.number{
                property_tag = 371,
                default = 0.501074903366021,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 3 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env2_time3_div = jbox.number{
                property_tag = 372,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 3 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env2_curve3 = jbox.number{
                property_tag = 373,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 2 Curve 3"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_level3 = jbox.number{
                property_tag = 374,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 2 Level 3"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_time4_sec = jbox.number{
                property_tag = 375,
                default = 0.50107490336602101074903366021,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 4 Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env2_time4_div = jbox.number{
                property_tag = 376,
                default = 11,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 2 Time 4 Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            amp_env2_curve4 = jbox.number{
                property_tag = 377,
                default = 0.5,
                ui_name = jbox.ui_text("Amp Envelope 2 Curve 4"),
                ui_type = jbox.ui_linear{
                    min = -10,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_level4 = jbox.number{
                property_tag = 378,
                default = 0,
                ui_name = jbox.ui_text("Amp Envelope 2 Level 4"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            amp_env2_draw_points = jbox.string{
                property_tag = 379,
                default = "000000007f0000007e0000007f000000000000007e000000",
                ui_name = jbox.ui_text("Amp Envelope 2 Editor Points"),
            },
            amp_env2_draw_time_sec = jbox.number{
                property_tag = 380,
                default = 0.675,
                ui_name = jbox.ui_text("Amp Envelope 2 Editor Time Sec"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=3}
                    },
                })
            },
            amp_env2_draw_time_div = jbox.number{
                property_tag = 381,
                default = 15,
                steps = 24,
                ui_name = jbox.ui_text("Amp Envelope 2 Editor Time Div"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("32/4"),
                    jbox.ui_text("64/4"),
                },
            },
            double_click_snapshot = jbox.number{
                property_tag = 382,
                default = 0,
                ui_name = jbox.ui_text("Double Click Snapshot"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1.0,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            effects_select = jbox.number{
                property_tag = 383,
                default = 0,
                ui_name = jbox.ui_text("Effects Selection"),
                steps = 6,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fx_comp_input_gain = jbox.number{
                property_tag = 384,
                default = 0.5,
                ui_name = jbox.ui_text("Compressor Input Gain"),
                ui_type = jbox.ui_linear{
                    min = -12,
                    max = 12,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_eq_low_freq = jbox.number{
                property_tag = 385,
                default = 0.5,
                ui_name = jbox.ui_text("EQ Low Shelf Frequency"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*math.pow(10, 1 + data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return math.log10(gui_value/2) - 1;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=0}
                    },
                })
            },
            fx_dist_mode_1 = jbox.number{
                property_tag = 386,
                default = 0,
                steps = 7,
                ui_name = jbox.ui_text("Distortion 1 Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Saturate"),
                    jbox.ui_text("Soft Clip"),
                    jbox.ui_text("Hard Clip"),
                    jbox.ui_text("Fold Back"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Decimate"),
                    jbox.ui_text("Quantize"),
                },
            },
            fx_phaser_num_stages = jbox.number{
                property_tag = 387,
                default = 5,
                ui_name = jbox.ui_text("Phaser Number of Stages"),
                steps = 7,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 7,
                    units = {
                        max_text = jbox.ui_text("Chorus"),
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fx_delay_mode = jbox.number{
                property_tag = 388,
                default = 5,
                steps = 16,
                ui_name = jbox.ui_text("Delay Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Normal - 25% Spread"),
                    jbox.ui_text("Normal - 50% Spread"),
                    jbox.ui_text("Normal - 75% Spread"),
                    jbox.ui_text("Normal - 100% Spread"),
                    jbox.ui_text("Ping Pong Left - 25% Spread"),
                    jbox.ui_text("Ping Pong Left - 50% Spread"),
                    jbox.ui_text("Ping Pong Left - 75% Spread"),
                    jbox.ui_text("Ping Pong Left - 100% Spread"),
                    jbox.ui_text("Ping Pong Right - 25% Spread"),
                    jbox.ui_text("Ping Pong Right - 50% Spread"),
                    jbox.ui_text("Ping Pong Right - 75% Spread"),
                    jbox.ui_text("Ping Pong Right - 100% Spread"),
                    jbox.ui_text("Reverse - 25% Spread"),
                    jbox.ui_text("Reverse - 50% Spread"),
                    jbox.ui_text("Reverse - 75% Spread"),
                    jbox.ui_text("Reverse - 100% Spread"),
                },
            },
            fx_reverb_low_time = jbox.number{
                property_tag = 389,
                default = 0.597494,
                ui_name = jbox.ui_text("Reverb Low Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 0.5*math.pow(2, 6*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return math.log10(gui_value/0.5)/math.log10(2)/6;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=1}
                    },
                })
            },
            fx_comp_threshold = jbox.number{
                property_tag = 390,
                default = 0.7,
                ui_name = jbox.ui_text("Compressor Threshold"),
                ui_type = jbox.ui_linear{
                    min = -36,
                    max = 0,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_eq_mid_freq = jbox.number{
                property_tag = 391,
                default = 0.5,
                ui_name = jbox.ui_text("EQ Midrange Frequency"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, 2 + 2*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value) - 2)/2;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=0}
                    },
                })
            },
            fx_dist_amount_1 = jbox.number{
                property_tag = 392,
                default = 0.25,
                ui_name = jbox.ui_text("Distortion 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_phaser_rate = jbox.number{
                property_tag = 393,
                default = 7,
                steps = 22,
                ui_name = jbox.ui_text("Phaser Modulation Rate"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("32/4"),
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            fx_delay_left_time = jbox.number{
                property_tag = 394,
                default = 7,
                steps = 18,
                ui_name = jbox.ui_text("Delay Left Time"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("12.1 ms"),
                    jbox.ui_text("8.0 ms"),
                    jbox.ui_text("6.4 ms"),
                },
            },
            fx_reverb_mid_time = jbox.number{
                property_tag = 395,
                default = 0.5,
                ui_name = jbox.ui_text("Reverb Mid Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 0.5*math.pow(2, 6*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return math.log10(gui_value/0.5)/math.log10(2)/6;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=1}
                    },
                })
            },
            fx_comp_knee = jbox.number{
                property_tag = 396,
                default = 0.00361111111111111,
                ui_name = jbox.ui_text("Compressor Knee"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 36,
                    units = {
                        min_text = jbox.ui_text("Hard"),
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_eq_high_freq = jbox.number{
                property_tag = 397,
                default = 0.5,
                ui_name = jbox.ui_text("EQ High Shelf Frequency"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*math.pow(10, 3 + data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return math.log10(gui_value/2) - 3;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=0}
                    },
                })
            },
            fx_dist_tone_1 = jbox.number{
                property_tag = 398,
                default = 0.5,
                ui_name = jbox.ui_text("Distortion 1 Tone"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_phaser_freq = jbox.number{
                property_tag = 399,
                default = 0.5,
                ui_name = jbox.ui_text("Phaser Frequency"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 1.6*math.pow(10, 1 + 3.096910013008056*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/1.6) - 1)/3.096910013008056;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=0}
                    },
                })
            },
            fx_delay_right_time = jbox.number{
                property_tag = 400,
                default = 7,
                steps = 18,
                ui_name = jbox.ui_text("Delay Right Time"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("3/32"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("12.1 ms"),
                    jbox.ui_text("8.0 ms"),
                    jbox.ui_text("6.4 ms"),
                },
            },
            fx_reverb_crossover = jbox.number{
                property_tag = 401,
                default = 0.880939,
                ui_name = jbox.ui_text("Reverb Low-Mid Crossover"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 50*math.pow(10, 0 + 1.301029995663981*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/50) + 0)/1.301029995663981;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=1}
                    },
                })
            },
            fx_comp_ratio = jbox.number{
                property_tag = 402,
                default = 0.21,
                ui_name = jbox.ui_text("Compressor Ratio"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(2, 4*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.25*math.log10(gui_value)/math.log10(2);
                    end,
                    units = {
                        max_text = jbox.ui_text("Limiter"),
                        {unit = {template = jbox.ui_text("^0 to 1"), base=1, default=true}, decimals=1}
                    },
                })
            },
            fx_eq_mid_q = jbox.number{
                property_tag = 403,
                default = 0.444444444444444,
                ui_name = jbox.ui_text("EQ Midrange Q"),
                ui_type = jbox.ui_linear{
                    min = 0.2,
                    max = 2,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_dist_balance = jbox.number{
                property_tag = 404,
                default = 0,
                ui_name = jbox.ui_text("Distortion 1-2 Mix"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_phaser_feedback = jbox.number{
                property_tag = 405,
                default = 0.510204081632653,
                ui_name = jbox.ui_text("Phaser Feedback"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 98,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_delay_feedback = jbox.number{
                property_tag = 406,
                default = 0.410526315789474,
                ui_name = jbox.ui_text("Delay Feedback"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 95,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_reverb_damping = jbox.number{
                property_tag = 407,
                default = 0.5162,
                ui_name = jbox.ui_text("Reverb Damping"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 1.5*math.pow(10, 0 + 1.166331421766525*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/1.5) + 0)/1.166331421766525;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 kHz"), base=1, default=true}, decimals=1}
                    },
                })
            },
            fx_comp_attack = jbox.number{
                property_tag = 408,
                default = 0.343434343434343,
                ui_name = jbox.ui_text("Compressor Attack"),
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_eq_low_gain = jbox.number{
                property_tag = 409,
                default = 0.5,
                ui_name = jbox.ui_text("EQ Low Shelf Gain"),
                ui_type = jbox.ui_linear{
                    min = -24,
                    max = 24,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_dist_mode_2 = jbox.number{
                property_tag = 410,
                default = 0,
                steps = 7,
                ui_name = jbox.ui_text("Distortion 2 Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Saturate"),
                    jbox.ui_text("Soft Clip"),
                    jbox.ui_text("Hard Clip"),
                    jbox.ui_text("Fold Back"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Decimate"),
                    jbox.ui_text("Quantize"),
                },
            },
            fx_phaser_shape = jbox.number{
                property_tag = 411,
                default = 2,
                steps = 6,
                ui_name = jbox.ui_text("Phaser Modulation Shape"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("Sine"),
                    jbox.ui_text("Tri"),
                    jbox.ui_text("Saw"),
                    jbox.ui_text("Square"),
                    jbox.ui_text("Random"),
                },
            },
            fx_delay_tone = jbox.number{
                property_tag = 412,
                default = 0.5,
                ui_name = jbox.ui_text("Delay Tone"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_reverb_delay = jbox.number{
                property_tag = 413,
                default = 0.08,
                ui_name = jbox.ui_text("Reverb Input Delay"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 250,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_comp_release = jbox.number{
                property_tag = 414,
                default = 0.314545454545455,
                ui_name = jbox.ui_text("Compressor Release"),
                ui_type = jbox.ui_linear{
                    min = 50,
                    max = 600,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 ms"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_eq_mid_gain = jbox.number{
                property_tag = 415,
                default = 0.5,
                ui_name = jbox.ui_text("EQ Midrange Gain"),
                ui_type = jbox.ui_linear{
                    min = -24,
                    max = 24,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_dist_amount_2 = jbox.number{
                property_tag = 416,
                default = 0.25,
                ui_name = jbox.ui_text("Distortion 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_phaser_offset = jbox.number{
                property_tag = 417,
                default = 1,
                steps = 4,
                ui_name = jbox.ui_text("Phaser Modulation Stereo Offset"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0 degrees"),
                    jbox.ui_text("90 degrees"),
                    jbox.ui_text("180 degrees"),
                    jbox.ui_text("270 degrees"),
                },
            },
            fx_delay_mod_amt = jbox.number{
                property_tag = 418,
                default = 0.2,
                ui_name = jbox.ui_text("Delay Modulation Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_reverb_mod_amt = jbox.number{
                property_tag = 419,
                default = 0.38,
                ui_name = jbox.ui_text("Reverb Modulation Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_comp_output_gain = jbox.number{
                property_tag = 420,
                default = 0.5,
                ui_name = jbox.ui_text("Compressor Output Gain"),
                ui_type = jbox.ui_linear{
                    min = -12,
                    max = 12,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_eq_high_gain = jbox.number{
                property_tag = 421,
                default = 0.5,
                ui_name = jbox.ui_text("EQ High Shelf Gain"),
                ui_type = jbox.ui_linear{
                    min = -24,
                    max = 24,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 dB"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_dist_tone_2 = jbox.number{
                property_tag = 422,
                default = 0.5,
                ui_name = jbox.ui_text("Distortion 2 Tone"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_phaser_spread = jbox.number{
                property_tag = 423,
                default = 1,
                ui_name = jbox.ui_text("Phaser Stereo Spread"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_delay_mod_rate = jbox.number{
                property_tag = 424,
                default = 0.215682,
                ui_name = jbox.ui_text("Delay Modulation Rate"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 2*math.pow(10, -1 + 2*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/2) + 1)/2;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=2}
                    },
                })
            },
            fx_reverb_mod_rate = jbox.number{
                property_tag = 425,
                default = 0.440598,
                ui_name = jbox.ui_text("Reverb Modulation Rate"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 5*math.pow(10, -1 + 1.602059991327963*data_value);
                    end,
                    gui_to_data = function(gui_value)
                        return (math.log10(gui_value/5) + 1)/1.602059991327963;
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 Hz"), base=1, default=true}, decimals=2}
                    },
                })
            },
            fx_comp_mix = jbox.number{
                property_tag = 426,
                default = 1,
                ui_name = jbox.ui_text("Compressor Mix"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_eq_mix = jbox.number{
                property_tag = 427,
                default = 1,
                ui_name = jbox.ui_text("EQ Mix"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_dist_mix = jbox.number{
                property_tag = 428,
                default = 1,
                ui_name = jbox.ui_text("Distortion Mix"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_phaser_mix = jbox.number{
                property_tag = 429,
                default = 0.5,
                ui_name = jbox.ui_text("Phaser Mix"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_delay_mix = jbox.number{
                property_tag = 430,
                default = 0.25,
                ui_name = jbox.ui_text("Delay Mix"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_reverb_mix = jbox.number{
                property_tag = 431,
                default = 0.25,
                ui_name = jbox.ui_text("Reverb Mix"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            fx_comp_enable = jbox.number{
                property_tag = 432,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Compressor Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            fx_eq_enable = jbox.number{
                property_tag = 433,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("EQ Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            fx_dist_enable = jbox.number{
                property_tag = 434,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Distortion Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            fx_phaser_enable = jbox.number{
                property_tag = 435,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Phaser Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            fx_delay_enable = jbox.number{
                property_tag = 436,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Delay Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            fx_reverb_enable = jbox.number{
                property_tag = 437,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Reverb Enable"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            fx_comp_slot = jbox.number{
                property_tag = 438,
                default = 0,
                ui_name = jbox.ui_text("Compressor Slot"),
                steps = 6,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fx_eq_slot = jbox.number{
                property_tag = 439,
                default = 1,
                ui_name = jbox.ui_text("EQ Slot"),
                steps = 6,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fx_dist_slot = jbox.number{
                property_tag = 440,
                default = 2,
                ui_name = jbox.ui_text("Distortion Slot"),
                steps = 6,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fx_phaser_slot = jbox.number{
                property_tag = 441,
                default = 3,
                ui_name = jbox.ui_text("Phaser Slot"),
                steps = 6,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fx_delay_slot = jbox.number{
                property_tag = 442,
                default = 4,
                ui_name = jbox.ui_text("Delay Slot"),
                steps = 6,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fx_reverb_slot = jbox.number{
                property_tag = 443,
                default = 5,
                ui_name = jbox.ui_text("Reverb Slot"),
                steps = 6,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row1_unipolar = jbox.boolean{
                property_tag = 444,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Row 1 Unipolar"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bipolar"),
                    jbox.ui_text("Unipolar"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            row2_unipolar = jbox.boolean{
                property_tag = 445,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Row 2 Unipolar"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bipolar"),
                    jbox.ui_text("Unipolar"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            row3_unipolar = jbox.boolean{
                property_tag = 446,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Row 3 Unipolar"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bipolar"),
                    jbox.ui_text("Unipolar"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            row4_unipolar = jbox.boolean{
                property_tag = 447,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Row 4 Unipolar"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bipolar"),
                    jbox.ui_text("Unipolar"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            row5_unipolar = jbox.boolean{
                property_tag = 448,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Row 5 Unipolar"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bipolar"),
                    jbox.ui_text("Unipolar"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            row6_unipolar = jbox.boolean{
                property_tag = 449,
                default = false,
                steps = 2,
                ui_name = jbox.ui_text("Row 6 Unipolar"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Bipolar"),
                    jbox.ui_text("Unipolar"),
                },
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            row1_source_select = jbox.number{
                property_tag = 450,
                default = 0,
                steps = 56,
                ui_name = jbox.ui_text("Row 1 Source Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("                                        Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Pitch Bend"),
                    jbox.ui_text("Aftertouch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("LFO 1"),
                    jbox.ui_text("LFO 1 Scaled"),
                    jbox.ui_text("LFO 1*MW"),
                    jbox.ui_text("LFO 1*AT"),
                    jbox.ui_text("LFO 1*Vel"),
                    jbox.ui_text("LFO 2"),
                    jbox.ui_text("LFO 2 Scaled"),
                    jbox.ui_text("LFO 2*MW"),
                    jbox.ui_text("LFO 2*AT"),
                    jbox.ui_text("LFO 2*Vel"),
                    jbox.ui_text("LFO 3"),
                    jbox.ui_text("LFO 3 Scaled"),
                    jbox.ui_text("LFO 3*MW"),
                    jbox.ui_text("LFO 3*AT"),
                    jbox.ui_text("LFO 3*Vel"),
                    jbox.ui_text("Mod Env 1"),
                    jbox.ui_text("Mod Env 1 Scaled"),
                    jbox.ui_text("Mod Env 1*MW"),
                    jbox.ui_text("Mod Env 1*AT"),
                    jbox.ui_text("Mod Env 1*Vel"),
                    jbox.ui_text("Mod Env 2"),
                    jbox.ui_text("Mod Env 2 Scaled"),
                    jbox.ui_text("Mod Env 2*MW"),
                    jbox.ui_text("Mod Env 2*AT"),
                    jbox.ui_text("Mod Env 2*Vel"),
                    jbox.ui_text("Mod Env 3"),
                    jbox.ui_text("Mod Env 3 Scaled"),
                    jbox.ui_text("Mod Env 3*MW"),
                    jbox.ui_text("Mod Env 3*AT"),
                    jbox.ui_text("Mod Env 3*Vel"),
                    jbox.ui_text("Amp Env 1"),
                    jbox.ui_text("Amp Env 1 Scaled"),
                    jbox.ui_text("Amp Env 1*MW"),
                    jbox.ui_text("Amp Env 1*AT"),
                    jbox.ui_text("Amp Env 1*Vel"),
                    jbox.ui_text("Amp Env 2"),
                    jbox.ui_text("Amp Env 2 Scaled"),
                    jbox.ui_text("Amp Env 2*MW"),
                    jbox.ui_text("Amp Env 2*AT"),
                    jbox.ui_text("Amp Env 2*Vel"),
                    jbox.ui_text("Amp Level"),
                    jbox.ui_text("Seq Note"),
                    jbox.ui_text("Seq Gate*Vel"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                    jbox.ui_text("CV In 1"),
                    jbox.ui_text("CV In 2"),
                    jbox.ui_text("CV In 3"),
                },
            },
            row2_source_select = jbox.number{
                property_tag = 451,
                default = 0,
                steps = 56,
                ui_name = jbox.ui_text("Row 2 Source Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("                                        Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Pitch Bend"),
                    jbox.ui_text("Aftertouch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("LFO 1"),
                    jbox.ui_text("LFO 1 Scaled"),
                    jbox.ui_text("LFO 1*MW"),
                    jbox.ui_text("LFO 1*AT"),
                    jbox.ui_text("LFO 1*Vel"),
                    jbox.ui_text("LFO 2"),
                    jbox.ui_text("LFO 2 Scaled"),
                    jbox.ui_text("LFO 2*MW"),
                    jbox.ui_text("LFO 2*AT"),
                    jbox.ui_text("LFO 2*Vel"),
                    jbox.ui_text("LFO 3"),
                    jbox.ui_text("LFO 3 Scaled"),
                    jbox.ui_text("LFO 3*MW"),
                    jbox.ui_text("LFO 3*AT"),
                    jbox.ui_text("LFO 3*Vel"),
                    jbox.ui_text("Mod Env 1"),
                    jbox.ui_text("Mod Env 1 Scaled"),
                    jbox.ui_text("Mod Env 1*MW"),
                    jbox.ui_text("Mod Env 1*AT"),
                    jbox.ui_text("Mod Env 1*Vel"),
                    jbox.ui_text("Mod Env 2"),
                    jbox.ui_text("Mod Env 2 Scaled"),
                    jbox.ui_text("Mod Env 2*MW"),
                    jbox.ui_text("Mod Env 2*AT"),
                    jbox.ui_text("Mod Env 2*Vel"),
                    jbox.ui_text("Mod Env 3"),
                    jbox.ui_text("Mod Env 3 Scaled"),
                    jbox.ui_text("Mod Env 3*MW"),
                    jbox.ui_text("Mod Env 3*AT"),
                    jbox.ui_text("Mod Env 3*Vel"),
                    jbox.ui_text("Amp Env 1"),
                    jbox.ui_text("Amp Env 1 Scaled"),
                    jbox.ui_text("Amp Env 1*MW"),
                    jbox.ui_text("Amp Env 1*AT"),
                    jbox.ui_text("Amp Env 1*Vel"),
                    jbox.ui_text("Amp Env 2"),
                    jbox.ui_text("Amp Env 2 Scaled"),
                    jbox.ui_text("Amp Env 2*MW"),
                    jbox.ui_text("Amp Env 2*AT"),
                    jbox.ui_text("Amp Env 2*Vel"),
                    jbox.ui_text("Amp Level"),
                    jbox.ui_text("Seq Note"),
                    jbox.ui_text("Seq Gate*Vel"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                    jbox.ui_text("CV In 1"),
                    jbox.ui_text("CV In 2"),
                    jbox.ui_text("CV In 3"),
                },
            },
            row3_source_select = jbox.number{
                property_tag = 452,
                default = 0,
                steps = 56,
                ui_name = jbox.ui_text("Row 3 Source Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("                                        Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Pitch Bend"),
                    jbox.ui_text("Aftertouch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("LFO 1"),
                    jbox.ui_text("LFO 1 Scaled"),
                    jbox.ui_text("LFO 1*MW"),
                    jbox.ui_text("LFO 1*AT"),
                    jbox.ui_text("LFO 1*Vel"),
                    jbox.ui_text("LFO 2"),
                    jbox.ui_text("LFO 2 Scaled"),
                    jbox.ui_text("LFO 2*MW"),
                    jbox.ui_text("LFO 2*AT"),
                    jbox.ui_text("LFO 2*Vel"),
                    jbox.ui_text("LFO 3"),
                    jbox.ui_text("LFO 3 Scaled"),
                    jbox.ui_text("LFO 3*MW"),
                    jbox.ui_text("LFO 3*AT"),
                    jbox.ui_text("LFO 3*Vel"),
                    jbox.ui_text("Mod Env 1"),
                    jbox.ui_text("Mod Env 1 Scaled"),
                    jbox.ui_text("Mod Env 1*MW"),
                    jbox.ui_text("Mod Env 1*AT"),
                    jbox.ui_text("Mod Env 1*Vel"),
                    jbox.ui_text("Mod Env 2"),
                    jbox.ui_text("Mod Env 2 Scaled"),
                    jbox.ui_text("Mod Env 2*MW"),
                    jbox.ui_text("Mod Env 2*AT"),
                    jbox.ui_text("Mod Env 2*Vel"),
                    jbox.ui_text("Mod Env 3"),
                    jbox.ui_text("Mod Env 3 Scaled"),
                    jbox.ui_text("Mod Env 3*MW"),
                    jbox.ui_text("Mod Env 3*AT"),
                    jbox.ui_text("Mod Env 3*Vel"),
                    jbox.ui_text("Amp Env 1"),
                    jbox.ui_text("Amp Env 1 Scaled"),
                    jbox.ui_text("Amp Env 1*MW"),
                    jbox.ui_text("Amp Env 1*AT"),
                    jbox.ui_text("Amp Env 1*Vel"),
                    jbox.ui_text("Amp Env 2"),
                    jbox.ui_text("Amp Env 2 Scaled"),
                    jbox.ui_text("Amp Env 2*MW"),
                    jbox.ui_text("Amp Env 2*AT"),
                    jbox.ui_text("Amp Env 2*Vel"),
                    jbox.ui_text("Amp Level"),
                    jbox.ui_text("Seq Note"),
                    jbox.ui_text("Seq Gate*Vel"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                    jbox.ui_text("CV In 1"),
                    jbox.ui_text("CV In 2"),
                    jbox.ui_text("CV In 3"),
                },
            },
            row4_source_select = jbox.number{
                property_tag = 453,
                default = 0,
                steps = 56,
                ui_name = jbox.ui_text("Row 4 Source Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("                                        Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Pitch Bend"),
                    jbox.ui_text("Aftertouch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("LFO 1"),
                    jbox.ui_text("LFO 1 Scaled"),
                    jbox.ui_text("LFO 1*MW"),
                    jbox.ui_text("LFO 1*AT"),
                    jbox.ui_text("LFO 1*Vel"),
                    jbox.ui_text("LFO 2"),
                    jbox.ui_text("LFO 2 Scaled"),
                    jbox.ui_text("LFO 2*MW"),
                    jbox.ui_text("LFO 2*AT"),
                    jbox.ui_text("LFO 2*Vel"),
                    jbox.ui_text("LFO 3"),
                    jbox.ui_text("LFO 3 Scaled"),
                    jbox.ui_text("LFO 3*MW"),
                    jbox.ui_text("LFO 3*AT"),
                    jbox.ui_text("LFO 3*Vel"),
                    jbox.ui_text("Mod Env 1"),
                    jbox.ui_text("Mod Env 1 Scaled"),
                    jbox.ui_text("Mod Env 1*MW"),
                    jbox.ui_text("Mod Env 1*AT"),
                    jbox.ui_text("Mod Env 1*Vel"),
                    jbox.ui_text("Mod Env 2"),
                    jbox.ui_text("Mod Env 2 Scaled"),
                    jbox.ui_text("Mod Env 2*MW"),
                    jbox.ui_text("Mod Env 2*AT"),
                    jbox.ui_text("Mod Env 2*Vel"),
                    jbox.ui_text("Mod Env 3"),
                    jbox.ui_text("Mod Env 3 Scaled"),
                    jbox.ui_text("Mod Env 3*MW"),
                    jbox.ui_text("Mod Env 3*AT"),
                    jbox.ui_text("Mod Env 3*Vel"),
                    jbox.ui_text("Amp Env 1"),
                    jbox.ui_text("Amp Env 1 Scaled"),
                    jbox.ui_text("Amp Env 1*MW"),
                    jbox.ui_text("Amp Env 1*AT"),
                    jbox.ui_text("Amp Env 1*Vel"),
                    jbox.ui_text("Amp Env 2"),
                    jbox.ui_text("Amp Env 2 Scaled"),
                    jbox.ui_text("Amp Env 2*MW"),
                    jbox.ui_text("Amp Env 2*AT"),
                    jbox.ui_text("Amp Env 2*Vel"),
                    jbox.ui_text("Amp Level"),
                    jbox.ui_text("Seq Note"),
                    jbox.ui_text("Seq Gate*Vel"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                    jbox.ui_text("CV In 1"),
                    jbox.ui_text("CV In 2"),
                    jbox.ui_text("CV In 3"),
                },
            },
            row5_source_select = jbox.number{
                property_tag = 454,
                default = 0,
                steps = 56,
                ui_name = jbox.ui_text("Row 5 Source Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("                                        Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Pitch Bend"),
                    jbox.ui_text("Aftertouch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("LFO 1"),
                    jbox.ui_text("LFO 1 Scaled"),
                    jbox.ui_text("LFO 1*MW"),
                    jbox.ui_text("LFO 1*AT"),
                    jbox.ui_text("LFO 1*Vel"),
                    jbox.ui_text("LFO 2"),
                    jbox.ui_text("LFO 2 Scaled"),
                    jbox.ui_text("LFO 2*MW"),
                    jbox.ui_text("LFO 2*AT"),
                    jbox.ui_text("LFO 2*Vel"),
                    jbox.ui_text("LFO 3"),
                    jbox.ui_text("LFO 3 Scaled"),
                    jbox.ui_text("LFO 3*MW"),
                    jbox.ui_text("LFO 3*AT"),
                    jbox.ui_text("LFO 3*Vel"),
                    jbox.ui_text("Mod Env 1"),
                    jbox.ui_text("Mod Env 1 Scaled"),
                    jbox.ui_text("Mod Env 1*MW"),
                    jbox.ui_text("Mod Env 1*AT"),
                    jbox.ui_text("Mod Env 1*Vel"),
                    jbox.ui_text("Mod Env 2"),
                    jbox.ui_text("Mod Env 2 Scaled"),
                    jbox.ui_text("Mod Env 2*MW"),
                    jbox.ui_text("Mod Env 2*AT"),
                    jbox.ui_text("Mod Env 2*Vel"),
                    jbox.ui_text("Mod Env 3"),
                    jbox.ui_text("Mod Env 3 Scaled"),
                    jbox.ui_text("Mod Env 3*MW"),
                    jbox.ui_text("Mod Env 3*AT"),
                    jbox.ui_text("Mod Env 3*Vel"),
                    jbox.ui_text("Amp Env 1"),
                    jbox.ui_text("Amp Env 1 Scaled"),
                    jbox.ui_text("Amp Env 1*MW"),
                    jbox.ui_text("Amp Env 1*AT"),
                    jbox.ui_text("Amp Env 1*Vel"),
                    jbox.ui_text("Amp Env 2"),
                    jbox.ui_text("Amp Env 2 Scaled"),
                    jbox.ui_text("Amp Env 2*MW"),
                    jbox.ui_text("Amp Env 2*AT"),
                    jbox.ui_text("Amp Env 2*Vel"),
                    jbox.ui_text("Amp Level"),
                    jbox.ui_text("Seq Note"),
                    jbox.ui_text("Seq Gate*Vel"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                    jbox.ui_text("CV In 1"),
                    jbox.ui_text("CV In 2"),
                    jbox.ui_text("CV In 3"),
                },
            },
            row6_source_select = jbox.number{
                property_tag = 455,
                default = 0,
                steps = 56,
                ui_name = jbox.ui_text("Row 6 Source Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("                                        Off"),
                    jbox.ui_text("Mod Wheel"),
                    jbox.ui_text("Pitch Bend"),
                    jbox.ui_text("Aftertouch"),
                    jbox.ui_text("Keyboard"),
                    jbox.ui_text("Velocity"),
                    jbox.ui_text("Random"),
                    jbox.ui_text("Noise"),
                    jbox.ui_text("LFO 1"),
                    jbox.ui_text("LFO 1 Scaled"),
                    jbox.ui_text("LFO 1*MW"),
                    jbox.ui_text("LFO 1*AT"),
                    jbox.ui_text("LFO 1*Vel"),
                    jbox.ui_text("LFO 2"),
                    jbox.ui_text("LFO 2 Scaled"),
                    jbox.ui_text("LFO 2*MW"),
                    jbox.ui_text("LFO 2*AT"),
                    jbox.ui_text("LFO 2*Vel"),
                    jbox.ui_text("LFO 3"),
                    jbox.ui_text("LFO 3 Scaled"),
                    jbox.ui_text("LFO 3*MW"),
                    jbox.ui_text("LFO 3*AT"),
                    jbox.ui_text("LFO 3*Vel"),
                    jbox.ui_text("Mod Env 1"),
                    jbox.ui_text("Mod Env 1 Scaled"),
                    jbox.ui_text("Mod Env 1*MW"),
                    jbox.ui_text("Mod Env 1*AT"),
                    jbox.ui_text("Mod Env 1*Vel"),
                    jbox.ui_text("Mod Env 2"),
                    jbox.ui_text("Mod Env 2 Scaled"),
                    jbox.ui_text("Mod Env 2*MW"),
                    jbox.ui_text("Mod Env 2*AT"),
                    jbox.ui_text("Mod Env 2*Vel"),
                    jbox.ui_text("Mod Env 3"),
                    jbox.ui_text("Mod Env 3 Scaled"),
                    jbox.ui_text("Mod Env 3*MW"),
                    jbox.ui_text("Mod Env 3*AT"),
                    jbox.ui_text("Mod Env 3*Vel"),
                    jbox.ui_text("Amp Env 1"),
                    jbox.ui_text("Amp Env 1 Scaled"),
                    jbox.ui_text("Amp Env 1*MW"),
                    jbox.ui_text("Amp Env 1*AT"),
                    jbox.ui_text("Amp Env 1*Vel"),
                    jbox.ui_text("Amp Env 2"),
                    jbox.ui_text("Amp Env 2 Scaled"),
                    jbox.ui_text("Amp Env 2*MW"),
                    jbox.ui_text("Amp Env 2*AT"),
                    jbox.ui_text("Amp Env 2*Vel"),
                    jbox.ui_text("Amp Level"),
                    jbox.ui_text("Seq Note"),
                    jbox.ui_text("Seq Gate*Vel"),
                    jbox.ui_text("CC 1"),
                    jbox.ui_text("CC 2"),
                    jbox.ui_text("CV In 1"),
                    jbox.ui_text("CV In 2"),
                    jbox.ui_text("CV In 3"),
                },
            },
            row1_destination1_amount = jbox.number{
                property_tag = 456,
                default = 0.5,
                ui_name = jbox.ui_text("Row 1 Destination 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row2_destination1_amount = jbox.number{
                property_tag = 457,
                default = 0.5,
                ui_name = jbox.ui_text("Row 2 Destination 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row3_destination1_amount = jbox.number{
                property_tag = 458,
                default = 0.5,
                ui_name = jbox.ui_text("Row 3 Destination 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row4_destination1_amount = jbox.number{
                property_tag = 459,
                default = 0.5,
                ui_name = jbox.ui_text("Row 4 Destination 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row5_destination1_amount = jbox.number{
                property_tag = 460,
                default = 0.5,
                ui_name = jbox.ui_text("Row 5 Destination 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row6_destination1_amount = jbox.number{
                property_tag = 461,
                default = 0.5,
                ui_name = jbox.ui_text("Row 6 Destination 1 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row1_destination1_select = jbox.number{
                property_tag = 462,
                default = 0,
                steps = 148,
                ui_name = jbox.ui_text("Row 1 Destination 1 Selection"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("                                        Off"),
                    jbox.ui_text("Pitch"),
                    jbox.ui_text("Fine"),
                    jbox.ui_text("Cutoff"),
                    jbox.ui_text("Res"),
                    jbox.ui_text("Amp"),
                    jbox.ui_text("Pan"),
                    jbox.ui_text("Filt 1 Cutoff"),
                    jbox.ui_text("Filt 1 Res"),
                    jbox.ui_text("Filt 1 Env Amt"),
                    jbox.ui_text("Filt 2 Cutoff"),
                    jbox.ui_text("Filt 2 Res"),
                    jbox.ui_text("Filt 2 Env Amt"),
                    jbox.ui_text("OSC1 Pitch"),
                    jbox.ui_text("OSC1 Fine"),
                    jbox.ui_text("OSC1 Pos"),
                    jbox.ui_text("OSC1 Noise Amt"),
                    jbox.ui_text("OSC1 Mod 1 Amt"),
                    jbox.ui_text("OSC1 Mod 2 Amt"),
                    jbox.ui_text("OSC1 Mod 3 Amt"),
                    jbox.ui_text("OSC1 Detune"),
                    jbox.ui_text("OSC1 Spread"),
                    jbox.ui_text("OSC1 Blend"),
                    jbox.ui_text("OSC1 Pan"),
                    jbox.ui_text("OSC1 Level"),
                    jbox.ui_text("OSC1 Filt Bal"),
                    jbox.ui_text("OSC2 Pitch"),
                    jbox.ui_text("OSC2 Fine"),
                    jbox.ui_text("OSC2 Pos"),
                    jbox.ui_text("OSC2 Noise Amt"),
                    jbox.ui_text("OSC2 Mod 1 Amt"),
                    jbox.ui_text("OSC2 Mod 2 Amt"),
                    jbox.ui_text("OSC2 Mod 3 Amt"),
                    jbox.ui_text("OSC2 Detune"),
                    jbox.ui_text("OSC2 Spread"),
                    jbox.ui_text("OSC2 Blend"),
                    jbox.ui_text("OSC2 Pan"),
                    jbox.ui_text("OSC2 Level"),
                    jbox.ui_text("OSC2 Filt Bal"),
                    jbox.ui_text("OSC3 Pitch"),
                    jbox.ui_text("OSC3 Fine"),
                    jbox.ui_text("OSC3 Pos"),
                    jbox.ui_text("OSC3 Noise Amt"),
                    jbox.ui_text("OSC3 Mod 1 Amt"),
                    jbox.ui_text("OSC3 Mod 2 Amt"),
                    jbox.ui_text("OSC3 Mod 3 Amt"),
                    jbox.ui_text("OSC3 Detune"),
                    jbox.ui_text("OSC3 Spread"),
                    jbox.ui_text("OSC3 Blend"),
                    jbox.ui_text("OSC3 Pan"),
                    jbox.ui_text("OSC3 Level"),
                    jbox.ui_text("OSC3 Filt Bal"),
                    jbox.ui_text("OSC4 Pitch"),
                    jbox.ui_text("OSC4 Fine"),
                    jbox.ui_text("OSC4 Pos"),
                    jbox.ui_text("OSC4 Noise Amt"),
                    jbox.ui_text("OSC4 Mod 1 Amt"),
                    jbox.ui_text("OSC4 Mod 2 Amt"),
                    jbox.ui_text("OSC4 Mod 3 Amt"),
                    jbox.ui_text("OSC4 Detune"),
                    jbox.ui_text("OSC4 Spread"),
                    jbox.ui_text("OSC4 Blend"),
                    jbox.ui_text("OSC4 Pan"),
                    jbox.ui_text("OSC4 Level"),
                    jbox.ui_text("OSC4 Filt Bal"),
                    jbox.ui_text("LFO1 Rate"),
                    jbox.ui_text("LFO2 Rate"),
                    jbox.ui_text("LFO3 Rate"),
                    jbox.ui_text("Mod Env 1 Rate"),
                    jbox.ui_text("Mod Env 2 Rate"),
                    jbox.ui_text("Mod Env 3 Rate"),
                    jbox.ui_text("Amp Env 1 Rate"),
                    jbox.ui_text("Amp Env 2 Rate"),
                    jbox.ui_text("Seq Rate"),
                    jbox.ui_text("CC Rate"),
                    jbox.ui_text("Comp In Gain"),
                    jbox.ui_text("Comp Threshold"),
                    jbox.ui_text("Comp Knee"),
                    jbox.ui_text("Comp Ratio"),
                    jbox.ui_text("Comp Attack"),
                    jbox.ui_text("Comp Release"),
                    jbox.ui_text("Comp Out Gain"),
                    jbox.ui_text("Comp Mix"),
                    jbox.ui_text("EQ Low Freq"),
                    jbox.ui_text("EQ Low Gain"),
                    jbox.ui_text("EQ Mid Freq"),
                    jbox.ui_text("EQ Mid Q"),
                    jbox.ui_text("EQ Mid Gain"),
                    jbox.ui_text("EQ High Freq"),
                    jbox.ui_text("EQ High Gain"),
                    jbox.ui_text("EQ Mix"),
                    jbox.ui_text("Dist Amt 1"),
                    jbox.ui_text("Dist Tone 1"),
                    jbox.ui_text("Dist Amt 2"),
                    jbox.ui_text("Dist Tone 2"),
                    jbox.ui_text("Dist Balance"),
                    jbox.ui_text("Dist Mix"),
                    jbox.ui_text("Phaser Rate"),
                    jbox.ui_text("Phaser Freq"),
                    jbox.ui_text("Phaser Feedbk"),
                    jbox.ui_text("Phaser Offset"),
                    jbox.ui_text("Phaser Spread"),
                    jbox.ui_text("Phaser Mix"),
                    jbox.ui_text("Delay L Time"),
                    jbox.ui_text("Delay R Time"),
                    jbox.ui_text("Delay Feedbk"),
                    jbox.ui_text("Delay Tone"),
                    jbox.ui_text("Delay Spread"),
                    jbox.ui_text("Delay M. Amt"),
                    jbox.ui_text("Delay M. Rate"),
                    jbox.ui_text("Delay Mix"),
                    jbox.ui_text("Reverb Lo Time"),
                    jbox.ui_text("Reverb Mid Time"),
                    jbox.ui_text("Reverb X-Over"),
                    jbox.ui_text("Reverb Damping"),
                    jbox.ui_text("Reverb In Delay"),
                    jbox.ui_text("Reverb M. Amt"),
                    jbox.ui_text("Reverb M. Rate"),
                    jbox.ui_text("Reverb Mix"),
                    jbox.ui_text("Matrix 1 Amt 1"),
                    jbox.ui_text("Matrix 1 Amt 2"),
                    jbox.ui_text("Matrix 1 Amt 3"),
                    jbox.ui_text("Matrix 2 Amt 1"),
                    jbox.ui_text("Matrix 2 Amt 2"),
                    jbox.ui_text("Matrix 2 Amt 3"),
                    jbox.ui_text("Matrix 3 Amt 1"),
                    jbox.ui_text("Matrix 3 Amt 2"),
                    jbox.ui_text("Matrix 3 Amt 3"),
                    jbox.ui_text("Matrix 4 Amt 1"),
                    jbox.ui_text("Matrix 4 Amt 2"),
                    jbox.ui_text("Matrix 4 Amt 3"),
                    jbox.ui_text("Matrix 5 Amt 1"),
                    jbox.ui_text("Matrix 5 Amt 2"),
                    jbox.ui_text("Matrix 5 Amt 3"),
                    jbox.ui_text("Matrix 6 Amt 1"),
                    jbox.ui_text("Matrix 6 Amt 2"),
                    jbox.ui_text("Matrix 6 Amt 3"),
                    jbox.ui_text("CV Out 1"),
                    jbox.ui_text("CV Out 2"),
                    jbox.ui_text("CV Out 3"),
                    jbox.ui_text("OSC1 EQ Offset"),
                    jbox.ui_text("OSC1 EQ Depth"),
                    jbox.ui_text("OSC2 EQ Offset"),
                    jbox.ui_text("OSC2 EQ Depth"),
                    jbox.ui_text("OSC3 EQ Offset"),
                    jbox.ui_text("OSC3 EQ Depth"),
                    jbox.ui_text("OSC4 EQ Offset"),
                    jbox.ui_text("OSC4 EQ Depth"),
                },
            },
            row2_destination1_select = jbox.number{
                property_tag = 463,
                default = 0,
                ui_name = jbox.ui_text("Row 2 Destination 1 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row3_destination1_select = jbox.number{
                property_tag = 464,
                default = 0,
                ui_name = jbox.ui_text("Row 3 Destination 1 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row4_destination1_select = jbox.number{
                property_tag = 465,
                default = 0,
                ui_name = jbox.ui_text("Row 4 Destination 1 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row5_destination1_select = jbox.number{
                property_tag = 466,
                default = 0,
                ui_name = jbox.ui_text("Row 5 Destination 1 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row6_destination1_select = jbox.number{
                property_tag = 467,
                default = 0,
                ui_name = jbox.ui_text("Row 6 Destination 1 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            drag_select_row = jbox.number{
                property_tag = 468,
                default = 0,
                ui_name = jbox.ui_text("Drag Selection Row"),
                steps = 7,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 6,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            drag_select_dest = jbox.number{
                property_tag = 469,
                default = 0,
                ui_name = jbox.ui_text("Drag Selection Destination"),
                steps = 4,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 3,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row1_destination2_amount = jbox.number{
                property_tag = 470,
                default = 0.5,
                ui_name = jbox.ui_text("Row 1 Destination 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row2_destination2_amount = jbox.number{
                property_tag = 471,
                default = 0.5,
                ui_name = jbox.ui_text("Row 2 Destination 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row3_destination2_amount = jbox.number{
                property_tag = 472,
                default = 0.5,
                ui_name = jbox.ui_text("Row 3 Destination 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row4_destination2_amount = jbox.number{
                property_tag = 473,
                default = 0.5,
                ui_name = jbox.ui_text("Row 4 Destination 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row5_destination2_amount = jbox.number{
                property_tag = 474,
                default = 0.5,
                ui_name = jbox.ui_text("Row 5 Destination 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row6_destination2_amount = jbox.number{
                property_tag = 475,
                default = 0.5,
                ui_name = jbox.ui_text("Row 6 Destination 2 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row1_destination2_select = jbox.number{
                property_tag = 476,
                default = 0,
                ui_name = jbox.ui_text("Row 1 Destination 2 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row2_destination2_select = jbox.number{
                property_tag = 477,
                default = 0,
                ui_name = jbox.ui_text("Row 2 Destination 2 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row3_destination2_select = jbox.number{
                property_tag = 478,
                default = 0,
                ui_name = jbox.ui_text("Row 3 Destination 2 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row4_destination2_select = jbox.number{
                property_tag = 479,
                default = 0,
                ui_name = jbox.ui_text("Row 4 Destination 2 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row5_destination2_select = jbox.number{
                property_tag = 480,
                default = 0,
                ui_name = jbox.ui_text("Row 5 Destination 2 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row6_destination2_select = jbox.number{
                property_tag = 481,
                default = 0,
                ui_name = jbox.ui_text("Row 6 Destination 2 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row1_destination3_amount = jbox.number{
                property_tag = 482,
                default = 0.5,
                ui_name = jbox.ui_text("Row 1 Destination 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row2_destination3_amount = jbox.number{
                property_tag = 483,
                default = 0.5,
                ui_name = jbox.ui_text("Row 2 Destination 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row3_destination3_amount = jbox.number{
                property_tag = 484,
                default = 0.5,
                ui_name = jbox.ui_text("Row 3 Destination 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row4_destination3_amount = jbox.number{
                property_tag = 485,
                default = 0.5,
                ui_name = jbox.ui_text("Row 4 Destination 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row5_destination3_amount = jbox.number{
                property_tag = 486,
                default = 0.5,
                ui_name = jbox.ui_text("Row 5 Destination 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row6_destination3_amount = jbox.number{
                property_tag = 487,
                default = 0.5,
                ui_name = jbox.ui_text("Row 6 Destination 3 Amount"),
                ui_type = jbox.ui_linear{
                    min = -100,
                    max = 100,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 %"), base=1, default=true}, decimals=1},
                    },
                },
            },
            row1_destination3_select = jbox.number{
                property_tag = 488,
                default = 0,
                ui_name = jbox.ui_text("Row 1 Destination 3 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row2_destination3_select = jbox.number{
                property_tag = 489,
                default = 0,
                ui_name = jbox.ui_text("Row 2 Destination 3 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row3_destination3_select = jbox.number{
                property_tag = 490,
                default = 0,
                ui_name = jbox.ui_text("Row 3 Destination 3 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row4_destination3_select = jbox.number{
                property_tag = 491,
                default = 0,
                ui_name = jbox.ui_text("Row 4 Destination 3 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row5_destination3_select = jbox.number{
                property_tag = 492,
                default = 0,
                ui_name = jbox.ui_text("Row 5 Destination 3 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            row6_destination3_select = jbox.number{
                property_tag = 493,
                default = 0,
                ui_name = jbox.ui_text("Row 6 Destination 3 Selection"),
                steps = 148,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 147,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            oversampling = jbox.number{
                property_tag = 494,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Oversampling"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            version = jbox.number{
                property_tag = 495,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Version"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                },
            },
            table_size = jbox.number{
                property_tag = 496,
                default = 1,
                steps = 3,
                ui_name = jbox.ui_text("Wavetable CPU Usage"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Low"),
                    jbox.ui_text("Medium"),
                    jbox.ui_text("High"),
                },
            },
            filter_oversampling = jbox.number{
                property_tag = 497,
                default = 1,
                steps = 3,
                ui_name = jbox.ui_text("Filter CPU Usage"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Low"),
                    jbox.ui_text("Medium"),
                    jbox.ui_text("High"),
                },
            },
            distortion_oversampling = jbox.number{
                property_tag = 498,
                default = 1,
                steps = 3,
                ui_name = jbox.ui_text("Distortion CPU Usage"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Low"),
                    jbox.ui_text("Medium"),
                    jbox.ui_text("High"),
                },
            },
        },
    },
    rtc_owner = {
        properties = {
            instance = jbox.native_object{
                property_tag = 499,
                default = {"Instance", {}}
            },
            osc1_sample = jbox.sample{
                property_tag = 500,
            },
            osc1_native_object = jbox.native_object{
                property_tag = 501,
            },
            osc2_sample = jbox.sample{
                property_tag = 502,
            },
            osc2_native_object = jbox.native_object{
                property_tag = 503,
            },
            osc3_sample = jbox.sample{
                property_tag = 504,
            },
            osc3_native_object = jbox.native_object{
                property_tag = 505,
            },
            osc4_sample = jbox.sample{
                property_tag = 506,
            },
            osc4_native_object = jbox.native_object{
                property_tag = 507,
            },
            lfo_sample = jbox.sample{
                property_tag = 508,
            },
            lfo_native_object = jbox.native_object{
                property_tag = 509,
            },
            user_sample_native_object_osc1 = jbox.native_object{
                property_tag = 510,
            },
            user_sample_native_object_osc2 = jbox.native_object{
                property_tag = 511,
            },
            user_sample_native_object_osc3 = jbox.native_object{
                property_tag = 512,
            },
            user_sample_native_object_osc4 = jbox.native_object{
                property_tag = 513,
            },
            mod_env12_native_object_morph_off = jbox.native_object{
                property_tag = 514,
            },
            mod_env12_native_object_morph_fade = jbox.native_object{
                property_tag = 515,
            },
            mod_env12_native_object_morph_spec = jbox.native_object{
                property_tag = 516,
            },
            mod_env23_native_object_morph_off = jbox.native_object{
                property_tag = 517,
            },
            mod_env23_native_object_morph_fade = jbox.native_object{
                property_tag = 518,
            },
            mod_env23_native_object_morph_spec = jbox.native_object{
                property_tag = 519,
            },
            mod_env123_native_object_morph_off = jbox.native_object{
                property_tag = 520,
            },
            mod_env123_native_object_morph_fade = jbox.native_object{
                property_tag = 521,
            },
            mod_env123_native_object_morph_spec = jbox.native_object{
                property_tag = 522,
            },
            amp_env12_native_object_morph_off = jbox.native_object{
                property_tag = 523,
            },
            amp_env12_native_object_morph_fade = jbox.native_object{
                property_tag = 524,
            },
            amp_env12_native_object_morph_spec = jbox.native_object{
                property_tag = 525,
            },
        }
    },
    rt_owner = {
        properties = {
            note_on = jbox.number{
                property_tag = 526,
                default = 0,
                ui_name = jbox.ui_text("Note On LED"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_1 = jbox.number{
                property_tag = 527,
                default = 0,
                ui_name = jbox.ui_text("Waveform 1"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_2 = jbox.number{
                property_tag = 528,
                default = 0,
                ui_name = jbox.ui_text("Waveform 2"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_3 = jbox.number{
                property_tag = 529,
                default = 0,
                ui_name = jbox.ui_text("Waveform 3"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_4 = jbox.number{
                property_tag = 530,
                default = 0,
                ui_name = jbox.ui_text("Waveform 4"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_5 = jbox.number{
                property_tag = 531,
                default = 0,
                ui_name = jbox.ui_text("Waveform 5"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_6 = jbox.number{
                property_tag = 532,
                default = 0,
                ui_name = jbox.ui_text("Waveform 6"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_7 = jbox.number{
                property_tag = 533,
                default = 0,
                ui_name = jbox.ui_text("Waveform 7"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_8 = jbox.number{
                property_tag = 534,
                default = 0,
                ui_name = jbox.ui_text("Waveform 8"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_9 = jbox.number{
                property_tag = 535,
                default = 0,
                ui_name = jbox.ui_text("Waveform 9"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_10 = jbox.number{
                property_tag = 536,
                default = 0,
                ui_name = jbox.ui_text("Waveform 10"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_11 = jbox.number{
                property_tag = 537,
                default = 0,
                ui_name = jbox.ui_text("Waveform 11"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_12 = jbox.number{
                property_tag = 538,
                default = 0,
                ui_name = jbox.ui_text("Waveform 12"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_13 = jbox.number{
                property_tag = 539,
                default = 0,
                ui_name = jbox.ui_text("Waveform 13"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_14 = jbox.number{
                property_tag = 540,
                default = 0,
                ui_name = jbox.ui_text("Waveform 14"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_15 = jbox.number{
                property_tag = 541,
                default = 0,
                ui_name = jbox.ui_text("Waveform 15"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_16 = jbox.number{
                property_tag = 542,
                default = 0,
                ui_name = jbox.ui_text("Waveform 16"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_17 = jbox.number{
                property_tag = 543,
                default = 0,
                ui_name = jbox.ui_text("Waveform 17"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_18 = jbox.number{
                property_tag = 544,
                default = 0,
                ui_name = jbox.ui_text("Waveform 18"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_19 = jbox.number{
                property_tag = 545,
                default = 0,
                ui_name = jbox.ui_text("Waveform 19"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_20 = jbox.number{
                property_tag = 546,
                default = 0,
                ui_name = jbox.ui_text("Waveform 20"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_21 = jbox.number{
                property_tag = 547,
                default = 0,
                ui_name = jbox.ui_text("Waveform 21"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_22 = jbox.number{
                property_tag = 548,
                default = 0,
                ui_name = jbox.ui_text("Waveform 22"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_23 = jbox.number{
                property_tag = 549,
                default = 0,
                ui_name = jbox.ui_text("Waveform 23"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_24 = jbox.number{
                property_tag = 550,
                default = 0,
                ui_name = jbox.ui_text("Waveform 24"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_25 = jbox.number{
                property_tag = 551,
                default = 0,
                ui_name = jbox.ui_text("Waveform 25"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_26 = jbox.number{
                property_tag = 552,
                default = 0,
                ui_name = jbox.ui_text("Waveform 26"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_27 = jbox.number{
                property_tag = 553,
                default = 0,
                ui_name = jbox.ui_text("Waveform 27"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_28 = jbox.number{
                property_tag = 554,
                default = 0,
                ui_name = jbox.ui_text("Waveform 28"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_29 = jbox.number{
                property_tag = 555,
                default = 0,
                ui_name = jbox.ui_text("Waveform 29"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_30 = jbox.number{
                property_tag = 556,
                default = 0,
                ui_name = jbox.ui_text("Waveform 30"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_31 = jbox.number{
                property_tag = 557,
                default = 0,
                ui_name = jbox.ui_text("Waveform 31"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_32 = jbox.number{
                property_tag = 558,
                default = 0,
                ui_name = jbox.ui_text("Waveform 32"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_33 = jbox.number{
                property_tag = 559,
                default = 0,
                ui_name = jbox.ui_text("Waveform 33"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_34 = jbox.number{
                property_tag = 560,
                default = 0,
                ui_name = jbox.ui_text("Waveform 34"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_35 = jbox.number{
                property_tag = 561,
                default = 0,
                ui_name = jbox.ui_text("Waveform 35"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_36 = jbox.number{
                property_tag = 562,
                default = 0,
                ui_name = jbox.ui_text("Waveform 36"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_37 = jbox.number{
                property_tag = 563,
                default = 0,
                ui_name = jbox.ui_text("Waveform 37"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_38 = jbox.number{
                property_tag = 564,
                default = 0,
                ui_name = jbox.ui_text("Waveform 38"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_39 = jbox.number{
                property_tag = 565,
                default = 0,
                ui_name = jbox.ui_text("Waveform 39"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_40 = jbox.number{
                property_tag = 566,
                default = 0,
                ui_name = jbox.ui_text("Waveform 40"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_41 = jbox.number{
                property_tag = 567,
                default = 0,
                ui_name = jbox.ui_text("Waveform 41"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_42 = jbox.number{
                property_tag = 568,
                default = 0,
                ui_name = jbox.ui_text("Waveform 42"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_43 = jbox.number{
                property_tag = 569,
                default = 0,
                ui_name = jbox.ui_text("Waveform 43"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_44 = jbox.number{
                property_tag = 570,
                default = 0,
                ui_name = jbox.ui_text("Waveform 44"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_45 = jbox.number{
                property_tag = 571,
                default = 0,
                ui_name = jbox.ui_text("Waveform 45"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_46 = jbox.number{
                property_tag = 572,
                default = 0,
                ui_name = jbox.ui_text("Waveform 46"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_47 = jbox.number{
                property_tag = 573,
                default = 0,
                ui_name = jbox.ui_text("Waveform 47"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_48 = jbox.number{
                property_tag = 574,
                default = 0,
                ui_name = jbox.ui_text("Waveform 48"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_49 = jbox.number{
                property_tag = 575,
                default = 0,
                ui_name = jbox.ui_text("Waveform 49"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_50 = jbox.number{
                property_tag = 576,
                default = 0,
                ui_name = jbox.ui_text("Waveform 50"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_51 = jbox.number{
                property_tag = 577,
                default = 0,
                ui_name = jbox.ui_text("Waveform 51"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_52 = jbox.number{
                property_tag = 578,
                default = 0,
                ui_name = jbox.ui_text("Waveform 52"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_53 = jbox.number{
                property_tag = 579,
                default = 0,
                ui_name = jbox.ui_text("Waveform 53"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_54 = jbox.number{
                property_tag = 580,
                default = 0,
                ui_name = jbox.ui_text("Waveform 54"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_55 = jbox.number{
                property_tag = 581,
                default = 0,
                ui_name = jbox.ui_text("Waveform 55"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            waveform_56 = jbox.number{
                property_tag = 582,
                default = 0,
                ui_name = jbox.ui_text("Waveform 56"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            note_seq_cur_step = jbox.number{
                property_tag = 583,
                default = 16,
                ui_name = jbox.ui_text("Note Sequencer Current Step"),
                steps = 17,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 17,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            cc_seq_cur_step = jbox.number{
                property_tag = 584,
                default = 16,
                ui_name = jbox.ui_text("CC Sequencer Current Step"),
                steps = 17,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 17,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_1 = jbox.number{
                property_tag = 585,
                default = 0,
                ui_name = jbox.ui_text("Waveform 1"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_2 = jbox.number{
                property_tag = 586,
                default = 0,
                ui_name = jbox.ui_text("Waveform 2"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_3 = jbox.number{
                property_tag = 587,
                default = 0,
                ui_name = jbox.ui_text("Waveform 3"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_4 = jbox.number{
                property_tag = 588,
                default = 0,
                ui_name = jbox.ui_text("Waveform 4"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_5 = jbox.number{
                property_tag = 589,
                default = 0,
                ui_name = jbox.ui_text("Waveform 5"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_6 = jbox.number{
                property_tag = 590,
                default = 0,
                ui_name = jbox.ui_text("Waveform 6"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_7 = jbox.number{
                property_tag = 591,
                default = 0,
                ui_name = jbox.ui_text("Waveform 7"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_8 = jbox.number{
                property_tag = 592,
                default = 0,
                ui_name = jbox.ui_text("Waveform 8"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_9 = jbox.number{
                property_tag = 593,
                default = 0,
                ui_name = jbox.ui_text("Waveform 9"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_10 = jbox.number{
                property_tag = 594,
                default = 0,
                ui_name = jbox.ui_text("Waveform 10"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_11 = jbox.number{
                property_tag = 595,
                default = 0,
                ui_name = jbox.ui_text("Waveform 11"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_12 = jbox.number{
                property_tag = 596,
                default = 0,
                ui_name = jbox.ui_text("Waveform 12"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_13 = jbox.number{
                property_tag = 597,
                default = 0,
                ui_name = jbox.ui_text("Waveform 13"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_14 = jbox.number{
                property_tag = 598,
                default = 0,
                ui_name = jbox.ui_text("Waveform 14"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_15 = jbox.number{
                property_tag = 599,
                default = 0,
                ui_name = jbox.ui_text("Waveform 15"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_16 = jbox.number{
                property_tag = 600,
                default = 0,
                ui_name = jbox.ui_text("Waveform 16"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_17 = jbox.number{
                property_tag = 601,
                default = 0,
                ui_name = jbox.ui_text("Waveform 17"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_18 = jbox.number{
                property_tag = 602,
                default = 0,
                ui_name = jbox.ui_text("Waveform 18"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_19 = jbox.number{
                property_tag = 603,
                default = 0,
                ui_name = jbox.ui_text("Waveform 19"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_20 = jbox.number{
                property_tag = 604,
                default = 0,
                ui_name = jbox.ui_text("Waveform 20"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_21 = jbox.number{
                property_tag = 605,
                default = 0,
                ui_name = jbox.ui_text("Waveform 21"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_22 = jbox.number{
                property_tag = 606,
                default = 0,
                ui_name = jbox.ui_text("Waveform 22"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_23 = jbox.number{
                property_tag = 607,
                default = 0,
                ui_name = jbox.ui_text("Waveform 23"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_24 = jbox.number{
                property_tag = 608,
                default = 0,
                ui_name = jbox.ui_text("Waveform 24"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_25 = jbox.number{
                property_tag = 609,
                default = 0,
                ui_name = jbox.ui_text("Waveform 25"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_26 = jbox.number{
                property_tag = 610,
                default = 0,
                ui_name = jbox.ui_text("Waveform 26"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_27 = jbox.number{
                property_tag = 611,
                default = 0,
                ui_name = jbox.ui_text("Waveform 27"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_28 = jbox.number{
                property_tag = 612,
                default = 0,
                ui_name = jbox.ui_text("Waveform 28"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_29 = jbox.number{
                property_tag = 613,
                default = 0,
                ui_name = jbox.ui_text("Waveform 29"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_30 = jbox.number{
                property_tag = 614,
                default = 0,
                ui_name = jbox.ui_text("Waveform 30"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_31 = jbox.number{
                property_tag = 615,
                default = 0,
                ui_name = jbox.ui_text("Waveform 31"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_32 = jbox.number{
                property_tag = 616,
                default = 0,
                ui_name = jbox.ui_text("Waveform 32"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_33 = jbox.number{
                property_tag = 617,
                default = 0,
                ui_name = jbox.ui_text("Waveform 33"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_34 = jbox.number{
                property_tag = 618,
                default = 0,
                ui_name = jbox.ui_text("Waveform 34"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_35 = jbox.number{
                property_tag = 619,
                default = 0,
                ui_name = jbox.ui_text("Waveform 35"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_36 = jbox.number{
                property_tag = 620,
                default = 0,
                ui_name = jbox.ui_text("Waveform 36"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_37 = jbox.number{
                property_tag = 621,
                default = 0,
                ui_name = jbox.ui_text("Waveform 37"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_38 = jbox.number{
                property_tag = 622,
                default = 0,
                ui_name = jbox.ui_text("Waveform 38"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_39 = jbox.number{
                property_tag = 623,
                default = 0,
                ui_name = jbox.ui_text("Waveform 39"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_40 = jbox.number{
                property_tag = 624,
                default = 0,
                ui_name = jbox.ui_text("Waveform 40"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_41 = jbox.number{
                property_tag = 625,
                default = 0,
                ui_name = jbox.ui_text("Waveform 41"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_42 = jbox.number{
                property_tag = 626,
                default = 0,
                ui_name = jbox.ui_text("Waveform 42"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_43 = jbox.number{
                property_tag = 627,
                default = 0,
                ui_name = jbox.ui_text("Waveform 43"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_44 = jbox.number{
                property_tag = 628,
                default = 0,
                ui_name = jbox.ui_text("Waveform 44"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_45 = jbox.number{
                property_tag = 629,
                default = 0,
                ui_name = jbox.ui_text("Waveform 45"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_46 = jbox.number{
                property_tag = 630,
                default = 0,
                ui_name = jbox.ui_text("Waveform 46"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_47 = jbox.number{
                property_tag = 631,
                default = 0,
                ui_name = jbox.ui_text("Waveform 47"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_48 = jbox.number{
                property_tag = 632,
                default = 0,
                ui_name = jbox.ui_text("Waveform 48"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_49 = jbox.number{
                property_tag = 633,
                default = 0,
                ui_name = jbox.ui_text("Waveform 49"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_50 = jbox.number{
                property_tag = 634,
                default = 0,
                ui_name = jbox.ui_text("Waveform 50"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_51 = jbox.number{
                property_tag = 635,
                default = 0,
                ui_name = jbox.ui_text("Waveform 51"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_52 = jbox.number{
                property_tag = 636,
                default = 0,
                ui_name = jbox.ui_text("Waveform 52"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_53 = jbox.number{
                property_tag = 637,
                default = 0,
                ui_name = jbox.ui_text("Waveform 53"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_54 = jbox.number{
                property_tag = 638,
                default = 0,
                ui_name = jbox.ui_text("Waveform 54"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_55 = jbox.number{
                property_tag = 639,
                default = 0,
                ui_name = jbox.ui_text("Waveform 55"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            lfo_waveform_56 = jbox.number{
                property_tag = 640,
                default = 0,
                ui_name = jbox.ui_text("Waveform 56"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            double_click_timer = jbox.number{
                property_tag = 641,
                default = 0.01,
                ui_name = jbox.ui_text("Double Click Timer"),
                ui_type = jbox.ui_linear{
                    min = 0.0,
                    max = 1.0,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
        }
    }
}

user_samples = {
    jbox.user_sample{
	    ui_name = jbox.ui_text("OSC 1 User Sample"),
	    sample_parameters = { "root_key", "tune_cents", "play_range_start", "play_range_end", "loop_range_start", "loop_range_end", "loop_mode", "preview_volume_level" }
    },
    jbox.user_sample{
	    ui_name = jbox.ui_text("OSC 2 User Sample"),
	    sample_parameters = { "root_key", "tune_cents", "play_range_start", "play_range_end", "loop_range_start", "loop_range_end", "loop_mode", "preview_volume_level" }
    },
    jbox.user_sample{
	    ui_name = jbox.ui_text("OSC 3 User Sample"),
	    sample_parameters = { "root_key", "tune_cents", "play_range_start", "play_range_end", "loop_range_start", "loop_range_end", "loop_mode", "preview_volume_level" }
    },
    jbox.user_sample{
	    ui_name = jbox.ui_text("OSC 4 User Sample"),
	    sample_parameters = { "root_key", "tune_cents", "play_range_start", "play_range_end", "loop_range_start", "loop_range_end", "loop_mode", "preview_volume_level" }
    },
}

midi_implementation_chart = {
    midi_cc_chart = {
        [4] = "/custom_properties/portamento_amount",
        [5] = "/custom_properties/volume",
        [7] = "/custom_properties/note_seq_mode",
        [8] = "/custom_properties/note_seq_rate",
        [10] = "/custom_properties/note_seq_direction",
        [12] = "/custom_properties/cc_seq_rate",
        [13] = "/custom_properties/cc_seq_cc1_lag",
        [14] = "/custom_properties/cc_seq_cc2_lag",
        [15] = "/custom_properties/osc1_wavetable_position",
        [16] = "/custom_properties/osc2_wavetable_position",
        [17] = "/custom_properties/osc3_wavetable_position",
        [18] = "/custom_properties/osc4_wavetable_position",
        [19] = "/custom_properties/osc1_random",
        [20] = "/custom_properties/osc2_random",
        [21] = "/custom_properties/osc3_random",
        [22] = "/custom_properties/osc4_random",
        [23] = "/custom_properties/osc1_noise",
        [24] = "/custom_properties/osc2_noise",
        [25] = "/custom_properties/osc3_noise",
        [26] = "/custom_properties/osc4_noise",
        [27] = "/custom_properties/osc1_mod1_select",
        [28] = "/custom_properties/osc2_mod1_select",
        [29] = "/custom_properties/osc3_mod1_select",
        [30] = "/custom_properties/osc4_mod1_select",
        [31] = "/custom_properties/osc1_mod2_select",
        [33] = "/custom_properties/osc2_mod2_select",
        [34] = "/custom_properties/osc3_mod2_select",
        [35] = "/custom_properties/osc4_mod2_select",
        [36] = "/custom_properties/osc1_mod3_select",
        [37] = "/custom_properties/osc2_mod3_select",
        [39] = "/custom_properties/osc3_mod3_select",
        [40] = "/custom_properties/osc4_mod3_select",
        [41] = "/custom_properties/osc1_mod1_amount",
        [42] = "/custom_properties/osc2_mod1_amount",
        [43] = "/custom_properties/osc3_mod1_amount",
        [44] = "/custom_properties/osc4_mod1_amount",
        [45] = "/custom_properties/osc1_mod2_amount",
        [46] = "/custom_properties/osc2_mod2_amount",
        [47] = "/custom_properties/osc3_mod2_amount",
        [48] = "/custom_properties/osc4_mod2_amount",
        [49] = "/custom_properties/osc1_mod3_amount",
        [50] = "/custom_properties/osc2_mod3_amount",
        [51] = "/custom_properties/osc3_mod3_amount",
        [52] = "/custom_properties/osc4_mod3_amount",
        [53] = "/custom_properties/osc1_octave",
        [54] = "/custom_properties/osc2_octave",
        [55] = "/custom_properties/osc3_octave",
        [56] = "/custom_properties/osc4_octave",
        [57] = "/custom_properties/osc1_semi",
        [58] = "/custom_properties/osc2_semi",
        [59] = "/custom_properties/osc3_semi",
        [60] = "/custom_properties/osc4_semi",
        [61] = "/custom_properties/osc1_fine",
        [62] = "/custom_properties/osc2_fine",
        [63] = "/custom_properties/osc3_fine",
        [65] = "/custom_properties/osc4_fine",
        [66] = "/custom_properties/osc1_unison_density",
        [67] = "/custom_properties/osc2_unison_density",
        [68] = "/custom_properties/osc3_unison_density",
        [69] = "/custom_properties/osc4_unison_density",
        [70] = "/custom_properties/osc1_unison_blend",
        [71] = "/custom_properties/osc2_unison_blend",
        [72] = "/custom_properties/osc3_unison_blend",
        [73] = "/custom_properties/osc4_unison_blend",
        [74] = "/custom_properties/osc1_unison_detune",
        [75] = "/custom_properties/osc2_unison_detune",
        [76] = "/custom_properties/osc3_unison_detune",
        [77] = "/custom_properties/osc4_unison_detune",
        [78] = "/custom_properties/osc1_unison_spread",
        [79] = "/custom_properties/osc2_unison_spread",
        [80] = "/custom_properties/osc3_unison_spread",
        [81] = "/custom_properties/osc4_unison_spread",
        [82] = "/custom_properties/osc1_pan",
        [83] = "/custom_properties/osc2_pan",
        [84] = "/custom_properties/osc3_pan",
        [85] = "/custom_properties/osc4_pan",
        [86] = "/custom_properties/osc1_mix",
        [87] = "/custom_properties/osc2_mix",
        [88] = "/custom_properties/osc3_mix",
        [89] = "/custom_properties/osc4_mix",
        [90] = "/custom_properties/osc1_filter12_mix",
        [91] = "/custom_properties/osc2_filter12_mix",
        [92] = "/custom_properties/osc3_filter12_mix",
        [93] = "/custom_properties/osc4_filter12_mix",
        [94] = "/custom_properties/osc1_solo",
        [95] = "/custom_properties/osc2_solo",
        [102] = "/custom_properties/osc3_solo",
        [103] = "/custom_properties/osc4_solo",
        [104] = "/custom_properties/filter1_type",
        [105] = "/custom_properties/filter1_frequency",
        [106] = "/custom_properties/filter1_resonance",
        [107] = "/custom_properties/filter1_kbd_amount",
        [108] = "/custom_properties/filter1_env_amount",
        [109] = "/custom_properties/filter2_type",
        [110] = "/custom_properties/filter2_frequency",
        [111] = "/custom_properties/filter2_resonance",
        [112] = "/custom_properties/filter2_kbd_amount",
        [113] = "/custom_properties/filter2_env_amount",
        [114] = "/custom_properties/lfo1_rate",
        [115] = "/custom_properties/lfo2_rate",
        [116] = "/custom_properties/lfo3_rate",
        [117] = "/custom_properties/lfo1_fade",
        [118] = "/custom_properties/lfo2_fade",
        [119] = "/custom_properties/lfo3_fade",
        [128] = "/custom_properties/lfo1_lag",
        [129] = "/custom_properties/lfo2_lag",
        [130] = "/custom_properties/lfo3_lag",
        [131] = "/custom_properties/lfo1_sync",
        [132] = "/custom_properties/lfo2_sync",
        [133] = "/custom_properties/lfo3_sync",
        [134] = "/custom_properties/lfo1_target_1",
        [135] = "/custom_properties/lfo2_target_1",
        [136] = "/custom_properties/lfo3_target_1",
        [137] = "/custom_properties/lfo1_target_2",
        [138] = "/custom_properties/lfo2_target_2",
        [139] = "/custom_properties/lfo3_target_2",
        [140] = "/custom_properties/lfo1_target_3",
        [141] = "/custom_properties/lfo2_target_3",
        [142] = "/custom_properties/lfo3_target_3",
        [143] = "/custom_properties/lfo1_target_4",
        [144] = "/custom_properties/lfo2_target_4",
        [145] = "/custom_properties/lfo3_target_4",
        [146] = "/custom_properties/lfo1_waveform",
        [147] = "/custom_properties/lfo2_waveform",
        [148] = "/custom_properties/lfo3_waveform",
        [149] = "/custom_properties/mod_env1_loop",
        [150] = "/custom_properties/mod_env2_loop",
        [151] = "/custom_properties/mod_env3_loop",
        [152] = "/custom_properties/mod_env1_time1_sec",
        [153] = "/custom_properties/mod_env1_time2_sec",
        [154] = "/custom_properties/mod_env1_time3_sec",
        [155] = "/custom_properties/mod_env1_time4_sec",
        [156] = "/custom_properties/mod_env2_time1_sec",
        [157] = "/custom_properties/mod_env2_time2_sec",
        [158] = "/custom_properties/mod_env2_time3_sec",
        [159] = "/custom_properties/mod_env2_time4_sec",
        [160] = "/custom_properties/mod_env3_time1_sec",
        [161] = "/custom_properties/mod_env3_time2_sec",
        [162] = "/custom_properties/mod_env3_time3_sec",
        [163] = "/custom_properties/mod_env3_time4_sec",
        [164] = "/custom_properties/amp_env1_loop",
        [165] = "/custom_properties/amp_env2_loop",
        [166] = "/custom_properties/amp_env1_time1_sec",
        [167] = "/custom_properties/amp_env1_time2_sec",
        [168] = "/custom_properties/amp_env1_time3_sec",
        [169] = "/custom_properties/amp_env1_time4_sec",
        [170] = "/custom_properties/amp_env2_time1_sec",
        [171] = "/custom_properties/amp_env2_time2_sec",
        [172] = "/custom_properties/amp_env2_time3_sec",
        [173] = "/custom_properties/amp_env2_time4_sec",
        [174] = "/custom_properties/fx_comp_input_gain",
        [175] = "/custom_properties/fx_eq_low_freq",
        [176] = "/custom_properties/fx_dist_mode_1",
        [177] = "/custom_properties/fx_phaser_num_stages",
        [178] = "/custom_properties/fx_delay_mode",
        [179] = "/custom_properties/fx_reverb_low_time",
        [180] = "/custom_properties/fx_comp_threshold",
        [181] = "/custom_properties/fx_eq_mid_freq",
        [182] = "/custom_properties/fx_dist_amount_1",
        [183] = "/custom_properties/fx_phaser_rate",
        [184] = "/custom_properties/fx_delay_left_time",
        [185] = "/custom_properties/fx_reverb_mid_time",
        [186] = "/custom_properties/fx_comp_knee",
        [187] = "/custom_properties/fx_eq_high_freq",
        [188] = "/custom_properties/fx_dist_tone_1",
        [189] = "/custom_properties/fx_phaser_freq",
        [190] = "/custom_properties/fx_delay_right_time",
        [191] = "/custom_properties/fx_reverb_crossover",
        [192] = "/custom_properties/fx_comp_ratio",
        [193] = "/custom_properties/fx_eq_mid_q",
        [194] = "/custom_properties/fx_dist_balance",
        [195] = "/custom_properties/fx_phaser_feedback",
        [196] = "/custom_properties/fx_delay_feedback",
        [197] = "/custom_properties/fx_reverb_damping",
        [198] = "/custom_properties/fx_comp_attack",
        [199] = "/custom_properties/fx_eq_low_gain",
        [200] = "/custom_properties/fx_dist_mode_2",
        [201] = "/custom_properties/fx_phaser_shape",
        [202] = "/custom_properties/fx_delay_tone",
        [203] = "/custom_properties/fx_reverb_delay",
        [204] = "/custom_properties/fx_comp_release",
        [205] = "/custom_properties/fx_eq_mid_gain",
        [206] = "/custom_properties/fx_dist_amount_2",
        [207] = "/custom_properties/fx_phaser_offset",
        [208] = "/custom_properties/fx_delay_mod_amt",
        [209] = "/custom_properties/fx_reverb_mod_amt",
        [210] = "/custom_properties/fx_comp_output_gain",
        [211] = "/custom_properties/fx_eq_high_gain",
        [212] = "/custom_properties/fx_dist_tone_2",
        [213] = "/custom_properties/fx_phaser_spread",
        [214] = "/custom_properties/fx_delay_mod_rate",
        [215] = "/custom_properties/fx_reverb_mod_rate",
        [216] = "/custom_properties/fx_comp_mix",
        [217] = "/custom_properties/fx_eq_mix",
        [218] = "/custom_properties/fx_dist_mix",
        [219] = "/custom_properties/fx_phaser_mix",
        [220] = "/custom_properties/fx_delay_mix",
        [221] = "/custom_properties/fx_reverb_mix",
        [222] = "/custom_properties/row1_destination1_amount",
        [223] = "/custom_properties/row2_destination1_amount",
        [224] = "/custom_properties/row3_destination1_amount",
        [225] = "/custom_properties/row4_destination1_amount",
        [226] = "/custom_properties/row5_destination1_amount",
        [227] = "/custom_properties/row6_destination1_amount",
        [228] = "/custom_properties/row1_destination2_amount",
        [229] = "/custom_properties/row2_destination2_amount",
        [230] = "/custom_properties/row3_destination2_amount",
        [231] = "/custom_properties/row4_destination2_amount",
        [232] = "/custom_properties/row5_destination2_amount",
        [233] = "/custom_properties/row6_destination2_amount",
        [234] = "/custom_properties/row1_destination3_amount",
        [235] = "/custom_properties/row2_destination3_amount",
        [236] = "/custom_properties/row3_destination3_amount",
        [237] = "/custom_properties/row4_destination3_amount",
        [238] = "/custom_properties/row5_destination3_amount",
        [239] = "/custom_properties/row6_destination3_amount",
    }
}

remote_implementation_chart = {
    ["/custom_properties/pitch_wheel_range"] = { internal_name = "Pitch Wheel Range", short_ui_name = jbox.ui_text("Range"), shortest_ui_name = jbox.ui_text("Rnge")},
    ["/custom_properties/polyphony"] = { internal_name = "Polyphony", short_ui_name = jbox.ui_text("Poly"), shortest_ui_name = jbox.ui_text("Poly")},
    ["/custom_properties/legato"] = { internal_name = "Keyboard Mode", short_ui_name = jbox.ui_text("Key Mode"), shortest_ui_name = jbox.ui_text("KeyM")},
    ["/custom_properties/portamento_amount"] = { internal_name = "Portamento", short_ui_name = jbox.ui_text("Por Amt"), shortest_ui_name = jbox.ui_text("PA")},
    ["/custom_properties/portamento_mode"] = { internal_name = "Portamento Mode", short_ui_name = jbox.ui_text("Por Mode"), shortest_ui_name = jbox.ui_text("PM")},
    ["/custom_properties/portamento_glide_mode"] = { internal_name = "Glide Mode", short_ui_name = jbox.ui_text("Gld Mode"), shortest_ui_name = jbox.ui_text("GM")},
    ["/custom_properties/portamento_time_mode"] = { internal_name = "Time Mode", short_ui_name = jbox.ui_text("Tim Mode"), shortest_ui_name = jbox.ui_text("RM")},
    ["/custom_properties/volume"] = { internal_name = "Volume", short_ui_name = jbox.ui_text("Volume"), shortest_ui_name = jbox.ui_text("Vol")},
    ["/custom_properties/note_seq_mode"] = { internal_name = "Note Sequencer Mode", short_ui_name = jbox.ui_text("Seq Mode"), shortest_ui_name = jbox.ui_text("SMd")},
    ["/custom_properties/note_seq_rate"] = { internal_name = "Note Sequencer Rate", short_ui_name = jbox.ui_text("Seq Rate"), shortest_ui_name = jbox.ui_text("SRt")},
    ["/custom_properties/note_seq_swing"] = { internal_name = "Note Sequencer Swing", short_ui_name = jbox.ui_text("Seq Swng"), shortest_ui_name = jbox.ui_text("SSw")},
    ["/custom_properties/note_seq_direction"] = { internal_name = "Note Sequencer Direction", short_ui_name = jbox.ui_text("Seq Dir"), shortest_ui_name = jbox.ui_text("SDir")},
    ["/custom_properties/note_seq_select"] = { internal_name = "Note Sequencer Steps Range", short_ui_name = jbox.ui_text("Seq SR"), shortest_ui_name = jbox.ui_text("SSR")},
    ["/custom_properties/note_seq_num_steps"] = { internal_name = "Note Sequencer Number of Steps", short_ui_name = jbox.ui_text("Seq NOS"), shortest_ui_name = jbox.ui_text("SNS")},
    ["/custom_properties/cc_seq_mode"] = { internal_name = "CC Sequencer Mode", short_ui_name = jbox.ui_text("CC Mode"), shortest_ui_name = jbox.ui_text("CCM")},
    ["/custom_properties/cc_seq_rate"] = { internal_name = "CC Sequencer Rate", short_ui_name = jbox.ui_text("CC Rate"), shortest_ui_name = jbox.ui_text("CCR")},
    ["/custom_properties/cc_seq_swing"] = { internal_name = "CC Sequencer Swing", short_ui_name = jbox.ui_text("CC Swing"), shortest_ui_name = jbox.ui_text("CCSw")},
    ["/custom_properties/cc_seq_direction"] = { internal_name = "CC Sequencer Direction", short_ui_name = jbox.ui_text("CC Dir"), shortest_ui_name = jbox.ui_text("CCD")},
    ["/custom_properties/cc_seq_select"] = { internal_name = "CC Sequencer Steps Range", short_ui_name = jbox.ui_text("CC SR"), shortest_ui_name = jbox.ui_text("CCSR")},
    ["/custom_properties/cc_seq_num_steps"] = { internal_name = "CC Sequencer Number of Steps", short_ui_name = jbox.ui_text("CC NOS"), shortest_ui_name = jbox.ui_text("CCNS")},
    ["/custom_properties/cc_seq_cc1_lag"] = { internal_name = "CC Sequencer CC 1 Lag", short_ui_name = jbox.ui_text("CC 1 Lag"), shortest_ui_name = jbox.ui_text("CC1L")},
    ["/custom_properties/cc_seq_cc2_lag"] = { internal_name = "CC Sequencer CC 2 Lag", short_ui_name = jbox.ui_text("CC 2 Lag"), shortest_ui_name = jbox.ui_text("CC2L")},
    ["/custom_properties/osc_select"] = { internal_name = "OSC Selection", short_ui_name = jbox.ui_text("Osc Sel"), shortest_ui_name = jbox.ui_text("OSel")},
    ["/custom_properties/osc1_wavetable_select"] = { internal_name = "OSC 1 Waveform", short_ui_name = jbox.ui_text("1 Wave"), shortest_ui_name = jbox.ui_text("1W")},
    ["/custom_properties/osc2_wavetable_select"] = { internal_name = "OSC 2 Waveform", short_ui_name = jbox.ui_text("2 Wave"), shortest_ui_name = jbox.ui_text("2W")},
    ["/custom_properties/osc3_wavetable_select"] = { internal_name = "OSC 3 Waveform", short_ui_name = jbox.ui_text("3 Wave"), shortest_ui_name = jbox.ui_text("3W")},
    ["/custom_properties/osc4_wavetable_select"] = { internal_name = "OSC 4 Waveform", short_ui_name = jbox.ui_text("4 Wave"), shortest_ui_name = jbox.ui_text("4W")},
    ["/custom_properties/osc1_wavetable_position"] = { internal_name = "OSC 1 Wavetable Position", short_ui_name = jbox.ui_text("1 Pos"), shortest_ui_name = jbox.ui_text("1Pos")},
    ["/custom_properties/osc2_wavetable_position"] = { internal_name = "OSC 2 Wavetable Position", short_ui_name = jbox.ui_text("2 Pos"), shortest_ui_name = jbox.ui_text("2Pos")},
    ["/custom_properties/osc3_wavetable_position"] = { internal_name = "OSC 3 Wavetable Position", short_ui_name = jbox.ui_text("3 Pos"), shortest_ui_name = jbox.ui_text("3Pos")},
    ["/custom_properties/osc4_wavetable_position"] = { internal_name = "OSC 4 Wavetable Position", short_ui_name = jbox.ui_text("4 Pos"), shortest_ui_name = jbox.ui_text("4Pos")},
    ["/custom_properties/osc1_random"] = { internal_name = "OSC 1 Random Phase", short_ui_name = jbox.ui_text("1 Random"), shortest_ui_name = jbox.ui_text("1Rnd")},
    ["/custom_properties/osc2_random"] = { internal_name = "OSC 2 Random Phase", short_ui_name = jbox.ui_text("2 Random"), shortest_ui_name = jbox.ui_text("2Rnd")},
    ["/custom_properties/osc3_random"] = { internal_name = "OSC 3 Random Phase", short_ui_name = jbox.ui_text("3 Random"), shortest_ui_name = jbox.ui_text("3Rnd")},
    ["/custom_properties/osc4_random"] = { internal_name = "OSC 4 Random Phase", short_ui_name = jbox.ui_text("4 Random"), shortest_ui_name = jbox.ui_text("4Rnd")},
    ["/custom_properties/osc1_noise"] = { internal_name = "OSC 1 Noise Amount", short_ui_name = jbox.ui_text("1 Noise"), shortest_ui_name = jbox.ui_text("1Noi")},
    ["/custom_properties/osc2_noise"] = { internal_name = "OSC 2 Noise Amount", short_ui_name = jbox.ui_text("2 Noise"), shortest_ui_name = jbox.ui_text("2Noi")},
    ["/custom_properties/osc3_noise"] = { internal_name = "OSC 3 Noise Amount", short_ui_name = jbox.ui_text("3 Noise"), shortest_ui_name = jbox.ui_text("3Noi")},
    ["/custom_properties/osc4_noise"] = { internal_name = "OSC 4 Noise Amount", short_ui_name = jbox.ui_text("4 Noise"), shortest_ui_name = jbox.ui_text("4Noi")},
    ["/custom_properties/osc1_mod1_select"] = { internal_name = "OSC 1 Mod 1 Selection", short_ui_name = jbox.ui_text("1 Mod1 S"), shortest_ui_name = jbox.ui_text("1M1S")},
    ["/custom_properties/osc2_mod1_select"] = { internal_name = "OSC 2 Mod 1 Selection", short_ui_name = jbox.ui_text("2 Mod1 S"), shortest_ui_name = jbox.ui_text("2M1S")},
    ["/custom_properties/osc3_mod1_select"] = { internal_name = "OSC 3 Mod 1 Selection", short_ui_name = jbox.ui_text("3 Mod1 S"), shortest_ui_name = jbox.ui_text("3M1S")},
    ["/custom_properties/osc4_mod1_select"] = { internal_name = "OSC 4 Mod 1 Selection", short_ui_name = jbox.ui_text("4 Mod1 S"), shortest_ui_name = jbox.ui_text("4M1S")},
    ["/custom_properties/osc1_mod2_select"] = { internal_name = "OSC 1 Mod 2 Selection", short_ui_name = jbox.ui_text("1 Mod2 S"), shortest_ui_name = jbox.ui_text("1M2S")},
    ["/custom_properties/osc2_mod2_select"] = { internal_name = "OSC 2 Mod 2 Selection", short_ui_name = jbox.ui_text("2 Mod2 S"), shortest_ui_name = jbox.ui_text("2M2S")},
    ["/custom_properties/osc3_mod2_select"] = { internal_name = "OSC 3 Mod 2 Selection", short_ui_name = jbox.ui_text("3 Mod2 S"), shortest_ui_name = jbox.ui_text("3M2S")},
    ["/custom_properties/osc4_mod2_select"] = { internal_name = "OSC 4 Mod 2 Selection", short_ui_name = jbox.ui_text("4 Mod2 S"), shortest_ui_name = jbox.ui_text("4M2S")},
    ["/custom_properties/osc1_mod3_select"] = { internal_name = "OSC 1 Mod 3 Selection", short_ui_name = jbox.ui_text("1 Mod3 S"), shortest_ui_name = jbox.ui_text("1M3S")},
    ["/custom_properties/osc2_mod3_select"] = { internal_name = "OSC 2 Mod 3 Selection", short_ui_name = jbox.ui_text("2 Mod3 S"), shortest_ui_name = jbox.ui_text("2M3S")},
    ["/custom_properties/osc3_mod3_select"] = { internal_name = "OSC 3 Mod 3 Selection", short_ui_name = jbox.ui_text("3 Mod3 S"), shortest_ui_name = jbox.ui_text("3M3S")},
    ["/custom_properties/osc4_mod3_select"] = { internal_name = "OSC 4 Mod 3 Selection", short_ui_name = jbox.ui_text("4 Mod3 S"), shortest_ui_name = jbox.ui_text("4M3S")},
    ["/custom_properties/osc1_mod1_amount"] = { internal_name = "OSC 1 Mod 1 Amount", short_ui_name = jbox.ui_text("1 Mod1 A"), shortest_ui_name = jbox.ui_text("1M1A")},
    ["/custom_properties/osc2_mod1_amount"] = { internal_name = "OSC 2 Mod 1 Amount", short_ui_name = jbox.ui_text("2 Mod1 A"), shortest_ui_name = jbox.ui_text("2M1A")},
    ["/custom_properties/osc3_mod1_amount"] = { internal_name = "OSC 3 Mod 1 Amount", short_ui_name = jbox.ui_text("3 Mod1 A"), shortest_ui_name = jbox.ui_text("3M1A")},
    ["/custom_properties/osc4_mod1_amount"] = { internal_name = "OSC 4 Mod 1 Amount", short_ui_name = jbox.ui_text("4 Mod1 A"), shortest_ui_name = jbox.ui_text("4M1A")},
    ["/custom_properties/osc1_mod2_amount"] = { internal_name = "OSC 1 Mod 2 Amount", short_ui_name = jbox.ui_text("1 Mod2 A"), shortest_ui_name = jbox.ui_text("1M2A")},
    ["/custom_properties/osc2_mod2_amount"] = { internal_name = "OSC 2 Mod 2 Amount", short_ui_name = jbox.ui_text("2 Mod2 A"), shortest_ui_name = jbox.ui_text("2M2A")},
    ["/custom_properties/osc3_mod2_amount"] = { internal_name = "OSC 3 Mod 2 Amount", short_ui_name = jbox.ui_text("3 Mod2 A"), shortest_ui_name = jbox.ui_text("3M2A")},
    ["/custom_properties/osc4_mod2_amount"] = { internal_name = "OSC 4 Mod 2 Amount", short_ui_name = jbox.ui_text("4 Mod2 A"), shortest_ui_name = jbox.ui_text("4M2A")},
    ["/custom_properties/osc1_mod3_amount"] = { internal_name = "OSC 1 Mod 3 Amount", short_ui_name = jbox.ui_text("1 Mod3 A"), shortest_ui_name = jbox.ui_text("1M3A")},
    ["/custom_properties/osc2_mod3_amount"] = { internal_name = "OSC 2 Mod 3 Amount", short_ui_name = jbox.ui_text("2 Mod3 A"), shortest_ui_name = jbox.ui_text("2M2A")},
    ["/custom_properties/osc3_mod3_amount"] = { internal_name = "OSC 3 Mod 3 Amount", short_ui_name = jbox.ui_text("3 Mod3 A"), shortest_ui_name = jbox.ui_text("3M3A")},
    ["/custom_properties/osc4_mod3_amount"] = { internal_name = "OSC 4 Mod 3 Amount", short_ui_name = jbox.ui_text("4 Mod3 A"), shortest_ui_name = jbox.ui_text("4M3A")},
    ["/custom_properties/osc1_mod1_post"] = { internal_name = "OSC 1 Mod 1 Routing", short_ui_name = jbox.ui_text("1 Mod1 P"), shortest_ui_name = jbox.ui_text("1M1P")},
    ["/custom_properties/osc2_mod1_post"] = { internal_name = "OSC 2 Mod 1 Routing", short_ui_name = jbox.ui_text("2 Mod1 P"), shortest_ui_name = jbox.ui_text("2M1P")},
    ["/custom_properties/osc3_mod1_post"] = { internal_name = "OSC 3 Mod 1 Routing", short_ui_name = jbox.ui_text("3 Mod1 P"), shortest_ui_name = jbox.ui_text("3M1P")},
    ["/custom_properties/osc4_mod1_post"] = { internal_name = "OSC 4 Mod 1 Routing", short_ui_name = jbox.ui_text("4 Mod1 P"), shortest_ui_name = jbox.ui_text("4M1P")},
    ["/custom_properties/osc1_mod2_post"] = { internal_name = "OSC 1 Mod 2 Routing", short_ui_name = jbox.ui_text("1 Mod2 P"), shortest_ui_name = jbox.ui_text("1M2P")},
    ["/custom_properties/osc2_mod2_post"] = { internal_name = "OSC 2 Mod 2 Routing", short_ui_name = jbox.ui_text("2 Mod2 P"), shortest_ui_name = jbox.ui_text("2M2P")},
    ["/custom_properties/osc3_mod2_post"] = { internal_name = "OSC 3 Mod 2 Routing", short_ui_name = jbox.ui_text("3 Mod2 P"), shortest_ui_name = jbox.ui_text("3M2P")},
    ["/custom_properties/osc4_mod2_post"] = { internal_name = "OSC 4 Mod 2 Routing", short_ui_name = jbox.ui_text("4 Mod2 P"), shortest_ui_name = jbox.ui_text("4M2P")},
    ["/custom_properties/osc1_mod3_post"] = { internal_name = "OSC 1 Mod 3 Routing", short_ui_name = jbox.ui_text("1 Mod3 P"), shortest_ui_name = jbox.ui_text("1M3P")},
    ["/custom_properties/osc2_mod3_post"] = { internal_name = "OSC 2 Mod 3 Routing", short_ui_name = jbox.ui_text("2 Mod3 P"), shortest_ui_name = jbox.ui_text("2M3P")},
    ["/custom_properties/osc3_mod3_post"] = { internal_name = "OSC 3 Mod 3 Routing", short_ui_name = jbox.ui_text("3 Mod3 P"), shortest_ui_name = jbox.ui_text("3M3P")},
    ["/custom_properties/osc4_mod3_post"] = { internal_name = "OSC 4 Mod 3 Routing", short_ui_name = jbox.ui_text("4 Mod3 P"), shortest_ui_name = jbox.ui_text("4M3P")},
    ["/custom_properties/main_display_select"] = { internal_name = "Main Display Page", short_ui_name = jbox.ui_text("MD Page"), shortest_ui_name = jbox.ui_text("MDP")},
    ["/custom_properties/osc1_kbd"] = { internal_name = "OSC 1 Keyboard Tracking", short_ui_name = jbox.ui_text("1 Kbd"), shortest_ui_name = jbox.ui_text("1Kbd")},
    ["/custom_properties/osc2_kbd"] = { internal_name = "OSC 2 Keyboard Tracking", short_ui_name = jbox.ui_text("2 Kbd"), shortest_ui_name = jbox.ui_text("2Kbd")},
    ["/custom_properties/osc3_kbd"] = { internal_name = "OSC 3 Keyboard Tracking", short_ui_name = jbox.ui_text("3 Kbd"), shortest_ui_name = jbox.ui_text("3Kbd")},
    ["/custom_properties/osc4_kbd"] = { internal_name = "OSC 4 Keyboard Tracking", short_ui_name = jbox.ui_text("4 Kbd"), shortest_ui_name = jbox.ui_text("4Kbd")},
    ["/custom_properties/osc1_drift"] = { internal_name = "OSC 1 Drift", short_ui_name = jbox.ui_text("1 Drift"), shortest_ui_name = jbox.ui_text("1Dr")},
    ["/custom_properties/osc2_drift"] = { internal_name = "OSC 2 Drift", short_ui_name = jbox.ui_text("2 Drift"), shortest_ui_name = jbox.ui_text("2Dr")},
    ["/custom_properties/osc3_drift"] = { internal_name = "OSC 3 Drift", short_ui_name = jbox.ui_text("3 Drift"), shortest_ui_name = jbox.ui_text("3Dr")},
    ["/custom_properties/osc4_drift"] = { internal_name = "OSC 4 Drift", short_ui_name = jbox.ui_text("4 Drift"), shortest_ui_name = jbox.ui_text("4Dr")},
    ["/custom_properties/osc1_octave"] = { internal_name = "OSC 1 Octave", short_ui_name = jbox.ui_text("1 Octave"), shortest_ui_name = jbox.ui_text("1Oct")},
    ["/custom_properties/osc2_octave"] = { internal_name = "OSC 2 Octave", short_ui_name = jbox.ui_text("2 Octave"), shortest_ui_name = jbox.ui_text("2Oct")},
    ["/custom_properties/osc3_octave"] = { internal_name = "OSC 3 Octave", short_ui_name = jbox.ui_text("3 Octave"), shortest_ui_name = jbox.ui_text("3Oct")},
    ["/custom_properties/osc4_octave"] = { internal_name = "OSC 4 Octave", short_ui_name = jbox.ui_text("4 Octave"), shortest_ui_name = jbox.ui_text("4Oct")},
    ["/custom_properties/osc1_semi"] = { internal_name = "OSC 1 Semitones", short_ui_name = jbox.ui_text("1 Semi"), shortest_ui_name = jbox.ui_text("1Sem")},
    ["/custom_properties/osc2_semi"] = { internal_name = "OSC 2 Semitones", short_ui_name = jbox.ui_text("2 Semi"), shortest_ui_name = jbox.ui_text("2Sem")},
    ["/custom_properties/osc3_semi"] = { internal_name = "OSC 3 Semitones", short_ui_name = jbox.ui_text("3 Semi"), shortest_ui_name = jbox.ui_text("3Sem")},
    ["/custom_properties/osc4_semi"] = { internal_name = "OSC 4 Semitones", short_ui_name = jbox.ui_text("4 Semi"), shortest_ui_name = jbox.ui_text("4Sem")},
    ["/custom_properties/osc1_fine"] = { internal_name = "OSC 1 Fine Tune", short_ui_name = jbox.ui_text("1 Fine"), shortest_ui_name = jbox.ui_text("1Fin")},
    ["/custom_properties/osc2_fine"] = { internal_name = "OSC 2 Fine Tune", short_ui_name = jbox.ui_text("2 Fine"), shortest_ui_name = jbox.ui_text("2Fin")},
    ["/custom_properties/osc3_fine"] = { internal_name = "OSC 3 Fine Tune", short_ui_name = jbox.ui_text("3 Fine"), shortest_ui_name = jbox.ui_text("3Fin")},
    ["/custom_properties/osc4_fine"] = { internal_name = "OSC 4 Fine Tune", short_ui_name = jbox.ui_text("4 Fine"), shortest_ui_name = jbox.ui_text("4Fin")},
    ["/custom_properties/osc1_unison_tuning"] = { internal_name = "OSC 1 Unison Tuning", short_ui_name = jbox.ui_text("1 Tuning"), shortest_ui_name = jbox.ui_text("1Tun")},
    ["/custom_properties/osc2_unison_tuning"] = { internal_name = "OSC 2 Unison Tuning", short_ui_name = jbox.ui_text("2 Tuning"), shortest_ui_name = jbox.ui_text("2Tun")},
    ["/custom_properties/osc3_unison_tuning"] = { internal_name = "OSC 3 Unison Tuning", short_ui_name = jbox.ui_text("3 Tuning"), shortest_ui_name = jbox.ui_text("3Tun")},
    ["/custom_properties/osc4_unison_tuning"] = { internal_name = "OSC 4 Unison Tuning", short_ui_name = jbox.ui_text("4 Tuning"), shortest_ui_name = jbox.ui_text("4Tun")},
    ["/custom_properties/osc1_unison_density"] = { internal_name = "OSC 1 Unison Density", short_ui_name = jbox.ui_text("1 Dense"), shortest_ui_name = jbox.ui_text("1Den")},
    ["/custom_properties/osc2_unison_density"] = { internal_name = "OSC 2 Unison Density", short_ui_name = jbox.ui_text("2 Dense"), shortest_ui_name = jbox.ui_text("2Den")},
    ["/custom_properties/osc3_unison_density"] = { internal_name = "OSC 3 Unison Density", short_ui_name = jbox.ui_text("3 Dense"), shortest_ui_name = jbox.ui_text("3Den")},
    ["/custom_properties/osc4_unison_density"] = { internal_name = "OSC 4 Unison Density", short_ui_name = jbox.ui_text("4 Dense"), shortest_ui_name = jbox.ui_text("4Den")},
    ["/custom_properties/osc1_unison_blend"] = { internal_name = "OSC 1 Unison Blend", short_ui_name = jbox.ui_text("1 Blend"), shortest_ui_name = jbox.ui_text("1Bln")},
    ["/custom_properties/osc2_unison_blend"] = { internal_name = "OSC 2 Unison Blend", short_ui_name = jbox.ui_text("2 Blend"), shortest_ui_name = jbox.ui_text("2Bln")},
    ["/custom_properties/osc3_unison_blend"] = { internal_name = "OSC 3 Unison Blend", short_ui_name = jbox.ui_text("3 Blend"), shortest_ui_name = jbox.ui_text("3Bln")},
    ["/custom_properties/osc4_unison_blend"] = { internal_name = "OSC 4 Unison Blend", short_ui_name = jbox.ui_text("4 Blend"), shortest_ui_name = jbox.ui_text("4Bln")},
    ["/custom_properties/osc1_unison_detune"] = { internal_name = "OSC 1 Unison Detune", short_ui_name = jbox.ui_text("1 Det"), shortest_ui_name = jbox.ui_text("1Det")},
    ["/custom_properties/osc2_unison_detune"] = { internal_name = "OSC 2 Unison Detune", short_ui_name = jbox.ui_text("2 Det"), shortest_ui_name = jbox.ui_text("2Det")},
    ["/custom_properties/osc3_unison_detune"] = { internal_name = "OSC 3 Unison Detune", short_ui_name = jbox.ui_text("3 Det"), shortest_ui_name = jbox.ui_text("3Det")},
    ["/custom_properties/osc4_unison_detune"] = { internal_name = "OSC 4 Unison Detune", short_ui_name = jbox.ui_text("4 Det"), shortest_ui_name = jbox.ui_text("4Det")},
    ["/custom_properties/osc1_unison_spread"] = { internal_name = "OSC 1 Unison Spread", short_ui_name = jbox.ui_text("1 Spread"), shortest_ui_name = jbox.ui_text("1Spr")},
    ["/custom_properties/osc2_unison_spread"] = { internal_name = "OSC 2 Unison Spread", short_ui_name = jbox.ui_text("2 Spread"), shortest_ui_name = jbox.ui_text("2Spr")},
    ["/custom_properties/osc3_unison_spread"] = { internal_name = "OSC 3 Unison Spread", short_ui_name = jbox.ui_text("3 Spread"), shortest_ui_name = jbox.ui_text("3Spr")},
    ["/custom_properties/osc4_unison_spread"] = { internal_name = "OSC 4 Unison Spread", short_ui_name = jbox.ui_text("4 Spread"), shortest_ui_name = jbox.ui_text("4Spr")},
    ["/custom_properties/osc1_pan"] = { internal_name = "OSC 1 Pan", short_ui_name = jbox.ui_text("1 Pan"), shortest_ui_name = jbox.ui_text("1Pan")},
    ["/custom_properties/osc2_pan"] = { internal_name = "OSC 2 Pan", short_ui_name = jbox.ui_text("2 Pan"), shortest_ui_name = jbox.ui_text("2Pan")},
    ["/custom_properties/osc3_pan"] = { internal_name = "OSC 3 Pan", short_ui_name = jbox.ui_text("3 Pan"), shortest_ui_name = jbox.ui_text("3Pan")},
    ["/custom_properties/osc4_pan"] = { internal_name = "OSC 4 Pan", short_ui_name = jbox.ui_text("4 Pan"), shortest_ui_name = jbox.ui_text("4Pan")},
    ["/custom_properties/osc1_mix"] = { internal_name = "OSC 1 Level", short_ui_name = jbox.ui_text("1 Lev"), shortest_ui_name = jbox.ui_text("1Lev")},
    ["/custom_properties/osc2_mix"] = { internal_name = "OSC 2 Level", short_ui_name = jbox.ui_text("2 Lev"), shortest_ui_name = jbox.ui_text("2Lev")},
    ["/custom_properties/osc3_mix"] = { internal_name = "OSC 3 Level", short_ui_name = jbox.ui_text("3 Lev"), shortest_ui_name = jbox.ui_text("3Lev")},
    ["/custom_properties/osc4_mix"] = { internal_name = "OSC 4 Level", short_ui_name = jbox.ui_text("4 Lev"), shortest_ui_name = jbox.ui_text("4Lev")},
    ["/custom_properties/osc1_filter12_mix"] = { internal_name = "OSC 1 Filter 1-2 Mix", short_ui_name = jbox.ui_text("1 F1-F2"), shortest_ui_name = jbox.ui_text("1Mix")},
    ["/custom_properties/osc2_filter12_mix"] = { internal_name = "OSC 2 Filter 1-2 Mix", short_ui_name = jbox.ui_text("2 F1-F2"), shortest_ui_name = jbox.ui_text("2Mix")},
    ["/custom_properties/osc3_filter12_mix"] = { internal_name = "OSC 3 Filter 1-2 Mix", short_ui_name = jbox.ui_text("3 F1-F2"), shortest_ui_name = jbox.ui_text("3Mix")},
    ["/custom_properties/osc4_filter12_mix"] = { internal_name = "OSC 4 Filter 1-2 Mix", short_ui_name = jbox.ui_text("4 F1-F2"), shortest_ui_name = jbox.ui_text("4Mix")},
    ["/custom_properties/osc1_solo"] = { internal_name = "OSC 1 Solo", short_ui_name = jbox.ui_text("1 Solo"), shortest_ui_name = jbox.ui_text("1S")},
    ["/custom_properties/osc2_solo"] = { internal_name = "OSC 2 Solo", short_ui_name = jbox.ui_text("2 Solo"), shortest_ui_name = jbox.ui_text("2S")},
    ["/custom_properties/osc3_solo"] = { internal_name = "OSC 3 Solo", short_ui_name = jbox.ui_text("3 Solo"), shortest_ui_name = jbox.ui_text("3S")},
    ["/custom_properties/osc4_solo"] = { internal_name = "OSC 4 Solo", short_ui_name = jbox.ui_text("4 Solo"), shortest_ui_name = jbox.ui_text("4S")},
    ["/custom_properties/osc1_eq_enable"] = { internal_name = "OSC 1 EQ Enable", short_ui_name = jbox.ui_text("1 EQ E"), shortest_ui_name = jbox.ui_text("1EQE")},
    ["/custom_properties/osc2_eq_enable"] = { internal_name = "OSC 2 EQ Enable", short_ui_name = jbox.ui_text("2 EQ E"), shortest_ui_name = jbox.ui_text("2EQE")},
    ["/custom_properties/osc3_eq_enable"] = { internal_name = "OSC 3 EQ Enable", short_ui_name = jbox.ui_text("3 EQ E"), shortest_ui_name = jbox.ui_text("3EQE")},
    ["/custom_properties/osc4_eq_enable"] = { internal_name = "OSC 4 EQ Enable", short_ui_name = jbox.ui_text("4 EQ E"), shortest_ui_name = jbox.ui_text("4EQE")},
    ["/custom_properties/osc1_eq_offset"] = { internal_name = "OSC 1 EQ Octave Offset", short_ui_name = jbox.ui_text("1 EQ O"), shortest_ui_name = jbox.ui_text("1EQO")},
    ["/custom_properties/osc2_eq_offset"] = { internal_name = "OSC 2 EQ Octave Offset", short_ui_name = jbox.ui_text("2 EQ O"), shortest_ui_name = jbox.ui_text("2EQO")},
    ["/custom_properties/osc3_eq_offset"] = { internal_name = "OSC 3 EQ Octave Offset", short_ui_name = jbox.ui_text("3 EQ O"), shortest_ui_name = jbox.ui_text("3EQO")},
    ["/custom_properties/osc4_eq_offset"] = { internal_name = "OSC 4 EQ Octave Offset", short_ui_name = jbox.ui_text("4 EQ O"), shortest_ui_name = jbox.ui_text("4EQO")},
    ["/custom_properties/osc1_eq_depth"] = { internal_name = "OSC 1 EQ Depth", short_ui_name = jbox.ui_text("1 EQ D"), shortest_ui_name = jbox.ui_text("1EQD")},
    ["/custom_properties/osc2_eq_depth"] = { internal_name = "OSC 2 EQ Depth", short_ui_name = jbox.ui_text("2 EQ D"), shortest_ui_name = jbox.ui_text("2EQD")},
    ["/custom_properties/osc3_eq_depth"] = { internal_name = "OSC 3 EQ Depth", short_ui_name = jbox.ui_text("3 EQ D"), shortest_ui_name = jbox.ui_text("3EQD")},
    ["/custom_properties/osc4_eq_depth"] = { internal_name = "OSC 4 EQ Depth", short_ui_name = jbox.ui_text("4 EQ D"), shortest_ui_name = jbox.ui_text("4EQD")},
    ["/custom_properties/filter1_type"] = { internal_name = "Filter 1 Type", short_ui_name = jbox.ui_text("1 Type"), shortest_ui_name = jbox.ui_text("1Typ")},
    ["/custom_properties/filter1_frequency"] = { internal_name = "Filter 1 Cutoff", short_ui_name = jbox.ui_text("1 Cutoff"), shortest_ui_name = jbox.ui_text("1Cut")},
    ["/custom_properties/filter1_resonance"] = { internal_name = "Filter 1 Resonance", short_ui_name = jbox.ui_text("1 Res"), shortest_ui_name = jbox.ui_text("1Res")},
    ["/custom_properties/filter1_kbd_amount"] = { internal_name = "Filter 1 Keyboard Tracking", short_ui_name = jbox.ui_text("1 Kbd"), shortest_ui_name = jbox.ui_text("1Kbd")},
    ["/custom_properties/filter1_env_amount"] = { internal_name = "Filter 1 Envelope Amount", short_ui_name = jbox.ui_text("1 Env"), shortest_ui_name = jbox.ui_text("1Env")},
    ["/custom_properties/filter1_env_select"] = { internal_name = "Filter 1 Envelope Selection", short_ui_name = jbox.ui_text("1 Env"), shortest_ui_name = jbox.ui_text("1Env")},
    ["/custom_properties/filter_1_to_2"] = { internal_name = "Filter 1 to Filter 2", short_ui_name = jbox.ui_text("F1 to F2"), shortest_ui_name = jbox.ui_text("1to2")},
    ["/custom_properties/filter2_type"] = { internal_name = "Filter 2 Type", short_ui_name = jbox.ui_text("2 Type"), shortest_ui_name = jbox.ui_text("2Typ")},
    ["/custom_properties/filter2_frequency"] = { internal_name = "Filter 2 Cutoff", short_ui_name = jbox.ui_text("2 Cutoff"), shortest_ui_name = jbox.ui_text("2Cut")},
    ["/custom_properties/filter2_resonance"] = { internal_name = "Filter 2 Resonance", short_ui_name = jbox.ui_text("2 Res"), shortest_ui_name = jbox.ui_text("2Res")},
    ["/custom_properties/filter2_kbd_amount"] = { internal_name = "Filter 2 Keyboard Tracking", short_ui_name = jbox.ui_text("2 Kbd"), shortest_ui_name = jbox.ui_text("2Kbd")},
    ["/custom_properties/filter2_env_amount"] = { internal_name = "Filter 2 Envelope Amount", short_ui_name = jbox.ui_text("2 Env"), shortest_ui_name = jbox.ui_text("2Env")},
    ["/custom_properties/filter2_env_select"] = { internal_name = "Filter 2 Envelope Selection", short_ui_name = jbox.ui_text("2 Env"), shortest_ui_name = jbox.ui_text("2Env")},
    ["/custom_properties/lfo_select"] = { internal_name = "LFO Selection", short_ui_name = jbox.ui_text("LFO Sel"), shortest_ui_name = jbox.ui_text("LSel")},
    ["/custom_properties/lfo1_rate"] = { internal_name = "LFO 1 Rate", short_ui_name = jbox.ui_text("L1 Rate"), shortest_ui_name = jbox.ui_text("L1Rt")},
    ["/custom_properties/lfo2_rate"] = { internal_name = "LFO 2 Rate", short_ui_name = jbox.ui_text("L2 Rate"), shortest_ui_name = jbox.ui_text("L2Rt")},
    ["/custom_properties/lfo3_rate"] = { internal_name = "LFO 3 Rate", short_ui_name = jbox.ui_text("L3 Rate"), shortest_ui_name = jbox.ui_text("L3Rt")},
    ["/custom_properties/lfo1_fade"] = { internal_name = "LFO 1 Fade", short_ui_name = jbox.ui_text("L1 Fade"), shortest_ui_name = jbox.ui_text("L1Fd")},
    ["/custom_properties/lfo2_fade"] = { internal_name = "LFO 2 Fade", short_ui_name = jbox.ui_text("L2 Fade"), shortest_ui_name = jbox.ui_text("L2Fd")},
    ["/custom_properties/lfo3_fade"] = { internal_name = "LFO 3 Fade", short_ui_name = jbox.ui_text("L3 Fade"), shortest_ui_name = jbox.ui_text("L3Fd")},
    ["/custom_properties/lfo1_lag"] = { internal_name = "LFO 1 Lag", short_ui_name = jbox.ui_text("L1 Lag"), shortest_ui_name = jbox.ui_text("L1Lg")},
    ["/custom_properties/lfo2_lag"] = { internal_name = "LFO 2 Lag", short_ui_name = jbox.ui_text("L2 Lag"), shortest_ui_name = jbox.ui_text("L2Lg")},
    ["/custom_properties/lfo3_lag"] = { internal_name = "LFO 3 Lag", short_ui_name = jbox.ui_text("L3 Lag"), shortest_ui_name = jbox.ui_text("L3Lg")},
    ["/custom_properties/lfo1_sync"] = { internal_name = "LFO 1 Sync", short_ui_name = jbox.ui_text("L1 Sync"), shortest_ui_name = jbox.ui_text("L1Sy")},
    ["/custom_properties/lfo2_sync"] = { internal_name = "LFO 2 Sync", short_ui_name = jbox.ui_text("L2 Sync"), shortest_ui_name = jbox.ui_text("L2Sy")},
    ["/custom_properties/lfo3_sync"] = { internal_name = "LFO 3 Sync", short_ui_name = jbox.ui_text("L3 Sync"), shortest_ui_name = jbox.ui_text("L3Sy")},
    ["/custom_properties/lfo1_scale"] = { internal_name = "LFO 1 Scale Source", short_ui_name = jbox.ui_text("L1 Scale"), shortest_ui_name = jbox.ui_text("L1Sc")},
    ["/custom_properties/lfo2_scale"] = { internal_name = "LFO 2 Scale Source", short_ui_name = jbox.ui_text("L2 Scale"), shortest_ui_name = jbox.ui_text("L2Sc")},
    ["/custom_properties/lfo3_scale"] = { internal_name = "LFO 3 Scale Source", short_ui_name = jbox.ui_text("L3 Scale"), shortest_ui_name = jbox.ui_text("L3Sc")},
    ["/custom_properties/lfo1_scale_amt"] = { internal_name = "LFO 1 Scale Amount", short_ui_name = jbox.ui_text("L1 Scl A"), shortest_ui_name = jbox.ui_text("L1SA")},
    ["/custom_properties/lfo2_scale_amt"] = { internal_name = "LFO 2 Scale Amount", short_ui_name = jbox.ui_text("L2 Scl A"), shortest_ui_name = jbox.ui_text("L2SA")},
    ["/custom_properties/lfo3_scale_amt"] = { internal_name = "LFO 3 Scale Amount", short_ui_name = jbox.ui_text("L3 Scl A"), shortest_ui_name = jbox.ui_text("L3SA")},
    ["/custom_properties/lfo1_target_1"] = { internal_name = "LFO 1 Target 1 Amount", short_ui_name = jbox.ui_text("L1 1 Amt"), shortest_ui_name = jbox.ui_text("L11A")},
    ["/custom_properties/lfo2_target_1"] = { internal_name = "LFO 2 Target 1 Amount", short_ui_name = jbox.ui_text("L2 1 Amt"), shortest_ui_name = jbox.ui_text("L21A")},
    ["/custom_properties/lfo3_target_1"] = { internal_name = "LFO 3 Target 1 Amount", short_ui_name = jbox.ui_text("L3 1 Amt"), shortest_ui_name = jbox.ui_text("L31A")},
    ["/custom_properties/lfo1_target_2"] = { internal_name = "LFO 1 Target 2 Amount", short_ui_name = jbox.ui_text("L1 2 Amt"), shortest_ui_name = jbox.ui_text("L12A")},
    ["/custom_properties/lfo2_target_2"] = { internal_name = "LFO 2 Target 2 Amount", short_ui_name = jbox.ui_text("L2 2 Amt"), shortest_ui_name = jbox.ui_text("L22A")},
    ["/custom_properties/lfo3_target_2"] = { internal_name = "LFO 3 Target 2 Amount", short_ui_name = jbox.ui_text("L3 2 Amt"), shortest_ui_name = jbox.ui_text("L32A")},
    ["/custom_properties/lfo1_target_3"] = { internal_name = "LFO 1 Target 3 Amount", short_ui_name = jbox.ui_text("L1 3 Amt"), shortest_ui_name = jbox.ui_text("L13A")},
    ["/custom_properties/lfo2_target_3"] = { internal_name = "LFO 2 Target 3 Amount", short_ui_name = jbox.ui_text("L2 3 Amt"), shortest_ui_name = jbox.ui_text("L23A")},
    ["/custom_properties/lfo3_target_3"] = { internal_name = "LFO 3 Target 3 Amount", short_ui_name = jbox.ui_text("L3 3 Amt"), shortest_ui_name = jbox.ui_text("L33A")},
    ["/custom_properties/lfo1_target_4"] = { internal_name = "LFO 1 Target 4 Amount", short_ui_name = jbox.ui_text("L1 4 Amt"), shortest_ui_name = jbox.ui_text("L14A")},
    ["/custom_properties/lfo2_target_4"] = { internal_name = "LFO 2 Target 4 Amount", short_ui_name = jbox.ui_text("L2 4 Amt"), shortest_ui_name = jbox.ui_text("L24A")},
    ["/custom_properties/lfo3_target_4"] = { internal_name = "LFO 3 Target 4 Amount", short_ui_name = jbox.ui_text("L3 4 Amt"), shortest_ui_name = jbox.ui_text("L34A")},
    ["/custom_properties/lfo1_waveform"] = { internal_name = "LFO 1 Waveform", short_ui_name = jbox.ui_text("L1 Wave"), shortest_ui_name = jbox.ui_text("L1Wv")},
    ["/custom_properties/lfo2_waveform"] = { internal_name = "LFO 2 Waveform", short_ui_name = jbox.ui_text("L2 Wave"), shortest_ui_name = jbox.ui_text("L2Wv")},
    ["/custom_properties/lfo3_waveform"] = { internal_name = "LFO 3 Waveform", short_ui_name = jbox.ui_text("L3 Wave"), shortest_ui_name = jbox.ui_text("L3Wv")},
    ["/custom_properties/mod_env_select"] = { internal_name = "Mod Envelope Selection", short_ui_name = jbox.ui_text("MEnv Sel"), shortest_ui_name = jbox.ui_text("MSel")},
    ["/custom_properties/mod_env1_mode"] = { internal_name = "Mod Envelope 1 Mode", short_ui_name = jbox.ui_text("M1 Mode"), shortest_ui_name = jbox.ui_text("M1Md")},
    ["/custom_properties/mod_env2_mode"] = { internal_name = "Mod Envelope 2 Mode", short_ui_name = jbox.ui_text("M2 Mode"), shortest_ui_name = jbox.ui_text("M2Md")},
    ["/custom_properties/mod_env3_mode"] = { internal_name = "Mod Envelope 3 Mode", short_ui_name = jbox.ui_text("M3 Mode"), shortest_ui_name = jbox.ui_text("M3Md")},
    ["/custom_properties/mod_env1_units"] = { internal_name = "Mod Envelope 1 Units", short_ui_name = jbox.ui_text("M1 Units"), shortest_ui_name = jbox.ui_text("M1Un")},
    ["/custom_properties/mod_env2_units"] = { internal_name = "Mod Envelope 2 Units", short_ui_name = jbox.ui_text("M2 Units"), shortest_ui_name = jbox.ui_text("M2Un")},
    ["/custom_properties/mod_env3_units"] = { internal_name = "Mod Envelope 3 Units", short_ui_name = jbox.ui_text("M3 Units"), shortest_ui_name = jbox.ui_text("M3Un")},
    ["/custom_properties/mod_env1_loop"] = { internal_name = "Mod Envelope 1 Loop", short_ui_name = jbox.ui_text("M1 Loop"), shortest_ui_name = jbox.ui_text("M1Lp")},
    ["/custom_properties/mod_env2_loop"] = { internal_name = "Mod Envelope 2 Loop", short_ui_name = jbox.ui_text("M2 Loop"), shortest_ui_name = jbox.ui_text("M2Lp")},
    ["/custom_properties/mod_env3_loop"] = { internal_name = "Mod Envelope 3 Loop", short_ui_name = jbox.ui_text("M3 Loop"), shortest_ui_name = jbox.ui_text("M3Lp")},
    ["/custom_properties/mod_env1_scale"] = { internal_name = "Mod Envelope 1 Scale", short_ui_name = jbox.ui_text("M1 Scale"), shortest_ui_name = jbox.ui_text("M1Sc")},
    ["/custom_properties/mod_env2_scale"] = { internal_name = "Mod Envelope 2 Scale", short_ui_name = jbox.ui_text("M2 Scale"), shortest_ui_name = jbox.ui_text("M2Sc")},
    ["/custom_properties/mod_env3_scale"] = { internal_name = "Mod Envelope 3 Scale", short_ui_name = jbox.ui_text("M3 Scale"), shortest_ui_name = jbox.ui_text("M3Sc")},
    ["/custom_properties/mod_env1_scale_amount"] = { internal_name = "Mod Envelope 1 Scale Amount", short_ui_name = jbox.ui_text("M1 Scl A"), shortest_ui_name = jbox.ui_text("M1SA")},
    ["/custom_properties/mod_env2_scale_amount"] = { internal_name = "Mod Envelope 2 Scale Amount", short_ui_name = jbox.ui_text("M2 Scl A"), shortest_ui_name = jbox.ui_text("M2SA")},
    ["/custom_properties/mod_env3_scale_amount"] = { internal_name = "Mod Envelope 3 Scale Amount", short_ui_name = jbox.ui_text("M3 Scl A"), shortest_ui_name = jbox.ui_text("M3SA")},
    ["/custom_properties/mod_env1_loop_start"] = { internal_name = "Mod Envelope 1 Loop Start", short_ui_name = jbox.ui_text("M1 LS"), shortest_ui_name = jbox.ui_text("M1LS")},
    ["/custom_properties/mod_env1_loop_end"] = { internal_name = "Mod Envelope 1 Loop End", short_ui_name = jbox.ui_text("M1 LE"), shortest_ui_name = jbox.ui_text("M1LE")},
    ["/custom_properties/mod_env2_loop_start"] = { internal_name = "Mod Envelope 2 Loop Start", short_ui_name = jbox.ui_text("M2 LS"), shortest_ui_name = jbox.ui_text("M2LS")},
    ["/custom_properties/mod_env2_loop_end"] = { internal_name = "Mod Envelope 2 Loop End", short_ui_name = jbox.ui_text("M2 LE"), shortest_ui_name = jbox.ui_text("M2LE")},
    ["/custom_properties/mod_env3_loop_start"] = { internal_name = "Mod Envelope 3 Loop Start", short_ui_name = jbox.ui_text("M3 LS"), shortest_ui_name = jbox.ui_text("M3LS")},
    ["/custom_properties/mod_env3_loop_end"] = { internal_name = "Mod Envelope 3 Loop End", short_ui_name = jbox.ui_text("M3 LE"), shortest_ui_name = jbox.ui_text("M3LE")},
    ["/custom_properties/mod_env1_draw_loop_start"] = { internal_name = "Mod Envelope 1 Editor Loop Start", short_ui_name = jbox.ui_text("M1 E LS"), shortest_ui_name = jbox.ui_text("M1LS")},
    ["/custom_properties/mod_env1_draw_loop_end"] = { internal_name = "Mod Envelope 1 Editor Loop End", short_ui_name = jbox.ui_text("M1 E LE"), shortest_ui_name = jbox.ui_text("M1LE")},
    ["/custom_properties/mod_env1_draw_sustain_stage"] = { internal_name = "Mod Envelope 1 Editor Sustain Stage", short_ui_name = jbox.ui_text("M1 E SS"), shortest_ui_name = jbox.ui_text("M1SS")},
    ["/custom_properties/mod_env2_draw_loop_start"] = { internal_name = "Mod Envelope 2 Editor Loop Start", short_ui_name = jbox.ui_text("M2 E LS"), shortest_ui_name = jbox.ui_text("M2LS")},
    ["/custom_properties/mod_env2_draw_loop_end"] = { internal_name = "Mod Envelope 2 Editor Loop End", short_ui_name = jbox.ui_text("M2 E LE"), shortest_ui_name = jbox.ui_text("M2LE")},
    ["/custom_properties/mod_env2_draw_sustain_stage"] = { internal_name = "Mod Envelope 2 Editor Sustain Stage", short_ui_name = jbox.ui_text("M2 E SS"), shortest_ui_name = jbox.ui_text("M2SS")},
    ["/custom_properties/mod_env3_draw_loop_start"] = { internal_name = "Mod Envelope 3 Editor Loop Start", short_ui_name = jbox.ui_text("M3 E LS"), shortest_ui_name = jbox.ui_text("M3LS")},
    ["/custom_properties/mod_env3_draw_loop_end"] = { internal_name = "Mod Envelope 3 Editor Loop End", short_ui_name = jbox.ui_text("M3 E LE"), shortest_ui_name = jbox.ui_text("M3LE")},
    ["/custom_properties/mod_env3_draw_sustain_stage"] = { internal_name = "Mod Envelope 3 Editor Sustain Stage", short_ui_name = jbox.ui_text("M3 E SS"), shortest_ui_name = jbox.ui_text("M3SS")},
    ["/custom_properties/mod_env1_level0"] = { internal_name = "Mod Envelope 1 Level 0", short_ui_name = jbox.ui_text("M1 L0"), shortest_ui_name = jbox.ui_text("M1L0")},
    ["/custom_properties/mod_env1_time1_sec"] = { internal_name = "Mod Envelope 1 Time 1 Sec", short_ui_name = jbox.ui_text("M1 T1 S"), shortest_ui_name = jbox.ui_text("M1T1")},
    ["/custom_properties/mod_env1_time1_div"] = { internal_name = "Mod Envelope 1 Time 1 Div", short_ui_name = jbox.ui_text("M1 T1 D"), shortest_ui_name = jbox.ui_text("M1D1")},
    ["/custom_properties/mod_env1_curve1"] = { internal_name = "Mod Envelope 1 Curve 1", short_ui_name = jbox.ui_text("M1 C1"), shortest_ui_name = jbox.ui_text("M1C1")},
    ["/custom_properties/mod_env1_level1"] = { internal_name = "Mod Envelope 1 Level 1", short_ui_name = jbox.ui_text("M1 L1"), shortest_ui_name = jbox.ui_text("M1L1")},
    ["/custom_properties/mod_env1_time2_sec"] = { internal_name = "Mod Envelope 1 Time 2 Sec", short_ui_name = jbox.ui_text("M1 T2 S"), shortest_ui_name = jbox.ui_text("M1T2")},
    ["/custom_properties/mod_env1_time2_div"] = { internal_name = "Mod Envelope 1 Time 2 Div", short_ui_name = jbox.ui_text("M1 T2 D"), shortest_ui_name = jbox.ui_text("M1D2")},
    ["/custom_properties/mod_env1_curve2"] = { internal_name = "Mod Envelope 1 Curve 2", short_ui_name = jbox.ui_text("M1 C2"), shortest_ui_name = jbox.ui_text("M1C2")},
    ["/custom_properties/mod_env1_level2"] = { internal_name = "Mod Envelope 1 Level 2", short_ui_name = jbox.ui_text("M1 L2"), shortest_ui_name = jbox.ui_text("M1L2")},
    ["/custom_properties/mod_env1_time3_sec"] = { internal_name = "Mod Envelope 1 Time 3 Sec", short_ui_name = jbox.ui_text("M1 T3 S"), shortest_ui_name = jbox.ui_text("M1T3")},
    ["/custom_properties/mod_env1_time3_div"] = { internal_name = "Mod Envelope 1 Time 3 Div", short_ui_name = jbox.ui_text("M1 T3 D"), shortest_ui_name = jbox.ui_text("M1D3")},
    ["/custom_properties/mod_env1_curve3"] = { internal_name = "Mod Envelope 1 Curve 3", short_ui_name = jbox.ui_text("M1 C3"), shortest_ui_name = jbox.ui_text("M1C3")},
    ["/custom_properties/mod_env1_level3"] = { internal_name = "Mod Envelope 1 Level 3", short_ui_name = jbox.ui_text("M1 L3"), shortest_ui_name = jbox.ui_text("M1L3")},
    ["/custom_properties/mod_env1_time4_sec"] = { internal_name = "Mod Envelope 1 Time 4 Sec", short_ui_name = jbox.ui_text("M1 T4 S"), shortest_ui_name = jbox.ui_text("M1T4")},
    ["/custom_properties/mod_env1_curve4"] = { internal_name = "Mod Envelope 1 Curve 4", short_ui_name = jbox.ui_text("M1 C4"), shortest_ui_name = jbox.ui_text("M1C4")},
    ["/custom_properties/mod_env1_time4_div"] = { internal_name = "Mod Envelope 1 Time 4 Div", short_ui_name = jbox.ui_text("M1 T4 D"), shortest_ui_name = jbox.ui_text("M1D4")},
    ["/custom_properties/mod_env1_level4"] = { internal_name = "Mod Envelope 1 Level 4", short_ui_name = jbox.ui_text("M1 L4"), shortest_ui_name = jbox.ui_text("M1L4")},
    ["/custom_properties/mod_env1_draw_time_sec"] = { internal_name = "Mod Envelope 1 Editor Time Sec", short_ui_name = jbox.ui_text("M1 ET S"), shortest_ui_name = jbox.ui_text("M1ES")},
    ["/custom_properties/mod_env1_draw_time_div"] = { internal_name = "Mod Envelope 1 Editor Time Div", short_ui_name = jbox.ui_text("M1 ET D"), shortest_ui_name = jbox.ui_text("M1ED")},
    ["/custom_properties/mod_env2_level0"] = { internal_name = "Mod Envelope 2 Level 0", short_ui_name = jbox.ui_text("M2 L0"), shortest_ui_name = jbox.ui_text("M2L0")},
    ["/custom_properties/mod_env2_time1_sec"] = { internal_name = "Mod Envelope 2 Time 1 Sec", short_ui_name = jbox.ui_text("M2 T1 S"), shortest_ui_name = jbox.ui_text("M2T1")},
    ["/custom_properties/mod_env2_time1_div"] = { internal_name = "Mod Envelope 2 Time 1 Div", short_ui_name = jbox.ui_text("M2 T1 D"), shortest_ui_name = jbox.ui_text("M2D1")},
    ["/custom_properties/mod_env2_curve1"] = { internal_name = "Mod Envelope 2 Curve 1", short_ui_name = jbox.ui_text("M2 C1"), shortest_ui_name = jbox.ui_text("M2C1")},
    ["/custom_properties/mod_env2_level1"] = { internal_name = "Mod Envelope 2 Level 1", short_ui_name = jbox.ui_text("M2 L1"), shortest_ui_name = jbox.ui_text("M2L1")},
    ["/custom_properties/mod_env2_time2_sec"] = { internal_name = "Mod Envelope 2 Time 2 Sec", short_ui_name = jbox.ui_text("M2 T2 S"), shortest_ui_name = jbox.ui_text("M2T2")},
    ["/custom_properties/mod_env2_time2_div"] = { internal_name = "Mod Envelope 2 Time 2 Div", short_ui_name = jbox.ui_text("M2 T2 D"), shortest_ui_name = jbox.ui_text("M2D2")},
    ["/custom_properties/mod_env2_curve2"] = { internal_name = "Mod Envelope 2 Curve 2", short_ui_name = jbox.ui_text("M2 C2"), shortest_ui_name = jbox.ui_text("M2C2")},
    ["/custom_properties/mod_env2_level2"] = { internal_name = "Mod Envelope 2 Level 2", short_ui_name = jbox.ui_text("M2 L2"), shortest_ui_name = jbox.ui_text("M2L2")},
    ["/custom_properties/mod_env2_time3_sec"] = { internal_name = "Mod Envelope 2 Time 3 Sec", short_ui_name = jbox.ui_text("M2 T3 S"), shortest_ui_name = jbox.ui_text("M2T3")},
    ["/custom_properties/mod_env2_time3_div"] = { internal_name = "Mod Envelope 2 Time 3 Div", short_ui_name = jbox.ui_text("M2 T3 D"), shortest_ui_name = jbox.ui_text("M2D3")},
    ["/custom_properties/mod_env2_curve3"] = { internal_name = "Mod Envelope 2 Curve 3", short_ui_name = jbox.ui_text("M2 C3"), shortest_ui_name = jbox.ui_text("M2C3")},
    ["/custom_properties/mod_env2_level3"] = { internal_name = "Mod Envelope 2 Level 3", short_ui_name = jbox.ui_text("M2 L3"), shortest_ui_name = jbox.ui_text("M2L3")},
    ["/custom_properties/mod_env2_time4_sec"] = { internal_name = "Mod Envelope 2 Time 4 Sec", short_ui_name = jbox.ui_text("M2 T4 S"), shortest_ui_name = jbox.ui_text("M2T4")},
    ["/custom_properties/mod_env2_time4_div"] = { internal_name = "Mod Envelope 2 Time 4 Div", short_ui_name = jbox.ui_text("M2 T4 D"), shortest_ui_name = jbox.ui_text("M2D4")},
    ["/custom_properties/mod_env2_curve4"] = { internal_name = "Mod Envelope 2 Curve 4", short_ui_name = jbox.ui_text("M2 C4"), shortest_ui_name = jbox.ui_text("M2C4")},
    ["/custom_properties/mod_env2_level4"] = { internal_name = "Mod Envelope 2 Level 4", short_ui_name = jbox.ui_text("M2 L4"), shortest_ui_name = jbox.ui_text("M2L4")},
    ["/custom_properties/mod_env2_draw_time_sec"] = { internal_name = "Mod Envelope 2 Editor Time Sec", short_ui_name = jbox.ui_text("M2 ET S"), shortest_ui_name = jbox.ui_text("M2ES")},
    ["/custom_properties/mod_env2_draw_time_div"] = { internal_name = "Mod Envelope 2 Editor Time Div", short_ui_name = jbox.ui_text("M2 ET D"), shortest_ui_name = jbox.ui_text("M1ED")},
    ["/custom_properties/mod_env3_level0"] = { internal_name = "Mod Envelope 3 Level 0", short_ui_name = jbox.ui_text("M3 L0"), shortest_ui_name = jbox.ui_text("M3L0")},
    ["/custom_properties/mod_env3_time1_sec"] = { internal_name = "Mod Envelope 3 Time 1 Sec", short_ui_name = jbox.ui_text("M3 T1 S"), shortest_ui_name = jbox.ui_text("M3T1")},
    ["/custom_properties/mod_env3_time1_div"] = { internal_name = "Mod Envelope 3 Time 1 Div", short_ui_name = jbox.ui_text("M3 T1 D"), shortest_ui_name = jbox.ui_text("M3D1")},
    ["/custom_properties/mod_env3_curve1"] = { internal_name = "Mod Envelope 3 Curve 1", short_ui_name = jbox.ui_text("M3 C1"), shortest_ui_name = jbox.ui_text("M3C1")},
    ["/custom_properties/mod_env3_level1"] = { internal_name = "Mod Envelope 3 Level 1", short_ui_name = jbox.ui_text("M3 L1"), shortest_ui_name = jbox.ui_text("M3L1")},
    ["/custom_properties/mod_env3_time2_sec"] = { internal_name = "Mod Envelope 3 Time 2 Sec", short_ui_name = jbox.ui_text("M3 T2 S"), shortest_ui_name = jbox.ui_text("M3T2")},
    ["/custom_properties/mod_env3_time2_div"] = { internal_name = "Mod Envelope 3 Time 2 Div", short_ui_name = jbox.ui_text("M3 T2 D"), shortest_ui_name = jbox.ui_text("M3D2")},
    ["/custom_properties/mod_env3_curve2"] = { internal_name = "Mod Envelope 3 Curve 2", short_ui_name = jbox.ui_text("M3 C2"), shortest_ui_name = jbox.ui_text("M3C2")},
    ["/custom_properties/mod_env3_level2"] = { internal_name = "Mod Envelope 3 Level 2", short_ui_name = jbox.ui_text("M3 L2"), shortest_ui_name = jbox.ui_text("M3L2")},
    ["/custom_properties/mod_env3_time3_sec"] = { internal_name = "Mod Envelope 3 Time 3 Sec", short_ui_name = jbox.ui_text("M3 T3 S"), shortest_ui_name = jbox.ui_text("M3T3")},
    ["/custom_properties/mod_env3_time3_div"] = { internal_name = "Mod Envelope 3 Time 3 Div", short_ui_name = jbox.ui_text("M3 T3 D"), shortest_ui_name = jbox.ui_text("M3D3")},
    ["/custom_properties/mod_env3_curve3"] = { internal_name = "Mod Envelope 3 Curve 3", short_ui_name = jbox.ui_text("M3 C3"), shortest_ui_name = jbox.ui_text("M3C3")},
    ["/custom_properties/mod_env3_level3"] = { internal_name = "Mod Envelope 3 Level 3", short_ui_name = jbox.ui_text("M3 L3"), shortest_ui_name = jbox.ui_text("M3L3")},
    ["/custom_properties/mod_env3_time4_sec"] = { internal_name = "Mod Envelope 3 Time 4 Sec", short_ui_name = jbox.ui_text("M3 T4 S"), shortest_ui_name = jbox.ui_text("M3T4")},
    ["/custom_properties/mod_env3_time4_div"] = { internal_name = "Mod Envelope 3 Time 4 Div", short_ui_name = jbox.ui_text("M3 T4 D"), shortest_ui_name = jbox.ui_text("M3D4")},
    ["/custom_properties/mod_env3_curve4"] = { internal_name = "Mod Envelope 3 Curve 4", short_ui_name = jbox.ui_text("M3 C4"), shortest_ui_name = jbox.ui_text("M3C4")},
    ["/custom_properties/mod_env3_level4"] = { internal_name = "Mod Envelope 3 Level 4", short_ui_name = jbox.ui_text("M3 L4"), shortest_ui_name = jbox.ui_text("M3L4")},
    ["/custom_properties/mod_env3_draw_time_sec"] = { internal_name = "Mod Envelope 3 Editor Time Sec", short_ui_name = jbox.ui_text("M3 ET S"), shortest_ui_name = jbox.ui_text("M3ES")},
    ["/custom_properties/mod_env3_draw_time_div"] = { internal_name = "Mod Envelope 3 Editor Time Div", short_ui_name = jbox.ui_text("M3 ET D"), shortest_ui_name = jbox.ui_text("M3ED")},
    ["/custom_properties/amp_env_select"] = { internal_name = "Amp Envelope Selection", short_ui_name = jbox.ui_text("AEnv Sel"), shortest_ui_name = jbox.ui_text("ASel")},
    ["/custom_properties/amp_env_1_2_connect"] = { internal_name = "Amp Envelope 1 to Amp 2", short_ui_name = jbox.ui_text("A1 to A2"), shortest_ui_name = jbox.ui_text("A12")},
    ["/custom_properties/amp_env1_mode"] = { internal_name = "Amp Envelope 1 Mode", short_ui_name = jbox.ui_text("A1 Mode"), shortest_ui_name = jbox.ui_text("A1Md")},
    ["/custom_properties/amp_env2_mode"] = { internal_name = "Amp Envelope 2 Mode", short_ui_name = jbox.ui_text("A2 Mode"), shortest_ui_name = jbox.ui_text("A2Md")},
    ["/custom_properties/amp_env1_units"] = { internal_name = "Amp Envelope 1 Units", short_ui_name = jbox.ui_text("A1 Units"), shortest_ui_name = jbox.ui_text("A1Un")},
    ["/custom_properties/amp_env2_units"] = { internal_name = "Amp Envelope 2 Units", short_ui_name = jbox.ui_text("A2 Units"), shortest_ui_name = jbox.ui_text("A2Un")},
    ["/custom_properties/amp_env1_loop"] = { internal_name = "Amp Envelope 1 Loop", short_ui_name = jbox.ui_text("A1 Loop"), shortest_ui_name = jbox.ui_text("A1Lp")},
    ["/custom_properties/amp_env2_loop"] = { internal_name = "Amp Envelope 2 Loop", short_ui_name = jbox.ui_text("A2 Loop"), shortest_ui_name = jbox.ui_text("A2Lp")},
    ["/custom_properties/amp_env1_scale"] = { internal_name = "Amp Envelope 1 Scale", short_ui_name = jbox.ui_text("A1 Scale"), shortest_ui_name = jbox.ui_text("A1Sc")},
    ["/custom_properties/amp_env2_scale"] = { internal_name = "Amp Envelope 2 Scale", short_ui_name = jbox.ui_text("A2 Scale"), shortest_ui_name = jbox.ui_text("A2Sc")},
    ["/custom_properties/amp_env1_scale_amount"] = { internal_name = "Amp Envelope 1 Scale Amount", short_ui_name = jbox.ui_text("A1 Scl A"), shortest_ui_name = jbox.ui_text("A1SA")},
    ["/custom_properties/amp_env2_scale_amount"] = { internal_name = "Amp Envelope 2 Scale Amount", short_ui_name = jbox.ui_text("A2 Scl A"), shortest_ui_name = jbox.ui_text("A2SA")},
    ["/custom_properties/amp_env1_loop_start"] = { internal_name = "Amp Envelope 1 Loop Start", short_ui_name = jbox.ui_text("A1 LS"), shortest_ui_name = jbox.ui_text("A1LS")},
    ["/custom_properties/amp_env1_loop_end"] = { internal_name = "Amp Envelope 1 Loop End", short_ui_name = jbox.ui_text("A1 LE"), shortest_ui_name = jbox.ui_text("A1LE")},
    ["/custom_properties/amp_env2_loop_start"] = { internal_name = "Amp Envelope 2 Loop Start", short_ui_name = jbox.ui_text("A2 LS"), shortest_ui_name = jbox.ui_text("A2LS")},
    ["/custom_properties/amp_env2_loop_end"] = { internal_name = "Amp Envelope 2 Loop End", short_ui_name = jbox.ui_text("A2 LE"), shortest_ui_name = jbox.ui_text("A2LE")},
    ["/custom_properties/amp_env1_draw_loop_start"] = { internal_name = "Amp Envelope 1 Editor Loop Start", short_ui_name = jbox.ui_text("A1 E LS"), shortest_ui_name = jbox.ui_text("A1LS")},
    ["/custom_properties/amp_env1_draw_loop_end"] = { internal_name = "Amp Envelope 1 Editor Loop End", short_ui_name = jbox.ui_text("A1 E LE"), shortest_ui_name = jbox.ui_text("A1LE")},
    ["/custom_properties/amp_env1_draw_sustain_stage"] = { internal_name = "Amp Envelope 1 Editor Sustain Stage", short_ui_name = jbox.ui_text("A1 E SS"), shortest_ui_name = jbox.ui_text("A1SS")},
    ["/custom_properties/amp_env2_draw_loop_start"] = { internal_name = "Amp Envelope 2 Editor Loop Start", short_ui_name = jbox.ui_text("A2 E LS"), shortest_ui_name = jbox.ui_text("A2LS")},
    ["/custom_properties/amp_env2_draw_loop_end"] = { internal_name = "Amp Envelope 2 Editor Loop End", short_ui_name = jbox.ui_text("A2 E LE"), shortest_ui_name = jbox.ui_text("A2LE")},
    ["/custom_properties/amp_env2_draw_sustain_stage"] = { internal_name = "Amp Envelope 2 Editor Sustain Stage", short_ui_name = jbox.ui_text("A2 E SS"), shortest_ui_name = jbox.ui_text("A2SS")},
    ["/custom_properties/amp_env1_level0"] = { internal_name = "Amp Envelope 1 Level 0", short_ui_name = jbox.ui_text("A1 L0"), shortest_ui_name = jbox.ui_text("A1L0")},
    ["/custom_properties/amp_env1_time1_sec"] = { internal_name = "Amp Envelope 1 Time 1 Sec", short_ui_name = jbox.ui_text("A1 T1 S"), shortest_ui_name = jbox.ui_text("A1T1")},
    ["/custom_properties/amp_env1_time1_div"] = { internal_name = "Amp Envelope 1 Time 1 Div", short_ui_name = jbox.ui_text("A1 T1 D"), shortest_ui_name = jbox.ui_text("A1D1")},
    ["/custom_properties/amp_env1_curve1"] = { internal_name = "Amp Envelope 1 Curve 1", short_ui_name = jbox.ui_text("A1 C1"), shortest_ui_name = jbox.ui_text("A1C1")},
    ["/custom_properties/amp_env1_level1"] = { internal_name = "Amp Envelope 1 Level 1", short_ui_name = jbox.ui_text("A1 L1"), shortest_ui_name = jbox.ui_text("A1L1")},
    ["/custom_properties/amp_env1_time2_sec"] = { internal_name = "Amp Envelope 1 Time 2 Sec", short_ui_name = jbox.ui_text("A1 T2 S"), shortest_ui_name = jbox.ui_text("A1T2")},
    ["/custom_properties/amp_env1_time2_div"] = { internal_name = "Amp Envelope 1 Time 2 Div", short_ui_name = jbox.ui_text("A1 T2 D"), shortest_ui_name = jbox.ui_text("A1D2")},
    ["/custom_properties/amp_env1_curve2"] = { internal_name = "Amp Envelope 1 Curve 2", short_ui_name = jbox.ui_text("A1 C2"), shortest_ui_name = jbox.ui_text("A1C2")},
    ["/custom_properties/amp_env1_level2"] = { internal_name = "Amp Envelope 1 Level 2", short_ui_name = jbox.ui_text("A1 L2"), shortest_ui_name = jbox.ui_text("A1L2")},
    ["/custom_properties/amp_env1_time3_sec"] = { internal_name = "Amp Envelope 1 Time 3 Sec", short_ui_name = jbox.ui_text("A1 T3 S"), shortest_ui_name = jbox.ui_text("A1T3")},
    ["/custom_properties/amp_env1_time3_div"] = { internal_name = "Amp Envelope 1 Time 3 Div", short_ui_name = jbox.ui_text("A1 T3 D"), shortest_ui_name = jbox.ui_text("A1D3")},
    ["/custom_properties/amp_env1_curve3"] = { internal_name = "Amp Envelope 1 Curve 3", short_ui_name = jbox.ui_text("A1 C3"), shortest_ui_name = jbox.ui_text("A1C3")},
    ["/custom_properties/amp_env1_level3"] = { internal_name = "Amp Envelope 1 Level 3", short_ui_name = jbox.ui_text("A1 L3"), shortest_ui_name = jbox.ui_text("A1L3")},
    ["/custom_properties/amp_env1_time4_sec"] = { internal_name = "Amp Envelope 1 Time 4 Sec", short_ui_name = jbox.ui_text("A1 T4 S"), shortest_ui_name = jbox.ui_text("A1T4")},
    ["/custom_properties/amp_env1_curve4"] = { internal_name = "Amp Envelope 1 Curve 4", short_ui_name = jbox.ui_text("A1 C4"), shortest_ui_name = jbox.ui_text("A1C4")},
    ["/custom_properties/amp_env1_time4_div"] = { internal_name = "Amp Envelope 1 Time 4 Div", short_ui_name = jbox.ui_text("A1 T4 D"), shortest_ui_name = jbox.ui_text("A1D4")},
    ["/custom_properties/amp_env1_level4"] = { internal_name = "Amp Envelope 1 Level 4", short_ui_name = jbox.ui_text("A1 L4"), shortest_ui_name = jbox.ui_text("A1L4")},
    ["/custom_properties/amp_env1_draw_time_sec"] = { internal_name = "Amp Envelope 1 Editor Time Sec", short_ui_name = jbox.ui_text("A1 ET S"), shortest_ui_name = jbox.ui_text("A1ES")},
    ["/custom_properties/amp_env1_draw_time_div"] = { internal_name = "Amp Envelope 1 Editor Time Div", short_ui_name = jbox.ui_text("A1 ET D"), shortest_ui_name = jbox.ui_text("A1ED")},
    ["/custom_properties/amp_env2_level0"] = { internal_name = "Amp Envelope 2 Level 0", short_ui_name = jbox.ui_text("A2 L0"), shortest_ui_name = jbox.ui_text("A2L0")},
    ["/custom_properties/amp_env2_time1_sec"] = { internal_name = "Amp Envelope 2 Time 1 Sec", short_ui_name = jbox.ui_text("A2 T1 S"), shortest_ui_name = jbox.ui_text("A2T1")},
    ["/custom_properties/amp_env2_time1_div"] = { internal_name = "Amp Envelope 2 Time 1 Div", short_ui_name = jbox.ui_text("A2 T1 D"), shortest_ui_name = jbox.ui_text("A2D1")},
    ["/custom_properties/amp_env2_curve1"] = { internal_name = "Amp Envelope 2 Curve 1", short_ui_name = jbox.ui_text("A2 C1"), shortest_ui_name = jbox.ui_text("A2C1")},
    ["/custom_properties/amp_env2_level1"] = { internal_name = "Amp Envelope 2 Level 1", short_ui_name = jbox.ui_text("A2 L1"), shortest_ui_name = jbox.ui_text("A2L1")},
    ["/custom_properties/amp_env2_time2_sec"] = { internal_name = "Amp Envelope 2 Time 2 Sec", short_ui_name = jbox.ui_text("A2 T2 S"), shortest_ui_name = jbox.ui_text("A2T2")},
    ["/custom_properties/amp_env2_time2_div"] = { internal_name = "Amp Envelope 2 Time 2 Div", short_ui_name = jbox.ui_text("A2 T2 D"), shortest_ui_name = jbox.ui_text("A2D2")},
    ["/custom_properties/amp_env2_curve2"] = { internal_name = "Amp Envelope 2 Curve 2", short_ui_name = jbox.ui_text("A2 C2"), shortest_ui_name = jbox.ui_text("A2C2")},
    ["/custom_properties/amp_env2_level2"] = { internal_name = "Amp Envelope 2 Level 2", short_ui_name = jbox.ui_text("A2 L2"), shortest_ui_name = jbox.ui_text("A2L2")},
    ["/custom_properties/amp_env2_time3_sec"] = { internal_name = "Amp Envelope 2 Time 3 Sec", short_ui_name = jbox.ui_text("A2 T3 S"), shortest_ui_name = jbox.ui_text("A2T3")},
    ["/custom_properties/amp_env2_time3_div"] = { internal_name = "Amp Envelope 2 Time 3 Div", short_ui_name = jbox.ui_text("A2 T3 D"), shortest_ui_name = jbox.ui_text("A2D3")},
    ["/custom_properties/amp_env2_curve3"] = { internal_name = "Amp Envelope 2 Curve 3", short_ui_name = jbox.ui_text("A2 C3"), shortest_ui_name = jbox.ui_text("A2C3")},
    ["/custom_properties/amp_env2_level3"] = { internal_name = "Amp Envelope 2 Level 3", short_ui_name = jbox.ui_text("A2 L3"), shortest_ui_name = jbox.ui_text("A2L3")},
    ["/custom_properties/amp_env2_time4_sec"] = { internal_name = "Amp Envelope 2 Time 4 Sec", short_ui_name = jbox.ui_text("A2 T4 S"), shortest_ui_name = jbox.ui_text("A2T4")},
    ["/custom_properties/amp_env2_time4_div"] = { internal_name = "Amp Envelope 2 Time 4 Div", short_ui_name = jbox.ui_text("A2 T4 D"), shortest_ui_name = jbox.ui_text("A2D4")},
    ["/custom_properties/amp_env2_curve4"] = { internal_name = "Amp Envelope 2 Curve 4", short_ui_name = jbox.ui_text("A2 C4"), shortest_ui_name = jbox.ui_text("A2C4")},
    ["/custom_properties/amp_env2_level4"] = { internal_name = "Amp Envelope 2 Level 4", short_ui_name = jbox.ui_text("A2 L4"), shortest_ui_name = jbox.ui_text("A2L4")},
    ["/custom_properties/amp_env2_draw_time_sec"] = { internal_name = "Amp Envelope 2 Editor Time Sec", short_ui_name = jbox.ui_text("A2 ET S"), shortest_ui_name = jbox.ui_text("A2ES")},
    ["/custom_properties/amp_env2_draw_time_div"] = { internal_name = "Amp Envelope 2 Editor Time Div", short_ui_name = jbox.ui_text("A2 ET D"), shortest_ui_name = jbox.ui_text("A2ED")},
    ["/custom_properties/double_click_snapshot"] = { internal_name = "Double Click Snapshot", short_ui_name = jbox.ui_text("DCSnap"), shortest_ui_name = jbox.ui_text("DCS")},
    ["/custom_properties/effects_select"] = { internal_name = "Effects Selection", short_ui_name = jbox.ui_text("FX Sel"), shortest_ui_name = jbox.ui_text("FXS")},
    ["/custom_properties/fx_comp_input_gain"] = { internal_name = "Compressor Input Gain", short_ui_name = jbox.ui_text("Comp IG"), shortest_ui_name = jbox.ui_text("CIG")},
    ["/custom_properties/fx_eq_low_freq"] = { internal_name = "EQ Low Shelf Frequency", short_ui_name = jbox.ui_text("EQ LF"), shortest_ui_name = jbox.ui_text("EQLF")},
    ["/custom_properties/fx_dist_mode_1"] = { internal_name = "Distortion 1 Mode", short_ui_name = jbox.ui_text("Dist1 M"), shortest_ui_name = jbox.ui_text("D1M")},
    ["/custom_properties/fx_phaser_num_stages"] = { internal_name = "Phaser Number of Stages", short_ui_name = jbox.ui_text("Phsr NS"), shortest_ui_name = jbox.ui_text("PNS")},
    ["/custom_properties/fx_delay_mode"] = { internal_name = "Delay Mode", short_ui_name = jbox.ui_text("Delay M"), shortest_ui_name = jbox.ui_text("DM")},
    ["/custom_properties/fx_reverb_low_time"] = { internal_name = "Reverb Low Time", short_ui_name = jbox.ui_text("Rev LT"), shortest_ui_name = jbox.ui_text("RLT")},
    ["/custom_properties/fx_comp_threshold"] = { internal_name = "Compressor Threshold", short_ui_name = jbox.ui_text("Comp T"), shortest_ui_name = jbox.ui_text("CT")},
    ["/custom_properties/fx_eq_mid_freq"] = { internal_name = "EQ Midrange Frequency", short_ui_name = jbox.ui_text("EQ MF"), shortest_ui_name = jbox.ui_text("EQMF")},
    ["/custom_properties/fx_dist_amount_1"] = { internal_name = "Distortion 1 Amount", short_ui_name = jbox.ui_text("Dist1 A"), shortest_ui_name = jbox.ui_text("D1A")},
    ["/custom_properties/fx_phaser_rate"] = { internal_name = "Phaser Modulation Rate", short_ui_name = jbox.ui_text("Phsr R"), shortest_ui_name = jbox.ui_text("PR")},
    ["/custom_properties/fx_delay_left_time"] = { internal_name = "Delay Left Time", short_ui_name = jbox.ui_text("Delay LT"), shortest_ui_name = jbox.ui_text("DLT")},
    ["/custom_properties/fx_reverb_mid_time"] = { internal_name = "Reverb Mid Time", short_ui_name = jbox.ui_text("Rev MT"), shortest_ui_name = jbox.ui_text("RMT")},
    ["/custom_properties/fx_comp_knee"] = { internal_name = "Compressor Knee", short_ui_name = jbox.ui_text("Comp M"), shortest_ui_name = jbox.ui_text("CM")},
    ["/custom_properties/fx_eq_high_freq"] = { internal_name = "EQ High Shelf Frequency", short_ui_name = jbox.ui_text("EQ HF"), shortest_ui_name = jbox.ui_text("EQHF")},
    ["/custom_properties/fx_dist_tone_1"] = { internal_name = "Distortion 1 Tone", short_ui_name = jbox.ui_text("Dist1 T"), shortest_ui_name = jbox.ui_text("D1T")},
    ["/custom_properties/fx_phaser_freq"] = { internal_name = "Phaser Frequency", short_ui_name = jbox.ui_text("Phsr F"), shortest_ui_name = jbox.ui_text("PF")},
    ["/custom_properties/fx_delay_right_time"] = { internal_name = "Delay Right Time", short_ui_name = jbox.ui_text("Delay RT"), shortest_ui_name = jbox.ui_text("DRT")},
    ["/custom_properties/fx_reverb_crossover"] = { internal_name = "Reverb Low-Mid Crossover", short_ui_name = jbox.ui_text("Rev LMC"), shortest_ui_name = jbox.ui_text("RLMC")},
    ["/custom_properties/fx_comp_ratio"] = { internal_name = "Compressor Ratio", short_ui_name = jbox.ui_text("Comp R"), shortest_ui_name = jbox.ui_text("CR")},
    ["/custom_properties/fx_eq_mid_q"] = { internal_name = "EQ Midrange Q", short_ui_name = jbox.ui_text("EQ MQ"), shortest_ui_name = jbox.ui_text("EQMQ")},
    ["/custom_properties/fx_dist_balance"] = { internal_name = "Distortion 1-2 Mix", short_ui_name = jbox.ui_text("Dist 1-2"), shortest_ui_name = jbox.ui_text("D12M")},
    ["/custom_properties/fx_phaser_feedback"] = { internal_name = "Phaser Feedback", short_ui_name = jbox.ui_text("Phsr F"), shortest_ui_name = jbox.ui_text("PF")},
    ["/custom_properties/fx_delay_feedback"] = { internal_name = "Delay Feedback", short_ui_name = jbox.ui_text("Delay F"), shortest_ui_name = jbox.ui_text("DF")},
    ["/custom_properties/fx_reverb_damping"] = { internal_name = "Reverb Damping", short_ui_name = jbox.ui_text("Rev D"), shortest_ui_name = jbox.ui_text("RD")},
    ["/custom_properties/fx_comp_attack"] = { internal_name = "Compressor Attack", short_ui_name = jbox.ui_text("Comp A"), shortest_ui_name = jbox.ui_text("CA")},
    ["/custom_properties/fx_eq_low_gain"] = { internal_name = "EQ Low Shelf Gain", short_ui_name = jbox.ui_text("EQ LG"), shortest_ui_name = jbox.ui_text("EQLG")},
    ["/custom_properties/fx_dist_mode_2"] = { internal_name = "Distortion 2 Mode", short_ui_name = jbox.ui_text("Dist2 M"), shortest_ui_name = jbox.ui_text("D2M")},
    ["/custom_properties/fx_phaser_shape"] = { internal_name = "Phaser Modulation Shape", short_ui_name = jbox.ui_text("Phsr S"), shortest_ui_name = jbox.ui_text("PS")},
    ["/custom_properties/fx_delay_tone"] = { internal_name = "Delay Tone", short_ui_name = jbox.ui_text("Delay T"), shortest_ui_name = jbox.ui_text("DT")},
    ["/custom_properties/fx_reverb_delay"] = { internal_name = "Reverb Input Delay", short_ui_name = jbox.ui_text("Rev ID"), shortest_ui_name = jbox.ui_text("RID")},
    ["/custom_properties/fx_comp_release"] = { internal_name = "Compressor Release", short_ui_name = jbox.ui_text("Comp R"), shortest_ui_name = jbox.ui_text("CR")},
    ["/custom_properties/fx_eq_mid_gain"] = { internal_name = "EQ Midrange Gain", short_ui_name = jbox.ui_text("EQ MG"), shortest_ui_name = jbox.ui_text("EQMG")},
    ["/custom_properties/fx_dist_amount_2"] = { internal_name = "Distortion 2 Amount", short_ui_name = jbox.ui_text("Dist2 A"), shortest_ui_name = jbox.ui_text("D2A")},
    ["/custom_properties/fx_phaser_offset"] = { internal_name = "Phaser Modulation Stereo Offset", short_ui_name = jbox.ui_text("Phsr S"), shortest_ui_name = jbox.ui_text("PS")},
    ["/custom_properties/fx_delay_mod_amt"] = { internal_name = "Delay Modulation Amount", short_ui_name = jbox.ui_text("Delay MA"), shortest_ui_name = jbox.ui_text("DMA")},
    ["/custom_properties/fx_reverb_mod_amt"] = { internal_name = "Reverb Modulation Amount", short_ui_name = jbox.ui_text("Rev MA"), shortest_ui_name = jbox.ui_text("RMA")},
    ["/custom_properties/fx_comp_output_gain"] = { internal_name = "Compressor Output Gain", short_ui_name = jbox.ui_text("Comp OG"), shortest_ui_name = jbox.ui_text("COG")},
    ["/custom_properties/fx_eq_high_gain"] = { internal_name = "EQ High Shelf Gain", short_ui_name = jbox.ui_text("EQ HG"), shortest_ui_name = jbox.ui_text("EQHG")},
    ["/custom_properties/fx_dist_tone_2"] = { internal_name = "Distortion 2 Tone", short_ui_name = jbox.ui_text("Dist2 T"), shortest_ui_name = jbox.ui_text("D2T")},
    ["/custom_properties/fx_phaser_spread"] = { internal_name = "Phaser Stereo Spread", short_ui_name = jbox.ui_text("Phsr SS"), shortest_ui_name = jbox.ui_text("PSS")},
    ["/custom_properties/fx_delay_mod_rate"] = { internal_name = "Delay Modulation Rate", short_ui_name = jbox.ui_text("Delay MR"), shortest_ui_name = jbox.ui_text("DMR")},
    ["/custom_properties/fx_reverb_mod_rate"] = { internal_name = "Reverb Modulation Rate", short_ui_name = jbox.ui_text("Rev MR"), shortest_ui_name = jbox.ui_text("RMR")},
    ["/custom_properties/fx_comp_mix"] = { internal_name = "Compressor Mix", short_ui_name = jbox.ui_text("Comp M"), shortest_ui_name = jbox.ui_text("CM")},
    ["/custom_properties/fx_eq_mix"] = { internal_name = "EQ Mix", short_ui_name = jbox.ui_text("EQ M"), shortest_ui_name = jbox.ui_text("EQM")},
    ["/custom_properties/fx_dist_mix"] = { internal_name = "Distortion Mix", short_ui_name = jbox.ui_text("Dist M"), shortest_ui_name = jbox.ui_text("DM")},
    ["/custom_properties/fx_phaser_mix"] = { internal_name = "Phaser Mix", short_ui_name = jbox.ui_text("Phsr M"), shortest_ui_name = jbox.ui_text("PM")},
    ["/custom_properties/fx_delay_mix"] = { internal_name = "Delay Mix", short_ui_name = jbox.ui_text("Delay M"), shortest_ui_name = jbox.ui_text("DM")},
    ["/custom_properties/fx_reverb_mix"] = { internal_name = "Reverb Mix", short_ui_name = jbox.ui_text("Rev M"), shortest_ui_name = jbox.ui_text("RM")},
    ["/custom_properties/fx_comp_enable"] = { internal_name = "Compressor Enable", short_ui_name = jbox.ui_text("Comp E"), shortest_ui_name = jbox.ui_text("CE")},
    ["/custom_properties/fx_eq_enable"] = { internal_name = "EQ Enable", short_ui_name = jbox.ui_text("EQ E"), shortest_ui_name = jbox.ui_text("EQE")},
    ["/custom_properties/fx_dist_enable"] = { internal_name = "Distortion Enable", short_ui_name = jbox.ui_text("Dist E"), shortest_ui_name = jbox.ui_text("DE")},
    ["/custom_properties/fx_phaser_enable"] = { internal_name = "Phaser Enable", short_ui_name = jbox.ui_text("Phsr E"), shortest_ui_name = jbox.ui_text("PE")},
    ["/custom_properties/fx_delay_enable"] = { internal_name = "Delay Enable", short_ui_name = jbox.ui_text("Delay E"), shortest_ui_name = jbox.ui_text("DE")},
    ["/custom_properties/fx_reverb_enable"] = { internal_name = "Reverb Enable", short_ui_name = jbox.ui_text("Rev E"), shortest_ui_name = jbox.ui_text("RE")},
    ["/custom_properties/row1_unipolar"] = { internal_name = "Row 1 Unipolar", short_ui_name = jbox.ui_text("1 Uni"), shortest_ui_name = jbox.ui_text("1Uni")},
    ["/custom_properties/row2_unipolar"] = { internal_name = "Row 2 Unipolar", short_ui_name = jbox.ui_text("2 Uni"), shortest_ui_name = jbox.ui_text("2Uni")},
    ["/custom_properties/row3_unipolar"] = { internal_name = "Row 3 Unipolar", short_ui_name = jbox.ui_text("3 Uni"), shortest_ui_name = jbox.ui_text("3Uni")},
    ["/custom_properties/row4_unipolar"] = { internal_name = "Row 4 Unipolar", short_ui_name = jbox.ui_text("4 Uni"), shortest_ui_name = jbox.ui_text("4Uni")},
    ["/custom_properties/row5_unipolar"] = { internal_name = "Row 5 Unipolar", short_ui_name = jbox.ui_text("5 Uni"), shortest_ui_name = jbox.ui_text("5Uni")},
    ["/custom_properties/row6_unipolar"] = { internal_name = "Row 6 Unipolar", short_ui_name = jbox.ui_text("6 Uni"), shortest_ui_name = jbox.ui_text("6Uni")},
    ["/custom_properties/row1_source_select"] = { internal_name = "Row 1 Source Selection", short_ui_name = jbox.ui_text("1 Src"), shortest_ui_name = jbox.ui_text("1Src")},
    ["/custom_properties/row2_source_select"] = { internal_name = "Row 2 Source Selection", short_ui_name = jbox.ui_text("2 Src"), shortest_ui_name = jbox.ui_text("2Src")},
    ["/custom_properties/row3_source_select"] = { internal_name = "Row 3 Source Selection", short_ui_name = jbox.ui_text("3 Src"), shortest_ui_name = jbox.ui_text("3Src")},
    ["/custom_properties/row4_source_select"] = { internal_name = "Row 4 Source Selection", short_ui_name = jbox.ui_text("4 Src"), shortest_ui_name = jbox.ui_text("4Src")},
    ["/custom_properties/row5_source_select"] = { internal_name = "Row 5 Source Selection", short_ui_name = jbox.ui_text("5 Src"), shortest_ui_name = jbox.ui_text("5Src")},
    ["/custom_properties/row6_source_select"] = { internal_name = "Row 6 Source Selection", short_ui_name = jbox.ui_text("6 Src"), shortest_ui_name = jbox.ui_text("6Src")},
    ["/custom_properties/row1_destination1_amount"] = { internal_name = "Row 1 Destination 1 Amount", short_ui_name = jbox.ui_text("1 D1 Amt"), shortest_ui_name = jbox.ui_text("1D1A")},
    ["/custom_properties/row2_destination1_amount"] = { internal_name = "Row 2 Destination 1 Amount", short_ui_name = jbox.ui_text("2 D1 Amt"), shortest_ui_name = jbox.ui_text("2D1A")},
    ["/custom_properties/row3_destination1_amount"] = { internal_name = "Row 3 Destination 1 Amount", short_ui_name = jbox.ui_text("3 D1 Amt"), shortest_ui_name = jbox.ui_text("3D1A")},
    ["/custom_properties/row4_destination1_amount"] = { internal_name = "Row 4 Destination 1 Amount", short_ui_name = jbox.ui_text("4 D1 Amt"), shortest_ui_name = jbox.ui_text("4D1A")},
    ["/custom_properties/row5_destination1_amount"] = { internal_name = "Row 5 Destination 1 Amount", short_ui_name = jbox.ui_text("5 D1 Amt"), shortest_ui_name = jbox.ui_text("5D1A")},
    ["/custom_properties/row6_destination1_amount"] = { internal_name = "Row 6 Destination 1 Amount", short_ui_name = jbox.ui_text("6 D1 Amt"), shortest_ui_name = jbox.ui_text("6D1A")},
    ["/custom_properties/row1_destination1_select"] = { internal_name = "Row 1 Destination 1 Selection", short_ui_name = jbox.ui_text("1 D1 Sel"), shortest_ui_name = jbox.ui_text("1D1S")},
    ["/custom_properties/row2_destination1_select"] = { internal_name = "Row 2 Destination 1 Selection", short_ui_name = jbox.ui_text("2 D1 Sel"), shortest_ui_name = jbox.ui_text("2D1S")},
    ["/custom_properties/row3_destination1_select"] = { internal_name = "Row 3 Destination 1 Selection", short_ui_name = jbox.ui_text("3 D1 Sel"), shortest_ui_name = jbox.ui_text("3D1S")},
    ["/custom_properties/row4_destination1_select"] = { internal_name = "Row 4 Destination 1 Selection", short_ui_name = jbox.ui_text("4 D1 Sel"), shortest_ui_name = jbox.ui_text("4D1S")},
    ["/custom_properties/row5_destination1_select"] = { internal_name = "Row 5 Destination 1 Selection", short_ui_name = jbox.ui_text("5 D1 Sel"), shortest_ui_name = jbox.ui_text("5D1S")},
    ["/custom_properties/row6_destination1_select"] = { internal_name = "Row 6 Destination 1 Selection", short_ui_name = jbox.ui_text("6 D1 Sel"), shortest_ui_name = jbox.ui_text("6D1S")},
    ["/custom_properties/row1_destination2_amount"] = { internal_name = "Row 1 Destination 2 Amount", short_ui_name = jbox.ui_text("1 D2 Amt"), shortest_ui_name = jbox.ui_text("1D2A")},
    ["/custom_properties/row2_destination2_amount"] = { internal_name = "Row 2 Destination 2 Amount", short_ui_name = jbox.ui_text("2 D2 Amt"), shortest_ui_name = jbox.ui_text("2D2A")},
    ["/custom_properties/row3_destination2_amount"] = { internal_name = "Row 3 Destination 2 Amount", short_ui_name = jbox.ui_text("3 D2 Amt"), shortest_ui_name = jbox.ui_text("3D2A")},
    ["/custom_properties/row4_destination2_amount"] = { internal_name = "Row 4 Destination 2 Amount", short_ui_name = jbox.ui_text("4 D2 Amt"), shortest_ui_name = jbox.ui_text("4D2A")},
    ["/custom_properties/row5_destination2_amount"] = { internal_name = "Row 5 Destination 2 Amount", short_ui_name = jbox.ui_text("5 D2 Amt"), shortest_ui_name = jbox.ui_text("5D2A")},
    ["/custom_properties/row6_destination2_amount"] = { internal_name = "Row 6 Destination 2 Amount", short_ui_name = jbox.ui_text("6 D2 Amt"), shortest_ui_name = jbox.ui_text("6D2A")},
    ["/custom_properties/row1_destination2_select"] = { internal_name = "Row 1 Destination 2 Selection", short_ui_name = jbox.ui_text("1 D2 Sel"), shortest_ui_name = jbox.ui_text("1D2S")},
    ["/custom_properties/row2_destination2_select"] = { internal_name = "Row 2 Destination 2 Selection", short_ui_name = jbox.ui_text("2 D2 Sel"), shortest_ui_name = jbox.ui_text("2D2S")},
    ["/custom_properties/row3_destination2_select"] = { internal_name = "Row 3 Destination 2 Selection", short_ui_name = jbox.ui_text("3 D2 Sel"), shortest_ui_name = jbox.ui_text("3D2S")},
    ["/custom_properties/row4_destination2_select"] = { internal_name = "Row 4 Destination 2 Selection", short_ui_name = jbox.ui_text("4 D2 Sel"), shortest_ui_name = jbox.ui_text("4D2S")},
    ["/custom_properties/row5_destination2_select"] = { internal_name = "Row 5 Destination 2 Selection", short_ui_name = jbox.ui_text("5 D2 Sel"), shortest_ui_name = jbox.ui_text("5D2S")},
    ["/custom_properties/row6_destination2_select"] = { internal_name = "Row 6 Destination 2 Selection", short_ui_name = jbox.ui_text("6 D2 Sel"), shortest_ui_name = jbox.ui_text("6D2S")},
    ["/custom_properties/row1_destination3_amount"] = { internal_name = "Row 1 Destination 3 Amount", short_ui_name = jbox.ui_text("1 D3 Amt"), shortest_ui_name = jbox.ui_text("1D3A")},
    ["/custom_properties/row2_destination3_amount"] = { internal_name = "Row 2 Destination 3 Amount", short_ui_name = jbox.ui_text("2 D3 Amt"), shortest_ui_name = jbox.ui_text("2D3A")},
    ["/custom_properties/row3_destination3_amount"] = { internal_name = "Row 3 Destination 3 Amount", short_ui_name = jbox.ui_text("3 D3 Amt"), shortest_ui_name = jbox.ui_text("3D3A")},
    ["/custom_properties/row4_destination3_amount"] = { internal_name = "Row 4 Destination 3 Amount", short_ui_name = jbox.ui_text("4 D3 Amt"), shortest_ui_name = jbox.ui_text("4D3A")},
    ["/custom_properties/row5_destination3_amount"] = { internal_name = "Row 5 Destination 3 Amount", short_ui_name = jbox.ui_text("5 D3 Amt"), shortest_ui_name = jbox.ui_text("5D3A")},
    ["/custom_properties/row6_destination3_amount"] = { internal_name = "Row 6 Destination 3 Amount", short_ui_name = jbox.ui_text("6 D3 Amt"), shortest_ui_name = jbox.ui_text("6D3A")},
    ["/custom_properties/row1_destination3_select"] = { internal_name = "Row 1 Destination 3 Selection", short_ui_name = jbox.ui_text("1 D3 Sel"), shortest_ui_name = jbox.ui_text("1D3S")},
    ["/custom_properties/row2_destination3_select"] = { internal_name = "Row 2 Destination 3 Selection", short_ui_name = jbox.ui_text("2 D3 Sel"), shortest_ui_name = jbox.ui_text("2D3S")},
    ["/custom_properties/row3_destination3_select"] = { internal_name = "Row 3 Destination 3 Selection", short_ui_name = jbox.ui_text("3 D3 Sel"), shortest_ui_name = jbox.ui_text("3D3S")},
    ["/custom_properties/row4_destination3_select"] = { internal_name = "Row 4 Destination 3 Selection", short_ui_name = jbox.ui_text("4 D3 Sel"), shortest_ui_name = jbox.ui_text("4D3S")},
    ["/custom_properties/row5_destination3_select"] = { internal_name = "Row 5 Destination 3 Selection", short_ui_name = jbox.ui_text("5 D3 Sel"), shortest_ui_name = jbox.ui_text("5D3S")},
    ["/custom_properties/row6_destination3_select"] = { internal_name = "Row 6 Destination 3 Selection", short_ui_name = jbox.ui_text("6 D3 Sel"), shortest_ui_name = jbox.ui_text("6D3S")},
}

ui_groups = {
    {
        ui_name = jbox.ui_text("Effects"),
        properties = {
            "/custom_properties/fx_comp_attack",
            "/custom_properties/fx_comp_enable",
            "/custom_properties/fx_comp_input_gain",
            "/custom_properties/fx_comp_knee",
            "/custom_properties/fx_comp_mix",
            "/custom_properties/fx_comp_output_gain",
            "/custom_properties/fx_comp_ratio",
            "/custom_properties/fx_comp_release",
            "/custom_properties/fx_comp_threshold",
            "/custom_properties/fx_delay_enable",
            "/custom_properties/fx_delay_feedback",
            "/custom_properties/fx_delay_left_time",
            "/custom_properties/fx_delay_mix",
            "/custom_properties/fx_delay_mode",
            "/custom_properties/fx_delay_mod_amt",
            "/custom_properties/fx_delay_mod_rate",
            "/custom_properties/fx_delay_right_time",
            "/custom_properties/fx_delay_tone",
            "/custom_properties/fx_dist_amount_1",
            "/custom_properties/fx_dist_mode_1",
            "/custom_properties/fx_dist_tone_1",
            "/custom_properties/fx_dist_balance",
            "/custom_properties/fx_dist_amount_2",
            "/custom_properties/fx_dist_mode_2",
            "/custom_properties/fx_dist_tone_2",
            "/custom_properties/fx_dist_enable",
            "/custom_properties/fx_dist_mix",
            "/custom_properties/fx_eq_enable",
            "/custom_properties/fx_eq_high_freq",
            "/custom_properties/fx_eq_high_gain",
            "/custom_properties/fx_eq_low_freq",
            "/custom_properties/fx_eq_low_gain",
            "/custom_properties/fx_eq_mid_freq",
            "/custom_properties/fx_eq_mid_gain",
            "/custom_properties/fx_eq_mid_q",
            "/custom_properties/fx_eq_mix",
            "/custom_properties/effects_select",
            "/custom_properties/fx_phaser_enable",
            "/custom_properties/fx_phaser_feedback",
            "/custom_properties/fx_phaser_freq",
            "/custom_properties/fx_phaser_mix",
            "/custom_properties/fx_phaser_rate",
            "/custom_properties/fx_phaser_shape",
            "/custom_properties/fx_phaser_offset",
            "/custom_properties/fx_phaser_num_stages",
            "/custom_properties/fx_phaser_spread",
            "/custom_properties/fx_reverb_damping",
            "/custom_properties/fx_reverb_enable",
            "/custom_properties/fx_reverb_delay",
            "/custom_properties/fx_reverb_low_time",
            "/custom_properties/fx_reverb_crossover",
            "/custom_properties/fx_reverb_mid_time",
            "/custom_properties/fx_reverb_mix",
            "/custom_properties/fx_reverb_mod_amt",
            "/custom_properties/fx_reverb_mod_rate",
        }
    },
    {
        ui_name = jbox.ui_text("Envelopes"),
        properties = {
            "/custom_properties/amp_env1_curve1",
            "/custom_properties/amp_env1_curve2",
            "/custom_properties/amp_env1_curve3",
            "/custom_properties/amp_env1_curve4",
            "/custom_properties/amp_env1_draw_loop_end",
            "/custom_properties/amp_env1_draw_loop_start",
            "/custom_properties/amp_env1_draw_sustain_stage",
            "/custom_properties/amp_env1_draw_time_div",
            "/custom_properties/amp_env1_draw_time_sec",
            "/custom_properties/amp_env1_level0",
            "/custom_properties/amp_env1_level1",
            "/custom_properties/amp_env1_level2",
            "/custom_properties/amp_env1_level3",
            "/custom_properties/amp_env1_level4",
            "/custom_properties/amp_env1_loop",
            "/custom_properties/amp_env1_loop_end",
            "/custom_properties/amp_env1_loop_start",
            "/custom_properties/amp_env1_mode",
            "/custom_properties/amp_env1_scale",
            "/custom_properties/amp_env1_scale_amount",
            "/custom_properties/amp_env1_time1_div",
            "/custom_properties/amp_env1_time1_sec",
            "/custom_properties/amp_env1_time2_div",
            "/custom_properties/amp_env1_time2_sec",
            "/custom_properties/amp_env1_time3_div",
            "/custom_properties/amp_env1_time3_sec",
            "/custom_properties/amp_env1_time4_div",
            "/custom_properties/amp_env1_time4_sec",
            "/custom_properties/amp_env1_units",
            "/custom_properties/amp_env_1_2_connect",
            "/custom_properties/amp_env2_curve1",
            "/custom_properties/amp_env2_curve2",
            "/custom_properties/amp_env2_curve3",
            "/custom_properties/amp_env2_curve4",
            "/custom_properties/amp_env2_draw_loop_end",
            "/custom_properties/amp_env2_draw_loop_start",
            "/custom_properties/amp_env2_draw_sustain_stage",
            "/custom_properties/amp_env2_draw_time_div",
            "/custom_properties/amp_env2_draw_time_sec",
            "/custom_properties/amp_env2_level0",
            "/custom_properties/amp_env2_level1",
            "/custom_properties/amp_env2_level2",
            "/custom_properties/amp_env2_level3",
            "/custom_properties/amp_env2_level4",
            "/custom_properties/amp_env2_loop",
            "/custom_properties/amp_env2_loop_end",
            "/custom_properties/amp_env2_loop_start",
            "/custom_properties/amp_env2_mode",
            "/custom_properties/amp_env2_scale",
            "/custom_properties/amp_env2_scale_amount",
            "/custom_properties/amp_env2_time1_div",
            "/custom_properties/amp_env2_time1_sec",
            "/custom_properties/amp_env2_time2_div",
            "/custom_properties/amp_env2_time2_sec",
            "/custom_properties/amp_env2_time3_div",
            "/custom_properties/amp_env2_time3_sec",
            "/custom_properties/amp_env2_time4_div",
            "/custom_properties/amp_env2_time4_sec",
            "/custom_properties/amp_env2_units",
            "/custom_properties/amp_env_select",
            "/custom_properties/double_click_snapshot",
            "/custom_properties/double_click_timer",
            "/custom_properties/mod_env1_curve1",
            "/custom_properties/mod_env1_curve2",
            "/custom_properties/mod_env1_curve3",
            "/custom_properties/mod_env1_curve4",
            "/custom_properties/mod_env1_draw_loop_end",
            "/custom_properties/mod_env1_draw_loop_start",
            "/custom_properties/mod_env1_draw_sustain_stage",
            "/custom_properties/mod_env1_draw_time_div",
            "/custom_properties/mod_env1_draw_time_sec",
            "/custom_properties/mod_env1_level0",
            "/custom_properties/mod_env1_level1",
            "/custom_properties/mod_env1_level2",
            "/custom_properties/mod_env1_level3",
            "/custom_properties/mod_env1_level4",
            "/custom_properties/mod_env1_loop",
            "/custom_properties/mod_env1_loop_end",
            "/custom_properties/mod_env1_loop_start",
            "/custom_properties/mod_env1_mode",
            "/custom_properties/mod_env1_scale",
            "/custom_properties/mod_env1_scale_amount",
            "/custom_properties/mod_env1_time1_div",
            "/custom_properties/mod_env1_time1_sec",
            "/custom_properties/mod_env1_time2_div",
            "/custom_properties/mod_env1_time2_sec",
            "/custom_properties/mod_env1_time3_div",
            "/custom_properties/mod_env1_time3_sec",
            "/custom_properties/mod_env1_time4_div",
            "/custom_properties/mod_env1_time4_sec",
            "/custom_properties/mod_env1_units",
            "/custom_properties/mod_env2_curve1",
            "/custom_properties/mod_env2_curve2",
            "/custom_properties/mod_env2_curve3",
            "/custom_properties/mod_env2_curve4",
            "/custom_properties/mod_env2_draw_loop_end",
            "/custom_properties/mod_env2_draw_loop_start",
            "/custom_properties/mod_env2_draw_sustain_stage",
            "/custom_properties/mod_env2_draw_time_div",
            "/custom_properties/mod_env2_draw_time_sec",
            "/custom_properties/mod_env2_level0",
            "/custom_properties/mod_env2_level1",
            "/custom_properties/mod_env2_level2",
            "/custom_properties/mod_env2_level3",
            "/custom_properties/mod_env2_level4",
            "/custom_properties/mod_env2_loop",
            "/custom_properties/mod_env2_loop_end",
            "/custom_properties/mod_env2_loop_start",
            "/custom_properties/mod_env2_mode",
            "/custom_properties/mod_env2_scale",
            "/custom_properties/mod_env2_scale_amount",
            "/custom_properties/mod_env2_time1_div",
            "/custom_properties/mod_env2_time1_sec",
            "/custom_properties/mod_env2_time2_div",
            "/custom_properties/mod_env2_time2_sec",
            "/custom_properties/mod_env2_time3_div",
            "/custom_properties/mod_env2_time3_sec",
            "/custom_properties/mod_env2_time4_div",
            "/custom_properties/mod_env2_time4_sec",
            "/custom_properties/mod_env2_units",
            "/custom_properties/mod_env3_curve1",
            "/custom_properties/mod_env3_curve2",
            "/custom_properties/mod_env3_curve3",
            "/custom_properties/mod_env3_curve4",
            "/custom_properties/mod_env3_draw_loop_end",
            "/custom_properties/mod_env3_draw_loop_start",
            "/custom_properties/mod_env3_draw_sustain_stage",
            "/custom_properties/mod_env3_draw_time_div",
            "/custom_properties/mod_env3_draw_time_sec",
            "/custom_properties/mod_env3_level0",
            "/custom_properties/mod_env3_level1",
            "/custom_properties/mod_env3_level2",
            "/custom_properties/mod_env3_level3",
            "/custom_properties/mod_env3_level4",
            "/custom_properties/mod_env3_loop",
            "/custom_properties/mod_env3_loop_end",
            "/custom_properties/mod_env3_loop_start",
            "/custom_properties/mod_env3_mode",
            "/custom_properties/mod_env3_scale",
            "/custom_properties/mod_env3_scale_amount",
            "/custom_properties/mod_env3_time1_div",
            "/custom_properties/mod_env3_time1_sec",
            "/custom_properties/mod_env3_time2_div",
            "/custom_properties/mod_env3_time2_sec",
            "/custom_properties/mod_env3_time3_div",
            "/custom_properties/mod_env3_time3_sec",
            "/custom_properties/mod_env3_time4_div",
            "/custom_properties/mod_env3_time4_sec",
            "/custom_properties/mod_env3_units",
            "/custom_properties/mod_env_select",
        }
    },
    {
        ui_name = jbox.ui_text("Filters"),
        properties = {
            "/custom_properties/filter1_frequency",
            "/custom_properties/filter1_env_amount",
            "/custom_properties/filter1_env_select",
            "/custom_properties/filter1_kbd_amount",
            "/custom_properties/filter1_resonance",
            "/custom_properties/filter1_type",
            "/custom_properties/filter_1_to_2",
            "/custom_properties/filter2_frequency",
            "/custom_properties/filter2_env_amount",
            "/custom_properties/filter2_env_select",
            "/custom_properties/filter2_kbd_amount",
            "/custom_properties/filter2_resonance",
            "/custom_properties/filter2_type",
        }
    },
    {
        ui_name = jbox.ui_text("LFOs"),
        properties = {
            "/custom_properties/lfo1_fade",
            "/custom_properties/lfo1_lag",
            "/custom_properties/lfo1_rate",
            "/custom_properties/lfo1_scale_amt",
            "/custom_properties/lfo1_scale",
            "/custom_properties/lfo1_sync",
            "/custom_properties/lfo1_target_1",
            "/custom_properties/lfo1_target_2",
            "/custom_properties/lfo1_target_3",
            "/custom_properties/lfo1_target_4",
            "/custom_properties/lfo1_waveform",
            "/custom_properties/lfo2_fade",
            "/custom_properties/lfo2_lag",
            "/custom_properties/lfo2_rate",
            "/custom_properties/lfo2_scale_amt",
            "/custom_properties/lfo2_scale",
            "/custom_properties/lfo2_sync",
            "/custom_properties/lfo2_target_1",
            "/custom_properties/lfo2_target_2",
            "/custom_properties/lfo2_target_3",
            "/custom_properties/lfo2_target_4",
            "/custom_properties/lfo2_waveform",
            "/custom_properties/lfo3_fade",
            "/custom_properties/lfo3_lag",
            "/custom_properties/lfo3_rate",
            "/custom_properties/lfo3_scale_amt",
            "/custom_properties/lfo3_scale",
            "/custom_properties/lfo3_sync",
            "/custom_properties/lfo3_target_1",
            "/custom_properties/lfo3_target_2",
            "/custom_properties/lfo3_target_3",
            "/custom_properties/lfo3_target_4",
            "/custom_properties/lfo3_waveform",
            "/custom_properties/lfo_select",
            "/custom_properties/lfo_waveform_1",
            "/custom_properties/lfo_waveform_10",
            "/custom_properties/lfo_waveform_11",
            "/custom_properties/lfo_waveform_12",
            "/custom_properties/lfo_waveform_13",
            "/custom_properties/lfo_waveform_14",
            "/custom_properties/lfo_waveform_15",
            "/custom_properties/lfo_waveform_16",
            "/custom_properties/lfo_waveform_17",
            "/custom_properties/lfo_waveform_18",
            "/custom_properties/lfo_waveform_19",
            "/custom_properties/lfo_waveform_2",
            "/custom_properties/lfo_waveform_20",
            "/custom_properties/lfo_waveform_21",
            "/custom_properties/lfo_waveform_22",
            "/custom_properties/lfo_waveform_23",
            "/custom_properties/lfo_waveform_24",
            "/custom_properties/lfo_waveform_25",
            "/custom_properties/lfo_waveform_26",
            "/custom_properties/lfo_waveform_27",
            "/custom_properties/lfo_waveform_28",
            "/custom_properties/lfo_waveform_29",
            "/custom_properties/lfo_waveform_3",
            "/custom_properties/lfo_waveform_30",
            "/custom_properties/lfo_waveform_31",
            "/custom_properties/lfo_waveform_32",
            "/custom_properties/lfo_waveform_33",
            "/custom_properties/lfo_waveform_34",
            "/custom_properties/lfo_waveform_35",
            "/custom_properties/lfo_waveform_36",
            "/custom_properties/lfo_waveform_37",
            "/custom_properties/lfo_waveform_38",
            "/custom_properties/lfo_waveform_39",
            "/custom_properties/lfo_waveform_4",
            "/custom_properties/lfo_waveform_40",
            "/custom_properties/lfo_waveform_41",
            "/custom_properties/lfo_waveform_42",
            "/custom_properties/lfo_waveform_43",
            "/custom_properties/lfo_waveform_44",
            "/custom_properties/lfo_waveform_45",
            "/custom_properties/lfo_waveform_46",
            "/custom_properties/lfo_waveform_47",
            "/custom_properties/lfo_waveform_48",
            "/custom_properties/lfo_waveform_49",
            "/custom_properties/lfo_waveform_5",
            "/custom_properties/lfo_waveform_50",
            "/custom_properties/lfo_waveform_51",
            "/custom_properties/lfo_waveform_52",
            "/custom_properties/lfo_waveform_53",
            "/custom_properties/lfo_waveform_54",
            "/custom_properties/lfo_waveform_55",
            "/custom_properties/lfo_waveform_56",
            "/custom_properties/lfo_waveform_6",
            "/custom_properties/lfo_waveform_7",
            "/custom_properties/lfo_waveform_8",
            "/custom_properties/lfo_waveform_9",
        }
    },
    {
        ui_name = jbox.ui_text("Mod Matrix"),
        properties = {
            "/custom_properties/row1_destination1_amount",
            "/custom_properties/row1_destination1_select",
            "/custom_properties/row1_destination2_amount",
            "/custom_properties/row1_destination2_select",
            "/custom_properties/row1_destination3_amount",
            "/custom_properties/row1_destination3_select",
            "/custom_properties/row1_source_select",
            "/custom_properties/row1_unipolar",
            "/custom_properties/row2_destination1_amount",
            "/custom_properties/row2_destination1_select",
            "/custom_properties/row2_destination2_amount",
            "/custom_properties/row2_destination2_select",
            "/custom_properties/row2_destination3_amount",
            "/custom_properties/row2_destination3_select",
            "/custom_properties/row2_source_select",
            "/custom_properties/row2_unipolar",
            "/custom_properties/row3_destination1_amount",
            "/custom_properties/row3_destination1_select",
            "/custom_properties/row3_destination2_amount",
            "/custom_properties/row3_destination2_select",
            "/custom_properties/row3_destination3_amount",
            "/custom_properties/row3_destination3_select",
            "/custom_properties/row3_source_select",
            "/custom_properties/row3_unipolar",
            "/custom_properties/row4_destination1_amount",
            "/custom_properties/row4_destination1_select",
            "/custom_properties/row4_destination2_amount",
            "/custom_properties/row4_destination2_select",
            "/custom_properties/row4_destination3_amount",
            "/custom_properties/row4_destination3_select",
            "/custom_properties/row4_source_select",
            "/custom_properties/row4_unipolar",
            "/custom_properties/row5_destination1_amount",
            "/custom_properties/row5_destination1_select",
            "/custom_properties/row5_destination2_amount",
            "/custom_properties/row5_destination2_select",
            "/custom_properties/row5_destination3_amount",
            "/custom_properties/row5_destination3_select",
            "/custom_properties/row5_source_select",
            "/custom_properties/row5_unipolar",
            "/custom_properties/row6_destination1_amount",
            "/custom_properties/row6_destination1_select",
            "/custom_properties/row6_destination2_amount",
            "/custom_properties/row6_destination2_select",
            "/custom_properties/row6_destination3_amount",
            "/custom_properties/row6_destination3_select",
            "/custom_properties/row6_source_select",
            "/custom_properties/row6_unipolar",
        }
    },
    {
        ui_name = jbox.ui_text("Oscillators"),
        properties = {
            "/custom_properties/main_display_select",
            "/custom_properties/osc1_drift",
            "/custom_properties/osc1_eq_depth",
            "/custom_properties/osc1_eq_enable",
            "/custom_properties/osc1_eq_offset",
            "/custom_properties/osc1_filter12_mix",
            "/custom_properties/osc1_fine",
            "/custom_properties/osc1_kbd",
            "/custom_properties/osc1_mix",
            "/custom_properties/osc1_mod1_amount",
            "/custom_properties/osc1_mod1_post",
            "/custom_properties/osc1_mod1_select",
            "/custom_properties/osc1_mod2_amount",
            "/custom_properties/osc1_mod2_post",
            "/custom_properties/osc1_mod2_select",
            "/custom_properties/osc1_mod3_amount",
            "/custom_properties/osc1_mod3_post",
            "/custom_properties/osc1_mod3_select",
            "/custom_properties/osc1_noise",
            "/custom_properties/osc1_octave",
            "/custom_properties/osc1_pan",
            "/custom_properties/osc1_random",
            "/custom_properties/osc1_semi",
            "/custom_properties/osc1_solo",
            "/custom_properties/osc1_unison_blend",
            "/custom_properties/osc1_unison_density",
            "/custom_properties/osc1_unison_detune",
            "/custom_properties/osc1_unison_spread",
            "/custom_properties/osc1_unison_tuning",
            "/custom_properties/osc1_wavetable_select",
            "/custom_properties/osc1_wavetable_position",
            "/custom_properties/osc2_drift",
            "/custom_properties/osc2_eq_depth",
            "/custom_properties/osc2_eq_enable",
            "/custom_properties/osc2_eq_offset",
            "/custom_properties/osc2_filter12_mix",
            "/custom_properties/osc2_fine",
            "/custom_properties/osc2_kbd",
            "/custom_properties/osc2_mix",
            "/custom_properties/osc2_mod1_amount",
            "/custom_properties/osc2_mod1_post",
            "/custom_properties/osc2_mod1_select",
            "/custom_properties/osc2_mod2_amount",
            "/custom_properties/osc2_mod2_post",
            "/custom_properties/osc2_mod2_select",
            "/custom_properties/osc2_mod3_amount",
            "/custom_properties/osc2_mod3_post",
            "/custom_properties/osc2_mod3_select",
            "/custom_properties/osc2_noise",
            "/custom_properties/osc2_octave",
            "/custom_properties/osc2_pan",
            "/custom_properties/osc2_random",
            "/custom_properties/osc2_semi",
            "/custom_properties/osc2_solo",
            "/custom_properties/osc2_unison_blend",
            "/custom_properties/osc2_unison_density",
            "/custom_properties/osc2_unison_detune",
            "/custom_properties/osc2_unison_spread",
            "/custom_properties/osc2_unison_tuning",
            "/custom_properties/osc2_wavetable_select",
            "/custom_properties/osc2_wavetable_position",
            "/custom_properties/osc3_drift",
            "/custom_properties/osc3_eq_depth",
            "/custom_properties/osc3_eq_enable",
            "/custom_properties/osc3_eq_offset",
            "/custom_properties/osc3_filter12_mix",
            "/custom_properties/osc3_fine",
            "/custom_properties/osc3_kbd",
            "/custom_properties/osc3_mix",
            "/custom_properties/osc3_mod1_amount",
            "/custom_properties/osc3_mod1_post",
            "/custom_properties/osc3_mod1_select",
            "/custom_properties/osc3_mod2_amount",
            "/custom_properties/osc3_mod2_post",
            "/custom_properties/osc3_mod2_select",
            "/custom_properties/osc3_mod3_amount",
            "/custom_properties/osc3_mod3_post",
            "/custom_properties/osc3_mod3_select",
            "/custom_properties/osc3_noise",
            "/custom_properties/osc3_octave",
            "/custom_properties/osc3_pan",
            "/custom_properties/osc3_random",
            "/custom_properties/osc3_semi",
            "/custom_properties/osc3_solo",
            "/custom_properties/osc3_unison_blend",
            "/custom_properties/osc3_unison_density",
            "/custom_properties/osc3_unison_detune",
            "/custom_properties/osc3_unison_spread",
            "/custom_properties/osc3_unison_tuning",
            "/custom_properties/osc3_wavetable_select",
            "/custom_properties/osc3_wavetable_position",
            "/custom_properties/osc4_drift",
            "/custom_properties/osc4_eq_depth",
            "/custom_properties/osc4_eq_enable",
            "/custom_properties/osc4_eq_offset",
            "/custom_properties/osc4_filter12_mix",
            "/custom_properties/osc4_fine",
            "/custom_properties/osc4_kbd",
            "/custom_properties/osc4_mix",
            "/custom_properties/osc4_mod1_amount",
            "/custom_properties/osc4_mod1_post",
            "/custom_properties/osc4_mod1_select",
            "/custom_properties/osc4_mod2_amount",
            "/custom_properties/osc4_mod2_post",
            "/custom_properties/osc4_mod2_select",
            "/custom_properties/osc4_mod3_amount",
            "/custom_properties/osc4_mod3_post",
            "/custom_properties/osc4_mod3_select",
            "/custom_properties/osc4_noise",
            "/custom_properties/osc4_octave",
            "/custom_properties/osc4_pan",
            "/custom_properties/osc4_random",
            "/custom_properties/osc4_semi",
            "/custom_properties/osc4_solo",
            "/custom_properties/osc4_unison_blend",
            "/custom_properties/osc4_unison_density",
            "/custom_properties/osc4_unison_detune",
            "/custom_properties/osc4_unison_spread",
            "/custom_properties/osc4_unison_tuning",
            "/custom_properties/osc4_wavetable_select",
            "/custom_properties/osc4_wavetable_position",
            "/custom_properties/osc_select",
        }
    },
    {
        ui_name = jbox.ui_text("Sequencers"),
        properties = {
            "/custom_properties/cc_seq_cc1_lag",
            "/custom_properties/cc_seq_cc2_lag",
            "/custom_properties/cc_seq_cur_step",
            "/custom_properties/cc_seq_direction",
            "/custom_properties/cc_seq_mode",
            "/custom_properties/cc_seq_num_steps",
            "/custom_properties/cc_seq_rate",
            "/custom_properties/cc_seq_select",
            "/custom_properties/cc_seq_swing",
            "/custom_properties/note_seq_cur_step",
            "/custom_properties/note_seq_direction",
            "/custom_properties/note_seq_mode",
            "/custom_properties/note_seq_num_steps",
            "/custom_properties/note_seq_rate",
            "/custom_properties/note_seq_select",
            "/custom_properties/note_seq_swing",
        }
    },
}

audio_inputs = {
    audio_in_l = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Left")
    },
    audio_in_r = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input Right")
    },
    sidechain_in_l = jbox.audio_input{
        ui_name = jbox.ui_text("Sidechain Input Left")
    },
    sidechain_in_r = jbox.audio_input{
        ui_name = jbox.ui_text("Sidechain Input Right")
    },
}

audio_outputs = {
    audio_out_l = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Left")
    },
    audio_out_r = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Right")
    },
}

cv_inputs = {
    cv_in_gate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate")
    },
    cv_in_note = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note")
    },
    cv_in_pw = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pitch Bend")
    },
    cv_in_mw = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Mod Wheel")
    },
    cv_in_at = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Aftertouch")
    },
    cv_in_sust = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Sustain Pedal")
    },
    cv_in_pitch = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pitch")
    },
    cv_in_pan = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pan")
    },
    cv_in_amp = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Amp")
    },
    cv_in_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input 1")
    },
    cv_in_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input 2")
    },
    cv_in_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input 3")
    },
    cv_in_freq = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Cutoff")
    },
    cv_in_freq_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Cutoff 1")
    },
    cv_in_freq_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Cutoff 2")
    },
    cv_in_res = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Resonance")
    },
    cv_in_res_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Resonance 1")
    },
    cv_in_res_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Cutoff 2")
    },
    cv_in_osc1_pitch = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 1 Pitch")
    },
    cv_in_osc1_position = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 1 Wavetable Position")
    },
    cv_in_osc1_mod_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 1 Mod 1 Amount")
    },
    cv_in_osc1_mod_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 1 Mod 2 Amount")
    },
    cv_in_osc1_mod_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 1 Mod 3 Amount")
    },
    cv_in_osc2_pitch = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 2 Pitch")
    },
    cv_in_osc2_position = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 2 Wavetable Position")
    },
    cv_in_osc2_mod_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 2 Mod 1 Amount")
    },
    cv_in_osc2_mod_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 2 Mod 2 Amount")
    },
    cv_in_osc2_mod_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 2 Mod 3 Amount")
    },
    cv_in_osc3_pitch = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 3 Pitch")
    },
    cv_in_osc3_position = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 3 Wavetable Position")
    },
    cv_in_osc3_mod_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 3 Mod 1 Amount")
    },
    cv_in_osc3_mod_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 3 Mod 2 Amount")
    },
    cv_in_osc3_mod_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 3 Mod 3 Amount")
    },
    cv_in_osc4_pitch = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 4 Pitch")
    },
    cv_in_osc4_position = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 4 Wavetable Position")
    },
    cv_in_osc4_mod_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 4 Mod 1 Amount")
    },
    cv_in_osc4_mod_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 4 Mod 2 Amount")
    },
    cv_in_osc4_mod_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Oscillator 4 Mod 3 Amount")
    },
}

cv_outputs = {
    cv_out_mod_env1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut Mod 1 Envelope")
    },
    cv_out_mod_env2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut Mod 2 Envelope")
    },
    cv_out_mod_env3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut Mod 3 Envelope")
    },
    cv_out_amp_env1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut Amp 1 Envelope")
    },
    cv_out_amp_env2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut Amp 2 Envelope")
    },
    cv_out_lfo_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut LFO 1")
    },
    cv_out_lfo_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut LFO 2")
    },
    cv_out_lfo_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut LFO 3")
    },
    cv_out_seq_gate = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut Sequencer Gate")
    },
    cv_out_seq_note = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut Sequencer Note")
    },
    cv_out_cc1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut CC 1")
    },
    cv_out_cc2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut CC 2")
    },
    cv_out_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut 1")
    },
    cv_out_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut 2")
    },
    cv_out_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Ouptut 3")
    },
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/audio_in_l",
    right = "/audio_inputs/audio_in_r",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_inputs/sidechain_in_l",
    right = "/audio_inputs/sidechain_in_r",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_l",
    right = "/audio_outputs/audio_out_r",
}

jbox.add_stereo_instrument_routing_hint{
    left_output = "/audio_outputs/audio_out_l",
    right_output = "/audio_outputs/audio_out_r",
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_l",
    right = "/audio_outputs/audio_out_r",
    auto_route_enable = true,
}

jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_inputs/cv_in_gate",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_inputs/cv_in_note",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch_wheel",
    path = "/cv_inputs/cv_in_pw",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "mod_wheel",
    path = "/cv_inputs/cv_in_mw",
    auto_route_enable = true
}


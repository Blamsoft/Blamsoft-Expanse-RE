-- Expanse GUI Script
-- Copyright 2016 Blamsoft, Inc.
format_version = "2.0"

front = jbox.panel{
	graphics= { main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Patch Browser
		jbox.patch_browse_group{
			graphics={
				main_node="/root/gui/Patches/Patch_Browse_Group",
			},
		},
		jbox.patch_name{
			graphics={
				main_node="/root/gui/Patches/Patch_Display",
				boundaries={left=-45, right=45, bottom=-6, top=6}
			},
			text_style = "Small LCD font",
			fg_color = {0.9*55, 0.9*171, 0.9*200, 255},
			loader_alt_color = {0,0,0},
			center = true,
		},
		-- Note On LED
        jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Performance/Note_On_LED"
			},
			value = "/custom_properties/note_on",
			-- ui_name = "Note On LED"
			-- min = 0
			-- max = 1
			-- rt_owner = true
        },
		jbox.pitch_wheel {
			graphics={
				main_node="/root/gui/Performance/Pitch_Wheel",
				boundaries={left=-8, right=8, bottom=-22, top=22},
			},
			value = "/custom_properties/pitch_bend",
			-- ui_name = "Pitch Wheel"
			-- performance = pitchbend
			-- iir = 0.012
		},
		-- Performance
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Performance/Mod_Wheel",
				boundaries={left=-8, right=8, bottom=-22, top=22},
			},
			value="/custom_properties/mod_wheel",
			-- ui_name = "Mod Wheel"
			-- performance = modwheel
			-- iir = 0.1
		},
        --jbox.number{
			-- value="/custom_properties/expression",
			-- performance = expression
            -- iir = 0.1
		--},
        --jbox.number{
			-- value="/custom_properties/aftertouch",
			-- performance = aftertouch
            -- iir = 0.1
		--},
        --jbox.number{
			-- value="/custom_properties/breath_control",
			-- performance = breathcontrol
            -- iir = 0.1
		--},
		--jbox.number{
			-- value="/custom_properties/sustain_pedal",
			-- performance = sustainpedal
		--},
		--jbox.number{
			-- value = "/custom_properties/pitch_wheel_range",
			-- ui_name = "Pitch Wheel Range"
			-- short_ui_name = "Range"
			-- shortest_ui_name = "Rnge"
            -- ui_selector_text = "  0"
			-- ui_selector_text = "  1"
            -- ui_selector_text = "  2"
            -- ui_selector_text = "  3"
            -- ui_selector_text = "  4"
            -- ui_selector_text = "  5"
            -- ui_selector_text = "  6"
            -- ui_selector_text = "  7"
            -- ui_selector_text = "  8"
            -- ui_selector_text = "  9"
            -- ui_selector_text = " 10"
            -- ui_selector_text = " 11"
            -- ui_selector_text = " 12"
            -- ui_selector_text = " 13"
            -- ui_selector_text = " 14"
            -- ui_selector_text = " 15"
            -- ui_selector_text = " 16"
            -- ui_selector_text = " 17"
            -- ui_selector_text = " 18"
            -- ui_selector_text = " 19"
            -- ui_selector_text = " 20"
            -- ui_selector_text = " 21"
            -- ui_selector_text = " 22"
            -- ui_selector_text = " 23"
            -- ui_selector_text = " 24"
            -- default = 2
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Performance/Bend_Display",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_pitch_wheel_range",
			gesture_function="recognize_gesture_pitch_wheel_range",
			values={
				"/custom_properties/pitch_wheel_range",
			},
			-- ui_text = "Change Pitch Wheel Range"
        },
		--jbox.number{
			-- value = "/custom_properties/polyphony",
			-- ui_name = "Polyphony"
			-- short_ui_name = "Poly"
			-- shortest_ui_name = "Poly"
			-- ui_selector_text = "  1"
            -- ui_selector_text = "  2"
            -- ui_selector_text = "  3"
            -- ui_selector_text = "  4"
            -- ui_selector_text = "  5"
            -- ui_selector_text = "  6"
            -- ui_selector_text = "  7"
            -- ui_selector_text = "  8"
            -- ui_selector_text = "  9"
            -- ui_selector_text = " 10"
            -- ui_selector_text = " 11"
            -- ui_selector_text = " 12"
            -- default = 7
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Performance/Poly_Display",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_polyphony",
			gesture_function="recognize_gesture_polyphony",
			values={
				"/custom_properties/polyphony",
			},
			-- ui_text = "Change Polyphony"
        },
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Performance/Keyboard_Mode",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 2.3,
			inset2 = 2.3,
			handle_size_mm = 5.0,
			value = "/custom_properties/legato",
			-- ui_name = "Keyboard Mode"
			-- short_ui_name = "Key Mode"
			-- shortest_ui_name = "KeyM"
			-- ui_selector_text = "Retrig"
			-- ui_selector_text = "Legato"
			-- midi_cc = remote_only
		},
		-- Portamento
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Portamento/Amount",
			    boundaries={left=-9, right=9, bottom=-9, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/portamento_amount",
		    -- ui_name = "Portamento"
		    -- short_ui_name = "Por Amt"
		    -- shortest_ui_name = "PA"
			-- min = 0
			-- max = 100
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
			-- units = "%"
	    },
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Portamento/On_Mode",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 2.3,
			inset2 = 2.3,
			handle_size_mm = 5.0,
			value = "/custom_properties/portamento_mode",
			-- ui_name = "Portamento Mode"
			-- short_ui_name = "Por Mode"
			-- shortest_ui_name = "PM"
			-- ui_selector_text = "Auto"
			-- ui_selector_text = "On"
			-- default = 1
			-- midi_cc = remote_only
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Portamento/Glide_Mode",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 2.3,
			inset2 = 2.3,
			handle_size_mm = 5.0,
			value = "/custom_properties/portamento_glide_mode",
			-- ui_name = "Glide Mode"
			-- short_ui_name = "Gld Mode"
			-- shortest_ui_name = "GM"
			-- ui_selector_text = "Gliss"
			-- ui_selector_text = "Glide"
			-- default = 1
			-- midi_cc = remote_only
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Portamento/Time_Mode",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 2.3,
			inset2 = 2.3,
			handle_size_mm = 5.0,
			value = "/custom_properties/portamento_time_mode",
			-- ui_name = "Time Mode"
			-- short_ui_name = "Tim Mode"
			-- shortest_ui_name = "RM"
			-- ui_selector_text = "Pitch"
			-- ui_selector_text = "Time"
			-- midi_cc = remote_only
		},
		-- Volume
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Volume",
			    boundaries={left=-15, right=15, bottom=-17, top=15},
			    hit_boundaries={left=-15, right=15, bottom=-15, top=15},
		    },
		    value = "/custom_properties/volume",
		    -- ui_name = "Volume"
		    -- short_ui_name = "Volume"
		    -- shortest_ui_name = "Vol"
		    -- data_to_gui = 20*math.log10(math.pow(data_value, 3))
		    -- gui_to_data = math.pow(math.pow(10, (gui_value/20)), 1/3)
			-- value_gen = none
			-- decimals = 1
			-- default = 0.7
			-- units = "dB"
			-- iir = 0.012
	    },
		--jbox.number{
			-- value="/custom_properties/waveform_1",
			-- ui_name = "Waveform 1"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_2",
			-- ui_name = "Waveform 2"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_3",
			-- ui_name = "Waveform 3"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_4",
			-- ui_name = "Waveform 4"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_5",
			-- ui_name = "Waveform 5"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_6",
			-- ui_name = "Waveform 6"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_7",
			-- ui_name = "Waveform 7"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_8",
			-- ui_name = "Waveform 8"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_9",
			-- ui_name = "Waveform 9"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_10",
			-- ui_name = "Waveform 10"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_11",
			-- ui_name = "Waveform 11"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_12",
			-- ui_name = "Waveform 12"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_13",
			-- ui_name = "Waveform 13"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_14",
			-- ui_name = "Waveform 14"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_15",
			-- ui_name = "Waveform 15"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_16",
			-- ui_name = "Waveform 16"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_17",
			-- ui_name = "Waveform 17"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_18",
			-- ui_name = "Waveform 18"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_19",
			-- ui_name = "Waveform 19"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_20",
			-- ui_name = "Waveform 20"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_21",
			-- ui_name = "Waveform 21"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_22",
			-- ui_name = "Waveform 22"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_23",
			-- ui_name = "Waveform 23"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_24",
			-- ui_name = "Waveform 24"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_25",
			-- ui_name = "Waveform 25"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_26",
			-- ui_name = "Waveform 26"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_27",
			-- ui_name = "Waveform 27"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_28",
			-- ui_name = "Waveform 28"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_29",
			-- ui_name = "Waveform 29"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_30",
			-- ui_name = "Waveform 30"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_31",
			-- ui_name = "Waveform 31"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_32",
			-- ui_name = "Waveform 32"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_33",
			-- ui_name = "Waveform 33"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_34",
			-- ui_name = "Waveform 34"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_35",
			-- ui_name = "Waveform 35"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_36",
			-- ui_name = "Waveform 36"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_37",
			-- ui_name = "Waveform 37"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_38",
			-- ui_name = "Waveform 38"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_39",
			-- ui_name = "Waveform 39"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_40",
			-- ui_name = "Waveform 40"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_41",
			-- ui_name = "Waveform 41"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_42",
			-- ui_name = "Waveform 42"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_43",
			-- ui_name = "Waveform 43"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_44",
			-- ui_name = "Waveform 44"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_45",
			-- ui_name = "Waveform 45"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_46",
			-- ui_name = "Waveform 46"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_47",
			-- ui_name = "Waveform 47"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_48",
			-- ui_name = "Waveform 48"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_49",
			-- ui_name = "Waveform 49"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_50",
			-- ui_name = "Waveform 50"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_51",
			-- ui_name = "Waveform 51"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_52",
			-- ui_name = "Waveform 52"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_53",
			-- ui_name = "Waveform 53"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_54",
			-- ui_name = "Waveform 54"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_55",
			-- ui_name = "Waveform 55"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/waveform_56",
			-- ui_name = "Waveform 56"
			-- rt_owner = true
		--},
		-- ui_group = "Sequencers"
		--jbox.number{
            -- value = "/custom_properties/note_seq_mode"
            -- ui_name = "Note Sequencer Mode"
			-- short_ui_name = "Seq Mode"
			-- shortest_ui_name = "SMd"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Rep"
			-- ui_selector_text = "Step"
			-- ui_selector_text = "Shot"
			-- ui_selector_text = "Mod"
			-- ui_selector_text = "Run"
        --},
		--jbox.number{
            -- value = "/custom_properties/note_seq_rate"
            -- ui_name = "Note Sequencer Rate"
			-- short_ui_name = "Seq Rate"
			-- shortest_ui_name = "SRt"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- default = 7
        --},
		--jbox.number{
            -- value = "/custom_properties/note_seq_swing"
            -- ui_name = "Note Sequencer Swing"
			-- short_ui_name = "Seq Swng"
			-- shortest_ui_name = "SSw"
			-- min = 25
			-- max = 75
			-- default = 50
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/note_seq_direction"
            -- ui_name = "Note Sequencer Direction"
			-- short_ui_name = "Seq Dir"
			-- shortest_ui_name = "SDir"
            -- ui_selector_text = "For"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Pend 1"
			-- ui_selector_text = "Pend 2"
			-- ui_selector_text = "Rand"
        --},
		--jbox.number{
            -- value = "/custom_properties/note_seq_select"
            -- ui_name = "Note Sequencer Steps Range"
			-- short_ui_name = "Seq SR"
			-- shortest_ui_name = "SSR"
            -- ui_selector_text = "1-8"
			-- ui_selector_text = "9-16"
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/note_seq_num_steps"
            -- ui_name = "Note Sequencer Number of Steps"
			-- short_ui_name = "Seq NOS"
			-- shortest_ui_name = "SNS"
            -- min = 1
			-- max = 16
			-- stepped = true
			-- default = 4
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/note_seq_cur_step"
            -- ui_name = "Note Sequencer Current Step"
            -- min = 1
			-- max = 17
			-- default = 17
			-- stepped = true
			-- rt_owner = true
        --},
		--jbox.string{
            -- value = "/custom_properties/note_seq_notes"
            -- ui_name = "Note Sequencer Notes"
            -- default = "84100000841000008410000084100000841000008410000084100000841000008410000084100000841000008410000084100000841000008410000084100000"
			-- callback = note_seq_string_change
		--},
		--jbox.string{
            -- value = "/custom_properties/note_seq_gates"
            -- ui_name = "Note Sequencer Gates"
            -- default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000"
			-- callback = note_seq_string_change
		--},
		--jbox.string{
            -- value = "/custom_properties/note_seq_velocities"
            -- ui_name = "Note Sequencer Velocities"
            -- default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000"
			-- callback = note_seq_string_change
		--},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_mode"
            -- ui_name = "CC Sequencer Mode"
			-- short_ui_name = "CC Mode"
			-- shortest_ui_name = "CCM"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Mono"
			-- ui_selector_text = "Poly"
			-- ui_selector_text = "Step"
			-- ui_selector_text = "Shot"
			-- ui_selector_text = "LFO"
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_rate"
            -- ui_name = "CC Sequencer Rate"
			-- short_ui_name = "CC Rate"
			-- shortest_ui_name = "CCR"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- default = 7
        --},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_swing"
            -- ui_name = "CC Sequencer Swing"
			-- short_ui_name = "CC Swing"
			-- shortest_ui_name = "CCSw"
			-- min = 25
			-- max = 75
			-- default = 50
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_direction"
            -- ui_name = "CC Sequencer Direction"
			-- short_ui_name = "CC Dir"
			-- shortest_ui_name = "CCD"
            -- ui_selector_text = "For"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Pend 1"
			-- ui_selector_text = "Pend 2"
			-- ui_selector_text = "Rand"
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_select"
            -- ui_name = "CC Sequencer Steps Range"
			-- short_ui_name = "CC SR"
			-- shortest_ui_name = "CCSR"
            -- ui_selector_text = "1-8"
			-- ui_selector_text = "9-16"
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_num_steps"
            -- ui_name = "CC Sequencer Number of Steps"
			-- short_ui_name = "CC NOS"
			-- shortest_ui_name = "CCNS"
            -- min = 1
			-- max = 16
			-- stepped = true
			-- default = 4
			-- midi_cc = remote_only
        --},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_cur_step"
            -- ui_name = "CC Sequencer Current Step"
            -- min = 1
			-- max = 17
			-- default = 17
			-- stepped = true
			-- rt_owner = true
        --},
		--jbox.string{
            -- value = "/custom_properties/cc_seq_cc1"
            -- ui_name = "CC Sequencer CC 1"
            -- default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000"
			-- callback = cc_seq_string_change
		--},
		--jbox.string{
            -- value = "/custom_properties/cc_seq_cc2"
            -- ui_name = "CC Sequencer CC 2"
            -- default = "7e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e0000007e000000"
			-- callback = cc_seq_string_change
		--},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_cc1_lag"
            -- ui_name = "CC Sequencer CC 1 Lag"
			-- short_ui_name = "CC 1 Lag"
			-- shortest_ui_name = "CC1L"
            -- min = 0
			-- max = 250
			-- default = 0
        --},
		--jbox.number{
            -- value = "/custom_properties/cc_seq_cc2_lag"
            -- ui_name = "CC Sequencer CC 2 Lag"
			-- short_ui_name = "CC 2 Lag"
			-- shortest_ui_name = "CC2L"
            -- min = 0
			-- max = 250
			-- default = 0
        --},
		-- ui_group = "Oscillators"
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Waveform/Waveform_Selection",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_osc_select",
			gesture_function="recognize_gesture_osc_select",
			values={
				"/custom_properties/osc_select",
				"/device_host/sample_context",
			},
			-- ui_text = "Change OSC Selection"
        },
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Oscillators/Osc_1_Button",
			},
			value = "/custom_properties/osc_select",
			index = 0,
			-- min = 0
			-- max = 3
			-- ui_name = "OSC Selection"
            -- short_ui_name = "Osc Sel"
            -- shortest_ui_name = "OSel"
            -- midi_cc = remote_only
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Oscillators/Osc_2_Button",
			},
			value = "/custom_properties/osc_select",
			index = 1,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Oscillators/Osc_3_Button",
			},
			value = "/custom_properties/osc_select",
			index = 2,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Oscillators/Osc_4_Button",
			},
			value = "/custom_properties/osc_select",
			index = 3,
		},
		jbox.value_display{
			graphics={
				main_node="/root/gui/Waveform/Waveform_Selection",
				boundaries={left=-36, right=36, bottom=-6, top=6},
			},
			text_style = "Small LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value_switch = "/custom_properties/osc_select",
			values = {
			    "/custom_properties/osc1_wavetable_select",
				-- ui_name = "OSC 1 Waveform"
				-- short_ui_name = "1 Wave"
				-- shortest_ui_name = "1W"
				-- default = 1001
				-- min = 1
				-- max = 1001
				-- stepped = true
				-- midi_cc = remote_only
				-- callback = wavetable_select_change
			    "/custom_properties/osc2_wavetable_select",
				-- ui_name = "OSC 2 Waveform"
				-- short_ui_name = "2 Wave"
				-- shortest_ui_name = "2W"
				-- default = 1001
				-- min = 1
				-- max = 1001
				-- stepped = true
				-- midi_cc = remote_only
				-- callback = wavetable_select_change
			    "/custom_properties/osc3_wavetable_select",
				-- ui_name = "OSC 3 Waveform"
				-- short_ui_name = "3 Wave"
				-- shortest_ui_name = "3W"
				-- default = 1001
				-- min = 1
				-- max = 1001
				-- stepped = true
				-- midi_cc = remote_only
				-- callback = wavetable_select_change
			    "/custom_properties/osc4_wavetable_select",
				-- ui_name = "OSC 4 Waveform"
				-- short_ui_name = "4 Wave"
				-- shortest_ui_name = "4W"
				-- default = 1001
				-- min = 1
				-- max = 1001
				-- stepped = true
				-- midi_cc = remote_only
				-- callback = wavetable_select_change
            },
		},
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Waveform/Position",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_wavetable_position",
				-- ui_name = "OSC 1 Wavetable Position"
				-- short_ui_name = "1 Pos"
				-- shortest_ui_name = "1Pos"
				-- min = 1
				-- max = 256
				-- default = 129
				-- decimals = 0
				-- callback = osc1_waveform_change
				-- iir = 0.012
				"/custom_properties/osc2_wavetable_position",
				-- ui_name = "OSC 2 Wavetable Position"
				-- short_ui_name = "2 Pos"
				-- shortest_ui_name = "2Pos"
				-- min = 1
				-- max = 256
				-- default = 129
				-- decimals = 0
				-- callback = osc2_waveform_change
				-- iir = 0.012
				"/custom_properties/osc3_wavetable_position",
				-- ui_name = "OSC 3 Wavetable Position"
				-- short_ui_name = "3 Pos"
				-- shortest_ui_name = "3Pos"
				-- min = 1
				-- max = 256
				-- default = 129
				-- decimals = 0
				-- callback = osc3_waveform_change
				-- iir = 0.012
				"/custom_properties/osc4_wavetable_position",
				-- ui_name = "OSC 4 Wavetable Position"
				-- short_ui_name = "4 Pos"
				-- shortest_ui_name = "4Pos"
				-- min = 1
				-- max = 256
				-- default = 129
				-- decimals = 0
				-- callback = osc4_waveform_change
				-- iir = 0.012
			},
	    },
		-- Waveform Display
		--jbox.number{
            -- value = "/custom_properties/osc1_morph_select"
            -- ui_name = "OSC 1 Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade - 2 Frames"
			-- ui_selector_text = "Crossfade - 3 Frames"
			-- ui_selector_text = "Crossfade - 4 Frames"
			-- ui_selector_text = "Crossfade - 5 Frames"
			-- ui_selector_text = "Crossfade - 6 Frames"
			-- ui_selector_text = "Crossfade - 7 Frames"
			-- ui_selector_text = "Crossfade - 8 Frames"
			-- ui_selector_text = "Crossfade - 9 Frames"
			-- ui_selector_text = "Crossfade - All Frames"
			-- ui_selector_text = "Spectral Morph - 2 Frames"
			-- ui_selector_text = "Spectral Morph - 3 Frames"
			-- ui_selector_text = "Spectral Morph - 4 Frames"
			-- ui_selector_text = "Spectral Morph - 5 Frames"
			-- ui_selector_text = "Spectral Morph - 6 Frames"
			-- ui_selector_text = "Spectral Morph - 7 Frames"
			-- ui_selector_text = "Spectral Morph - 8 Frames"
			-- ui_selector_text = "Spectral Morph - 9 Frames"
			-- ui_selector_text = "Spectral Morph - All Frames"
			-- default = 0
			-- midi_cc = none
        --},
		--jbox.number{
            -- value = "/custom_properties/osc2_morph_select"
            -- ui_name = "OSC 2 Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade - 2 Frames"
			-- ui_selector_text = "Crossfade - 3 Frames"
			-- ui_selector_text = "Crossfade - 4 Frames"
			-- ui_selector_text = "Crossfade - 5 Frames"
			-- ui_selector_text = "Crossfade - 6 Frames"
			-- ui_selector_text = "Crossfade - 7 Frames"
			-- ui_selector_text = "Crossfade - 8 Frames"
			-- ui_selector_text = "Crossfade - 9 Frames"
			-- ui_selector_text = "Crossfade - All Frames"
			-- ui_selector_text = "Spectral Morph - 2 Frames"
			-- ui_selector_text = "Spectral Morph - 3 Frames"
			-- ui_selector_text = "Spectral Morph - 4 Frames"
			-- ui_selector_text = "Spectral Morph - 5 Frames"
			-- ui_selector_text = "Spectral Morph - 6 Frames"
			-- ui_selector_text = "Spectral Morph - 7 Frames"
			-- ui_selector_text = "Spectral Morph - 8 Frames"
			-- ui_selector_text = "Spectral Morph - 9 Frames"
			-- ui_selector_text = "Spectral Morph - All Frames"
			-- default = 0
			-- midi_cc = none
        --},
		--jbox.number{
            -- value = "/custom_properties/osc3_morph_select"
            -- ui_name = "OSC 3 Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade - 2 Frames"
			-- ui_selector_text = "Crossfade - 3 Frames"
			-- ui_selector_text = "Crossfade - 4 Frames"
			-- ui_selector_text = "Crossfade - 5 Frames"
			-- ui_selector_text = "Crossfade - 6 Frames"
			-- ui_selector_text = "Crossfade - 7 Frames"
			-- ui_selector_text = "Crossfade - 8 Frames"
			-- ui_selector_text = "Crossfade - 9 Frames"
			-- ui_selector_text = "Crossfade - All Frames"
			-- ui_selector_text = "Spectral Morph - 2 Frames"
			-- ui_selector_text = "Spectral Morph - 3 Frames"
			-- ui_selector_text = "Spectral Morph - 4 Frames"
			-- ui_selector_text = "Spectral Morph - 5 Frames"
			-- ui_selector_text = "Spectral Morph - 6 Frames"
			-- ui_selector_text = "Spectral Morph - 7 Frames"
			-- ui_selector_text = "Spectral Morph - 8 Frames"
			-- ui_selector_text = "Spectral Morph - 9 Frames"
			-- ui_selector_text = "Spectral Morph - All Frames"
			-- default = 0
			-- midi_cc = none
        --},
		--jbox.number{
            -- value = "/custom_properties/osc4_morph_select"
            -- ui_name = "OSC 4 Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade - 2 Frames"
			-- ui_selector_text = "Crossfade - 3 Frames"
			-- ui_selector_text = "Crossfade - 4 Frames"
			-- ui_selector_text = "Crossfade - 5 Frames"
			-- ui_selector_text = "Crossfade - 6 Frames"
			-- ui_selector_text = "Crossfade - 7 Frames"
			-- ui_selector_text = "Crossfade - 8 Frames"
			-- ui_selector_text = "Crossfade - 9 Frames"
			-- ui_selector_text = "Crossfade - All Frames"
			-- ui_selector_text = "Spectral Morph - 2 Frames"
			-- ui_selector_text = "Spectral Morph - 3 Frames"
			-- ui_selector_text = "Spectral Morph - 4 Frames"
			-- ui_selector_text = "Spectral Morph - 5 Frames"
			-- ui_selector_text = "Spectral Morph - 6 Frames"
			-- ui_selector_text = "Spectral Morph - 7 Frames"
			-- ui_selector_text = "Spectral Morph - 8 Frames"
			-- ui_selector_text = "Spectral Morph - 9 Frames"
			-- ui_selector_text = "Spectral Morph - All Frames"
			-- default = 0
			-- midi_cc = none
        --},
		--jbox.number{
            -- value = "/custom_properties/osc1_env_morph_select"
            -- ui_name = "OSC 1 Envelope Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade"
			-- ui_selector_text = "Spectral Morph"
			-- default = 1
			-- midi_cc = none
			-- callback = env_morph_select_change
        --},
		--jbox.number{
            -- value = "/custom_properties/osc2_env_morph_select"
            -- ui_name = "OSC 2 Envelope Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade"
			-- ui_selector_text = "Spectral Morph"
			-- default = 1
			-- midi_cc = none
			-- callback = env_morph_select_change
        --},
		--jbox.number{
            -- value = "/custom_properties/osc3_env_morph_select"
            -- ui_name = "OSC 3 Envelope Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade"
			-- ui_selector_text = "Spectral Morph"
			-- default = 1
			-- midi_cc = none
			-- callback = env_morph_select_change
        --},
		--jbox.number{
            -- value = "/custom_properties/osc4_env_morph_select"
            -- ui_name = "OSC 4 Envelope Morph Selection"
            -- ui_selector_text = "Off"
			-- ui_selector_text = "Crossfade"
			-- ui_selector_text = "Spectral Morph"
			-- default = 1
			-- midi_cc = none
			-- callback = env_morph_select_change
        --},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Waveform/Waveform_Display/Waveform_Display/Display/Display/Pixels",
			},
			display_width_pixels = 112,
			display_height_pixels = 53,
			draw_function="display_waveform",
			gesture_function="recognize_gesture_waveform",
			values={
				"/custom_properties/osc_select",
				"/device_host/sample_context",
				"/custom_properties/osc1_morph_select",
				"/custom_properties/osc2_morph_select",
				"/custom_properties/osc3_morph_select",
				"/custom_properties/osc4_morph_select",
				"/custom_properties/osc1_env_morph_select",
				"/custom_properties/osc2_env_morph_select",
				"/custom_properties/osc3_env_morph_select",
				"/custom_properties/osc4_env_morph_select",
				"/custom_properties/osc1_wavetable_position",
				"/custom_properties/osc2_wavetable_position",
				"/custom_properties/osc3_wavetable_position",
				"/custom_properties/osc4_wavetable_position",
				"/custom_properties/osc1_wavetable_select",
				"/custom_properties/osc2_wavetable_select",
				"/custom_properties/osc3_wavetable_select",
				"/custom_properties/osc4_wavetable_select",
				"/user_samples/0/item",
				"/user_samples/1/item",
				"/user_samples/2/item",
				"/user_samples/3/item",
				"/custom_properties/waveform_1",
				"/custom_properties/waveform_2", -- no_gen
				"/custom_properties/waveform_3",
				"/custom_properties/waveform_4",
				"/custom_properties/waveform_5",
				"/custom_properties/waveform_6",
				"/custom_properties/waveform_7",
				"/custom_properties/waveform_8",
				"/custom_properties/waveform_9",
				"/custom_properties/waveform_10",
				"/custom_properties/waveform_11",
				"/custom_properties/waveform_12",
				"/custom_properties/waveform_13",
				"/custom_properties/waveform_14",
				"/custom_properties/waveform_15",
				"/custom_properties/waveform_16",
				"/custom_properties/waveform_17",
				"/custom_properties/waveform_18",
				"/custom_properties/waveform_19",
				"/custom_properties/waveform_20",
				"/custom_properties/waveform_21",
				"/custom_properties/waveform_22",
				"/custom_properties/waveform_23",
				"/custom_properties/waveform_24",
				"/custom_properties/waveform_25",
				"/custom_properties/waveform_26",
				"/custom_properties/waveform_27",
				"/custom_properties/waveform_28",
				"/custom_properties/waveform_29",
				"/custom_properties/waveform_30",
				"/custom_properties/waveform_31",
				"/custom_properties/waveform_32",
				"/custom_properties/waveform_33",
				"/custom_properties/waveform_34",
				"/custom_properties/waveform_35",
				"/custom_properties/waveform_36",
				"/custom_properties/waveform_37",
				"/custom_properties/waveform_38",
				"/custom_properties/waveform_39",
				"/custom_properties/waveform_40",
				"/custom_properties/waveform_41",
				"/custom_properties/waveform_42",
				"/custom_properties/waveform_43",
				"/custom_properties/waveform_44",
				"/custom_properties/waveform_45",
				"/custom_properties/waveform_46",
				"/custom_properties/waveform_47",
				"/custom_properties/waveform_48",
				"/custom_properties/waveform_49",
				"/custom_properties/waveform_50",
				"/custom_properties/waveform_51",
				"/custom_properties/waveform_52",
				"/custom_properties/waveform_53",
				"/custom_properties/waveform_54",
				"/custom_properties/waveform_55",
				"/custom_properties/waveform_56",
			},
			-- ui_text = "Change OSC 1 Wavetable Selection"
			-- ui_text = "Change OSC 2 Wavetable Selection"
			-- ui_text = "Change OSC 3 Wavetable Selection"
			-- ui_text = "Change OSC 4 Wavetable Selection"
			-- ui_text = "Change OSC 1 Morph Selection"
			-- ui_text = "Change OSC 2 Morph Selection"
			-- ui_text = "Change OSC 3 Morph Selection"
			-- ui_text = "Change OSC 4 Morph Selection"
			-- ui_text = "Change OSC 1 Position"
			-- ui_text = "Change OSC 2 Position"
			-- ui_text = "Change OSC 3 Position"
			-- ui_text = "Change OSC 4 Position"
        },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Waveform/Random",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_random",
				-- ui_name = "OSC 1 Random Phase"
				-- short_ui_name = "1 Random"
				-- shortest_ui_name = "1Rnd"
			    -- min = 0
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				"/custom_properties/osc2_random",
				-- ui_name = "OSC 2 Random Phase"
				-- short_ui_name = "2 Random"
				-- shortest_ui_name = "2Rnd"
			    -- min = 0
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				"/custom_properties/osc3_random",
				-- ui_name = "OSC 3 Random Phase"
				-- short_ui_name = "3 Random"
				-- shortest_ui_name = "3Rnd"
			    -- min = 0
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				"/custom_properties/osc4_random",
				-- ui_name = "OSC 4 Random Phase"
				-- short_ui_name = "4 Random"
				-- shortest_ui_name = "4Rnd"
			    -- min = 0
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
			},
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Waveform/Noise",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_noise",
				-- ui_name = "OSC 1 Noise Amount"
				-- short_ui_name = "1 Noise"
				-- shortest_ui_name = "1Noi"
			    -- min = 0
			    -- max = 100
				-- units = "%"
			    -- decimals = 1
                -- default = 0
				-- iir = 0.012
				"/custom_properties/osc2_noise",
				-- ui_name = "OSC 2 Noise Amount"
				-- short_ui_name = "2 Noise"
				-- shortest_ui_name = "2Noi"
			    -- min = 0
			    -- max = 100
				-- units = "%"
			    -- decimals = 1
                -- default = 0
				-- iir = 0.012
				"/custom_properties/osc3_noise",
				-- ui_name = "OSC 3 Noise Amount"
				-- short_ui_name = "3 Noise"
				-- shortest_ui_name = "3Noi"
			    -- min = 0
			    -- max = 100
				-- units = "%"
			    -- decimals = 1
                -- default = 0
				-- iir = 0.012
				"/custom_properties/osc4_noise",
				-- ui_name = "OSC 4 Noise Amount"
				-- short_ui_name = "4 Noise"
				-- shortest_ui_name = "4Noi"
			    -- min = 0
			    -- max = 100
				-- units = "%"
			    -- decimals = 1
                -- default = 0
				-- iir = 0.012
			},
	    },
		--jbox.number{
			-- value = "/custom_properties/osc1_mod1_select",
			-- ui_name = "OSC 1 Mod 1 Selection"
			-- short_ui_name = "1 Mod1 S"
			-- shortest_ui_name = "1M1S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc1_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc2_mod1_select",
			-- ui_name = "OSC 2 Mod 1 Selection"
			-- short_ui_name = "2 Mod1 S"
			-- shortest_ui_name = "2M1S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc2_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc3_mod1_select",
			-- ui_name = "OSC 3 Mod 1 Selection"
			-- short_ui_name = "3 Mod1 S"
			-- shortest_ui_name = "3M1S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc3_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc4_mod1_select",
			-- ui_name = "OSC 4 Mod 1 Selection"
			-- short_ui_name = "4 Mod1 S"
			-- shortest_ui_name = "4M1S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc4_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc1_mod2_select",
			-- ui_name = "OSC 1 Mod 2 Selection"
			-- short_ui_name = "1 Mod2 S"
			-- shortest_ui_name = "1M2S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc1_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc2_mod2_select",
			-- ui_name = "OSC 2 Mod 2 Selection"
			-- short_ui_name = "2 Mod2 S"
			-- shortest_ui_name = "2M2S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc2_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc3_mod2_select",
			-- ui_name = "OSC 3 Mod 2 Selection"
			-- short_ui_name = "3 Mod2 S"
			-- shortest_ui_name = "3M2S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc3_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc4_mod2_select",
			-- ui_name = "OSC 4 Mod 2 Selection"
			-- short_ui_name = "4 Mod2 S"
			-- shortest_ui_name = "4M2S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- default = 0
			-- callback = osc4_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc1_mod3_select",
			-- ui_name = "OSC 1 Mod 3 Selection"
			-- short_ui_name = "1 Mod3 S"
			-- shortest_ui_name = "1M3S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- ui_selector_text = "Pluck"
			-- ui_selector_text = "FM-1"
			-- ui_selector_text = "FM-2"
			-- ui_selector_text = "FM-3"
			-- ui_selector_text = "FM-4"
			-- ui_selector_text = "RM-1"
			-- ui_selector_text = "RM-2"
			-- ui_selector_text = "RM-3"
			-- ui_selector_text = "RM-4"
			-- default = 0
			-- callback = osc1_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc2_mod3_select",
			-- ui_name = "OSC 2 Mod 3 Selection"
			-- short_ui_name = "2 Mod3 S"
			-- shortest_ui_name = "2M3S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- ui_selector_text = "Pluck"
			-- ui_selector_text = "FM-1"
			-- ui_selector_text = "FM-2"
			-- ui_selector_text = "FM-3"
			-- ui_selector_text = "FM-4"
			-- ui_selector_text = "RM-1"
			-- ui_selector_text = "RM-2"
			-- ui_selector_text = "RM-3"
			-- ui_selector_text = "RM-4"
			-- default = 0
			-- callback = osc2_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc3_mod3_select",
			-- ui_name = "OSC 3 Mod 3 Selection"
			-- short_ui_name = "3 Mod3 S"
			-- shortest_ui_name = "3M3S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- ui_selector_text = "Pluck"
			-- ui_selector_text = "FM-1"
			-- ui_selector_text = "FM-2"
			-- ui_selector_text = "FM-3"
			-- ui_selector_text = "FM-4"
			-- ui_selector_text = "RM-1"
			-- ui_selector_text = "RM-2"
			-- ui_selector_text = "RM-3"
			-- ui_selector_text = "RM-4"
			-- default = 0
			-- callback = osc3_mod_select_change
		--}
		--jbox.number{
			-- value = "/custom_properties/osc4_mod3_select",
			-- ui_name = "OSC 4 Mod 3 Selection"
			-- short_ui_name = "4 Mod3 S"
			-- shortest_ui_name = "4M3S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "FM"
			-- ui_selector_text = "PD"
			-- ui_selector_text = "RM"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Inv"
			-- ui_selector_text = "Rev"
			-- ui_selector_text = "Dec"
			-- ui_selector_text = "Quan"
			-- ui_selector_text = "Clip"
			-- ui_selector_text = "Fold"
			-- ui_selector_text = "Sat"
			-- ui_selector_text = "Pinch"
			-- ui_selector_text = "Gate"
			-- ui_selector_text = "Juno"
			-- ui_selector_text = "Mirror"
			-- ui_selector_text = "Zoom"
			-- ui_selector_text = "Wrap"
			-- ui_selector_text = "LP"
			-- ui_selector_text = "HP"
			-- ui_selector_text = "Phase"
			-- ui_selector_text = "In"
			-- ui_selector_text = "Out"
			-- ui_selector_text = "Sine"
			-- ui_selector_text = "Even"
			-- ui_selector_text = "Odd"
			-- ui_selector_text = "Pluck"
			-- ui_selector_text = "FM-1"
			-- ui_selector_text = "FM-2"
			-- ui_selector_text = "FM-3"
			-- ui_selector_text = "FM-4"
			-- ui_selector_text = "RM-1"
			-- ui_selector_text = "RM-2"
			-- ui_selector_text = "RM-3"
			-- ui_selector_text = "RM-4"
			-- default = 0
			-- callback = osc4_mod_select_change
		--}
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod/Mod_1_Selection",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_mod1_select",
			gesture_function="recognize_gesture_mod1_select",
			values={
				"/custom_properties/osc_select",
				"/custom_properties/osc1_mod1_select",
				"/custom_properties/osc2_mod1_select",
				"/custom_properties/osc3_mod1_select",
				"/custom_properties/osc4_mod1_select",
			},
			-- ui_text = "Change OSC 1 Mod 1 Selection"
			-- ui_text = "Change OSC 2 Mod 1 Selection"
			-- ui_text = "Change OSC 3 Mod 1 Selection"
			-- ui_text = "Change OSC 4 Mod 1 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod/Mod_2_Selection",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_mod2_select",
			gesture_function="recognize_gesture_mod2_select",
			values={
				"/custom_properties/osc_select",
				"/custom_properties/osc1_mod2_select",
				"/custom_properties/osc2_mod2_select",
				"/custom_properties/osc3_mod2_select",
				"/custom_properties/osc4_mod2_select",
			},
			-- ui_text = "Change OSC 1 Mod 2 Selection"
			-- ui_text = "Change OSC 2 Mod 2 Selection"
			-- ui_text = "Change OSC 3 Mod 2 Selection"
			-- ui_text = "Change OSC 4 Mod 2 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod/Mod_3_Selection",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_mod3_select",
			gesture_function="recognize_gesture_mod3_select",
			values={
				"/custom_properties/osc_select",
				"/custom_properties/osc1_mod3_select",
				"/custom_properties/osc2_mod3_select",
				"/custom_properties/osc3_mod3_select",
				"/custom_properties/osc4_mod3_select",
			},
			-- ui_text = "Change OSC 1 Mod 3 Selection"
			-- ui_text = "Change OSC 2 Mod 3 Selection"
			-- ui_text = "Change OSC 3 Mod 3 Selection"
			-- ui_text = "Change OSC 4 Mod 3 Selection"
        },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Mod/Mod_1_Amount",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_mod1_amount",
				-- ui_name = "OSC 1 Mod 1 Amount"
				-- short_ui_name = "1 Mod1 A"
				-- shortest_ui_name = "1M1A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc1_waveform_change
				-- iir = 0.012
				"/custom_properties/osc2_mod1_amount",
				-- ui_name = "OSC 2 Mod 1 Amount"
				-- short_ui_name = "2 Mod1 A"
				-- shortest_ui_name = "2M1A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc2_waveform_change
				-- iir = 0.012
				"/custom_properties/osc3_mod1_amount",
				-- ui_name = "OSC 3 Mod 1 Amount"
				-- short_ui_name = "3 Mod1 A"
				-- shortest_ui_name = "3M1A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc3_waveform_change
				-- iir = 0.012
				"/custom_properties/osc4_mod1_amount",
				-- ui_name = "OSC 4 Mod 1 Amount"
				-- short_ui_name = "4 Mod1 A"
				-- shortest_ui_name = "4M1A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc4_waveform_change
				-- iir = 0.012
			},
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Mod/Mod_2_Amount",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_mod2_amount",
				-- ui_name = "OSC 1 Mod 2 Amount"
				-- short_ui_name = "1 Mod2 A"
				-- shortest_ui_name = "1M2A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc1_waveform_change
				-- iir = 0.012
				"/custom_properties/osc2_mod2_amount",
				-- ui_name = "OSC 2 Mod 2 Amount"
				-- short_ui_name = "2 Mod2 A"
				-- shortest_ui_name = "2M2A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc2_waveform_change
				-- iir = 0.012
				"/custom_properties/osc3_mod2_amount",
				-- ui_name = "OSC 3 Mod 2 Amount"
				-- short_ui_name = "3 Mod2 A"
				-- shortest_ui_name = "3M2A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc3_waveform_change
				-- iir = 0.012
				"/custom_properties/osc4_mod2_amount",
				-- ui_name = "OSC 4 Mod 2 Amount"
				-- short_ui_name = "4 Mod2 A"
				-- shortest_ui_name = "4M2A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc4_waveform_change
				-- iir = 0.012
			},
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Mod/Mod_3_Amount",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_mod3_amount",
				-- ui_name = "OSC 1 Mod 3 Amount"
				-- short_ui_name = "1 Mod3 A"
				-- shortest_ui_name = "1M3A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc1_waveform_change
				-- iir = 0.012
				"/custom_properties/osc2_mod3_amount",
				-- ui_name = "OSC 2 Mod 3 Amount"
				-- short_ui_name = "2 Mod3 A"
				-- shortest_ui_name = "2M2A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc2_waveform_change
				-- iir = 0.012
				"/custom_properties/osc3_mod3_amount",
				-- ui_name = "OSC 3 Mod 3 Amount"
				-- short_ui_name = "3 Mod3 A"
				-- shortest_ui_name = "3M3A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc3_waveform_change
				-- iir = 0.012
				"/custom_properties/osc4_mod3_amount",
				-- ui_name = "OSC 4 Mod 3 Amount"
				-- short_ui_name = "4 Mod3 A"
				-- shortest_ui_name = "4M3A"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- callback = osc4_waveform_change
				-- iir = 0.012
			},
	    },
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Mod/Mod_1_Post",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 2.3,
			inset2 = 2.3,
			handle_size_mm = 5.0,
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_mod1_post",
				-- ui_name = "OSC 1 Mod 1 Routing"
				-- short_ui_name = "1 Mod1 P"
				-- shortest_ui_name = "1M1P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc1_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc2_mod1_post",
				-- ui_name = "OSC 2 Mod 1 Routing"
				-- short_ui_name = "2 Mod1 P"
				-- shortest_ui_name = "2M1P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc2_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc3_mod1_post",
				-- ui_name = "OSC 3 Mod 1 Routing"
				-- short_ui_name = "3 Mod1 P"
				-- shortest_ui_name = "3M1P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc3_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc4_mod1_post",
				-- ui_name = "OSC 4 Mod 1 Routing"
				-- short_ui_name = "4 Mod1 P"
				-- shortest_ui_name = "4M1P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc4_waveform_change
				-- midi_cc = remote_only
			},
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Mod/Mod_2_Post",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 2.3,
			inset2 = 2.3,
			handle_size_mm = 5.0,
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_mod2_post",
				-- ui_name = "OSC 1 Mod 2 Routing"
				-- short_ui_name = "1 Mod2 P"
				-- shortest_ui_name = "1M2P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc1_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc2_mod2_post",
				-- ui_name = "OSC 2 Mod 2 Routing"
				-- short_ui_name = "2 Mod2 P"
				-- shortest_ui_name = "2M2P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc2_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc3_mod2_post",
				-- ui_name = "OSC 3 Mod 2 Routing"
				-- short_ui_name = "3 Mod2 P"
				-- shortest_ui_name = "3M2P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc3_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc4_mod2_post",
				-- ui_name = "OSC 4 Mod 2 Routing"
				-- short_ui_name = "4 Mod2 P"
				-- shortest_ui_name = "4M2P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc4_waveform_change
				-- midi_cc = remote_only
			},
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Mod/Mod_3_Post",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 2.3,
			inset2 = 2.3,
			handle_size_mm = 5.0,
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_mod3_post",
				-- ui_name = "OSC 1 Mod 3 Routing"
				-- short_ui_name = "1 Mod3 P"
				-- shortest_ui_name = "1M3P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc1_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc2_mod3_post",
				-- ui_name = "OSC 2 Mod 3 Routing"
				-- short_ui_name = "2 Mod3 P"
				-- shortest_ui_name = "2M3P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc2_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc3_mod3_post",
				-- ui_name = "OSC 3 Mod 3 Routing"
				-- short_ui_name = "3 Mod3 P"
				-- shortest_ui_name = "3M3P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc3_waveform_change
				-- midi_cc = remote_only
				"/custom_properties/osc4_mod3_post",
				-- ui_name = "OSC 4 Mod 3 Routing"
				-- short_ui_name = "4 Mod3 P"
				-- shortest_ui_name = "4M3P"
				-- ui_selector_text = "Pre Harmonics"
				-- ui_selector_text = "Post Harmonics"
				-- default = 0
				-- callback = osc4_waveform_change
				-- midi_cc = remote_only
			},
		},
		--jbox.number{
            -- value = "/custom_properties/main_display_select"
            -- ui_name = "Main Display Page"
			-- short_ui_name = "MD Page"
			-- shortest_ui_name = "MDP"
            -- ui_selector_text = "Oscillator"
			-- ui_selector_text = "Note Sequencer"
			-- ui_selector_text = "CC Sequencer"
			-- ui_selector_text = "EQ"
			-- midi_cc = remote_only
        --},
        --jbox.string{
            -- value = "/custom_properties/osc_copy_buffer",
            -- ui_name = "Oscillator Copy Buffer",
            -- default = ""
			-- persistence = "none"
        --},
		--jbox.string{
            -- value = "/custom_properties/harmonics_copy_buffer",
            -- ui_name = "Oscillator Harmonics Copy Buffer",
            -- default = ""
			-- persistence = "none"
        --},
		--jbox.string{
            -- value = "/custom_properties/eq_copy_buffer",
            -- ui_name = "Oscillator EQ Copy Buffer",
            -- default = ""
			-- persistence = "none"
        --},
        --jbox.string{
            -- value = "/custom_properties/env_copy_buffer",
            -- ui_name = "Envelope Copy Buffer",
            -- default = ""
			-- persistence = "none"
        --},
        --jbox.string{
            -- value = "/custom_properties/editor_copy_buffer",
            -- ui_name = "Editor Copy Buffer",
            -- default = ""
			-- persistence = "none"
        --},
		--jbox.string{
            -- value = "/custom_properties/osc1_magnitudes"
            -- ui_name = "OSC 1 Magnitudes"
            -- default = "7f000000"
			-- callback = osc1_harmonics_change
        --},
        --jbox.string{
            -- value = "/custom_properties/osc1_phases"
            -- ui_name = "OSC 1 Phases"
            -- default = "00000000"
			-- callback = osc1_harmonics_change
        --},
		--jbox.string{
            -- value = "/custom_properties/osc2_magnitudes"
            -- ui_name = "OSC 2 Magnitudes"
            -- default = "7f000000"
			-- callback = osc2_harmonics_change
        --},
        --jbox.string{
            -- value = "/custom_properties/osc2_phases"
            -- ui_name = "OSC 2 Phases"
            -- default = "00000000"
			-- callback = osc2_harmonics_change
        --},
		--jbox.string{
            -- value = "/custom_properties/osc3_magnitudes"
            -- ui_name = "OSC 3 Magnitudes"
            -- default = "7f000000"
			-- callback = osc3_harmonics_change
        --},
        --jbox.string{
            -- value = "/custom_properties/osc3_phases"
            -- ui_name = "OSC 3 Phases"
            -- default = "00000000"
			-- callback = osc3_harmonics_change
        --},
		--jbox.string{
            -- value = "/custom_properties/osc4_magnitudes"
            -- ui_name = "OSC 4 Magnitudes"
            -- default = "7f000000"
			-- callback = osc4_harmonics_change
        --},
        --jbox.string{
            -- value = "/custom_properties/osc4_phases"
            -- ui_name = "OSC 4 Phases"
            -- default = "00000000"
			-- callback = osc4_harmonics_change
        --},
		--jbox.number{
		    -- value = "/custom_properties/osc1_kbd",
		    -- ui_name = "OSC 1 Keyboard Tracking"
		    -- short_ui_name = "1 Kbd"
		    -- shortest_ui_name = "1Kbd"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 100
			-- midi_cc = remote_only
	    --},
		--jbox.number{
		    -- value = "/custom_properties/osc2_kbd",
		    -- ui_name = "OSC 2 Keyboard Tracking"
		    -- short_ui_name = "2 Kbd"
		    -- shortest_ui_name = "2Kbd"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 100
			-- midi_cc = remote_only
	    --},
		--jbox.number{
		    -- value = "/custom_properties/osc3_kbd",
		    -- ui_name = "OSC 3 Keyboard Tracking"
		    -- short_ui_name = "3 Kbd"
		    -- shortest_ui_name = "3Kbd"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 100
			-- midi_cc = remote_only
	    --},
		--jbox.number{
		    -- value = "/custom_properties/osc4_kbd",
		    -- ui_name = "OSC 4 Keyboard Tracking"
		    -- short_ui_name = "4 Kbd"
		    -- shortest_ui_name = "4Kbd"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 100
			-- midi_cc = remote_only
	    --},
		--jbox.number{
		    -- value = "/custom_properties/osc1_drift",
		    -- ui_name = "OSC 1 Drift"
		    -- short_ui_name = "1 Drift"
		    -- shortest_ui_name = "1Dr"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- midi_cc = remote_only
	    --},
		--jbox.number{
		    -- value = "/custom_properties/osc2_drift",
		    -- ui_name = "OSC 2 Drift"
		    -- short_ui_name = "2 Drift"
		    -- shortest_ui_name = "2Dr"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- midi_cc = remote_only
	    --},
		--jbox.number{
		    -- value = "/custom_properties/osc3_drift",
		    -- ui_name = "OSC 3 Drift"
		    -- short_ui_name = "3 Drift"
		    -- shortest_ui_name = "3Dr"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- midi_cc = remote_only
	    --},
		--jbox.number{
		    -- value = "/custom_properties/osc4_drift",
		    -- ui_name = "OSC 4 Drift"
		    -- short_ui_name = "4 Drift"
		    -- shortest_ui_name = "4Dr"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- midi_cc = remote_only
	    --},
		--jbox.string{
            -- value = "/custom_properties/harmonics_updating_string"
            -- ui_name = "Harmonics Updating String"
            -- default = ""
            -- persistence = "none"
        --},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Tune/Octave",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
			},
			value_switch = "/custom_properties/osc_select",
			values = {
			    "/custom_properties/osc1_octave",
				-- ui_name = "OSC 1 Octave"
				-- short_ui_name = "1 Octave"
				-- shortest_ui_name = "1Oct"
				-- min = -3
				-- max = 3
				-- default = 0
				-- stepped = true
			    "/custom_properties/osc2_octave",
				-- ui_name = "OSC 2 Octave"
				-- short_ui_name = "2 Octave"
				-- shortest_ui_name = "2Oct"
				-- min = -3
				-- max = 3
				-- default = 0
				-- stepped = true
				"/custom_properties/osc3_octave",
				-- ui_name = "OSC 3 Octave"
				-- short_ui_name = "3 Octave"
				-- shortest_ui_name = "3Oct"
				-- min = -3
				-- max = 3
				-- default = 0
				-- stepped = true
				"/custom_properties/osc4_octave",
				-- ui_name = "OSC 4 Octave"
				-- short_ui_name = "4 Octave"
				-- shortest_ui_name = "4Oct"
				-- min = -3
				-- max = 3
				-- default = 0
				-- stepped = true
            },
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Tune/Semi",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
			},
			value_switch = "/custom_properties/osc_select",
			values = {
			    "/custom_properties/osc1_semi",
				-- ui_name = "OSC 1 Semitones"
				-- short_ui_name = "1 Semi"
				-- shortest_ui_name = "1Sem"
				-- min = -11
				-- max = 11
				-- default = 0
				-- stepped = true
			    "/custom_properties/osc2_semi",
				-- ui_name = "OSC 2 Semitones"
				-- short_ui_name = "2 Semi"
				-- shortest_ui_name = "2Sem"
				-- min = -11
				-- max = 11
				-- default = 0
				-- stepped = true
				"/custom_properties/osc3_semi",
				-- ui_name = "OSC 3 Semitones"
				-- short_ui_name = "3 Semi"
				-- shortest_ui_name = "3Sem"
				-- min = -11
				-- max = 11
				-- default = 0
				-- stepped = true
				"/custom_properties/osc4_semi",
				-- ui_name = "OSC 4 Semitones"
				-- short_ui_name = "4 Semi"
				-- shortest_ui_name = "4Sem"
				-- min = -11
				-- max = 11
				-- default = 0
				-- stepped = true
            },
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Tune/Fine",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
			},
			value_switch = "/custom_properties/osc_select",
			values = {
			    "/custom_properties/osc1_fine",
				-- ui_name = "OSC 1 Fine Tune"
				-- short_ui_name = "1 Fine"
				-- shortest_ui_name = "1Fin"
				-- min = -0.5
				-- max = 0.5
				-- default = 0
				-- decimals  = 2
			    "/custom_properties/osc2_fine",
				-- ui_name = "OSC 2 Fine Tune"
				-- short_ui_name = "2 Fine"
				-- shortest_ui_name = "2Fin"
				-- min = -0.5
				-- max = 0.5
				-- default = 0
				-- decimals  = 2
				"/custom_properties/osc3_fine",
				-- ui_name = "OSC 3 Fine Tune"
				-- short_ui_name = "3 Fine"
				-- shortest_ui_name = "3Fin"
				-- min = -0.5
				-- max = 0.5
				-- default = 0
				-- decimals  = 2
				"/custom_properties/osc4_fine",
				-- ui_name = "OSC 4 Fine Tune"
				-- short_ui_name = "4 Fine"
				-- shortest_ui_name = "4Fin"
				-- min = -0.5
				-- max = 0.5
				-- default = 0
				-- decimals  = 2
            },
		},
		--jbox.number{
			-- value = "/custom_properties/osc1_unison_tuning",
			-- ui_name = "OSC 1 Unison Tuning"
			-- short_ui_name = "1 Tuning"
			-- shortest_ui_name = "1Tun"
			-- ui_selector_text = "Cube"
			-- ui_selector_text = "Square"
			-- ui_selector_text = "Exp"
			-- ui_selector_text = "Linear"
			-- ui_selector_text = "Log"
			-- ui_selector_text = "Sqrt"
			-- ui_selector_text = "Fourth"
			-- ui_selector_text = "Fifth"
			-- ui_selector_text = "Oct Up"
			-- ui_selector_text = "Oct Up/Dn"
			-- default = 3
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/osc2_unison_tuning",
			-- ui_name = "OSC 2 Unison Tuning"
			-- short_ui_name = "2 Tuning"
			-- shortest_ui_name = "2Tun"
			-- ui_selector_text = "Cube"
			-- ui_selector_text = "Square"
			-- ui_selector_text = "Exp"
			-- ui_selector_text = "Linear"
			-- ui_selector_text = "Log"
			-- ui_selector_text = "Sqrt"
			-- ui_selector_text = "Fourth"
			-- ui_selector_text = "Fifth"
			-- ui_selector_text = "Oct Up"
			-- ui_selector_text = "Oct Up/Dn"
			-- default = 3
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/osc3_unison_tuning",
			-- ui_name = "OSC 3 Unison Tuning"
			-- short_ui_name = "3 Tuning"
			-- shortest_ui_name = "3Tun"
			-- ui_selector_text = "Cube"
			-- ui_selector_text = "Square"
			-- ui_selector_text = "Exp"
			-- ui_selector_text = "Linear"
			-- ui_selector_text = "Log"
			-- ui_selector_text = "Sqrt"
			-- ui_selector_text = "Fourth"
			-- ui_selector_text = "Fifth"
			-- ui_selector_text = "Oct Up"
			-- ui_selector_text = "Oct Up/Dn"
			-- default = 3
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/osc4_unison_tuning",
			-- ui_name = "OSC 4 Unison Tuning"
			-- short_ui_name = "4 Tuning"
			-- shortest_ui_name = "4Tun"
			-- ui_selector_text = "Cube"
			-- ui_selector_text = "Square"
			-- ui_selector_text = "Exp"
			-- ui_selector_text = "Linear"
			-- ui_selector_text = "Log"
			-- ui_selector_text = "Sqrt"
			-- ui_selector_text = "Fourth"
			-- ui_selector_text = "Fifth"
			-- ui_selector_text = "Oct Up"
			-- ui_selector_text = "Oct Up/Dn"
			-- default = 3
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Unison/Tuning",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_unison_tuning",
			gesture_function="recognize_gesture_unison_tuning",
			values={
				"/custom_properties/osc_select",
				"/custom_properties/osc1_unison_tuning",
				"/custom_properties/osc2_unison_tuning",
				"/custom_properties/osc3_unison_tuning",
				"/custom_properties/osc4_unison_tuning",
			},
			-- ui_text = "Change OSC 1 Unison Tuning"
			-- ui_text = "Change OSC 2 Unison Tuning"
			-- ui_text = "Change OSC 3 Unison Tuning"
			-- ui_text = "Change OSC 4 Unison Tuning"
        },
		--jbox.number{
			-- value = "/custom_properties/osc1_unison_density",
			-- ui_name = "OSC 1 Unison Density"
			-- short_ui_name = "1 Dense"
			-- shortest_ui_name = "1Den"
			-- min = 1
			-- max = 8
			-- stepped = true
		--},
		--jbox.number{
			-- value = "/custom_properties/osc2_unison_density",
			-- ui_name = "OSC 2 Unison Density"
			-- short_ui_name = "2 Dense"
			-- shortest_ui_name = "2Den"
			-- min = 1
			-- max = 8
			-- stepped = true
		--},
		--jbox.number{
			-- value = "/custom_properties/osc3_unison_density",
			-- ui_name = "OSC 3 Unison Density"
			-- short_ui_name = "3 Dense"
			-- shortest_ui_name = "3Den"
			-- min = 1
			-- max = 8
			-- stepped = true
		--},
		--jbox.number{
			-- value = "/custom_properties/osc4_unison_density",
			-- ui_name = "OSC 4 Unison Density"
			-- short_ui_name = "4 Dense"
			-- shortest_ui_name = "4Den"
			-- min = 1
			-- max = 8
			-- stepped = true
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Unison/Density",
			},
			display_width_pixels = 38,
			display_height_pixels = 18,
			draw_function="display_unison_density",
			gesture_function="recognize_gesture_unison_density",
			values={
				"/custom_properties/osc_select",
				"/custom_properties/osc1_unison_density",
				"/custom_properties/osc2_unison_density",
				"/custom_properties/osc3_unison_density",
				"/custom_properties/osc4_unison_density",
			},
			-- ui_text = "Change OSC 1 Unison Density"
			-- ui_text = "Change OSC 2 Unison Density"
			-- ui_text = "Change OSC 3 Unison Density"
			-- ui_text = "Change OSC 4 Unison Density"
        },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Unison/Blend",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_unison_blend",
				-- ui_name = "OSC 1 Unison Blend"
				-- short_ui_name = "1 Blend"
				-- shortest_ui_name = "1Bln"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- iir = 0.012
				"/custom_properties/osc2_unison_blend",
				-- ui_name = "OSC 2 Unison Blend"
				-- short_ui_name = "2 Blend"
				-- shortest_ui_name = "2Bln"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- iir = 0.012
				"/custom_properties/osc3_unison_blend",
				-- ui_name = "OSC 3 Unison Blend"
				-- short_ui_name = "3 Blend"
				-- shortest_ui_name = "3Bln"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- iir = 0.012
				"/custom_properties/osc4_unison_blend",
				-- ui_name = "OSC 4 Unison Blend"
				-- short_ui_name = "4 Blend"
				-- shortest_ui_name = "4Bln"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- iir = 0.012
			},
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Unison/Detune",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_unison_detune",
				-- ui_name = "OSC 1 Unison Detune"
				-- short_ui_name = "1 Det"
				-- shortest_ui_name = "1Det"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				"/custom_properties/osc2_unison_detune",
				-- ui_name = "OSC 2 Unison Detune"
				-- short_ui_name = "2 Det"
				-- shortest_ui_name = "2Det"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				"/custom_properties/osc3_unison_detune",
				-- ui_name = "OSC 3 Unison Detune"
				-- short_ui_name = "3 Det"
				-- shortest_ui_name = "3Det"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				"/custom_properties/osc4_unison_detune",
				-- ui_name = "OSC 4 Unison Detune"
				-- short_ui_name = "4 Det"
				-- shortest_ui_name = "4Det"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
			},
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Unison/Spread",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
			value_switch = "/custom_properties/osc_select",
			values = {
				"/custom_properties/osc1_unison_spread",
				-- ui_name = "OSC 1 Unison Spread"
				-- short_ui_name = "1 Spread"
				-- shortest_ui_name = "1Spr"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				"/custom_properties/osc2_unison_spread",
				-- ui_name = "OSC 2 Unison Spread"
				-- short_ui_name = "2 Spread"
				-- shortest_ui_name = "2Spr"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				"/custom_properties/osc3_unison_spread",
				-- ui_name = "OSC 3 Unison Spread"
				-- short_ui_name = "3 Spread"
				-- shortest_ui_name = "3Spr"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				"/custom_properties/osc4_unison_spread",
				-- ui_name = "OSC 4 Unison Spread"
				-- short_ui_name = "4 Spread"
				-- shortest_ui_name = "4Spr"
				-- min = 0
			    -- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
			},
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Pan/Osc_1_Pan",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc1_pan",
		    -- ui_name = "OSC 1 Pan"
		    -- short_ui_name = "1 Pan"
		    -- shortest_ui_name = "1Pan"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Pan/Osc_2_Pan",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc2_pan",
		    -- ui_name = "OSC 2 Pan"
		    -- short_ui_name = "2 Pan"
		    -- shortest_ui_name = "2Pan"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Pan/Osc_3_Pan",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc3_pan",
		    -- ui_name = "OSC 3 Pan"
		    -- short_ui_name = "3 Pan"
		    -- shortest_ui_name = "3Pan"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Pan/Osc_4_Pan",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc4_pan",
		    -- ui_name = "OSC 4 Pan"
		    -- short_ui_name = "4 Pan"
		    -- shortest_ui_name = "4Pan"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Volume_Mix/Osc_1_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc1_mix",
		    -- ui_name = "OSC 1 Level"
		    -- short_ui_name = "1 Lev"
		    -- shortest_ui_name = "1Lev"
		    -- data_to_gui = 20*math.log10(math.pow(data_value, 3))
		    -- gui_to_data = math.pow(math.pow(10, (gui_value/20)), 1/3)
			-- value_gen = none
			-- decimals = 1
			-- default = 1.0
			-- units = "dB"
			-- iir = 0.012
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Volume_Mix/Osc_2_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc2_mix",
		    -- ui_name = "OSC 2 Level"
		    -- short_ui_name = "2 Lev"
		    -- shortest_ui_name = "2Lev"
		    -- data_to_gui = 20*math.log10(math.pow(data_value, 3))
		    -- gui_to_data = math.pow(math.pow(10, (gui_value/20)), 1/3)
			-- value_gen = none
			-- decimals = 1
			-- default = 0
			-- units = "dB"
			-- iir = 0.012
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Volume_Mix/Osc_3_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc3_mix",
		    -- ui_name = "OSC 3 Level"
		    -- short_ui_name = "3 Lev"
		    -- shortest_ui_name = "3Lev"
		    -- data_to_gui = 20*math.log10(math.pow(data_value, 3))
		    -- gui_to_data = math.pow(math.pow(10, (gui_value/20)), 1/3)
			-- value_gen = none
			-- decimals = 1
			-- default = 0
			-- units = "dB"
			-- iir = 0.012
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Volume_Mix/Osc_4_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc4_mix",
		    -- ui_name = "OSC 4 Level"
		    -- short_ui_name = "4 Lev"
		    -- shortest_ui_name = "4Lev"
		    -- data_to_gui = 20*math.log10(math.pow(data_value, 3))
		    -- gui_to_data = math.pow(math.pow(10, (gui_value/20)), 1/3)
			-- value_gen = none
			-- decimals = 1
			-- default = 0
			-- units = "dB"
			-- iir = 0.012
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Filter_Mix/Osc_1_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc1_filter12_mix",
		    -- ui_name = "OSC 1 Filter 1-2 Mix"
		    -- short_ui_name = "1 F1-F2"
		    -- shortest_ui_name = "1Mix"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = -100
			-- iir = 0.012
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Filter_Mix/Osc_2_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc2_filter12_mix",
		    -- ui_name = "OSC 2 Filter 1-2 Mix"
		    -- short_ui_name = "2 F1-F2"
		    -- shortest_ui_name = "2Mix"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = -100
			-- iir = 0.012
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Filter_Mix/Osc_3_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc3_filter12_mix",
		    -- ui_name = "OSC 3 Filter 1-2 Mix"
		    -- short_ui_name = "3 F1-F2"
		    -- shortest_ui_name = "3Mix"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = -100
			-- iir = 0.012
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Filter_Mix/Osc_4_Mix",
			    boundaries={left=-9, right=9, bottom=-11, top=9},
			    hit_boundaries={left=-9, right=9, bottom=-9, top=9},
		    },
		    value = "/custom_properties/osc4_filter12_mix",
		    -- ui_name = "OSC 4 Filter 1-2 Mix"
		    -- short_ui_name = "4 F1-F2"
		    -- shortest_ui_name = "4Mix"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = -100
			-- iir = 0.012
	    },
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Solo/Osc_1_Solo",
				boundaries={left=-5, right=5, bottom=-5, top=5},
			},
			value = "/custom_properties/osc1_solo",
			-- ui_name = "OSC 1 Solo"
			-- short_ui_name = "1 Solo"
			-- shortest_ui_name = "1S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Solo/Osc_2_Solo",
				boundaries={left=-4, right=4, bottom=-4, top=4},
			},
			value = "/custom_properties/osc2_solo",
			-- ui_name = "OSC 2 Solo"
			-- short_ui_name = "2 Solo"
			-- shortest_ui_name = "2S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Solo/Osc_3_Solo",
				boundaries={left=-5, right=5, bottom=-5, top=5},
			},
			value = "/custom_properties/osc3_solo",
			-- ui_name = "OSC 3 Solo"
			-- short_ui_name = "3 Solo"
			-- shortest_ui_name = "3S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Solo/Osc_4_Solo",
				boundaries={left=-5, right=5, bottom=-5, top=5},
			},
			value = "/custom_properties/osc4_solo",
			-- ui_name = "OSC 4 Solo"
			-- short_ui_name = "4 Solo"
			-- shortest_ui_name = "4S"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
		},
		--jbox.string{
            -- value = "/custom_properties/osc1_eq_draw_points"
            -- ui_name = "OSC 1 EQ Editor Points"
            -- default = "000000007e0000007e0000007f0000007e0000007e000000"
			-- callback = osc1_eq_draw_points_change
		--},
		--jbox.string{
            -- value = "/custom_properties/osc2_eq_draw_points"
            -- ui_name = "OSC 2 EQ Editor Points"
            -- default = "000000007e0000007e0000007f0000007e0000007e000000"
			-- callback = osc2_eq_draw_points_change
		--},
		--jbox.string{
            -- value = "/custom_properties/osc3_eq_draw_points"
            -- ui_name = "OSC 3 EQ Editor Points"
            -- default = "000000007e0000007e0000007f0000007e0000007e000000"
			-- callback = osc3_eq_draw_points_change
		--},
		--jbox.string{
            -- value = "/custom_properties/osc4_eq_draw_points"
            -- ui_name = "OSC 4 EQ Editor Points"
            -- default = "000000007e0000007e0000007f0000007e0000007e000000"
			-- callback = osc4_eq_draw_points_change
		--},
        --jbox.number{
		    -- value = "/custom_properties/osc1_eq_enable",
		    -- ui_name = "OSC 1 EQ Enable"
		    -- short_ui_name = "1 EQ E"
		    -- shortest_ui_name = "1EQE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- midi_cc = remote_only
			-- callback = osc1_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc2_eq_enable",
		    -- ui_name = "OSC 2 EQ Enable"
		    -- short_ui_name = "2 EQ E"
		    -- shortest_ui_name = "2EQE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- midi_cc = remote_only
			-- callback = osc2_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc3_eq_enable",
		    -- ui_name = "OSC 3 EQ Enable"
		    -- short_ui_name = "3 EQ E"
		    -- shortest_ui_name = "3EQE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- midi_cc = remote_only
			-- callback = osc3_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc4_eq_enable",
		    -- ui_name = "OSC 4 EQ Enable"
		    -- short_ui_name = "4 EQ E"
		    -- shortest_ui_name = "4EQE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- midi_cc = remote_only
			-- callback = osc4_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc1_eq_offset",
		    -- ui_name = "OSC 1 EQ Octave Offset"
		    -- short_ui_name = "1 EQ O"
		    -- shortest_ui_name = "1EQO"
			-- min = -5
			-- max = 5
			-- units = "Octaves"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc1_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc2_eq_offset",
		    -- ui_name = "OSC 2 EQ Octave Offset"
		    -- short_ui_name = "2 EQ O"
		    -- shortest_ui_name = "2EQO"
			-- min = -5
			-- max = 5
			-- units = "Octaves"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc2_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc3_eq_offset",
		    -- ui_name = "OSC 3 EQ Octave Offset"
		    -- short_ui_name = "3 EQ O"
		    -- shortest_ui_name = "3EQO"
			-- min = -5
			-- max = 5
			-- units = "Octaves"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc3_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc4_eq_offset",
		    -- ui_name = "OSC 4 EQ Octave Offset"
		    -- short_ui_name = "4 EQ O"
		    -- shortest_ui_name = "4EQO"
			-- min = -5
			-- max = 5
			-- units = "Octaves"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc4_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc1_eq_depth",
		    -- ui_name = "OSC 1 EQ Depth"
		    -- short_ui_name = "1 EQ D"
		    -- shortest_ui_name = "1EQD"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc1_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc2_eq_depth",
		    -- ui_name = "OSC 2 EQ Depth"
		    -- short_ui_name = "2 EQ D"
		    -- shortest_ui_name = "2EQD"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc2_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc3_eq_depth",
		    -- ui_name = "OSC 3 EQ Depth"
		    -- short_ui_name = "3 EQ D"
		    -- shortest_ui_name = "3EQD"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc3_eq_dirty
	    --},
        --jbox.number{
		    -- value = "/custom_properties/osc4_eq_depth",
		    -- ui_name = "OSC 4 EQ Depth"
		    -- short_ui_name = "4 EQ D"
		    -- shortest_ui_name = "4EQD"
			-- min = 0
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 50
			-- iir = 0.012
			-- midi_cc = remote_only
			-- callback = osc4_eq_dirty
	    --},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Harmonics/Harmonics_Display/Harmonics_Display/Display/Display/Pixels",
			},
			display_width_pixels = 188,
			display_height_pixels = 115,
			draw_function="display_main",
			gesture_function="recognize_gesture_main",
			values={
				"/custom_properties/double_click_timer",
				"/custom_properties/double_click_snapshot",
				"/custom_properties/main_display_select",
				"/custom_properties/note_seq_mode",
				"/custom_properties/note_seq_rate",
				"/custom_properties/note_seq_swing",
				"/custom_properties/note_seq_direction",
				"/custom_properties/note_seq_select",
				"/custom_properties/note_seq_num_steps",
				"/custom_properties/note_seq_cur_step",
				"/custom_properties/note_seq_notes",
				"/custom_properties/note_seq_gates",
				"/custom_properties/note_seq_velocities",
				"/custom_properties/cc_seq_mode",
				"/custom_properties/cc_seq_rate",
				"/custom_properties/cc_seq_swing",
				"/custom_properties/cc_seq_direction",
				"/custom_properties/cc_seq_select",
				"/custom_properties/cc_seq_num_steps",
				"/custom_properties/cc_seq_cur_step",
				"/custom_properties/cc_seq_cc1",
				"/custom_properties/cc_seq_cc2",
				"/custom_properties/cc_seq_cc1_lag",
				"/custom_properties/cc_seq_cc2_lag",
				"/custom_properties/osc_select",
				"/custom_properties/osc1_env_morph_select",
				"/custom_properties/osc2_env_morph_select",
				"/custom_properties/osc3_env_morph_select",
				"/custom_properties/osc4_env_morph_select",
				"/custom_properties/osc1_eq_enable",
				"/custom_properties/osc2_eq_enable",
				"/custom_properties/osc3_eq_enable",
				"/custom_properties/osc4_eq_enable",
				"/custom_properties/osc1_eq_offset",
				"/custom_properties/osc2_eq_offset",
				"/custom_properties/osc3_eq_offset",
				"/custom_properties/osc4_eq_offset",
				"/custom_properties/osc1_eq_depth",
				"/custom_properties/osc2_eq_depth",
				"/custom_properties/osc3_eq_depth",
				"/custom_properties/osc4_eq_depth",
				"/custom_properties/osc1_eq_draw_points",
				"/custom_properties/osc2_eq_draw_points",
				"/custom_properties/osc3_eq_draw_points",
				"/custom_properties/osc4_eq_draw_points",
				"/custom_properties/eq_copy_buffer",
				"/custom_properties/osc1_magnitudes",
				"/custom_properties/osc1_phases",
				"/custom_properties/osc2_magnitudes",
				"/custom_properties/osc2_phases",
				"/custom_properties/osc3_magnitudes",
				"/custom_properties/osc3_phases",
				"/custom_properties/osc4_magnitudes",
				"/custom_properties/osc4_phases",
				"/custom_properties/harmonics_copy_buffer",
				"/custom_properties/harmonics_updating_string",
				"/custom_properties/osc_copy_buffer",
				"/custom_properties/osc1_wavetable_select",
				"/custom_properties/osc2_wavetable_select",
				"/custom_properties/osc3_wavetable_select",
				"/custom_properties/osc4_wavetable_select",
				"/custom_properties/osc1_wavetable_position",
				"/custom_properties/osc2_wavetable_position",
				"/custom_properties/osc3_wavetable_position",
				"/custom_properties/osc4_wavetable_position",
				"/custom_properties/osc1_random",
				"/custom_properties/osc2_random",
				"/custom_properties/osc3_random",
				"/custom_properties/osc4_random",
				"/custom_properties/osc1_noise",
				"/custom_properties/osc2_noise",
				"/custom_properties/osc3_noise",
				"/custom_properties/osc4_noise",
				"/custom_properties/osc1_mod1_select",
				"/custom_properties/osc2_mod1_select",
				"/custom_properties/osc3_mod1_select",
				"/custom_properties/osc4_mod1_select",
				"/custom_properties/osc1_mod2_select",
				"/custom_properties/osc2_mod2_select",
				"/custom_properties/osc3_mod2_select",
				"/custom_properties/osc4_mod2_select",
				"/custom_properties/osc1_mod3_select",
				"/custom_properties/osc2_mod3_select",
				"/custom_properties/osc3_mod3_select",
				"/custom_properties/osc4_mod3_select",
				"/custom_properties/osc1_mod1_amount",
				"/custom_properties/osc2_mod1_amount",
				"/custom_properties/osc3_mod1_amount",
				"/custom_properties/osc4_mod1_amount",
				"/custom_properties/osc1_mod2_amount",
				"/custom_properties/osc2_mod2_amount",
				"/custom_properties/osc3_mod2_amount",
				"/custom_properties/osc4_mod2_amount",
				"/custom_properties/osc1_mod3_amount",
				"/custom_properties/osc2_mod3_amount",
				"/custom_properties/osc3_mod3_amount",
				"/custom_properties/osc4_mod3_amount",
				"/custom_properties/osc1_mod1_post",
				"/custom_properties/osc2_mod1_post",
				"/custom_properties/osc3_mod1_post",
				"/custom_properties/osc4_mod1_post",
				"/custom_properties/osc1_mod2_post",
				"/custom_properties/osc2_mod2_post",
				"/custom_properties/osc3_mod2_post",
				"/custom_properties/osc4_mod2_post",
				"/custom_properties/osc1_mod3_post",
				"/custom_properties/osc2_mod3_post",
				"/custom_properties/osc3_mod3_post",
				"/custom_properties/osc4_mod3_post",
				"/custom_properties/osc1_octave",
				"/custom_properties/osc2_octave",
				"/custom_properties/osc3_octave",
				"/custom_properties/osc4_octave",
				"/custom_properties/osc1_semi",
				"/custom_properties/osc2_semi",
				"/custom_properties/osc3_semi",
				"/custom_properties/osc4_semi",
				"/custom_properties/osc1_fine",
				"/custom_properties/osc2_fine",
				"/custom_properties/osc3_fine",
				"/custom_properties/osc4_fine",
				"/custom_properties/osc1_unison_tuning",
				"/custom_properties/osc2_unison_tuning",
				"/custom_properties/osc3_unison_tuning",
				"/custom_properties/osc4_unison_tuning",
				"/custom_properties/osc1_unison_density",
				"/custom_properties/osc2_unison_density",
				"/custom_properties/osc3_unison_density",
				"/custom_properties/osc4_unison_density",
				"/custom_properties/osc1_unison_blend",
				"/custom_properties/osc2_unison_blend",
				"/custom_properties/osc3_unison_blend",
				"/custom_properties/osc4_unison_blend",
				"/custom_properties/osc1_unison_detune",
				"/custom_properties/osc2_unison_detune",
				"/custom_properties/osc3_unison_detune",
				"/custom_properties/osc4_unison_detune",
				"/custom_properties/osc1_unison_spread",
				"/custom_properties/osc2_unison_spread",
				"/custom_properties/osc3_unison_spread",
				"/custom_properties/osc4_unison_spread",
				"/custom_properties/osc1_pan",
				"/custom_properties/osc2_pan",
				"/custom_properties/osc3_pan",
				"/custom_properties/osc4_pan",
				"/custom_properties/osc1_mix",
				"/custom_properties/osc2_mix",
				"/custom_properties/osc3_mix",
				"/custom_properties/osc4_mix",
				"/custom_properties/osc1_filter12_mix",
				"/custom_properties/osc2_filter12_mix",
				"/custom_properties/osc3_filter12_mix",
				"/custom_properties/osc4_filter12_mix",
				"/custom_properties/osc1_kbd",
				"/custom_properties/osc2_kbd",
				"/custom_properties/osc3_kbd",
				"/custom_properties/osc4_kbd",
				"/custom_properties/osc1_drift",
				"/custom_properties/osc2_drift",
				"/custom_properties/osc3_drift",
				"/custom_properties/osc4_drift",
			},
			-- ui_text = "Change Display Page"
			-- ui_text = "Change OSC 1 EQ Enable"
			-- ui_text = "Change OSC 2 EQ Enable"
			-- ui_text = "Change OSC 3 EQ Enable"
			-- ui_text = "Change OSC 4 EQ Enable"
			-- ui_text = "Change OSC 1 EQ Offset"
			-- ui_text = "Change OSC 2 EQ Offset"
			-- ui_text = "Change OSC 3 EQ Offset"
			-- ui_text = "Change OSC 4 EQ Offset"
			-- ui_text = "Change OSC 1 EQ Depth"
			-- ui_text = "Change OSC 2 EQ Depth"
			-- ui_text = "Change OSC 3 EQ Depth"
			-- ui_text = "Change OSC 4 EQ Depth"
			-- ui_text = "Change OSC 1 EQ"
            -- ui_text = "Change OSC 2 EQ"
            -- ui_text = "Change OSC 3 EQ"
            -- ui_text = "Change OSC 4 EQ"
			-- ui_text = "Change OSC 1 Magnitudes"
            -- ui_text = "Change OSC 2 Magnitudes"
            -- ui_text = "Change OSC 3 Magnitudes"
            -- ui_text = "Change OSC 4 Magnitudes"
			-- ui_text = "Change OSC 1 Phases"
            -- ui_text = "Change OSC 2 Phases"
            -- ui_text = "Change OSC 3 Phases"
            -- ui_text = "Change OSC 4 Phases"
			-- ui_text = "Change OSC 1 Keyboard Tracking"
            -- ui_text = "Change OSC 2 Keyboard Tracking"
            -- ui_text = "Change OSC 3 Keyboard Tracking"
            -- ui_text = "Change OSC 4 Keyboard Tracking"
			-- ui_text = "Change OSC 1 Drift"
            -- ui_text = "Change OSC 2 Drift"
            -- ui_text = "Change OSC 3 Drift"
            -- ui_text = "Change OSC 4 Drift"
			-- ui_text = "Change Seq Mode"
			-- ui_text = "Change Seq Rate"
			-- ui_text = "Change Seq Swing"
			-- ui_text = "Change Seq Direction"
			-- ui_text = "Change Seq Steps Page"
			-- ui_text = "Change Seq Number of Steps"
			-- ui_text = "Change Seq Note"
			-- ui_text = "Change Seq Gate"
			-- ui_text = "Change Seq Velocity"
			-- ui_text = "Shift Notes Up"
			-- ui_text = "Shift Notes Down"
			-- ui_text = "Shift Notes Left"
			-- ui_text = "Shift Notes Right"
			-- ui_text = "Randomize Notes"
			-- ui_text = "Reset Notes"
			-- ui_text = "Shift Gates Left"
			-- ui_text = "Shift Gates Right"
			-- ui_text = "Randomize Gates"
			-- ui_text = "Reset Gates"
			-- ui_text = "Shift Velocities Left"
			-- ui_text = "Shift Velocities Right"
			-- ui_text = "Randomize Velocities"
			-- ui_text = "Reset Velocities"
			-- ui_text = "Shift Pattern Left"
			-- ui_text = "Shift Pattern Right"
			-- ui_text = "Randomize Pattern"
			-- ui_text = "Reset Pattern"
			-- ui_text = "Reset Sequencer"
			-- ui_text = "Change CC Mode"
			-- ui_text = "Change CC Rate"
			-- ui_text = "Change CC Swing"
			-- ui_text = "Change CC Direction"
			-- ui_text = "Change CC Steps Page"
			-- ui_text = "Change CC Number of Steps"
			-- ui_text = "Change CC 1 Lag"
			-- ui_text = "Change CC 2 Lag"
			-- ui_text = "Change CC 1"
			-- ui_text = "Change CC 2"
			-- ui_text = "CC 1 Sine"
			-- ui_text = "CC 1 Cosine"
			-- ui_text = "CC 1 Triangle"
			-- ui_text = "CC 1 Ramp Up"
			-- ui_text = "CC 1 Ramp Down"
			-- ui_text = "Shift CC 1 Left"
			-- ui_text = "Shift CC 1 Right"
			-- ui_text = "Flip CC 1 Horiz"
			-- ui_text = "Flip CC 1 Vert"
			-- ui_text = "Randomize CC 1"
			-- ui_text = "Reset CC 1"
			-- ui_text = "CC 2 Sine"
			-- ui_text = "CC 2 Cosine"
			-- ui_text = "CC 2 Triangle"
			-- ui_text = "CC 2 Ramp Up"
			-- ui_text = "CC 2 Ramp Down"
			-- ui_text = "Shift CC 2 Left"
			-- ui_text = "Shift CC 2 Right"
			-- ui_text = "Flip CC 2 Horiz"
			-- ui_text = "Flip CC 2 Vert"
			-- ui_text = "Randomize CC 2"
			-- ui_text = "Reset CC 2"
			-- ui_text = "Reset CC Pattern"
			-- ui_text = "Copy Oscillator"
			-- ui_text = "Paste Oscillator"
			-- ui_text = "Reset Oscillator"
			-- ui_text = "Copy Harmonics"
			-- ui_text = "Paste Harmonics"
			-- ui_text = "Reset Harmonics"
			-- ui_text = "Copy EQ"
			-- ui_text = "Paste EQ"
			-- ui_text = "Reset EQ"
			-- ui_text = "Load EQ Preset"
        },
		-- ui_group = "Filters"
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Filter_1/Type",
			},
			display_width_pixels = 84,
			display_height_pixels = 19,
			draw_function="display_filter1_type",
			gesture_function="recognize_gesture_filter1_type",
			values={
				"/custom_properties/filter1_type",
			},
			-- ui_text = "Change Filter 1 Type"
        },
		jbox.popup_button{
			graphics={
				main_node="/root/gui/Filter_1/Type_Dropdown",
			},
			text_style = "Big bold LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value = "/custom_properties/filter1_type",
			-- ui_name = "Filter 1 Type"
			-- short_ui_name = "1 Type"
			-- shortest_ui_name = "1Typ"
			-- ui_selector_text = "Bypass"
			-- ui_selector_text = "Sallen-Key Lowpass 12"
			-- ui_selector_text = "Sallen-Key Highpass 6"
			-- ui_selector_text = "State Variable Lowpass 12"
			-- ui_selector_text = "State Variable Lowpass 24"
			-- ui_selector_text = "State Variable Bandpass 6"
			-- ui_selector_text = "State Variable Bandpass 12"
			-- ui_selector_text = "State Variable Highpass 12"
			-- ui_selector_text = "State Variable Highpass 24"
			-- ui_selector_text = "Ladder Lowpass 6"
			-- ui_selector_text = "Ladder Lowpass 12"
			-- ui_selector_text = "Ladder Lowpass 18"
			-- ui_selector_text = "Ladder Lowpass 24"
			-- ui_selector_text = "Ladder Bandpass 6"
			-- ui_selector_text = "Ladder Bandpass 12"
			-- ui_selector_text = "Ladder Highpass 6"
			-- ui_selector_text = "Ladder Highpass 12"
			-- ui_selector_text = "Ladder Highpass 18"
			-- ui_selector_text = "Ladder Highpass 24"
			-- ui_selector_text = "Ladder Highpass 12 + Lowpass 6"
			-- ui_selector_text = "Ladder Highpass 18 + Lowpass 6"
			-- ui_selector_text = "Ladder Notch"
			-- ui_selector_text = "Ladder Notch + Lowpass 6"
			-- ui_selector_text = "Ladder Phase"
			-- ui_selector_text = "Ladder Phase + Lowpass 6"
			-- ui_selector_text = "Dual Resonator 1"
			-- ui_selector_text = "Dual Resonator 2"
			-- ui_selector_text = "Dual Resonator 3"
			-- ui_selector_text = "Comb +"
			-- ui_selector_text = "Comb -"
			-- ui_selector_text = "State Variable Peak 12"
			-- ui_selector_text = "State Variable Peak 24"
			-- ui_selector_text = "AM"
			-- default = 1
		},
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Filter_1/Knob_Cutoff",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter1_frequency",
		    -- ui_name = "Filter 1 Cutoff"
		    -- short_ui_name = "1 Cutoff"
		    -- shortest_ui_name = "1Cut"
		    -- data_to_gui = 2*math.pow(10, 1 + 3*data_value)
		    -- gui_to_data = (math.log10(gui_value/2) - 1)/3
		    -- iir = 0.012
		    -- default = 0.75
            -- units = "Hz"
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Filter_1/Knob_Resonance",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter1_resonance",
		    -- ui_name = "Filter 1 Resonance"
		    -- short_ui_name = "1 Res"
		    -- shortest_ui_name = "1Res"
		    -- min = 0
			-- max = 100
			-- units = "%"
		    -- iir = 0.012
		    -- default = 0
			-- decimals = 1
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Filter_1/Knob_Kbd_Amount",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter1_kbd_amount",
		    -- ui_name = "Filter 1 Keyboard Tracking"
		    -- short_ui_name = "1 Kbd"
		    -- shortest_ui_name = "1Kbd"
		    -- min = 0
			-- max = 100
			-- units = "%"
		    -- iir = 0.012
		    -- default = 0
			-- decimals = 1
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Filter_1/Knob_Env_Amount",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter1_env_amount",
		    -- ui_name = "Filter 1 Envelope Amount"
		    -- short_ui_name = "1 Env"
		    -- shortest_ui_name = "1Env"
		    -- min = -100
			-- max = 100
			-- units = "%"
		    -- iir = 0.012
		    -- default = 0
			-- decimals = 1
	    },
		--jbox.number{
			--value = "/custom_properties/filter1_env_select",
			-- ui_name = "Filter 1 Envelope Selection"
			-- short_ui_name = "1 Env"
			-- shortest_ui_name = "1Env"
			-- ui_selector_text = "M1"
			-- ui_selector_text = "M2"
			-- ui_selector_text = "M3"
			-- ui_selector_text = "A1"
			-- ui_selector_text = "A2"
			-- default = 0
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Filter_1/Env_Select",
			},
			display_width_pixels = 32,
			display_height_pixels = 18,
			draw_function="display_filter1_env_select",
			gesture_function="recognize_gesture_filter1_env_select",
			values={
				"/custom_properties/filter1_env_select",
			},
			-- ui_text = "Change Filter 1 Envelope Selection"
        },
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Routing/F1_to_F2",
				boundaries={left=-10, right=10, bottom=-10, top=10},
			},
			value = "/custom_properties/filter_1_to_2",
			-- ui_name = "Filter 1 to Filter 2"
			-- short_ui_name = "F1 to F2"
			-- shortest_ui_name = "1to2"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- midi_cc = remote_only
		},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Filter_2/Type",
			},
			display_width_pixels = 84,
			display_height_pixels = 19,
			draw_function="display_filter2_type",
			gesture_function="recognize_gesture_filter2_type",
			values={
				"/custom_properties/filter2_type",
			},
			-- ui_text = "Change Filter 2 Type"
        },
		jbox.popup_button{
			graphics={
				main_node="/root/gui/Filter_2/Type_Dropdown",
			},
			text_style = "Big bold LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value = "/custom_properties/filter2_type",
			-- ui_name = "Filter 2 Type"
			-- short_ui_name = "2 Type"
			-- shortest_ui_name = "2Typ"
			-- ui_selector_text = "Bypass"
			-- ui_selector_text = "Sallen-Key Lowpass 12"
			-- ui_selector_text = "Sallen-Key Highpass 6"
			-- ui_selector_text = "State Variable Lowpass 12"
			-- ui_selector_text = "State Variable Lowpass 24"
			-- ui_selector_text = "State Variable Bandpass 6"
			-- ui_selector_text = "State Variable Bandpass 12"
			-- ui_selector_text = "State Variable Highpass 12"
			-- ui_selector_text = "State Variable Highpass 24"
			-- ui_selector_text = "Ladder Lowpass 6"
			-- ui_selector_text = "Ladder Lowpass 12"
			-- ui_selector_text = "Ladder Lowpass 18"
			-- ui_selector_text = "Ladder Lowpass 24"
			-- ui_selector_text = "Ladder Bandpass 6"
			-- ui_selector_text = "Ladder Bandpass 12"
			-- ui_selector_text = "Ladder Highpass 6"
			-- ui_selector_text = "Ladder Highpass 12"
			-- ui_selector_text = "Ladder Highpass 18"
			-- ui_selector_text = "Ladder Highpass 24"
			-- ui_selector_text = "Ladder Highpass 12 + Lowpass 6"
			-- ui_selector_text = "Ladder Highpass 18 + Lowpass 6"
			-- ui_selector_text = "Ladder Notch"
			-- ui_selector_text = "Ladder Notch + Lowpass 6"
			-- ui_selector_text = "Ladder Phase"
			-- ui_selector_text = "Ladder Phase + Lowpass 6"
			-- ui_selector_text = "Dual Resonator 1"
			-- ui_selector_text = "Dual Resonator 2"
			-- ui_selector_text = "Dual Resonator 3"
			-- ui_selector_text = "Comb +"
			-- ui_selector_text = "Comb -"
			-- ui_selector_text = "State Variable Peak 12"
			-- ui_selector_text = "State Variable Peak 24"
			-- ui_selector_text = "AM"
			-- default = 0
		},
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Filter_2/Knob_Cutoff",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter2_frequency",
		    -- ui_name = "Filter 2 Cutoff"
		    -- short_ui_name = "2 Cutoff"
		    -- shortest_ui_name = "2Cut"
		    -- data_to_gui = 2*math.pow(10, 1 + 3*data_value)
		    -- gui_to_data = (math.log10(gui_value/2) - 1)/3
		    -- iir = 0.012
		    -- default = 0.75
            -- units = "Hz"
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Filter_2/Knob_Resonance",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter2_resonance",
		    -- ui_name = "Filter 2 Resonance"
		    -- short_ui_name = "2 Res"
		    -- shortest_ui_name = "2Res"
		    -- min = 0
			-- max = 100
			-- units = "%"
		    -- iir = 0.012
		    -- default = 0
			-- decimals = 1
	    },
        jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Filter_2/Knob_Kbd_Amount",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter2_kbd_amount",
		    -- ui_name = "Filter 2 Keyboard Tracking"
		    -- short_ui_name = "2 Kbd"
		    -- shortest_ui_name = "2Kbd"
		    -- min = 0
			-- max = 100
			-- units = "%"
		    -- iir = 0.012
		    -- default = 0
			-- decimals = 1
	    },
        jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Filter_2/Knob_Env_Amount",
			    boundaries={left=-10, right=10, bottom=-12, top=10},
			    hit_boundaries={left=-10, right=10, bottom=-10, top=10},
		    },
		    value = "/custom_properties/filter2_env_amount",
		    -- ui_name = "Filter 2 Envelope Amount"
		    -- short_ui_name = "2 Env"
		    -- shortest_ui_name = "2Env"
		    -- min = -100
			-- max = 100
			-- units = "%"
		    -- iir = 0.012
		    -- default = 0
			-- decimals = 1
	    },
		--jbox.number{
			-- value = "/custom_properties/filter2_env_select",
			-- ui_name = "Filter 2 Envelope Selection"
			-- short_ui_name = "2 Env"
			-- shortest_ui_name = "2Env"
			-- ui_selector_text = "M1"
			-- ui_selector_text = "M2"
			-- ui_selector_text = "M3"
			-- ui_selector_text = "A1"
			-- ui_selector_text = "A2"
			-- default = 1
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Filter_2/Env_Select",
			},
			display_width_pixels = 32,
			display_height_pixels = 18,
			draw_function="display_filter2_env_select",
			gesture_function="recognize_gesture_filter2_env_select",
			values={
				"/custom_properties/filter2_env_select",
			},
			-- ui_text = "Change Filter 2 Envelope Selection"
        },
		-- ui_group = "LFOs"
		jbox.radio_button{
			graphics={
				main_node="/root/gui/LFOs/LFO_Buttons/LFO_1_Button",
			},
			value = "/custom_properties/lfo_select",
			index = 0,
			-- min = 0
			-- max = 2
			-- ui_name = "LFO Selection"
            -- short_ui_name = "LFO Sel"
            -- shortest_ui_name = "LSel"
            -- midi_cc = remote_only
			-- callback = lfo_waveform_change
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/LFOs/LFO_Buttons/LFO_2_Button",
			},
			value = "/custom_properties/lfo_select",
			index = 1,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/LFOs/LFO_Buttons/LFO_3_Button",
			},
			value = "/custom_properties/lfo_select",
			index = 2,
		},
		jbox.value_display{
			graphics={
				main_node="/root/gui/LFOs/Rate_Value",
				boundaries={left=-16, right=16, bottom=-6, top=6},
			},
			text_style = "Small LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_rate",
				-- ui_name = "LFO 1 Rate"
				-- short_ui_name = "L1 Rate"
				-- shortest_ui_name = "L1Rt"
				-- default = 0.25
				-- data_to_gui = 0.1*math.pow(10, 3*data_value)
				-- gui_to_data = (1/3)*math.log10(gui_value/0.1)
				-- units = "Hz"
				-- iir = 0.012
				-- decimals = 2
				"/custom_properties/lfo2_rate",
				-- ui_name = "LFO 2 Rate"
				-- short_ui_name = "L2 Rate"
				-- shortest_ui_name = "L2Rt"
				-- default = 0.25
				-- data_to_gui = 0.1*math.pow(10, 3*data_value)
				-- gui_to_data = (1/3)*math.log10(gui_value/0.1)
				-- units = "Hz"
				-- iir = 0.012
				-- decimals = 2
				"/custom_properties/lfo3_rate",
				-- ui_name = "LFO 3 Rate"
				-- short_ui_name = "L3 Rate"
				-- shortest_ui_name = "L3Rt"
				-- default = 0.25
				-- data_to_gui = 0.1*math.pow(10, 3*data_value)
				-- gui_to_data = (1/3)*math.log10(gui_value/0.1)
				-- units = "Hz"
				-- iir = 0.012
				-- decimals = 2
			},
		},
		jbox.value_display{
			graphics={
				main_node="/root/gui/LFOs/Fade_Value",
				boundaries={left=-16, right=16, bottom=-6, top=6},
			},
			text_style = "Small LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_fade",
				-- ui_name = "LFO 1 Fade"
				-- short_ui_name = "L1 Fade"
				-- shortest_ui_name = "L1Fd"
				-- default = 0
				-- min = 0
				-- max = 5000
				-- units = "ms"
				-- decimals = 0
				"/custom_properties/lfo2_fade",
				-- ui_name = "LFO 2 Fade"
				-- short_ui_name = "L2 Fade"
				-- shortest_ui_name = "L2Fd"
				-- default = 0
				-- min = 0
				-- max = 5000
				-- units = "ms"
				-- decimals = 0
				"/custom_properties/lfo3_fade",
				-- ui_name = "LFO 3 Fade"
				-- short_ui_name = "L3 Fade"
				-- shortest_ui_name = "L3Fd"
				-- default = 0
				-- min = 0
				-- max = 5000
				-- units = "ms"
				-- decimals = 0
			},
		},
		jbox.value_display{
			graphics={
				main_node="/root/gui/LFOs/Lag_Value",
				boundaries={left=-16, right=16, bottom=-6, top=6},
			},
			text_style = "Small LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_lag",
				-- ui_name = "LFO 1 Lag"
				-- short_ui_name = "L1 Lag"
				-- shortest_ui_name = "L1Lg"
				-- default = 0
				-- min = 0
				-- max = 250
				-- units = "ms"
				-- decimals = 0
				"/custom_properties/lfo2_lag",
				-- ui_name = "LFO 2 Lag"
				-- short_ui_name = "L2 Lag"
				-- shortest_ui_name = "L2Lg"
				-- default = 0
				-- min = 0
				-- max = 250
				-- units = "ms"
				-- decimals = 0
				"/custom_properties/lfo3_lag",
				-- ui_name = "LFO 3 Lag"
				-- short_ui_name = "L3 Lag"
				-- shortest_ui_name = "L3Lg"
				-- default = 0
				-- min = 0
				-- max = 250
				-- units = "ms"
				-- decimals = 0
			},
		},
		--jbox.number{
			-- value = "/custom_properties/lfo1_sync",
			-- ui_name = "LFO 1 Sync"
			-- short_ui_name = "L1 Sync"
			-- shortest_ui_name = "L1Sy"
			-- ui_selector_text = "Free"
			-- ui_selector_text = "Key Res"
			-- ui_selector_text = "Poly"
			-- ui_selector_text = "Poly Res"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/lfo2_sync",
			-- ui_name = "LFO 2 Sync"
			-- short_ui_name = "L2 Sync"
			-- shortest_ui_name = "L2Sy"
			-- ui_selector_text = "Free"
			-- ui_selector_text = "Key Res"
			-- ui_selector_text = "Poly"
			-- ui_selector_text = "Poly Res"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/lfo3_sync",
			-- ui_name = "LFO 3 Sync"
			-- short_ui_name = "L3 Sync"
			-- shortest_ui_name = "L3Sy"
			-- ui_selector_text = "Free"
			-- ui_selector_text = "Key Res"
			-- ui_selector_text = "Poly"
			-- ui_selector_text = "Poly Res"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- default = 0
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/LFOs/Sync_Value",
			},
			display_width_pixels = 84,
			display_height_pixels = 19,
			draw_function="display_lfo_sync",
			gesture_function="recognize_gesture_lfo_sync",
			values={
				"/custom_properties/lfo_select",
				"/custom_properties/lfo1_sync",
				"/custom_properties/lfo2_sync",
				"/custom_properties/lfo3_sync",
			},
			-- ui_text = "Change LFO 1 Sync"
			-- ui_text = "Change LFO 2 Sync"
			-- ui_text = "Change LFO 3 Sync"
        },
		--jbox.number{
			-- value = "/custom_properties/lfo1_scale",
			-- ui_name = "LFO 1 Scale Source"
			-- short_ui_name = "L1 Scale"
			-- shortest_ui_name = "L1Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M1 Env"
			-- ui_selector_text = "M2 Env"
			-- ui_selector_text = "M3 Env"
			-- ui_selector_text = "A1 Env"
			-- ui_selector_text = "A2 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/lfo2_scale",
			-- ui_name = "LFO 2 Scale Source"
			-- short_ui_name = "L2 Scale"
			-- shortest_ui_name = "L2Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M1 Env"
			-- ui_selector_text = "M2 Env"
			-- ui_selector_text = "M3 Env"
			-- ui_selector_text = "A1 Env"
			-- ui_selector_text = "A2 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/lfo3_scale",
			-- ui_name = "LFO 3 Scale Source"
			-- short_ui_name = "L3 Scale"
			-- shortest_ui_name = "L3Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M1 Env"
			-- ui_selector_text = "M2 Env"
			-- ui_selector_text = "M3 Env"
			-- ui_selector_text = "A1 Env"
			-- ui_selector_text = "A2 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/LFOs/Scale_Value",
			},
			display_width_pixels = 84,
			display_height_pixels = 19,
			draw_function="display_lfo_scale",
			gesture_function="recognize_gesture_lfo_scale",
			values={
				"/custom_properties/lfo_select",
				"/custom_properties/lfo1_scale",
				"/custom_properties/lfo2_scale",
				"/custom_properties/lfo3_scale",
			},
			-- ui_text = "Change LFO 1 Scale Source"
			-- ui_text = "Change LFO 2 Scale Source"
			-- ui_text = "Change LFO 3 Scale Source"
        },
		jbox.value_display{
			graphics={
				main_node="/root/gui/LFOs/Scale_Amount_Value",
				boundaries={left=-16, right=16, bottom=-6, top=6},
			},
			text_style = "Small LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_scale_amt",
				-- ui_name = "LFO 1 Scale Amount"
				-- short_ui_name = "L1 Scl A"
				-- shortest_ui_name = "L1SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
				"/custom_properties/lfo2_scale_amt",
				-- ui_name = "LFO 2 Scale Amount"
				-- short_ui_name = "L2 Scl A"
				-- shortest_ui_name = "L2SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
				"/custom_properties/lfo3_scale_amt",
				-- ui_name = "LFO 3 Scale Amount"
				-- short_ui_name = "L3 Scl A"
				-- shortest_ui_name = "L3SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/LFOs/Knob_Target_1",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_target_1",
				-- ui_name = "LFO 1 Target 1 Amount"
				-- short_ui_name = "L1 1 Amt"
				-- shortest_ui_name = "L11A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo2_target_1",
				-- ui_name = "LFO 2 Target 1 Amount"
				-- short_ui_name = "L2 1 Amt"
				-- shortest_ui_name = "L21A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo3_target_1",
				-- ui_name = "LFO 3 Target 1 Amount"
				-- short_ui_name = "L3 1 Amt"
				-- shortest_ui_name = "L31A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/LFOs/Knob_Target_2",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_target_2",
				-- ui_name = "LFO 1 Target 2 Amount"
				-- short_ui_name = "L1 2 Amt"
				-- shortest_ui_name = "L12A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo2_target_2",
				-- ui_name = "LFO 2 Target 2 Amount"
				-- short_ui_name = "L2 2 Amt"
				-- shortest_ui_name = "L22A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo3_target_2",
				-- ui_name = "LFO 3 Target 2 Amount"
				-- short_ui_name = "L3 2 Amt"
				-- shortest_ui_name = "L32A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/LFOs/Knob_Target_3",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_target_3",
				-- ui_name = "LFO 1 Target 3 Amount"
				-- short_ui_name = "L1 3 Amt"
				-- shortest_ui_name = "L13A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo2_target_3",
				-- ui_name = "LFO 2 Target 3 Amount"
				-- short_ui_name = "L2 3 Amt"
				-- shortest_ui_name = "L23A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo3_target_3",
				-- ui_name = "LFO 3 Target 3 Amount"
				-- short_ui_name = "L3 3 Amt"
				-- shortest_ui_name = "L33A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/LFOs/Knob_Target_4",
				boundaries={left=-8, right=8, bottom=-8, top=8},
			},
			value_switch = "/custom_properties/lfo_select",
			values = {
				"/custom_properties/lfo1_target_4",
				-- ui_name = "LFO 1 Target 4 Amount"
				-- short_ui_name = "L1 4 Amt"
				-- shortest_ui_name = "L14A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo2_target_4",
				-- ui_name = "LFO 2 Target 4 Amount"
				-- short_ui_name = "L2 4 Amt"
				-- shortest_ui_name = "L24A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
				"/custom_properties/lfo3_target_4",
				-- ui_name = "LFO 3 Target 4 Amount"
				-- short_ui_name = "L3 4 Amt"
				-- shortest_ui_name = "L34A"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 0
                -- units = "%"
				-- iir = 0.012
			},
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/LFOs/Target_Labels",
			},
			value = "/custom_properties/lfo_select",
		},
		--jbox.number{
			-- value="/custom_properties/lfo1_waveform",
			-- ui_name = "LFO 1 Waveform"
			-- short_ui_name = "L1 Wave"
			-- shortest_ui_name = "L1Wv"
			-- min = 0
			-- max = 63
			-- stepped = true
			-- callback = lfo_waveform_change
		--},
		--jbox.number{
			-- value="/custom_properties/lfo2_waveform",
			-- ui_name = "LFO 2 Waveform"
			-- short_ui_name = "L2 Wave"
			-- shortest_ui_name = "L2Wv"
			-- min = 0
			-- max = 63
			-- stepped = true
			-- callback = lfo_waveform_change
		--},
		--jbox.number{
			-- value="/custom_properties/lfo3_waveform",
			-- ui_name = "LFO 3 Waveform"
			-- short_ui_name = "L3 Wave"
			-- shortest_ui_name = "L3Wv"
			-- min = 0
			-- max = 63
			-- stepped = true
			-- callback = lfo_waveform_change
		--},
		-- LFO Display
        --jbox.static_decoration{
        --	graphics={
		--		main_node="/root/gui/LFOs/LFO_Display/LFO_Display/Display/Display/Glass",
		--	},
		--	blend_mode="normal"
	    --},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/LFOs/LFO_Display/LFO_Display/Display/Display/Pixels",
			},
			display_width_pixels = 112,
			display_height_pixels = 77,
			draw_function="display_lfo",
			gesture_function="recognize_gesture_lfo",
			values={
				"/custom_properties/lfo_select",
				"/custom_properties/lfo1_waveform",
				"/custom_properties/lfo2_waveform",
				"/custom_properties/lfo3_waveform",
				"/custom_properties/lfo_waveform_1",
				"/custom_properties/lfo_waveform_2", -- no_gen
				"/custom_properties/lfo_waveform_3",
				"/custom_properties/lfo_waveform_4",
				"/custom_properties/lfo_waveform_5",
				"/custom_properties/lfo_waveform_6",
				"/custom_properties/lfo_waveform_7",
				"/custom_properties/lfo_waveform_8",
				"/custom_properties/lfo_waveform_9",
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
				"/custom_properties/lfo_waveform_50",
				"/custom_properties/lfo_waveform_51",
				"/custom_properties/lfo_waveform_52",
				"/custom_properties/lfo_waveform_53",
				"/custom_properties/lfo_waveform_54",
				"/custom_properties/lfo_waveform_55",
				"/custom_properties/lfo_waveform_56",
			},
			-- ui_text = "Change LFO 1 Waveform"
			-- ui_text = "Change LFO 2 Waveform"
			-- ui_text = "Change LFO 3 Waveform"
        },
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_1",
			-- ui_name = "Waveform 1"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_2",
			-- ui_name = "Waveform 2"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_3",
			-- ui_name = "Waveform 3"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_4",
			-- ui_name = "Waveform 4"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_5",
			-- ui_name = "Waveform 5"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_6",
			-- ui_name = "Waveform 6"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_7",
			-- ui_name = "Waveform 7"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_8",
			-- ui_name = "Waveform 8"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_9",
			-- ui_name = "Waveform 9"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_10",
			-- ui_name = "Waveform 10"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_11",
			-- ui_name = "Waveform 11"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_12",
			-- ui_name = "Waveform 12"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_13",
			-- ui_name = "Waveform 13"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_14",
			-- ui_name = "Waveform 14"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_15",
			-- ui_name = "Waveform 15"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_16",
			-- ui_name = "Waveform 16"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_17",
			-- ui_name = "Waveform 17"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_18",
			-- ui_name = "Waveform 18"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_19",
			-- ui_name = "Waveform 19"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_20",
			-- ui_name = "Waveform 20"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_21",
			-- ui_name = "Waveform 21"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_22",
			-- ui_name = "Waveform 22"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_23",
			-- ui_name = "Waveform 23"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_24",
			-- ui_name = "Waveform 24"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_25",
			-- ui_name = "Waveform 25"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_26",
			-- ui_name = "Waveform 26"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_27",
			-- ui_name = "Waveform 27"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_28",
			-- ui_name = "Waveform 28"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_29",
			-- ui_name = "Waveform 29"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_30",
			-- ui_name = "Waveform 30"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_31",
			-- ui_name = "Waveform 31"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_32",
			-- ui_name = "Waveform 32"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_33",
			-- ui_name = "Waveform 33"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_34",
			-- ui_name = "Waveform 34"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_35",
			-- ui_name = "Waveform 35"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_36",
			-- ui_name = "Waveform 36"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_37",
			-- ui_name = "Waveform 37"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_38",
			-- ui_name = "Waveform 38"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_39",
			-- ui_name = "Waveform 39"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_40",
			-- ui_name = "Waveform 40"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_41",
			-- ui_name = "Waveform 41"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_42",
			-- ui_name = "Waveform 42"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_43",
			-- ui_name = "Waveform 43"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_44",
			-- ui_name = "Waveform 44"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_45",
			-- ui_name = "Waveform 45"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_46",
			-- ui_name = "Waveform 46"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_47",
			-- ui_name = "Waveform 47"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_48",
			-- ui_name = "Waveform 48"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_49",
			-- ui_name = "Waveform 49"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_50",
			-- ui_name = "Waveform 50"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_51",
			-- ui_name = "Waveform 51"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_52",
			-- ui_name = "Waveform 52"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_53",
			-- ui_name = "Waveform 53"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_54",
			-- ui_name = "Waveform 54"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_55",
			-- ui_name = "Waveform 55"
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/lfo_waveform_56",
			-- ui_name = "Waveform 56"
			-- rt_owner = true
		--},
		-- ui_group = "Envelopes"
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Mod_Envelope/Mod_Env_1_Button",
				boundaries={left=-6, right=6, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/mod_env_select",
			index = 0,
			-- min = 0
			-- max = 2
			-- ui_name = "Mod Envelope Selection"
            -- short_ui_name = "MEnv Sel"
            -- shortest_ui_name = "MSel"
            -- midi_cc = remote_only
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Mod_Envelope/Mod_Env_2_Button",
				boundaries={left=-6, right=6, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/mod_env_select",
			index = 1,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Mod_Envelope/Mod_Env_3_Button",
				boundaries={left=-6, right=6, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/mod_env_select",
			index = 2,
		},
		 --jbox.string{
            -- value = "/custom_properties/env_updating_string",
            -- ui_name = "Envelope Updating String",
            -- default = ""
            -- persistence = "none",
        --},
		--jbox.number{
			-- value = "/custom_properties/mod_env1_mode",
			-- ui_name = "Mod Envelope 1 Mode"
			-- short_ui_name = "M1 Mode"
			-- shortest_ui_name = "M1Md"
			-- ui_selector_text = "Sus 0"
			-- ui_selector_text = "Sus 1"
			-- ui_selector_text = "Sus 2"
			-- ui_selector_text = "Sus 3"
			-- ui_selector_text = "Sus 4"
			-- ui_selector_text = "Sus Off"
			-- ui_selector_text = "Shot"
			-- ui_selector_text = "Editor"
			-- default = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env2_mode",
			-- ui_name = "Mod Envelope 2 Mode"
			-- short_ui_name = "M2 Mode"
			-- shortest_ui_name = "M2Md"
			-- ui_selector_text = "Sus 0"
			-- ui_selector_text = "Sus 1"
			-- ui_selector_text = "Sus 2"
			-- ui_selector_text = "Sus 3"
			-- ui_selector_text = "Sus 4"
			-- ui_selector_text = "Sus Off"
			-- ui_selector_text = "Shot"
			-- ui_selector_text = "Editor"
			-- default = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env3_mode",
			-- ui_name = "Mod Envelope 3 Mode"
			-- short_ui_name = "M3 Mode"
			-- shortest_ui_name = "M3Md"
			-- ui_selector_text = "Sus 0"
			-- ui_selector_text = "Sus 1"
			-- ui_selector_text = "Sus 2"
			-- ui_selector_text = "Sus 3"
			-- ui_selector_text = "Sus 4"
			-- ui_selector_text = "Sus Off"
			-- ui_selector_text = "Shot"
			-- ui_selector_text = "Editor"
			-- default = 2
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Envelope/Mode_Value",
			},
			display_width_pixels = 84,
			display_height_pixels = 19,
			draw_function="display_mod_env_mode",
			gesture_function="recognize_gesture_mod_env_mode",
			values={
				"/custom_properties/mod_env_select",
				"/custom_properties/mod_env1_mode",
				"/custom_properties/mod_env2_mode",
				"/custom_properties/mod_env3_mode",
			},
			-- ui_text = "Change Mod Envelope 1 Mode"
			-- ui_text = "Change Mod Envelope 2 Mode"
			-- ui_text = "Change Mod Envelope 3 Mode"
        },
		--jbox.number{
			-- value = "/custom_properties/mod_env1_units",
			-- ui_name = "Mod Envelope 1 Units"
			-- short_ui_name = "M1 Units"
			-- shortest_ui_name = "M1Un"
			-- ui_selector_text = "Sec"
			-- ui_selector_text = "Div"
			-- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env2_units",
			-- ui_name = "Mod Envelope 2 Units"
			-- short_ui_name = "M2 Units"
			-- shortest_ui_name = "M2Un"
			-- ui_selector_text = "Sec"
			-- ui_selector_text = "Div"
			-- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env3_units",
			-- ui_name = "Mod Envelope 3 Units"
			-- short_ui_name = "M3 Units"
			-- shortest_ui_name = "M3Un"
			-- ui_selector_text = "Sec"
			-- ui_selector_text = "Div"
			-- default = 0
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Envelope/Units_Value",
			},
			display_width_pixels = 42,
			display_height_pixels = 18,
			draw_function="display_mod_env_units",
			gesture_function="recognize_gesture_mod_env_units",
			values={
				"/custom_properties/mod_env_select",
				"/custom_properties/mod_env1_units",
				"/custom_properties/mod_env2_units",
				"/custom_properties/mod_env3_units",
			},
			-- ui_text = "Change Mod Envelope 1 Units"
			-- ui_text = "Change Mod Envelope 2 Units"
			-- ui_text = "Change Mod Envelope 3 Units"
        },
		--jbox.number{
			-- value = "/custom_properties/mod_env1_loop",
			-- ui_name = "Mod Envelope 1 Loop"
			-- short_ui_name = "M1 Loop"
			-- shortest_ui_name = "M1Lp"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Reset"
			-- ui_selector_text = "LFO"
			-- ui_selector_text = "ALR"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "64/4"
			-- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env2_loop",
			-- ui_name = "Mod Envelope 2 Loop"
			-- short_ui_name = "M2 Loop"
			-- shortest_ui_name = "M2Lp"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Reset"
			-- ui_selector_text = "LFO"
			-- ui_selector_text = "ALR"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "64/4"
			-- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env3_loop",
			-- ui_name = "Mod Envelope 3 Loop"
			-- short_ui_name = "M3 Loop"
			-- shortest_ui_name = "M3Lp"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Reset"
			-- ui_selector_text = "LFO"
			-- ui_selector_text = "ALR"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "64/4"
			-- default = 0
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Envelope/Loop_Value",
			},
			display_width_pixels = 84,
			display_height_pixels = 19,
			draw_function="display_mod_env_loop",
			gesture_function="recognize_gesture_mod_env_loop",
			values={
				"/custom_properties/mod_env_select",
				"/custom_properties/mod_env1_loop",
				"/custom_properties/mod_env2_loop",
				"/custom_properties/mod_env3_loop",
			},
			-- ui_text = "Change Mod Envelope 1 Loop"
			-- ui_text = "Change Mod Envelope 2 Loop"
			-- ui_text = "Change Mod Envelope 3 Loop"
        },
		--jbox.number{
			-- value = "/custom_properties/mod_env1_scale",
			-- ui_name = "Mod Envelope 1 Scale"
			-- short_ui_name = "M1 Scale"
			-- shortest_ui_name = "M1Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M2 Env"
			-- ui_selector_text = "M3 Env"
			-- ui_selector_text = "A1 Env"
			-- ui_selector_text = "A2 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env2_scale",
			-- ui_name = "Mod Envelope 2 Scale"
			-- short_ui_name = "M2 Scale"
			-- shortest_ui_name = "M2Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M1 Env"
			-- ui_selector_text = "M3 Env"
			-- ui_selector_text = "A1 Env"
			-- ui_selector_text = "A2 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/mod_env3_scale",
			-- ui_name = "Mod Envelope 3 Scale"
			-- short_ui_name = "M3 Scale"
			-- shortest_ui_name = "M3Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M1 Env"
			-- ui_selector_text = "M2 Env"
			-- ui_selector_text = "A1 Env"
			-- ui_selector_text = "A2 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- default = 0
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Envelope/Scale_Value",
			},
			display_width_pixels = 84,
			display_height_pixels = 19,
			draw_function="display_mod_env_scale",
			gesture_function="recognize_gesture_mod_env_scale",
			values={
				"/custom_properties/mod_env_select",
				"/custom_properties/mod_env1_scale",
				"/custom_properties/mod_env2_scale",
				"/custom_properties/mod_env3_scale",
			},
			-- ui_text = "Change Mod Envelope 1 Scale"
			-- ui_text = "Change Mod Envelope 2 Scale"
			-- ui_text = "Change Mod Envelope 3 Scale"
        },
		jbox.value_display{
			graphics={
				main_node="/root/gui/Mod_Envelope/Scale_Amount_Value",
				boundaries={left=-13.2, right=13.2, bottom=-6, top=6},
			},
			text_style = "Small LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value_switch = "/custom_properties/mod_env_select",
			values = {
				"/custom_properties/mod_env1_scale_amount",
				-- ui_name = "Mod Envelope 1 Scale Amount"
				-- short_ui_name = "M1 Scl A"
				-- shortest_ui_name = "M1SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
				"/custom_properties/mod_env2_scale_amount",
				-- ui_name = "Mod Envelope 2 Scale Amount"
				-- short_ui_name = "M2 Scl A"
				-- shortest_ui_name = "M2SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
				"/custom_properties/mod_env3_scale_amount",
				-- ui_name = "Mod Envelope 3 Scale Amount"
				-- short_ui_name = "M3 Scl A"
				-- shortest_ui_name = "M3SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
			},
		},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Envelope/Envelope_Display/Envelope_Display/Display/Display/Pixels",
			},
			display_width_pixels = 213,
			display_height_pixels = 101,
			draw_function="display_mod_env",
			gesture_function="recognize_gesture_mod_env",
			values={
				"/custom_properties/double_click_timer",
				"/custom_properties/double_click_snapshot",
				"/custom_properties/env_copy_buffer",
				"/custom_properties/editor_copy_buffer",
				"/custom_properties/env_updating_string",
				"/custom_properties/mod_env_select",
				"/custom_properties/mod_env1_mode",
				"/custom_properties/mod_env1_units",
				"/custom_properties/mod_env1_scale",
				"/custom_properties/mod_env1_scale_amount",
				"/custom_properties/mod_env1_loop",
				"/custom_properties/mod_env1_loop_start",
				"/custom_properties/mod_env1_loop_end",
				"/custom_properties/mod_env1_level0",
				"/custom_properties/mod_env1_level1",
				"/custom_properties/mod_env1_level2",
				"/custom_properties/mod_env1_level3",
				"/custom_properties/mod_env1_level4",
				"/custom_properties/mod_env1_curve1",
				"/custom_properties/mod_env1_curve2",
				"/custom_properties/mod_env1_curve3",
				"/custom_properties/mod_env1_curve4",
				"/custom_properties/mod_env1_time1_sec",
				"/custom_properties/mod_env1_time2_sec",
				"/custom_properties/mod_env1_time3_sec",
				"/custom_properties/mod_env1_time4_sec",
				"/custom_properties/mod_env1_time1_div",
				"/custom_properties/mod_env1_time2_div",
				"/custom_properties/mod_env1_time3_div",
				"/custom_properties/mod_env1_time4_div",
				"/custom_properties/mod_env1_draw_points",
				"/custom_properties/mod_env1_draw_time_sec",
				"/custom_properties/mod_env1_draw_time_div",
				"/custom_properties/mod_env1_draw_loop_start",
				"/custom_properties/mod_env1_draw_loop_end",
				"/custom_properties/mod_env1_draw_sustain_stage",
				"/custom_properties/mod_env2_mode",
				"/custom_properties/mod_env2_units",
				"/custom_properties/mod_env2_scale",
				"/custom_properties/mod_env2_scale_amount",
				"/custom_properties/mod_env2_loop",
				"/custom_properties/mod_env2_loop_start",
				"/custom_properties/mod_env2_loop_end",
				"/custom_properties/mod_env2_level0",
				"/custom_properties/mod_env2_level1",
				"/custom_properties/mod_env2_level2",
				"/custom_properties/mod_env2_level3",
				"/custom_properties/mod_env2_level4",
				"/custom_properties/mod_env2_curve1",
				"/custom_properties/mod_env2_curve2",
				"/custom_properties/mod_env2_curve3",
				"/custom_properties/mod_env2_curve4",
				"/custom_properties/mod_env2_time1_sec",
				"/custom_properties/mod_env2_time2_sec",
				"/custom_properties/mod_env2_time3_sec",
				"/custom_properties/mod_env2_time4_sec",
				"/custom_properties/mod_env2_time1_div",
				"/custom_properties/mod_env2_time2_div",
				"/custom_properties/mod_env2_time3_div",
				"/custom_properties/mod_env2_time4_div",
				"/custom_properties/mod_env2_draw_points",
				"/custom_properties/mod_env2_draw_time_sec",
				"/custom_properties/mod_env2_draw_time_div",
				"/custom_properties/mod_env2_draw_loop_start",
				"/custom_properties/mod_env2_draw_loop_end",
				"/custom_properties/mod_env2_draw_sustain_stage",
				"/custom_properties/mod_env3_mode",
				"/custom_properties/mod_env3_units",
				"/custom_properties/mod_env3_scale",
				"/custom_properties/mod_env3_scale_amount",
				"/custom_properties/mod_env3_loop",
				"/custom_properties/mod_env3_loop_start",
				"/custom_properties/mod_env3_loop_end",
				"/custom_properties/mod_env3_level0",
				"/custom_properties/mod_env3_level1",
				"/custom_properties/mod_env3_level2",
				"/custom_properties/mod_env3_level3",
				"/custom_properties/mod_env3_level4",
				"/custom_properties/mod_env3_curve1",
				"/custom_properties/mod_env3_curve2",
				"/custom_properties/mod_env3_curve3",
				"/custom_properties/mod_env3_curve4",
				"/custom_properties/mod_env3_time1_sec",
				"/custom_properties/mod_env3_time2_sec",
				"/custom_properties/mod_env3_time3_sec",
				"/custom_properties/mod_env3_time4_sec",
				"/custom_properties/mod_env3_time1_div",
				"/custom_properties/mod_env3_time2_div",
				"/custom_properties/mod_env3_time3_div",
				"/custom_properties/mod_env3_time4_div",
				"/custom_properties/mod_env3_draw_points",
				"/custom_properties/mod_env3_draw_time_sec",
				"/custom_properties/mod_env3_draw_time_div",
				"/custom_properties/mod_env3_draw_loop_start",
				"/custom_properties/mod_env3_draw_loop_end",
				"/custom_properties/mod_env3_draw_sustain_stage",
			},
			-- ui_text = "Change Mod Envelope 1 Time 1"
			-- ui_text = "Change Mod Envelope 1 Time 2"
			-- ui_text = "Change Mod Envelope 1 Time 3"
			-- ui_text = "Change Mod Envelope 1 Time 4"
			-- ui_text = "Change Mod Envelope 2 Time 1"
			-- ui_text = "Change Mod Envelope 2 Time 2"
			-- ui_text = "Change Mod Envelope 2 Time 3"
			-- ui_text = "Change Mod Envelope 2 Time 4"
			-- ui_text = "Change Mod Envelope 3 Time 1"
			-- ui_text = "Change Mod Envelope 3 Time 2"
			-- ui_text = "Change Mod Envelope 3 Time 3"
			-- ui_text = "Change Mod Envelope 3 Time 4"
			-- ui_text = "Change Mod Envelope 1 Level 0"
			-- ui_text = "Change Mod Envelope 1 Level 1"
			-- ui_text = "Change Mod Envelope 1 Level 2"
			-- ui_text = "Change Mod Envelope 1 Level 3"
			-- ui_text = "Change Mod Envelope 1 Level 4"
			-- ui_text = "Change Mod Envelope 2 Level 0"
			-- ui_text = "Change Mod Envelope 2 Level 1"
			-- ui_text = "Change Mod Envelope 2 Level 2"
			-- ui_text = "Change Mod Envelope 2 Level 3"
			-- ui_text = "Change Mod Envelope 2 Level 4"
			-- ui_text = "Change Mod Envelope 3 Level 0"
			-- ui_text = "Change Mod Envelope 3 Level 1"
			-- ui_text = "Change Mod Envelope 3 Level 2"
			-- ui_text = "Change Mod Envelope 3 Level 3"
			-- ui_text = "Change Mod Envelope 3 Level 4"
			-- ui_text = "Change Mod Envelope 1 Curve 1"
			-- ui_text = "Change Mod Envelope 1 Curve 2"
			-- ui_text = "Change Mod Envelope 1 Curve 3"
			-- ui_text = "Change Mod Envelope 1 Curve 4"
			-- ui_text = "Change Mod Envelope 2 Curve 1"
			-- ui_text = "Change Mod Envelope 2 Curve 2"
			-- ui_text = "Change Mod Envelope 2 Curve 3"
			-- ui_text = "Change Mod Envelope 2 Curve 4"
			-- ui_text = "Change Mod Envelope 3 Curve 1"
			-- ui_text = "Change Mod Envelope 3 Curve 2"
			-- ui_text = "Change Mod Envelope 3 Curve 3"
			-- ui_text = "Change Mod Envelope 3 Curve 4"
			-- ui_text = "Change Mod Envelope 1 Stage 1"
			-- ui_text = "Change Mod Envelope 1 Stage 2"
			-- ui_text = "Change Mod Envelope 1 Stage 3"
			-- ui_text = "Change Mod Envelope 1 Stage 4"
			-- ui_text = "Change Mod Envelope 2 Stage 1"
			-- ui_text = "Change Mod Envelope 2 Stage 2"
			-- ui_text = "Change Mod Envelope 2 Stage 3"
			-- ui_text = "Change Mod Envelope 2 Stage 4"
			-- ui_text = "Change Mod Envelope 3 Stage 1"
			-- ui_text = "Change Mod Envelope 3 Stage 2"
			-- ui_text = "Change Mod Envelope 3 Stage 3"
			-- ui_text = "Change Mod Envelope 3 Stage 4"
			-- ui_text = "Change Mod Envelope 1 Loop Start"
			-- ui_text = "Change Mod Envelope 2 Loop Start"
			-- ui_text = "Change Mod Envelope 3 Loop Start"
			-- ui_text = "Change Mod Envelope 1 Loop End"
			-- ui_text = "Change Mod Envelope 2 Loop End"
			-- ui_text = "Change Mod Envelope 3 Loop End"
			-- ui_text = "Change Mod Envelope 1 Editor Time"
			-- ui_text = "Change Mod Envelope 2 Editor Time"
			-- ui_text = "Change Mod Envelope 3 Editor Time"
			-- ui_text = "Change Mod Envelope 1 Editor Stage"
			-- ui_text = "Change Mod Envelope 2 Editor Stage"
			-- ui_text = "Change Mod Envelope 3 Editor Stage"
			-- ui_text = "Copy Envelope"
			-- ui_text = "Paste Envelope"
			-- ui_text = "Reset Envelope"
			-- ui_text = "Copy Editor"
			-- ui_text = "Paste Editor"
			-- ui_text = "Reset Editor"
			-- ui_text = "Load Editor Preset"
        },
		--jbox.number{
			-- value="/custom_properties/mod_env1_loop_start",
			-- ui_name = "Mod Envelope 1 Loop Start"
			-- short_ui_name = "M1 LS"
			-- shortest_ui_name = "M1LS"
			-- min = 0
			-- max = 3
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_loop_end",
			-- ui_name = "Mod Envelope 1 Loop End"
			-- short_ui_name = "M1 LE"
			-- shortest_ui_name = "M1LE"
			-- min = 1
			-- max = 4
            -- default = 4
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_loop_start",
			-- ui_name = "Mod Envelope 2 Loop Start"
			-- short_ui_name = "M2 LS"
			-- shortest_ui_name = "M2LS"
			-- min = 0
			-- max = 3
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_loop_end",
			-- ui_name = "Mod Envelope 2 Loop End"
			-- short_ui_name = "M2 LE"
			-- shortest_ui_name = "M2LE"
			-- min = 1
			-- max = 4
            -- default = 4
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_loop_start",
			-- ui_name = "Mod Envelope 3 Loop Start"
			-- short_ui_name = "M3 LS"
			-- shortest_ui_name = "M3LS"
			-- min = 0
			-- max = 3
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_loop_end",
			-- ui_name = "Mod Envelope 3 Loop End"
			-- short_ui_name = "M3 LE"
			-- shortest_ui_name = "M3LE"
			-- min = 1
			-- max = 4
            -- default = 4
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_draw_loop_start",
			-- ui_name = "Mod Envelope 1 Editor Loop Start"
			-- short_ui_name = "M1 E LS"
			-- shortest_ui_name = "M1LS"
			-- min = 0
			-- max = 100
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_draw_loop_end",
			-- ui_name = "Mod Envelope 1 Editor Loop End"
			-- short_ui_name = "M1 E LE"
			-- shortest_ui_name = "M1LE"
			-- min = 1
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_draw_sustain_stage",
			-- ui_name = "Mod Envelope 1 Editor Sustain Stage"
			-- short_ui_name = "M1 E SS"
			-- shortest_ui_name = "M1SS"
			-- min = 0
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_draw_loop_start",
			-- ui_name = "Mod Envelope 2 Editor Loop Start"
			-- short_ui_name = "M2 E LS"
			-- shortest_ui_name = "M2LS"
			-- min = 0
			-- max = 100
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_draw_loop_end",
			-- ui_name = "Mod Envelope 2 Editor Loop End"
			-- short_ui_name = "M2 E LE"
			-- shortest_ui_name = "M2LE"
			-- min = 1
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_draw_sustain_stage",
			-- ui_name = "Mod Envelope 2 Editor Sustain Stage"
			-- short_ui_name = "M2 E SS"
			-- shortest_ui_name = "M2SS"
			-- min = 0
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_draw_loop_start",
			-- ui_name = "Mod Envelope 3 Editor Loop Start"
			-- short_ui_name = "M3 E LS"
			-- shortest_ui_name = "M3LS"
			-- min = 0
			-- max = 100
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_draw_loop_end",
			-- ui_name = "Mod Envelope 3 Editor Loop End"
			-- short_ui_name = "M3 E LE"
			-- shortest_ui_name = "M3LE"
			-- min = 1
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_draw_sustain_stage",
			-- ui_name = "Mod Envelope 3 Editor Sustain Stage"
			-- short_ui_name = "M3 E SS"
			-- shortest_ui_name = "M3SS"
			-- min = 0
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_level0",
			-- ui_name = "Mod Envelope 1 Level 0"
			-- short_ui_name = "M1 L0"
			-- shortest_ui_name = "M1L0"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time1_sec",
			-- ui_name = "Mod Envelope 1 Time 1 Sec"
			-- short_ui_name = "M1 T1 S"
			-- shortest_ui_name = "M1T1"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.1
			-- decimals = 3
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time1_div",
			-- ui_name = "Mod Envelope 1 Time 1 Div"
			-- short_ui_name = "M1 T1 D"
			-- shortest_ui_name = "M1D1"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_curve1",
			-- ui_name = "Mod Envelope 1 Curve 1"
			-- short_ui_name = "M1 C1"
			-- shortest_ui_name = "M1C1"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_level1",
			-- ui_name = "Mod Envelope 1 Level 1"
			-- short_ui_name = "M1 L1"
			-- shortest_ui_name = "M1L1"
			-- min = 0
			-- max = 10
            -- default = 10
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time2_sec",
			-- ui_name = "Mod Envelope 1 Time 2 Sec"
			-- short_ui_name = "M1 T2 S"
			-- shortest_ui_name = "M1T2"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time2_div",
			-- ui_name = "Mod Envelope 1 Time 2 Div"
			-- short_ui_name = "M1 T2 D"
			-- shortest_ui_name = "M1D2"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_curve2",
			-- ui_name = "Mod Envelope 1 Curve 2"
			-- short_ui_name = "M1 C2"
			-- shortest_ui_name = "M1C2"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_level2",
			-- ui_name = "Mod Envelope 1 Level 2"
			-- short_ui_name = "M1 L2"
			-- shortest_ui_name = "M1L2"
			-- min = 0
			-- max = 10
            -- default = 7.5
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time3_sec",
			-- ui_name = "Mod Envelope 1 Time 3 Sec"
			-- short_ui_name = "M1 T3 S"
			-- shortest_ui_name = "M1T3"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time3_div",
			-- ui_name = "Mod Envelope 1 Time 3 Div"
			-- short_ui_name = "M1 T3 D"
			-- shortest_ui_name = "M1D3"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--}
		--jbox.number{
			-- value="/custom_properties/mod_env1_curve3",
			-- ui_name = "Mod Envelope 1 Curve 3"
			-- short_ui_name = "M1 C3"
			-- shortest_ui_name = "M1C3"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_level3",
			-- ui_name = "Mod Envelope 1 Level 3"
			-- short_ui_name = "M1 L3"
			-- shortest_ui_name = "M1L3"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time4_sec",
			-- ui_name = "Mod Envelope 1 Time 4 Sec"
			-- short_ui_name = "M1 T4 S"
			-- shortest_ui_name = "M1T4"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_curve4",
			-- ui_name = "Mod Envelope 1 Curve 4"
			-- short_ui_name = "M1 C4"
			-- shortest_ui_name = "M1C4"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_time4_div",
			-- ui_name = "Mod Envelope 1 Time 4 Div"
			-- short_ui_name = "M1 T4 D"
			-- shortest_ui_name = "M1D4"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_level4",
			-- ui_name = "Mod Envelope 1 Level 4"
			-- short_ui_name = "M1 L4"
			-- shortest_ui_name = "M1L4"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.string{
            -- value = "/custom_properties/mod_env1_draw_points"
            -- ui_name = "Mod Envelope 1 Editor Points"
            -- default = "000000007f0000007e0000007f000000000000007e000000"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_draw_time_sec",
			-- ui_name = "Mod Envelope 1 Editor Time Sec"
			-- short_ui_name = "M1 ET S"
			-- shortest_ui_name = "M1ES"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.675
			-- decimals = 3
			-- units = "s"
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env1_draw_time_div",
			-- ui_name = "Mod Envelope 1 Editor Time Div"
			-- short_ui_name = "M1 ET D"
			-- shortest_ui_name = "M1ED"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 15
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_level0",
			-- ui_name = "Mod Envelope 2 Level 0"
			-- short_ui_name = "M2 L0"
			-- shortest_ui_name = "M2L0"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time1_sec",
			-- ui_name = "Mod Envelope 2 Time 1 Sec"
			-- short_ui_name = "M2 T1 S"
			-- shortest_ui_name = "M2T1"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.1
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time1_div",
			-- ui_name = "Mod Envelope 2 Time 1 Div"
			-- short_ui_name = "M2 T1 D"
			-- shortest_ui_name = "M2D1"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_curve1",
			-- ui_name = "Mod Envelope 2 Curve 1"
			-- short_ui_name = "M2 C1"
			-- shortest_ui_name = "M2C1"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_level1",
			-- ui_name = "Mod Envelope 2 Level 1"
			-- short_ui_name = "M2 L1"
			-- shortest_ui_name = "M2L1"
			-- min = 0
			-- max = 10
            -- default = 10
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time2_sec",
			-- ui_name = "Mod Envelope 2 Time 2 Sec"
			-- short_ui_name = "M2 T2 S"
			-- shortest_ui_name = "M2T2"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time2_div",
			-- ui_name = "Mod Envelope 2 Time 2 Div"
			-- short_ui_name = "M2 T2 D"
			-- shortest_ui_name = "M2D2"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_curve2",
			-- ui_name = "Mod Envelope 2 Curve 2"
			-- short_ui_name = "M2 C2"
			-- shortest_ui_name = "M2C2"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_level2",
			-- ui_name = "Mod Envelope 2 Level 2"
			-- short_ui_name = "M2 L2"
			-- shortest_ui_name = "M2L2"
			-- min = 0
			-- max = 10
            -- default = 7.5
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time3_sec",
			-- ui_name = "Mod Envelope 2 Time 3 Sec"
			-- short_ui_name = "M2 T3 S"
			-- shortest_ui_name = "M2T3"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time3_div",
			-- ui_name = "Mod Envelope 2 Time 3 Div"
			-- short_ui_name = "M2 T3 D"
			-- shortest_ui_name = "M2D3"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_curve3",
			-- ui_name = "Mod Envelope 2 Curve 3"
			-- short_ui_name = "M2 C3"
			-- shortest_ui_name = "M2C3"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_level3",
			-- ui_name = "Mod Envelope 2 Level 3"
			-- short_ui_name = "M2 L3"
			-- shortest_ui_name = "M2L3"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time4_sec",
			-- ui_name = "Mod Envelope 2 Time 4 Sec"
			-- short_ui_name = "M2 T4 S"
			-- shortest_ui_name = "M2T4"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_time4_div",
			-- ui_name = "Mod Envelope 2 Time 4 Div"
			-- short_ui_name = "M2 T4 D"
			-- shortest_ui_name = "M2D4"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_curve4",
			-- ui_name = "Mod Envelope 2 Curve 4"
			-- short_ui_name = "M2 C4"
			-- shortest_ui_name = "M2C4"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_level4",
			-- ui_name = "Mod Envelope 2 Level 4"
			-- short_ui_name = "M2 L4"
			-- shortest_ui_name = "M2L4"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.string{
            -- value = "/custom_properties/mod_env2_draw_points"
            -- ui_name = "Mod Envelope 2 Editor Points"
            -- default = "000000007f0000007e0000007f000000000000007e000000"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_draw_time_sec",
			-- ui_name = "Mod Envelope 2 Editor Time Sec"
			-- short_ui_name = "M2 ET S"
			-- shortest_ui_name = "M2ES"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.675
			-- decimals = 3
			-- units = "s"
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env2_draw_time_div",
			-- ui_name = "Mod Envelope 2 Editor Time Div"
			-- short_ui_name = "M2 ET D"
			-- shortest_ui_name = "M1ED"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 15
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_level0",
			-- ui_name = "Mod Envelope 3 Level 0"
			-- short_ui_name = "M3 L0"
			-- shortest_ui_name = "M3L0"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time1_sec",
			-- ui_name = "Mod Envelope 3 Time 1 Sec"
			-- short_ui_name = "M3 T1 S"
			-- shortest_ui_name = "M3T1"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.1
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time1_div",
			-- ui_name = "Mod Envelope 3 Time 1 Div"
			-- short_ui_name = "M3 T1 D"
			-- shortest_ui_name = "M3D1"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_curve1",
			-- ui_name = "Mod Envelope 3 Curve 1"
			-- short_ui_name = "M3 C1"
			-- shortest_ui_name = "M3C1"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_level1",
			-- ui_name = "Mod Envelope 3 Level 1"
			-- short_ui_name = "M3 L1"
			-- shortest_ui_name = "M3L1"
			-- min = 0
			-- max = 10
            -- default = 10
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time2_sec",
			-- ui_name = "Mod Envelope 3 Time 2 Sec"
			-- short_ui_name = "M3 T2 S"
			-- shortest_ui_name = "M3T2"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time2_div",
			-- ui_name = "Mod Envelope 3 Time 2 Div"
			-- short_ui_name = "M3 T2 D"
			-- shortest_ui_name = "M3D2"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_curve2",
			-- ui_name = "Mod Envelope 3 Curve 2"
			-- short_ui_name = "M3 C2"
			-- shortest_ui_name = "M3C2"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_level2",
			-- ui_name = "Mod Envelope 3 Level 2"
			-- short_ui_name = "M3 L2"
			-- shortest_ui_name = "M3L2"
			-- min = 0
			-- max = 10
            -- default = 7.5
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time3_sec",
			-- ui_name = "Mod Envelope 3 Time 3 Sec"
			-- short_ui_name = "M3 T3 S"
			-- shortest_ui_name = "M3T3"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time3_div",
			-- ui_name = "Mod Envelope 3 Time 3 Div"
			-- short_ui_name = "M3 T3 D"
			-- shortest_ui_name = "M3D3"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_curve3",
			-- ui_name = "Mod Envelope 3 Curve 3"
			-- short_ui_name = "M3 C3"
			-- shortest_ui_name = "M3C3"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_level3",
			-- ui_name = "Mod Envelope 3 Level 3"
			-- short_ui_name = "M3 L3"
			-- shortest_ui_name = "M3L3"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time4_sec",
			-- ui_name = "Mod Envelope 3 Time 4 Sec"
			-- short_ui_name = "M3 T4 S"
			-- shortest_ui_name = "M3T4"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_time4_div",
			-- ui_name = "Mod Envelope 3 Time 4 Div"
			-- short_ui_name = "M3 T4 D"
			-- shortest_ui_name = "M3D4"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_curve4",
			-- ui_name = "Mod Envelope 3 Curve 4"
			-- short_ui_name = "M3 C4"
			-- shortest_ui_name = "M3C4"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_level4",
			-- ui_name = "Mod Envelope 3 Level 4"
			-- short_ui_name = "M3 L4"
			-- shortest_ui_name = "M3L4"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.string{
            -- value = "/custom_properties/mod_env3_draw_points"
            -- ui_name = "Mod Envelope 3 Editor Points"
            -- default = "000000007f0000007e0000007f000000000000007e000000"
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_draw_time_sec",
			-- ui_name = "Mod Envelope 3 Editor Time Sec"
			-- short_ui_name = "M3 ET S"
			-- shortest_ui_name = "M3ES"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.675
			-- decimals = 3
			-- units = "s"
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/mod_env3_draw_time_div",
			-- ui_name = "Mod Envelope 3 Editor Time Div"
			-- short_ui_name = "M3 ET D"
			-- shortest_ui_name = "M3ED"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 15
			-- midi_cc = remote_only
		--},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Amp_Envelope/Amp_Env_1_Button",
				boundaries={left=-6, right=6, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/amp_env_select",
			index = 0,
			-- min = 0
			-- max = 1
			-- ui_name = "Amp Envelope Selection"
            -- short_ui_name = "AEnv Sel"
            -- shortest_ui_name = "ASel"
            -- midi_cc = remote_only
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Amp_Envelope/Amp_Env_2_Button",
				boundaries={left=-6, right=6, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/amp_env_select",
			index = 1,
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Amp_Envelope/Amp_Env_12_Button",
				boundaries={left=-6, right=6, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/amp_env_1_2_connect",
			-- ui_name = "Amp Envelope 1 to Amp 2"
			-- short_ui_name = "A1 to A2"
			-- shortest_ui_name = "A12"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- midi_cc = remote_only
		},
		--jbox.number{
			-- value = "/custom_properties/amp_env1_mode",
			-- ui_name = "Amp Envelope 1 Mode"
			-- short_ui_name = "A1 Mode"
			-- shortest_ui_name = "A1Md"
			-- ui_selector_text = "Sus 0"
			-- ui_selector_text = "Sus 1"
			-- ui_selector_text = "Sus 2"
			-- ui_selector_text = "Sus 3"
			-- ui_selector_text = "Sus 4"
			-- ui_selector_text = "Sus Off"
			-- ui_selector_text = "Shot"
			-- ui_selector_text = "Editor"
			-- default = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/amp_env2_mode",
			-- ui_name = "Amp Envelope 2 Mode"
			-- short_ui_name = "A2 Mode"
			-- shortest_ui_name = "A2Md"
			-- ui_selector_text = "Sus 0"
			-- ui_selector_text = "Sus 1"
			-- ui_selector_text = "Sus 2"
			-- ui_selector_text = "Sus 3"
			-- ui_selector_text = "Sus 4"
			-- ui_selector_text = "Sus Off"
			-- ui_selector_text = "Shot"
			-- ui_selector_text = "Editor"
			-- default = 2
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Amp_Envelope/Mode_Value",
			},
			display_width_pixels = 42,
			display_height_pixels = 18,
			draw_function="display_amp_env_mode",
			gesture_function="recognize_gesture_amp_env_mode",
			values={
				"/custom_properties/amp_env_select",
				"/custom_properties/amp_env1_mode",
				"/custom_properties/amp_env2_mode",
			},
			-- ui_text = "Change Amp Envelope 1 Mode"
			-- ui_text = "Change Amp Envelope 2 Mode"
        },
		--jbox.number{
			-- value = "/custom_properties/amp_env1_units",
			-- ui_name = "Amp Envelope 1 Units"
			-- short_ui_name = "A1 Units"
			-- shortest_ui_name = "A1Un"
			-- ui_selector_text = "Sec"
			-- ui_selector_text = "Div"
			-- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/amp_env2_units",
			-- ui_name = "Amp Envelope 2 Units"
			-- short_ui_name = "A2 Units"
			-- shortest_ui_name = "A2Un"
			-- ui_selector_text = "Sec"
			-- ui_selector_text = "Div"
			-- default = 0
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Amp_Envelope/Units_Value",
			},
			display_width_pixels = 42,
			display_height_pixels = 18,
			draw_function="display_amp_env_units",
			gesture_function="recognize_gesture_amp_env_units",
			values={
				"/custom_properties/amp_env_select",
				"/custom_properties/amp_env1_units",
				"/custom_properties/amp_env2_units",
			},
			-- ui_text = "Change Amp Envelope 1 Units"
			-- ui_text = "Change Amp Envelope 2 Units"
        },
		--jbox.number{
			-- value = "/custom_properties/amp_env1_loop",
			-- ui_name = "Amp Envelope 1 Loop"
			-- short_ui_name = "A1 Loop"
			-- shortest_ui_name = "A1Lp"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Reset"
			-- ui_selector_text = "LFO"
			-- ui_selector_text = "ALR"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "64/4"
			-- default = 0
		--},
		--jbox.number{
			-- value = "/custom_properties/amp_env2_loop",
			-- ui_name = "Amp Envelope 2 Loop"
			-- short_ui_name = "A2 Loop"
			-- shortest_ui_name = "A2Lp"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Reset"
			-- ui_selector_text = "LFO"
			-- ui_selector_text = "ALR"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "64/4"
			-- default = 0
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Amp_Envelope/Loop_Value",
			},
			display_width_pixels = 42,
			display_height_pixels = 18,
			draw_function="display_amp_env_loop",
			gesture_function="recognize_gesture_amp_env_loop",
			values={
				"/custom_properties/amp_env_select",
				"/custom_properties/amp_env1_loop",
				"/custom_properties/amp_env2_loop",
			},
			-- ui_text = "Change Amp Envelope 1 Loop"
			-- ui_text = "Change Amp Envelope 2 Loop"
        },
		--jbox.number{
			-- value = "/custom_properties/amp_env1_scale",
			-- ui_name = "Amp Envelope 1 Scale"
			-- short_ui_name = "A1 Scale"
			-- shortest_ui_name = "A1Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M1 Env"
			-- ui_selector_text = "M2 Env"
			-- ui_selector_text = "M3 Env"
			-- ui_selector_text = "A2 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/amp_env2_scale",
			-- ui_name = "Amp Envelope 2 Scale"
			-- short_ui_name = "A2 Scale"
			-- shortest_ui_name = "A2Sc"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "A. Touch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "M1 Env"
			-- ui_selector_text = "M2 Env"
			-- ui_selector_text = "M3 Env"
			-- ui_selector_text = "A1 Env"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- default = 0
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Amp_Envelope/Scale_Value",
			},
			display_width_pixels = 42,
			display_height_pixels = 18,
			draw_function="display_amp_env_scale",
			gesture_function="recognize_gesture_amp_env_scale",
			values={
				"/custom_properties/amp_env_select",
				"/custom_properties/amp_env1_scale",
				"/custom_properties/amp_env2_scale",
			},
			-- ui_text = "Change Amp Envelope 1 Scale"
			-- ui_text = "Change Amp Envelope 2 Scale"
        },
		jbox.value_display{
			graphics={
				main_node="/root/gui/Amp_Envelope/Scale_Amount_Value",
				boundaries={left=-13.2, right=13.2, bottom=-6, top=6},
			},
			text_style = "Small LCD font",
			text_color = { 0.9*55, 0.9*171, 0.9*200, 255},
			value_switch = "/custom_properties/amp_env_select",
			values = {
				"/custom_properties/amp_env1_scale_amount",
				-- ui_name = "Amp Envelope 1 Scale Amount"
				-- short_ui_name = "A1 Scl A"
				-- shortest_ui_name = "A1SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
				"/custom_properties/amp_env2_scale_amount",
				-- ui_name = "Amp Envelope 2 Scale Amount"
				-- short_ui_name = "A2 Scl A"
				-- shortest_ui_name = "A2SA"
			    -- min = -100
			    -- max = 100
			    -- decimals = 1
                -- default = 100
                -- units = "%"
				-- iir = 0.012
				-- midi_cc = remote_only
			},
		},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Amp_Envelope/Envelope_Display/Envelope_Display/Display/Display/Pixels",
			},
			display_width_pixels = 212,
			display_height_pixels = 101,
			draw_function="display_amp_env",
			gesture_function="recognize_gesture_amp_env",
			values={
				"/custom_properties/double_click_timer",
				"/custom_properties/double_click_snapshot",
				"/custom_properties/env_copy_buffer",
				"/custom_properties/editor_copy_buffer",
				"/custom_properties/env_updating_string",
				"/custom_properties/amp_env_select",
				"/custom_properties/amp_env1_mode",
				"/custom_properties/amp_env1_units",
				"/custom_properties/amp_env1_scale",
				"/custom_properties/amp_env1_scale_amount",
				"/custom_properties/amp_env1_loop",
				"/custom_properties/amp_env1_loop_start",
				"/custom_properties/amp_env1_loop_end",
				"/custom_properties/amp_env1_level0",
				"/custom_properties/amp_env1_level1",
				"/custom_properties/amp_env1_level2",
				"/custom_properties/amp_env1_level3",
				"/custom_properties/amp_env1_level4",
				"/custom_properties/amp_env1_curve1",
				"/custom_properties/amp_env1_curve2",
				"/custom_properties/amp_env1_curve3",
				"/custom_properties/amp_env1_curve4",
				"/custom_properties/amp_env1_time1_sec",
				"/custom_properties/amp_env1_time2_sec",
				"/custom_properties/amp_env1_time3_sec",
				"/custom_properties/amp_env1_time4_sec",
				"/custom_properties/amp_env1_time1_div",
				"/custom_properties/amp_env1_time2_div",
				"/custom_properties/amp_env1_time3_div",
				"/custom_properties/amp_env1_time4_div",
				"/custom_properties/amp_env1_draw_points",
				"/custom_properties/amp_env1_draw_time_sec",
				"/custom_properties/amp_env1_draw_time_div",
				"/custom_properties/amp_env1_draw_loop_start",
				"/custom_properties/amp_env1_draw_loop_end",
				"/custom_properties/amp_env1_draw_sustain_stage",
				"/custom_properties/amp_env2_mode",
				"/custom_properties/amp_env2_units",
				"/custom_properties/amp_env2_scale",
				"/custom_properties/amp_env2_scale_amount",
				"/custom_properties/amp_env2_loop",
				"/custom_properties/amp_env2_loop_start",
				"/custom_properties/amp_env2_loop_end",
				"/custom_properties/amp_env2_level0",
				"/custom_properties/amp_env2_level1",
				"/custom_properties/amp_env2_level2",
				"/custom_properties/amp_env2_level3",
				"/custom_properties/amp_env2_level4",
				"/custom_properties/amp_env2_curve1",
				"/custom_properties/amp_env2_curve2",
				"/custom_properties/amp_env2_curve3",
				"/custom_properties/amp_env2_curve4",
				"/custom_properties/amp_env2_time1_sec",
				"/custom_properties/amp_env2_time2_sec",
				"/custom_properties/amp_env2_time3_sec",
				"/custom_properties/amp_env2_time4_sec",
				"/custom_properties/amp_env2_time1_div",
				"/custom_properties/amp_env2_time2_div",
				"/custom_properties/amp_env2_time3_div",
				"/custom_properties/amp_env2_time4_div",
				"/custom_properties/amp_env2_draw_points",
				"/custom_properties/amp_env2_draw_time_sec",
				"/custom_properties/amp_env2_draw_time_div",
				"/custom_properties/amp_env2_draw_loop_start",
				"/custom_properties/amp_env2_draw_loop_end",
				"/custom_properties/amp_env2_draw_sustain_stage",
			},
			-- ui_text = "Change Amp Envelope 1 Time 1"
			-- ui_text = "Change Amp Envelope 1 Time 2"
			-- ui_text = "Change Amp Envelope 1 Time 3"
			-- ui_text = "Change Amp Envelope 1 Time 4"
			-- ui_text = "Change Amp Envelope 2 Time 1"
			-- ui_text = "Change Amp Envelope 2 Time 2"
			-- ui_text = "Change Amp Envelope 2 Time 3"
			-- ui_text = "Change Amp Envelope 2 Time 4"
			-- ui_text = "Change Amp Envelope 1 Level 0"
			-- ui_text = "Change Amp Envelope 1 Level 1"
			-- ui_text = "Change Amp Envelope 1 Level 2"
			-- ui_text = "Change Amp Envelope 1 Level 3"
			-- ui_text = "Change Amp Envelope 1 Level 4"
			-- ui_text = "Change Amp Envelope 2 Level 0"
			-- ui_text = "Change Amp Envelope 2 Level 1"
			-- ui_text = "Change Amp Envelope 2 Level 2"
			-- ui_text = "Change Amp Envelope 2 Level 3"
			-- ui_text = "Change Amp Envelope 2 Level 4"
			-- ui_text = "Change Amp Envelope 1 Curve 1"
			-- ui_text = "Change Amp Envelope 1 Curve 2"
			-- ui_text = "Change Amp Envelope 1 Curve 3"
			-- ui_text = "Change Amp Envelope 1 Curve 4"
			-- ui_text = "Change Amp Envelope 2 Curve 1"
			-- ui_text = "Change Amp Envelope 2 Curve 2"
			-- ui_text = "Change Amp Envelope 2 Curve 3"
			-- ui_text = "Change Amp Envelope 2 Curve 4"
			-- ui_text = "Change Amp Envelope 1 Stage 1"
			-- ui_text = "Change Amp Envelope 1 Stage 2"
			-- ui_text = "Change Amp Envelope 1 Stage 3"
			-- ui_text = "Change Amp Envelope 1 Stage 4"
			-- ui_text = "Change Amp Envelope 2 Stage 1"
			-- ui_text = "Change Amp Envelope 2 Stage 2"
			-- ui_text = "Change Amp Envelope 2 Stage 3"
			-- ui_text = "Change Amp Envelope 2 Stage 4"
			-- ui_text = "Change Amp Envelope 1 Loop Start"
			-- ui_text = "Change Amp Envelope 2 Loop Start"
			-- ui_text = "Change Amp Envelope 1 Loop End"
			-- ui_text = "Change Amp Envelope 1 Editor Time"
			-- ui_text = "Change Amp Envelope 2 Editor Time"
			-- ui_text = "Change Amp Envelope 1 Editor Stage"
			-- ui_text = "Change Amp Envelope 2 Editor Stage"
        },
		--jbox.number{
			-- value="/custom_properties/amp_env1_loop_start",
			-- ui_name = "Amp Envelope 1 Loop Start"
			-- short_ui_name = "A1 LS"
			-- shortest_ui_name = "A1LS"
			-- min = 0
			-- max = 3
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_loop_end",
			-- ui_name = "Amp Envelope 1 Loop End"
			-- short_ui_name = "A1 LE"
			-- shortest_ui_name = "A1LE"
			-- min = 1
			-- max = 4
            -- default = 4
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_loop_start",
			-- ui_name = "Amp Envelope 2 Loop Start"
			-- short_ui_name = "A2 LS"
			-- shortest_ui_name = "A2LS"
			-- min = 0
			-- max = 3
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_loop_end",
			-- ui_name = "Amp Envelope 2 Loop End"
			-- short_ui_name = "A2 LE"
			-- shortest_ui_name = "A2LE"
			-- min = 1
			-- max = 4
            -- default = 4
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_draw_loop_start",
			-- ui_name = "Amp Envelope 1 Editor Loop Start"
			-- short_ui_name = "A1 E LS"
			-- shortest_ui_name = "A1LS"
			-- min = 0
			-- max = 100
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_draw_loop_end",
			-- ui_name = "Amp Envelope 1 Editor Loop End"
			-- short_ui_name = "A1 E LE"
			-- shortest_ui_name = "A1LE"
			-- min = 1
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_draw_sustain_stage",
			-- ui_name = "Amp Envelope 1 Editor Sustain Stage"
			-- short_ui_name = "A1 E SS"
			-- shortest_ui_name = "A1SS"
			-- min = 0
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_draw_loop_start",
			-- ui_name = "Amp Envelope 2 Editor Loop Start"
			-- short_ui_name = "A2 E LS"
			-- shortest_ui_name = "A2LS"
			-- min = 0
			-- max = 100
            -- default = 0
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_draw_loop_end",
			-- ui_name = "Amp Envelope 2 Editor Loop End"
			-- short_ui_name = "A2 E LE"
			-- shortest_ui_name = "A2LE"
			-- min = 1
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_draw_sustain_stage",
			-- ui_name = "Amp Envelope 2 Editor Sustain Stage"
			-- short_ui_name = "A2 E SS"
			-- shortest_ui_name = "A2SS"
			-- min = 0
			-- max = 100
            -- default = 1
			-- stepped = true
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_level0",
			-- ui_name = "Amp Envelope 1 Level 0"
			-- short_ui_name = "A1 L0"
			-- shortest_ui_name = "A1L0"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time1_sec",
			-- ui_name = "Amp Envelope 1 Time 1 Sec"
			-- short_ui_name = "A1 T1 S"
			-- shortest_ui_name = "A1T1"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.1
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time1_div",
			-- ui_name = "Amp Envelope 1 Time 1 Div"
			-- short_ui_name = "A1 T1 D"
			-- shortest_ui_name = "A1D1"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_curve1",
			-- ui_name = "Amp Envelope 1 Curve 1"
			-- short_ui_name = "A1 C1"
			-- shortest_ui_name = "A1C1"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_level1",
			-- ui_name = "Amp Envelope 1 Level 1"
			-- short_ui_name = "A1 L1"
			-- shortest_ui_name = "A1L1"
			-- min = 0
			-- max = 10
            -- default = 10
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time2_sec",
			-- ui_name = "Amp Envelope 1 Time 2 Sec"
			-- short_ui_name = "A1 T2 S"
			-- shortest_ui_name = "A1T2"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time2_div",
			-- ui_name = "Amp Envelope 1 Time 2 Div"
			-- short_ui_name = "A1 T2 D"
			-- shortest_ui_name = "A1D2"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_curve2",
			-- ui_name = "Amp Envelope 1 Curve 2"
			-- short_ui_name = "A1 C2"
			-- shortest_ui_name = "A1C2"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_level2",
			-- ui_name = "Amp Envelope 1 Level 2"
			-- short_ui_name = "A1 L2"
			-- shortest_ui_name = "A1L2"
			-- min = 0
			-- max = 10
            -- default = 7.5
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time3_sec",
			-- ui_name = "Amp Envelope 1 Time 3 Sec"
			-- short_ui_name = "A1 T3 S"
			-- shortest_ui_name = "A1T3"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time3_div",
			-- ui_name = "Amp Envelope 1 Time 3 Div"
			-- short_ui_name = "A1 T3 D"
			-- shortest_ui_name = "A1D3"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--}
		--jbox.number{
			-- value="/custom_properties/amp_env1_curve3",
			-- ui_name = "Amp Envelope 1 Curve 3"
			-- short_ui_name = "A1 C3"
			-- shortest_ui_name = "A1C3"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_level3",
			-- ui_name = "Amp Envelope 1 Level 3"
			-- short_ui_name = "A1 L3"
			-- shortest_ui_name = "A1L3"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time4_sec",
			-- ui_name = "Amp Envelope 1 Time 4 Sec"
			-- short_ui_name = "A1 T4 S"
			-- shortest_ui_name = "A1T4"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_curve4",
			-- ui_name = "Amp Envelope 1 Curve 4"
			-- short_ui_name = "A1 C4"
			-- shortest_ui_name = "A1C4"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_time4_div",
			-- ui_name = "Amp Envelope 1 Time 4 Div"
			-- short_ui_name = "A1 T4 D"
			-- shortest_ui_name = "A1D4"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_level4",
			-- ui_name = "Amp Envelope 1 Level 4"
			-- short_ui_name = "A1 L4"
			-- shortest_ui_name = "A1L4"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.string{
            -- value = "/custom_properties/amp_env1_draw_points"
            -- ui_name = "Amp Envelope 1 Editor Points"
            -- default = "000000007f0000007e0000007f000000000000007e000000"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_draw_time_sec",
			-- ui_name = "Amp Envelope 1 Editor Time Sec"
			-- short_ui_name = "A1 ET S"
			-- shortest_ui_name = "A1ES"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.675
			-- decimals = 3
			-- units = "s"
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env1_draw_time_div",
			-- ui_name = "Amp Envelope 1 Editor Time Div"
			-- short_ui_name = "A1 ET D"
			-- shortest_ui_name = "A1ED"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 15
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_level0",
			-- ui_name = "Amp Envelope 2 Level 0"
			-- short_ui_name = "A2 L0"
			-- shortest_ui_name = "A2L0"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time1_sec",
			-- ui_name = "Amp Envelope 2 Time 1 Sec"
			-- short_ui_name = "A2 T1 S"
			-- shortest_ui_name = "A2T1"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.1
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time1_div",
			-- ui_name = "Amp Envelope 2 Time 1 Div"
			-- short_ui_name = "A2 T1 D"
			-- shortest_ui_name = "A2D1"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_curve1",
			-- ui_name = "Amp Envelope 2 Curve 1"
			-- short_ui_name = "A2 C1"
			-- shortest_ui_name = "A2C1"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_level1",
			-- ui_name = "Amp Envelope 2 Level 1"
			-- short_ui_name = "A2 L1"
			-- shortest_ui_name = "A2L1"
			-- min = 0
			-- max = 10
            -- default = 10
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time2_sec",
			-- ui_name = "Amp Envelope 2 Time 2 Sec"
			-- short_ui_name = "A2 T2 S"
			-- shortest_ui_name = "A2T2"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time2_div",
			-- ui_name = "Amp Envelope 2 Time 2 Div"
			-- short_ui_name = "A2 T2 D"
			-- shortest_ui_name = "A2D2"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_curve2",
			-- ui_name = "Amp Envelope 2 Curve 2"
			-- short_ui_name = "A2 C2"
			-- shortest_ui_name = "A2C2"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_level2",
			-- ui_name = "Amp Envelope 2 Level 2"
			-- short_ui_name = "A2 L2"
			-- shortest_ui_name = "A2L2"
			-- min = 0
			-- max = 10
            -- default = 7.5
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time3_sec",
			-- ui_name = "Amp Envelope 2 Time 3 Sec"
			-- short_ui_name = "A2 T3 S"
			-- shortest_ui_name = "A2T3"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.501074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time3_div",
			-- ui_name = "Amp Envelope 2 Time 3 Div"
			-- short_ui_name = "A2 T3 D"
			-- shortest_ui_name = "A2D3"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_curve3",
			-- ui_name = "Amp Envelope 2 Curve 3"
			-- short_ui_name = "A2 C3"
			-- shortest_ui_name = "A2C3"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_level3",
			-- ui_name = "Amp Envelope 2 Level 3"
			-- short_ui_name = "A2 L3"
			-- shortest_ui_name = "A2L3"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time4_sec",
			-- ui_name = "Amp Envelope 2 Time 4 Sec"
			-- short_ui_name = "A2 T4 S"
			-- shortest_ui_name = "A2T4"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.50107490336602101074903366021
			-- decimals = 3
			-- units = "s"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_time4_div",
			-- ui_name = "Amp Envelope 2 Time 4 Div"
			-- short_ui_name = "A2 T4 D"
			-- shortest_ui_name = "A2D4"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 11
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_curve4",
			-- ui_name = "Amp Envelope 2 Curve 4"
			-- short_ui_name = "A2 C4"
			-- shortest_ui_name = "A2C4"
			-- min = -10
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_level4",
			-- ui_name = "Amp Envelope 2 Level 4"
			-- short_ui_name = "A2 L4"
			-- shortest_ui_name = "A2L4"
			-- min = 0
			-- max = 10
            -- default = 0
			-- decimals = 2
			-- midi_cc = remote_only
		--},
		--jbox.string{
            -- value = "/custom_properties/amp_env2_draw_points"
            -- ui_name = "Amp Envelope 2 Editor Points"
            -- default = "000000007f0000007e0000007f000000000000007e000000"
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_draw_time_sec",
			-- ui_name = "Amp Envelope 2 Editor Time Sec"
			-- short_ui_name = "A2 ET S"
			-- shortest_ui_name = "A2ES"
			-- data_to_gui = 2*(math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001)
			-- gui_to_data = 0.24999728582466339409682147297594*(math.log10(gui_value/2 + 0.001) + 3.0)
			-- default = 0.675
			-- decimals = 3
			-- units = "s"
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/amp_env2_draw_time_div",
			-- ui_name = "Amp Envelope 2 Editor Time Div"
			-- short_ui_name = "A2 ET D"
			-- shortest_ui_name = "A2ED"
			-- ui_selector_text = "0"
			-- ui_selector_text = "1/128"
			-- ui_selector_text = "1/64"
			-- ui_selector_text = "1/32"
			-- ui_selector_text = "1/16T"
			-- ui_selector_text = "1/16"
			-- ui_selector_text = "1/8T"
			-- ui_selector_text = "3/32"
			-- ui_selector_text = "1/8"
			-- ui_selector_text = "1/4T"
			-- ui_selector_text = "3/16"
			-- ui_selector_text = "1/4"
			-- ui_selector_text = "3/8"
			-- ui_selector_text = "1/2"
			-- ui_selector_text = "3/4"
			-- ui_selector_text = "4/4"
			-- ui_selector_text = "5/4"
			-- ui_selector_text = "3/2"
			-- ui_selector_text = "7/4"
			-- ui_selector_text = "8/4"
			-- ui_selector_text = "12/4"
			-- ui_selector_text = "16/4"
			-- ui_selector_text = "32/4"
			-- ui_selector_text = "64/4"
			-- default = 15
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value="/custom_properties/double_click_timer",
			-- ui_name = "Double Click Timer"
			-- min = 0.0
			-- max = 1.0
			-- default = 0.01
			-- decimals = 1
			-- rt_owner = true
		--},
		--jbox.number{
			-- value="/custom_properties/double_click_snapshot",
			-- ui_name = "Double Click Snapshot"
			-- short_ui_name = "DCSnap"
			-- shortest_ui_name = "DCS"
			-- min = 0
			-- max = 1.0
            -- default = 0
			-- decimals = 1
			-- midi_cc = remote_only
		--},
		-- ui_group = "Effects"
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Effects/Button_Comp",
				boundaries={left=-11, right=11, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/effects_select",
			index = 0,
			-- min = 0
			-- max = 5
			-- ui_name = "Effects Selection"
            -- short_ui_name = "FX Sel"
            -- shortest_ui_name = "FXS"
            -- midi_cc = remote_only
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Effects/Labels_Upper",
			},
			value = "/custom_properties/effects_select",
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Effects/Labels_Lower",
			},
			value = "/custom_properties/effects_select",
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Effects/Button_EQ",
				boundaries={left=-7, right=7, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/effects_select",
			index = 1,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Effects/Button_Dist",
				boundaries={left=-9, right=9, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/effects_select",
			index = 2,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Effects/Button_Phsr",
				boundaries={left=-10, right=10, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/effects_select",
			index = 3,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Effects/Button_Del",
				boundaries={left=-8, right=8, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/effects_select",
			index = 4,
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Effects/Button_Rev",
				boundaries={left=-8, right=8, bottom=-4.5, top=4.5},
			},
			value = "/custom_properties/effects_select",
			index = 5,
		},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Effects/Effects_Display/Effects_Display/Display/Display/Pixels",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_effects",
			gesture_function="recognize_gesture_effects",
			values={
				"/custom_properties/fx_comp_enable",
				"/custom_properties/fx_eq_enable",
				"/custom_properties/fx_dist_enable",
				"/custom_properties/fx_phaser_enable",
				"/custom_properties/fx_delay_enable",
				"/custom_properties/fx_reverb_enable",
				"/custom_properties/fx_comp_slot",
				"/custom_properties/fx_eq_slot",
				"/custom_properties/fx_dist_slot",
				"/custom_properties/fx_phaser_slot",
				"/custom_properties/fx_delay_slot",
				"/custom_properties/fx_reverb_slot",
			},
			-- ui_text = "Change Effects Ordering"
			-- ui_text = "Change Distortion Effect Enable"
			-- ui_text = "Change Reverb Effect Enable"
			-- ui_text = "Change EQ Effect Enable"
			-- ui_text = "Change Phaser Effect Enable"
			-- ui_text = "Change Delay Effect Enable"
			-- ui_text = "Change Compressor Effect Enable"
        },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_1",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_input_gain",
				-- ui_name = "Compressor Input Gain"
				-- short_ui_name = "Comp IG"
				-- shortest_ui_name = "CIG"
				-- min = -12
				-- max = 12
				-- units = "dB"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				-- mod_destination = "Comp In Gain"
				"/custom_properties/fx_eq_low_freq",
				-- ui_name = "EQ Low Shelf Frequency"
				-- short_ui_name = "EQ LF"
				-- shortest_ui_name = "EQLF"
				-- data_to_gui = 2*math.pow(10, 1 + data_value)
				-- gui_to_data = math.log10(gui_value/2) - 1
				-- units = "Hz"
				-- decimals = 0
				-- iir = 0.012
				-- default = 0.5
				-- mod_destination = "EQ Low Freq"
				"/custom_properties/fx_dist_mode_1",
				-- ui_name = "Distortion 1 Mode"
				-- short_ui_name = "Dist1 M"
				-- shortest_ui_name = "D1M"
				-- ui_selector_text = "Saturate"
				-- ui_selector_text = "Soft Clip"
				-- ui_selector_text = "Hard Clip"
				-- ui_selector_text = "Fold Back"
				-- ui_selector_text = "Sine"
				-- ui_selector_text = "Decimate"
				-- ui_selector_text = "Quantize"
				"/custom_properties/fx_phaser_num_stages",
				-- ui_name = "Phaser Number of Stages"
				-- short_ui_name = "Phsr NS"
				-- shortest_ui_name = "PNS"
				-- min = 1
				-- max = 7
				-- default = 6
				-- max_text = "Chorus"
				-- stepped = true
				"/custom_properties/fx_delay_mode",
				-- ui_name = "Delay Mode"
				-- short_ui_name = "Delay M"
				-- shortest_ui_name = "DM"
				-- ui_selector_text = "Normal - 25% Spread"
				-- ui_selector_text = "Normal - 50% Spread"
				-- ui_selector_text = "Normal - 75% Spread"
				-- ui_selector_text = "Normal - 100% Spread"
				-- ui_selector_text = "Ping Pong Left - 25% Spread"
				-- ui_selector_text = "Ping Pong Left - 50% Spread"
				-- ui_selector_text = "Ping Pong Left - 75% Spread"
				-- ui_selector_text = "Ping Pong Left - 100% Spread"
				-- ui_selector_text = "Ping Pong Right - 25% Spread"
				-- ui_selector_text = "Ping Pong Right - 50% Spread"
				-- ui_selector_text = "Ping Pong Right - 75% Spread"
				-- ui_selector_text = "Ping Pong Right - 100% Spread"
				-- ui_selector_text = "Reverse - 25% Spread"
				-- ui_selector_text = "Reverse - 50% Spread"
				-- ui_selector_text = "Reverse - 75% Spread"
				-- ui_selector_text = "Reverse - 100% Spread"
				-- default = 5
				"/custom_properties/fx_reverb_low_time",
				-- ui_name = "Reverb Low Time"
				-- short_ui_name = "Rev LT"
				-- shortest_ui_name = "RLT"
				-- data_to_gui = 0.5*math.pow(2, 6*data_value)
				-- gui_to_data = math.log10(gui_value/0.5)/math.log10(2)/6
				-- decimals = 1
				-- units = "s"
				-- iir = 0.012
				-- default = 0.597494
				-- mod_destination = "Reverb Lo Time"
			},
	    },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_2",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_threshold",
				-- ui_name = "Compressor Threshold"
				-- short_ui_name = "Comp T"
				-- shortest_ui_name = "CT"
				-- min = -36
				-- max = 0
				-- units = "dB"
				-- decimals = 1
				-- default = -10.8
				-- iir = 0.012
				-- mod_destination = "Comp Threshold"
				"/custom_properties/fx_eq_mid_freq",
				-- ui_name = "EQ Midrange Frequency"
				-- short_ui_name = "EQ MF"
				-- shortest_ui_name = "EQMF"
				-- data_to_gui = math.pow(10, 2 + 2*data_value)
				-- gui_to_data = (math.log10(gui_value) - 2)/2
				-- units = "Hz"
				-- decimals = 0
				-- iir = 0.012
				-- default = 0.5
				-- mod_destination = "EQ Mid Freq"
				"/custom_properties/fx_dist_amount_1",
				-- ui_name = "Distortion 1 Amount"
				-- short_ui_name = "Dist1 A"
				-- shortest_ui_name = "D1A"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 25
				-- iir = 0.012
				-- mod_destination = "Dist Amt 1"
				"/custom_properties/fx_phaser_rate",
				-- ui_name = "Phaser Modulation Rate"
				-- short_ui_name = "Phsr R"
				-- shortest_ui_name = "PR"
				-- ui_selector_text = "32/4"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 7
				"/custom_properties/fx_delay_left_time",
				-- ui_name = "Delay Left Time"
				-- short_ui_name = "Delay LT"
				-- shortest_ui_name = "DLT"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "12.1 ms"
				-- ui_selector_text = "8.0 ms"
				-- ui_selector_text = "6.4 ms"
				-- default = 7
				"/custom_properties/fx_reverb_mid_time",
				-- ui_name = "Reverb Mid Time"
				-- short_ui_name = "Rev MT"
				-- shortest_ui_name = "RMT"
				-- data_to_gui = 0.5*math.pow(2, 6*data_value)
				-- gui_to_data = math.log10(gui_value/0.5)/math.log10(2)/6
				-- decimals = 1
				-- units = "s"
				-- iir = 0.012
				-- default = 0.5
				-- mod_destination = "Reverb Mid Time"
			},
	    },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_3",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_knee",
				-- ui_name = "Compressor Knee"
				-- short_ui_name = "Comp M"
				-- shortest_ui_name = "CM"
				-- min = 0
				-- max = 36
				-- min_text = "Hard"
				-- units = "dB"
				-- decimals = 1
				-- default = 0.13
				-- iir = 0.012
				-- mod_destination = "Comp Knee"
				"/custom_properties/fx_eq_high_freq",
				-- ui_name = "EQ High Shelf Frequency"
				-- short_ui_name = "EQ HF"
				-- shortest_ui_name = "EQHF"
				-- data_to_gui = 2*math.pow(10, 3 + data_value)
				-- gui_to_data = math.log10(gui_value/2) - 3
				-- units = "Hz"
				-- decimals = 0
				-- iir = 0.012
				-- default = 0.5
				-- mod_destination = "EQ High Freq"
				"/custom_properties/fx_dist_tone_1",
				-- ui_name = "Distortion 1 Tone"
				-- short_ui_name = "Dist1 T"
				-- shortest_ui_name = "D1T"
				-- min = -100
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				-- mod_destination = "Dist Tone 1"
				"/custom_properties/fx_phaser_freq",
				-- ui_name = "Phaser Frequency"
				-- short_ui_name = "Phsr F"
				-- shortest_ui_name = "PF"
				-- data_to_gui = 1.6*math.pow(10, 1 + 3.096910013008056*data_value)
				-- gui_to_data = (math.log10(gui_value/1.6) - 1)/3.096910013008056
				-- units = "Hz"
				-- decimals = 0
				-- default = 0.5
				-- iir = 0.012
				-- mod_destination = "Phaser Freq"
				"/custom_properties/fx_delay_right_time",
				-- ui_name = "Delay Right Time"
				-- short_ui_name = "Delay RT"
				-- shortest_ui_name = "DRT"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "3/32"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "12.1 ms"
				-- ui_selector_text = "8.0 ms"
				-- ui_selector_text = "6.4 ms"
				-- default = 7
				"/custom_properties/fx_reverb_crossover",
				-- ui_name = "Reverb Low-Mid Crossover"
				-- short_ui_name = "Rev LMC"
				-- shortest_ui_name = "RLMC"
				-- data_to_gui = 50*math.pow(10, 0 + 1.301029995663981*data_value)
				-- gui_to_data = (math.log10(gui_value/50) + 0)/1.301029995663981
				-- decimals = 1
				-- units = "Hz"
				-- iir = 0.012
				-- default = 0.880939
				-- mod_destination = "Reverb X-Over"
			},
	    },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_4",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_ratio",
				-- ui_name = "Compressor Ratio"
				-- short_ui_name = "Comp R"
				-- shortest_ui_name = "CR"
				-- data_to_gui = math.pow(2, 4*data_value)
				-- gui_to_data = 0.25*math.log10(gui_value)/math.log10(2)
				-- units = "to 1"
				-- max_text = "Limiter"
				-- decimals = 1
				-- default = 0.21
				-- iir = 0.012
				-- mod_destination = "Comp Ratio"
				"/custom_properties/fx_eq_mid_q",
				-- ui_name = "EQ Midrange Q"
				-- short_ui_name = "EQ MQ"
				-- shortest_ui_name = "EQMQ"
				-- min = 0.2
				-- max = 2
				-- decimals = 1
				-- iir = 0.012
				-- default = 1.0
				-- mod_destination = "EQ Mid Q"
				"/custom_properties/fx_dist_balance",
				-- ui_name = "Distortion 1-2 Mix"
				-- short_ui_name = "Dist 1-2"
				-- shortest_ui_name = "D12M"
				-- min = -100
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = -100
				-- iir = 0.012
				-- mod_destination = "Dist Balance"
				"/custom_properties/fx_phaser_feedback",
				-- ui_name = "Phaser Feedback"
				-- short_ui_name = "Phsr F"
				-- shortest_ui_name = "PF"
				-- min = 0
				-- max = 98
				-- units = "%"
				-- decimals = 1
				-- default = 50
				-- iir = 0.012
				-- mod_destination = "Phaser Feedbk"
				"/custom_properties/fx_delay_feedback",
				-- ui_name = "Delay Feedback"
				-- short_ui_name = "Delay F"
				-- shortest_ui_name = "DF"
				-- min = 0
				-- max = 95
				-- units = "%"
				-- decimals = 1
				-- default = 39
				-- iir = 0.012
				-- mod_destination = "Delay Feedbk"
				"/custom_properties/fx_reverb_damping",
				-- ui_name = "Reverb Damping"
				-- short_ui_name = "Rev D"
				-- shortest_ui_name = "RD"
				-- data_to_gui = 1.5*math.pow(10, 0 + 1.166331421766525*data_value)
				-- gui_to_data = (math.log10(gui_value/1.5) + 0)/1.166331421766525
				-- decimals = 1
				-- units = "kHz"
				-- iir = 0.012
				-- default = 0.5162
				-- mod_destination = "Reverb Damping"
			},
	    },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_5",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_attack",
				-- ui_name = "Compressor Attack"
				-- short_ui_name = "Comp A"
				-- shortest_ui_name = "CA"
				-- min = 1
				-- max = 100
				-- units = "ms"
				-- decimals = 1
				-- default = 35
				-- iir = 0.012
				-- mod_destination = "Comp Attack"
				"/custom_properties/fx_eq_low_gain",
				-- ui_name = "EQ Low Shelf Gain"
				-- short_ui_name = "EQ LG"
				-- shortest_ui_name = "EQLG"
				-- min = -24
				-- max = 24
				-- units = "dB"
				-- decimals = 1
				-- iir = 0.012
				-- default = 0
				-- mod_destination = "EQ Low Gain"
				"/custom_properties/fx_dist_mode_2",
				-- ui_name = "Distortion 2 Mode"
				-- short_ui_name = "Dist2 M"
				-- shortest_ui_name = "D2M"
				-- ui_selector_text = "Saturate"
				-- ui_selector_text = "Soft Clip"
				-- ui_selector_text = "Hard Clip"
				-- ui_selector_text = "Fold Back"
				-- ui_selector_text = "Sine"
				-- ui_selector_text = "Decimate"
				-- ui_selector_text = "Quantize"
				"/custom_properties/fx_phaser_shape",
				-- ui_name = "Phaser Modulation Shape"
				-- short_ui_name = "Phsr S"
				-- shortest_ui_name = "PS"
				-- ui_selector_text = "Off"
				-- ui_selector_text = "Sine"
				-- ui_selector_text = "Tri"
				-- ui_selector_text = "Saw"
				-- ui_selector_text = "Square"
				-- ui_selector_text = "Random"
				-- default = 2
				"/custom_properties/fx_delay_tone",
				-- ui_name = "Delay Tone"
				-- short_ui_name = "Delay T"
				-- shortest_ui_name = "DT"
				-- min = -100
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				-- mod_destination = "Delay Tone"
				"/custom_properties/fx_reverb_delay",
				-- ui_name = "Reverb Input Delay"
				-- short_ui_name = "Rev ID"
				-- shortest_ui_name = "RID"
				-- min = 0
				-- max = 250
				-- decimals = 1
				-- units = "ms"
				-- default = 20
				-- mod_destination = "Reverb In Delay"
			},
	    },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_6",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_release",
				-- ui_name = "Compressor Release"
				-- short_ui_name = "Comp R"
				-- shortest_ui_name = "CR"
				-- min = 50
				-- max = 600
				-- units = "ms"
				-- decimals = 1
				-- default = 223
				-- iir = 0.012
				-- mod_destination = "Comp Release"
				"/custom_properties/fx_eq_mid_gain",
				-- ui_name = "EQ Midrange Gain"
				-- short_ui_name = "EQ MG"
				-- shortest_ui_name = "EQMG"
				-- min = -24
				-- max = 24
				-- units = "dB"
				-- decimals = 1
				-- iir = 0.012
				-- default = 0
				-- mod_destination = "EQ Mid Gain"
				"/custom_properties/fx_dist_amount_2",
				-- ui_name = "Distortion 2 Amount"
				-- short_ui_name = "Dist2 A"
				-- shortest_ui_name = "D2A"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 25
				-- iir = 0.012
				-- mod_destination = "Dist Amt 2"
				"/custom_properties/fx_phaser_offset",
				-- ui_name = "Phaser Modulation Stereo Offset"
				-- short_ui_name = "Phsr S"
				-- shortest_ui_name = "PS"
				-- ui_selector_text = "0 degrees"
				-- ui_selector_text = "90 degrees"
				-- ui_selector_text = "180 degrees"
				-- ui_selector_text = "270 degrees"
				-- default = 1
				"/custom_properties/fx_delay_mod_amt",
				-- ui_name = "Delay Modulation Amount"
				-- short_ui_name = "Delay MA"
				-- shortest_ui_name = "DMA"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 20
				-- iir = 0.012
				-- mod_destination = "Delay M. Amt"
				"/custom_properties/fx_reverb_mod_amt",
				-- ui_name = "Reverb Modulation Amount"
				-- short_ui_name = "Rev MA"
				-- shortest_ui_name = "RMA"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 38
				-- iir = 0.012
				-- mod_destination = "Reverb M. Amt"
			},
	    },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_7",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_output_gain",
				-- ui_name = "Compressor Output Gain"
				-- short_ui_name = "Comp OG"
				-- shortest_ui_name = "COG"
				-- min = -12
				-- max = 12
				-- units = "dB"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				-- mod_destination = "Comp Out Gain"
				"/custom_properties/fx_eq_high_gain",
				-- ui_name = "EQ High Shelf Gain"
				-- short_ui_name = "EQ HG"
				-- shortest_ui_name = "EQHG"
				-- min = -24
				-- max = 24
				-- units = "dB"
				-- decimals = 1
				-- iir = 0.012
				-- default = 0
				-- mod_destination = "EQ High Gain"
				"/custom_properties/fx_dist_tone_2",
				-- ui_name = "Distortion 2 Tone"
				-- short_ui_name = "Dist2 T"
				-- shortest_ui_name = "D2T"
				-- min = -100
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 0
				-- iir = 0.012
				-- mod_destination = "Dist Tone 2"
				"/custom_properties/fx_phaser_spread",
				-- ui_name = "Phaser Stereo Spread"
				-- short_ui_name = "Phsr SS"
				-- shortest_ui_name = "PSS"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- mod_destination = "Phaser Spread"
				"/custom_properties/fx_delay_mod_rate",
				-- ui_name = "Delay Modulation Rate"
				-- short_ui_name = "Delay MR"
				-- shortest_ui_name = "DMR"
				-- data_to_gui = 2*math.pow(10, -1 + 2*data_value)
				-- gui_to_data = (math.log10(gui_value/2) + 1)/2
				-- decimals = 2
				-- units = "Hz"
				-- default = 0.215682
				-- iir = 0.012
				-- mod_destination = "Delay M. Rate"
				"/custom_properties/fx_reverb_mod_rate",
				-- ui_name = "Reverb Modulation Rate"
				-- short_ui_name = "Rev MR"
				-- shortest_ui_name = "RMR"
				-- data_to_gui = 5*math.pow(10, -1 + 1.602059991327963*data_value)
				-- gui_to_data = (math.log10(gui_value/5) + 1)/1.602059991327963
				-- decimals = 2
				-- units = "Hz"
				-- default = 0.440598
				-- iir = 0.012
				-- mod_destination = "Reverb M. Rate"
			},
	    },
		jbox.analog_knob{
		    graphics={
			    main_node="/root/gui/Effects/Knob_Param_8",
			    boundaries={left=-8, right=8, bottom=-8, top=8},
			    hit_boundaries={left=-8, right=8, bottom=-8, top=8},
		    },
			value_switch = "/custom_properties/effects_select",
			values = {
				"/custom_properties/fx_comp_mix",
				-- ui_name = "Compressor Mix"
				-- short_ui_name = "Comp M"
				-- shortest_ui_name = "CM"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- iir = 0.012
				-- mod_destination = "Comp Mix"
				"/custom_properties/fx_eq_mix",
				-- ui_name = "EQ Mix"
				-- short_ui_name = "EQ M"
				-- shortest_ui_name = "EQM"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- iir = 0.012
				-- mod_destination = "EQ Mix"
				"/custom_properties/fx_dist_mix",
				-- ui_name = "Distortion Mix"
				-- short_ui_name = "Dist M"
				-- shortest_ui_name = "DM"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 100
				-- iir = 0.012
				-- mod_destination = "Dist Mix"
				"/custom_properties/fx_phaser_mix",
				-- ui_name = "Phaser Mix"
				-- short_ui_name = "Phsr M"
				-- shortest_ui_name = "PM"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 50
				-- iir = 0.012
				-- mod_destination = "Phaser Mix"
				"/custom_properties/fx_delay_mix",
				-- ui_name = "Delay Mix"
				-- short_ui_name = "Delay M"
				-- shortest_ui_name = "DM"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 25
				-- iir = 0.012
				-- mod_destination = "Delay Mix"
				"/custom_properties/fx_reverb_mix",
				-- ui_name = "Reverb Mix"
				-- short_ui_name = "Rev M"
				-- shortest_ui_name = "RM"
				-- min = 0
				-- max = 100
				-- units = "%"
				-- decimals = 1
				-- default = 25
				-- iir = 0.012
				-- mod_destination = "Reverb Mix"
			},
	    },
		--jbox.number{
			-- value = "/custom_properties/fx_comp_enable"
			-- ui_name = "Compressor Enable"
			-- short_ui_name = "Comp E"
			-- shortest_ui_name = "CE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_eq_enable"
			-- ui_name = "EQ Enable"
			-- short_ui_name = "EQ E"
			-- shortest_ui_name = "EQE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_dist_enable"
			-- ui_name = "Distortion Enable"
			-- short_ui_name = "Dist E"
			-- shortest_ui_name = "DE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_enable"
			-- ui_name = "Phaser Enable"
			-- short_ui_name = "Phsr E"
			-- shortest_ui_name = "PE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_enable"
			-- ui_name = "Delay Enable"
			-- short_ui_name = "Delay E"
			-- shortest_ui_name = "DE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_enable"
			-- ui_name = "Reverb Enable"
			-- short_ui_name = "Rev E"
			-- shortest_ui_name = "RE"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
			-- midi_cc = remote_only
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_comp_slot"
			-- ui_name = "Compressor Slot"
			-- min = 0
			-- max = 5
			-- stepped = true
            -- default = 0
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_eq_slot"
			-- ui_name = "EQ Slot"
			-- min = 0
			-- max = 5
			-- stepped = true
            -- default = 1
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_dist_slot"
			-- ui_name = "Distortion Slot"
			-- min = 0
			-- max = 5
			-- stepped = true
            -- default = 2
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_phaser_slot"
			-- ui_name = "Phaser Slot"
			-- min = 0
			-- max = 5
			-- stepped = true
            -- default = 3
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_delay_slot"
			-- ui_name = "Delay Slot"
			-- min = 0
			-- max = 5
			-- stepped = true
            -- default = 4
			-- midi_cc = none
		--},
		--jbox.number{
			-- value = "/custom_properties/fx_reverb_slot"
			-- ui_name = "Reverb Slot"
			-- min = 0
			-- max = 5
			-- stepped = true
            -- default = 5
			-- midi_cc = none
		--},
		-- ui_group = "Mod Matrix"
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Unipolar",
				boundaries={left=-4, right=4, bottom=-4, top=4},
			},
			value = "/custom_properties/row1_unipolar",
			-- ui_name = "Row 1 Unipolar"
			-- short_ui_name = "1 Uni"
			-- shortest_ui_name = "1Uni"
			-- ui_selector_text = "Bipolar"
			-- ui_selector_text = "Unipolar"
			-- midi_cc = remote_only
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Unipolar",
				boundaries={left=-4, right=4, bottom=-4, top=4},
			},
			value = "/custom_properties/row2_unipolar",
			-- ui_name = "Row 2 Unipolar"
			-- short_ui_name = "2 Uni"
			-- shortest_ui_name = "2Uni"
			-- ui_selector_text = "Bipolar"
			-- ui_selector_text = "Unipolar"
			-- midi_cc = remote_only
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Unipolar",
				boundaries={left=-4, right=4, bottom=-4, top=4},
			},
			value = "/custom_properties/row3_unipolar",
			-- ui_name = "Row 3 Unipolar"
			-- short_ui_name = "3 Uni"
			-- shortest_ui_name = "3Uni"
			-- ui_selector_text = "Bipolar"
			-- ui_selector_text = "Unipolar"
			-- midi_cc = remote_only
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Unipolar",
				boundaries={left=-4, right=4, bottom=-4, top=4},
			},
			value = "/custom_properties/row4_unipolar",
			-- ui_name = "Row 4 Unipolar"
			-- short_ui_name = "4 Uni"
			-- shortest_ui_name = "4Uni"
			-- ui_selector_text = "Bipolar"
			-- ui_selector_text = "Unipolar"
			-- midi_cc = remote_only
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Unipolar",
				boundaries={left=-4, right=4, bottom=-4, top=4},
			},
			value = "/custom_properties/row5_unipolar",
			-- ui_name = "Row 5 Unipolar"
			-- short_ui_name = "5 Uni"
			-- shortest_ui_name = "5Uni"
			-- ui_selector_text = "Bipolar"
			-- ui_selector_text = "Unipolar"
			-- midi_cc = remote_only
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Unipolar",
				boundaries={left=-4, right=4, bottom=-4, top=4},
			},
			value = "/custom_properties/row6_unipolar",
			-- ui_name = "Row 6 Unipolar"
			-- short_ui_name = "6 Uni"
			-- shortest_ui_name = "6Uni"
			-- ui_selector_text = "Bipolar"
			-- ui_selector_text = "Unipolar"
			-- midi_cc = remote_only
		},
		--jbox.number{
			-- value = "/custom_properties/row1_source_select",
			-- ui_name = "Row 1 Source Selection"
			-- short_ui_name = "1 Src"
			-- shortest_ui_name = "1Src"
			-- ui_selector_text = "                                        Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Pitch Bend"
			-- ui_selector_text = "Aftertouch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "Noise"
			-- ui_selector_text = "LFO 1"
			-- ui_selector_text = "LFO 1 Scaled"
			-- ui_selector_text = "LFO 1*MW"
			-- ui_selector_text = "LFO 1*AT"
			-- ui_selector_text = "LFO 1*Vel"
			-- ui_selector_text = "LFO 2"
			-- ui_selector_text = "LFO 2 Scaled"
			-- ui_selector_text = "LFO 2*MW"
			-- ui_selector_text = "LFO 2*AT"
			-- ui_selector_text = "LFO 2*Vel"
			-- ui_selector_text = "LFO 3"
			-- ui_selector_text = "LFO 3 Scaled"
			-- ui_selector_text = "LFO 3*MW"
			-- ui_selector_text = "LFO 3*AT"
			-- ui_selector_text = "LFO 3*Vel"
			-- ui_selector_text = "Mod Env 1"
			-- ui_selector_text = "Mod Env 1 Scaled"
			-- ui_selector_text = "Mod Env 1*MW"
			-- ui_selector_text = "Mod Env 1*AT"
			-- ui_selector_text = "Mod Env 1*Vel"
			-- ui_selector_text = "Mod Env 2"
			-- ui_selector_text = "Mod Env 2 Scaled"
			-- ui_selector_text = "Mod Env 2*MW"
			-- ui_selector_text = "Mod Env 2*AT"
			-- ui_selector_text = "Mod Env 2*Vel"
			-- ui_selector_text = "Mod Env 3"
			-- ui_selector_text = "Mod Env 3 Scaled"
			-- ui_selector_text = "Mod Env 3*MW"
			-- ui_selector_text = "Mod Env 3*AT"
			-- ui_selector_text = "Mod Env 3*Vel"
			-- ui_selector_text = "Amp Env 1"
			-- ui_selector_text = "Amp Env 1 Scaled"
			-- ui_selector_text = "Amp Env 1*MW"
			-- ui_selector_text = "Amp Env 1*AT"
			-- ui_selector_text = "Amp Env 1*Vel"
			-- ui_selector_text = "Amp Env 2"
			-- ui_selector_text = "Amp Env 2 Scaled"
			-- ui_selector_text = "Amp Env 2*MW"
			-- ui_selector_text = "Amp Env 2*AT"
			-- ui_selector_text = "Amp Env 2*Vel"
			-- ui_selector_text = "Amp Level"
			-- ui_selector_text = "Seq Note"
			-- ui_selector_text = "Seq Gate*Vel"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Source_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_source_select",
			gesture_function="recognize_gesture_row1_source_select",
			values={
				"/custom_properties/row1_source_select",
			},
			-- ui_text = "Change Row 1 Source Selection"
        },
		--jbox.number{
			-- value = "/custom_properties/row2_source_select",
			-- ui_name = "Row 2 Source Selection"
			-- short_ui_name = "2 Src"
			-- shortest_ui_name = "2Src"
			-- ui_selector_text = "                                        Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Pitch Bend"
			-- ui_selector_text = "Aftertouch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "Noise"
			-- ui_selector_text = "LFO 1"
			-- ui_selector_text = "LFO 1 Scaled"
			-- ui_selector_text = "LFO 1*MW"
			-- ui_selector_text = "LFO 1*AT"
			-- ui_selector_text = "LFO 1*Vel"
			-- ui_selector_text = "LFO 2"
			-- ui_selector_text = "LFO 2 Scaled"
			-- ui_selector_text = "LFO 2*MW"
			-- ui_selector_text = "LFO 2*AT"
			-- ui_selector_text = "LFO 2*Vel"
			-- ui_selector_text = "LFO 3"
			-- ui_selector_text = "LFO 3 Scaled"
			-- ui_selector_text = "LFO 3*MW"
			-- ui_selector_text = "LFO 3*AT"
			-- ui_selector_text = "LFO 3*Vel"
			-- ui_selector_text = "Mod Env 1"
			-- ui_selector_text = "Mod Env 1 Scaled"
			-- ui_selector_text = "Mod Env 1*MW"
			-- ui_selector_text = "Mod Env 1*AT"
			-- ui_selector_text = "Mod Env 1*Vel"
			-- ui_selector_text = "Mod Env 2"
			-- ui_selector_text = "Mod Env 2 Scaled"
			-- ui_selector_text = "Mod Env 2*MW"
			-- ui_selector_text = "Mod Env 2*AT"
			-- ui_selector_text = "Mod Env 2*Vel"
			-- ui_selector_text = "Mod Env 3"
			-- ui_selector_text = "Mod Env 3 Scaled"
			-- ui_selector_text = "Mod Env 3*MW"
			-- ui_selector_text = "Mod Env 3*AT"
			-- ui_selector_text = "Mod Env 3*Vel"
			-- ui_selector_text = "Amp Env 1"
			-- ui_selector_text = "Amp Env 1 Scaled"
			-- ui_selector_text = "Amp Env 1*MW"
			-- ui_selector_text = "Amp Env 1*AT"
			-- ui_selector_text = "Amp Env 1*Vel"
			-- ui_selector_text = "Amp Env 2"
			-- ui_selector_text = "Amp Env 2 Scaled"
			-- ui_selector_text = "Amp Env 2*MW"
			-- ui_selector_text = "Amp Env 2*AT"
			-- ui_selector_text = "Amp Env 2*Vel"
			-- ui_selector_text = "Amp Level"
			-- ui_selector_text = "Seq Note"
			-- ui_selector_text = "Seq Gate*Vel"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Source_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_source_select",
			gesture_function="recognize_gesture_row2_source_select",
			values={
				"/custom_properties/row2_source_select",
			},
			-- ui_text = "Change Row 2 Source Selection"
        },
		--jbox.number{
			-- value = "/custom_properties/row3_source_select",
			-- ui_name = "Row 3 Source Selection"
			-- short_ui_name = "3 Src"
			-- shortest_ui_name = "3Src"
			-- ui_selector_text = "                                        Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Pitch Bend"
			-- ui_selector_text = "Aftertouch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "Noise"
			-- ui_selector_text = "LFO 1"
			-- ui_selector_text = "LFO 1 Scaled"
			-- ui_selector_text = "LFO 1*MW"
			-- ui_selector_text = "LFO 1*AT"
			-- ui_selector_text = "LFO 1*Vel"
			-- ui_selector_text = "LFO 2"
			-- ui_selector_text = "LFO 2 Scaled"
			-- ui_selector_text = "LFO 2*MW"
			-- ui_selector_text = "LFO 2*AT"
			-- ui_selector_text = "LFO 2*Vel"
			-- ui_selector_text = "LFO 3"
			-- ui_selector_text = "LFO 3 Scaled"
			-- ui_selector_text = "LFO 3*MW"
			-- ui_selector_text = "LFO 3*AT"
			-- ui_selector_text = "LFO 3*Vel"
			-- ui_selector_text = "Mod Env 1"
			-- ui_selector_text = "Mod Env 1 Scaled"
			-- ui_selector_text = "Mod Env 1*MW"
			-- ui_selector_text = "Mod Env 1*AT"
			-- ui_selector_text = "Mod Env 1*Vel"
			-- ui_selector_text = "Mod Env 2"
			-- ui_selector_text = "Mod Env 2 Scaled"
			-- ui_selector_text = "Mod Env 2*MW"
			-- ui_selector_text = "Mod Env 2*AT"
			-- ui_selector_text = "Mod Env 2*Vel"
			-- ui_selector_text = "Mod Env 3"
			-- ui_selector_text = "Mod Env 3 Scaled"
			-- ui_selector_text = "Mod Env 3*MW"
			-- ui_selector_text = "Mod Env 3*AT"
			-- ui_selector_text = "Mod Env 3*Vel"
			-- ui_selector_text = "Amp Env 1"
			-- ui_selector_text = "Amp Env 1 Scaled"
			-- ui_selector_text = "Amp Env 1*MW"
			-- ui_selector_text = "Amp Env 1*AT"
			-- ui_selector_text = "Amp Env 1*Vel"
			-- ui_selector_text = "Amp Env 2"
			-- ui_selector_text = "Amp Env 2 Scaled"
			-- ui_selector_text = "Amp Env 2*MW"
			-- ui_selector_text = "Amp Env 2*AT"
			-- ui_selector_text = "Amp Env 2*Vel"
			-- ui_selector_text = "Amp Level"
			-- ui_selector_text = "Seq Note"
			-- ui_selector_text = "Seq Gate*Vel"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Source_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_source_select",
			gesture_function="recognize_gesture_row3_source_select",
			values={
				"/custom_properties/row3_source_select",
			},
			-- ui_text = "Change Row 3 Source Selection"
        },
		--jbox.number{
			-- value = "/custom_properties/row4_source_select",
			-- ui_name = "Row 4 Source Selection"
			-- short_ui_name = "4 Src"
			-- shortest_ui_name = "4Src"
			-- ui_selector_text = "                                        Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Pitch Bend"
			-- ui_selector_text = "Aftertouch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "Noise"
			-- ui_selector_text = "LFO 1"
			-- ui_selector_text = "LFO 1 Scaled"
			-- ui_selector_text = "LFO 1*MW"
			-- ui_selector_text = "LFO 1*AT"
			-- ui_selector_text = "LFO 1*Vel"
			-- ui_selector_text = "LFO 2"
			-- ui_selector_text = "LFO 2 Scaled"
			-- ui_selector_text = "LFO 2*MW"
			-- ui_selector_text = "LFO 2*AT"
			-- ui_selector_text = "LFO 2*Vel"
			-- ui_selector_text = "LFO 3"
			-- ui_selector_text = "LFO 3 Scaled"
			-- ui_selector_text = "LFO 3*MW"
			-- ui_selector_text = "LFO 3*AT"
			-- ui_selector_text = "LFO 3*Vel"
			-- ui_selector_text = "Mod Env 1"
			-- ui_selector_text = "Mod Env 1 Scaled"
			-- ui_selector_text = "Mod Env 1*MW"
			-- ui_selector_text = "Mod Env 1*AT"
			-- ui_selector_text = "Mod Env 1*Vel"
			-- ui_selector_text = "Mod Env 2"
			-- ui_selector_text = "Mod Env 2 Scaled"
			-- ui_selector_text = "Mod Env 2*MW"
			-- ui_selector_text = "Mod Env 2*AT"
			-- ui_selector_text = "Mod Env 2*Vel"
			-- ui_selector_text = "Mod Env 3"
			-- ui_selector_text = "Mod Env 3 Scaled"
			-- ui_selector_text = "Mod Env 3*MW"
			-- ui_selector_text = "Mod Env 3*AT"
			-- ui_selector_text = "Mod Env 3*Vel"
			-- ui_selector_text = "Amp Env 1"
			-- ui_selector_text = "Amp Env 1 Scaled"
			-- ui_selector_text = "Amp Env 1*MW"
			-- ui_selector_text = "Amp Env 1*AT"
			-- ui_selector_text = "Amp Env 1*Vel"
			-- ui_selector_text = "Amp Env 2"
			-- ui_selector_text = "Amp Env 2 Scaled"
			-- ui_selector_text = "Amp Env 2*MW"
			-- ui_selector_text = "Amp Env 2*AT"
			-- ui_selector_text = "Amp Env 2*Vel"
			-- ui_selector_text = "Amp Level"
			-- ui_selector_text = "Seq Note"
			-- ui_selector_text = "Seq Gate*Vel"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Source_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_source_select",
			gesture_function="recognize_gesture_row4_source_select",
			values={
				"/custom_properties/row4_source_select",
			},
			-- ui_text = "Change Row 4 Source Selection"
        },
		--jbox.number{
			-- value = "/custom_properties/row5_source_select",
			-- ui_name = "Row 5 Source Selection"
			-- short_ui_name = "5 Src"
			-- shortest_ui_name = "5Src"
			-- ui_selector_text = "                                        Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Pitch Bend"
			-- ui_selector_text = "Aftertouch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "Noise"
			-- ui_selector_text = "LFO 1"
			-- ui_selector_text = "LFO 1 Scaled"
			-- ui_selector_text = "LFO 1*MW"
			-- ui_selector_text = "LFO 1*AT"
			-- ui_selector_text = "LFO 1*Vel"
			-- ui_selector_text = "LFO 2"
			-- ui_selector_text = "LFO 2 Scaled"
			-- ui_selector_text = "LFO 2*MW"
			-- ui_selector_text = "LFO 2*AT"
			-- ui_selector_text = "LFO 2*Vel"
			-- ui_selector_text = "LFO 3"
			-- ui_selector_text = "LFO 3 Scaled"
			-- ui_selector_text = "LFO 3*MW"
			-- ui_selector_text = "LFO 3*AT"
			-- ui_selector_text = "LFO 3*Vel"
			-- ui_selector_text = "Mod Env 1"
			-- ui_selector_text = "Mod Env 1 Scaled"
			-- ui_selector_text = "Mod Env 1*MW"
			-- ui_selector_text = "Mod Env 1*AT"
			-- ui_selector_text = "Mod Env 1*Vel"
			-- ui_selector_text = "Mod Env 2"
			-- ui_selector_text = "Mod Env 2 Scaled"
			-- ui_selector_text = "Mod Env 2*MW"
			-- ui_selector_text = "Mod Env 2*AT"
			-- ui_selector_text = "Mod Env 2*Vel"
			-- ui_selector_text = "Mod Env 3"
			-- ui_selector_text = "Mod Env 3 Scaled"
			-- ui_selector_text = "Mod Env 3*MW"
			-- ui_selector_text = "Mod Env 3*AT"
			-- ui_selector_text = "Mod Env 3*Vel"
			-- ui_selector_text = "Amp Env 1"
			-- ui_selector_text = "Amp Env 1 Scaled"
			-- ui_selector_text = "Amp Env 1*MW"
			-- ui_selector_text = "Amp Env 1*AT"
			-- ui_selector_text = "Amp Env 1*Vel"
			-- ui_selector_text = "Amp Env 2"
			-- ui_selector_text = "Amp Env 2 Scaled"
			-- ui_selector_text = "Amp Env 2*MW"
			-- ui_selector_text = "Amp Env 2*AT"
			-- ui_selector_text = "Amp Env 2*Vel"
			-- ui_selector_text = "Amp Level"
			-- ui_selector_text = "Seq Note"
			-- ui_selector_text = "Seq Gate*Vel"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Source_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_source_select",
			gesture_function="recognize_gesture_row5_source_select",
			values={
				"/custom_properties/row5_source_select",
			},
			-- ui_text = "Change Row 5 Source Selection"
        },
		--jbox.number{
			-- value = "/custom_properties/row6_source_select",
			-- ui_name = "Row 6 Source Selection"
			-- short_ui_name = "6 Src"
			-- shortest_ui_name = "6Src"
			-- ui_selector_text = "                                        Off"
			-- ui_selector_text = "Mod Wheel"
			-- ui_selector_text = "Pitch Bend"
			-- ui_selector_text = "Aftertouch"
			-- ui_selector_text = "Keyboard"
			-- ui_selector_text = "Velocity"
			-- ui_selector_text = "Random"
			-- ui_selector_text = "Noise"
			-- ui_selector_text = "LFO 1"
			-- ui_selector_text = "LFO 1 Scaled"
			-- ui_selector_text = "LFO 1*MW"
			-- ui_selector_text = "LFO 1*AT"
			-- ui_selector_text = "LFO 1*Vel"
			-- ui_selector_text = "LFO 2"
			-- ui_selector_text = "LFO 2 Scaled"
			-- ui_selector_text = "LFO 2*MW"
			-- ui_selector_text = "LFO 2*AT"
			-- ui_selector_text = "LFO 2*Vel"
			-- ui_selector_text = "LFO 3"
			-- ui_selector_text = "LFO 3 Scaled"
			-- ui_selector_text = "LFO 3*MW"
			-- ui_selector_text = "LFO 3*AT"
			-- ui_selector_text = "LFO 3*Vel"
			-- ui_selector_text = "Mod Env 1"
			-- ui_selector_text = "Mod Env 1 Scaled"
			-- ui_selector_text = "Mod Env 1*MW"
			-- ui_selector_text = "Mod Env 1*AT"
			-- ui_selector_text = "Mod Env 1*Vel"
			-- ui_selector_text = "Mod Env 2"
			-- ui_selector_text = "Mod Env 2 Scaled"
			-- ui_selector_text = "Mod Env 2*MW"
			-- ui_selector_text = "Mod Env 2*AT"
			-- ui_selector_text = "Mod Env 2*Vel"
			-- ui_selector_text = "Mod Env 3"
			-- ui_selector_text = "Mod Env 3 Scaled"
			-- ui_selector_text = "Mod Env 3*MW"
			-- ui_selector_text = "Mod Env 3*AT"
			-- ui_selector_text = "Mod Env 3*Vel"
			-- ui_selector_text = "Amp Env 1"
			-- ui_selector_text = "Amp Env 1 Scaled"
			-- ui_selector_text = "Amp Env 1*MW"
			-- ui_selector_text = "Amp Env 1*AT"
			-- ui_selector_text = "Amp Env 1*Vel"
			-- ui_selector_text = "Amp Env 2"
			-- ui_selector_text = "Amp Env 2 Scaled"
			-- ui_selector_text = "Amp Env 2*MW"
			-- ui_selector_text = "Amp Env 2*AT"
			-- ui_selector_text = "Amp Env 2*Vel"
			-- ui_selector_text = "Amp Level"
			-- ui_selector_text = "Seq Note"
			-- ui_selector_text = "Seq Gate*Vel"
			-- ui_selector_text = "CC 1"
			-- ui_selector_text = "CC 2"
			-- ui_selector_text = "CV In 1"
			-- ui_selector_text = "CV In 2"
			-- ui_selector_text = "CV In 3"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Source_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_source_select",
			gesture_function="recognize_gesture_row6_source_select",
			values={
				"/custom_properties/row6_source_select",
			},
			-- ui_text = "Change Row 6 Source Selection"
        },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_1_Destination_1_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row1_destination1_amount",
		    -- ui_name = "Row 1 Destination 1 Amount"
		    -- short_ui_name = "1 D1 Amt"
		    -- shortest_ui_name = "1D1A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_2_Destination_1_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row2_destination1_amount",
		    -- ui_name = "Row 2 Destination 1 Amount"
		    -- short_ui_name = "2 D1 Amt"
		    -- shortest_ui_name = "2D1A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_3_Destination_1_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row3_destination1_amount",
		    -- ui_name = "Row 3 Destination 1 Amount"
		    -- short_ui_name = "3 D1 Amt"
		    -- shortest_ui_name = "3D1A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_4_Destination_1_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row4_destination1_amount",
		    -- ui_name = "Row 4 Destination 1 Amount"
		    -- short_ui_name = "4 D1 Amt"
		    -- shortest_ui_name = "4D1A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_5_Destination_1_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row5_destination1_amount",
		    -- ui_name = "Row 5 Destination 1 Amount"
		    -- short_ui_name = "5 D1 Amt"
		    -- shortest_ui_name = "5D1A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_6_Destination_1_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row6_destination1_amount",
		    -- ui_name = "Row 6 Destination 1 Amount"
		    -- short_ui_name = "6 D1 Amt"
		    -- shortest_ui_name = "6D1A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		--jbox.number{
			-- value = "/custom_properties/row1_destination1_select",
			-- ui_name = "Row 1 Destination 1 Selection"
			-- short_ui_name = "1 D1 Sel"
			-- shortest_ui_name = "1D1S"
			-- ui_selector_text = "                                        Off"
			-- ui_selector_text = "Pitch"
			-- ui_selector_text = "Fine"
			-- ui_selector_text = "Cutoff"
			-- ui_selector_text = "Res"
			-- ui_selector_text = "Amp"
			-- ui_selector_text = "Pan"
			-- ui_selector_text = "Filt 1 Cutoff"
			-- ui_selector_text = "Filt 1 Res"
			-- ui_selector_text = "Filt 1 Env Amt"
			-- ui_selector_text = "Filt 2 Cutoff"
			-- ui_selector_text = "Filt 2 Res"
			-- ui_selector_text = "Filt 2 Env Amt"
			-- ui_selector_text = "OSC1 Pitch"
			-- ui_selector_text = "OSC1 Fine"
			-- ui_selector_text = "OSC1 Pos"
			-- ui_selector_text = "OSC1 Noise Amt"
			-- ui_selector_text = "OSC1 Mod 1 Amt"
			-- ui_selector_text = "OSC1 Mod 2 Amt"
			-- ui_selector_text = "OSC1 Mod 3 Amt"
			-- ui_selector_text = "OSC1 Detune"
			-- ui_selector_text = "OSC1 Spread"
			-- ui_selector_text = "OSC1 Blend"
			-- ui_selector_text = "OSC1 Pan"
			-- ui_selector_text = "OSC1 Level"
			-- ui_selector_text = "OSC1 Filt Bal"
			-- ui_selector_text = "OSC2 Pitch"
			-- ui_selector_text = "OSC2 Fine"
			-- ui_selector_text = "OSC2 Pos"
			-- ui_selector_text = "OSC2 Noise Amt"
			-- ui_selector_text = "OSC2 Mod 1 Amt"
			-- ui_selector_text = "OSC2 Mod 2 Amt"
			-- ui_selector_text = "OSC2 Mod 3 Amt"
			-- ui_selector_text = "OSC2 Detune"
			-- ui_selector_text = "OSC2 Spread"
			-- ui_selector_text = "OSC2 Blend"
			-- ui_selector_text = "OSC2 Pan"
			-- ui_selector_text = "OSC2 Level"
			-- ui_selector_text = "OSC2 Filt Bal"
			-- ui_selector_text = "OSC3 Pitch"
			-- ui_selector_text = "OSC3 Fine"
			-- ui_selector_text = "OSC3 Pos"
			-- ui_selector_text = "OSC3 Noise Amt"
			-- ui_selector_text = "OSC3 Mod 1 Amt"
			-- ui_selector_text = "OSC3 Mod 2 Amt"
			-- ui_selector_text = "OSC3 Mod 3 Amt"
			-- ui_selector_text = "OSC3 Detune"
			-- ui_selector_text = "OSC3 Spread"
			-- ui_selector_text = "OSC3 Blend"
			-- ui_selector_text = "OSC3 Pan"
			-- ui_selector_text = "OSC3 Level"
			-- ui_selector_text = "OSC3 Filt Bal"
			-- ui_selector_text = "OSC4 Pitch"
			-- ui_selector_text = "OSC4 Fine"
			-- ui_selector_text = "OSC4 Pos"
			-- ui_selector_text = "OSC4 Noise Amt"
			-- ui_selector_text = "OSC4 Mod 1 Amt"
			-- ui_selector_text = "OSC4 Mod 2 Amt"
			-- ui_selector_text = "OSC4 Mod 3 Amt"
			-- ui_selector_text = "OSC4 Detune"
			-- ui_selector_text = "OSC4 Spread"
			-- ui_selector_text = "OSC4 Blend"
			-- ui_selector_text = "OSC4 Pan"
			-- ui_selector_text = "OSC4 Level"
			-- ui_selector_text = "OSC4 Filt Bal"
			-- ui_selector_text = "LFO1 Rate"
			-- ui_selector_text = "LFO2 Rate"
			-- ui_selector_text = "LFO3 Rate"
			-- ui_selector_text = "Mod Env 1 Rate"
			-- ui_selector_text = "Mod Env 2 Rate"
			-- ui_selector_text = "Mod Env 3 Rate"
			-- ui_selector_text = "Amp Env 1 Rate"
			-- ui_selector_text = "Amp Env 2 Rate"
			-- ui_selector_text = "Seq Rate"
			-- ui_selector_text = "CC Rate"
			-- ui_selector_text = "Comp In Gain"
			-- ui_selector_text = "Comp Threshold"
			-- ui_selector_text = "Comp Knee"
			-- ui_selector_text = "Comp Ratio"
			-- ui_selector_text = "Comp Attack"
			-- ui_selector_text = "Comp Release"
			-- ui_selector_text = "Comp Out Gain"
			-- ui_selector_text = "Comp Mix"
			-- ui_selector_text = "EQ Low Freq"
			-- ui_selector_text = "EQ Low Gain"
			-- ui_selector_text = "EQ Mid Freq"
			-- ui_selector_text = "EQ Mid Q"
			-- ui_selector_text = "EQ Mid Gain"
			-- ui_selector_text = "EQ High Freq"
			-- ui_selector_text = "EQ High Gain"
			-- ui_selector_text = "EQ Mix"
			-- ui_selector_text = "Dist Amt 1"
			-- ui_selector_text = "Dist Tone 1"
			-- ui_selector_text = "Dist Amt 2"
			-- ui_selector_text = "Dist Tone 2"
			-- ui_selector_text = "Dist Balance"
			-- ui_selector_text = "Dist Mix"
			-- ui_selector_text = "Phaser Rate"
			-- ui_selector_text = "Phaser Freq"
			-- ui_selector_text = "Phaser Feedbk"
			-- ui_selector_text = "Phaser Offset"
			-- ui_selector_text = "Phaser Spread"
			-- ui_selector_text = "Phaser Mix"
			-- ui_selector_text = "Delay L Time"
			-- ui_selector_text = "Delay R Time"
			-- ui_selector_text = "Delay Feedbk"
			-- ui_selector_text = "Delay Tone"
			-- ui_selector_text = "Delay Spread"
			-- ui_selector_text = "Delay M. Amt"
			-- ui_selector_text = "Delay M. Rate"
			-- ui_selector_text = "Delay Mix"
			-- ui_selector_text = "Reverb Lo Time"
			-- ui_selector_text = "Reverb Mid Time"
			-- ui_selector_text = "Reverb X-Over"
			-- ui_selector_text = "Reverb Damping"
			-- ui_selector_text = "Reverb In Delay"
			-- ui_selector_text = "Reverb M. Amt"
			-- ui_selector_text = "Reverb M. Rate"
			-- ui_selector_text = "Reverb Mix"
			-- ui_selector_text = "Matrix 1 Amt 1"
			-- ui_selector_text = "Matrix 1 Amt 2"
			-- ui_selector_text = "Matrix 1 Amt 3"
			-- ui_selector_text = "Matrix 2 Amt 1"
			-- ui_selector_text = "Matrix 2 Amt 2"
			-- ui_selector_text = "Matrix 2 Amt 3"
			-- ui_selector_text = "Matrix 3 Amt 1"
			-- ui_selector_text = "Matrix 3 Amt 2"
			-- ui_selector_text = "Matrix 3 Amt 3"
			-- ui_selector_text = "Matrix 4 Amt 1"
			-- ui_selector_text = "Matrix 4 Amt 2"
			-- ui_selector_text = "Matrix 4 Amt 3"
			-- ui_selector_text = "Matrix 5 Amt 1"
			-- ui_selector_text = "Matrix 5 Amt 2"
			-- ui_selector_text = "Matrix 5 Amt 3"
			-- ui_selector_text = "Matrix 6 Amt 1"
			-- ui_selector_text = "Matrix 6 Amt 2"
			-- ui_selector_text = "Matrix 6 Amt 3"
			-- ui_selector_text = "CV Out 1"
			-- ui_selector_text = "CV Out 2"
			-- ui_selector_text = "CV Out 3"
			-- ui_selector_text = "OSC1 EQ Offset"
			-- ui_selector_text = "OSC1 EQ Depth"
			-- ui_selector_text = "OSC2 EQ Offset"
			-- ui_selector_text = "OSC2 EQ Depth"
			-- ui_selector_text = "OSC3 EQ Offset"
			-- ui_selector_text = "OSC3 EQ Depth"
			-- ui_selector_text = "OSC4 EQ Offset"
			-- ui_selector_text = "OSC4 EQ Depth"
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Destination_1_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row1_destination1_select",
			values={
				"/custom_properties/row1_destination1_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row2_destination1_select",
			-- ui_name = "Row 2 Destination 1 Selection"
			-- short_ui_name = "2 D1 Sel"
			-- shortest_ui_name = "2D1S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Destination_1_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row2_destination1_select",
			values={
				"/custom_properties/row2_destination1_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row3_destination1_select",
			-- ui_name = "Row 3 Destination 1 Selection"
			-- short_ui_name = "3 D1 Sel"
			-- shortest_ui_name = "3D1S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Destination_1_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row3_destination1_select",
			values={
				"/custom_properties/row3_destination1_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row4_destination1_select",
			-- ui_name = "Row 4 Destination 1 Selection"
			-- short_ui_name = "4 D1 Sel"
			-- shortest_ui_name = "4D1S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Destination_1_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row4_destination1_select",
			values={
				"/custom_properties/row4_destination1_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row5_destination1_select",
			-- ui_name = "Row 5 Destination 1 Selection"
			-- short_ui_name = "5 D1 Sel"
			-- shortest_ui_name = "5D1S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Destination_1_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row5_destination1_select",
			values={
				"/custom_properties/row5_destination1_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row6_destination1_select",
			-- ui_name = "Row 6 Destination 1 Selection"
			-- short_ui_name = "6 D1 Sel"
			-- shortest_ui_name = "6D1S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Destination_1_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row6_destination1_select",
			values={
				"/custom_properties/row6_destination1_select",
			},
        },
		--jbox.number{
		    -- value = "/custom_properties/drag_select_row",
		    -- ui_name = "Drag Selection Row"
			-- min = 0
			-- max = 6
			-- stepped = true
			-- midi_cc = none
			-- persistence = none
	    --},
		--jbox.number{
		    -- value = "/custom_properties/drag_select_dest",
		    -- ui_name = "Drag Selection Destination"
			-- min = 0
			-- max = 3
			-- stepped = true
			-- midi_cc = none
			-- persistence = none
	    --},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Destination_1_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_1_destination_1_drag",
			gesture_function="recognize_gesture_row_1_destination_1_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row1_destination1_select",
			},
			-- ui_text = "Change Row 1 Destination 1 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Destination_1_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_2_destination_1_drag",
			gesture_function="recognize_gesture_row_2_destination_1_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row2_destination1_select",
			},
			-- ui_text = "Change Row 2 Destination 1 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Destination_1_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_3_destination_1_drag",
			gesture_function="recognize_gesture_row_3_destination_1_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row3_destination1_select",
			},
			-- ui_text = "Change Row 3 Destination 1 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Destination_1_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_4_destination_1_drag",
			gesture_function="recognize_gesture_row_4_destination_1_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row4_destination1_select",
			},
			-- ui_text = "Change Row 4 Destination 1 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Destination_1_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_5_destination_1_drag",
			gesture_function="recognize_gesture_row_5_destination_1_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row5_destination1_select",
			},
			-- ui_text = "Change Row 5 Destination 1 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Destination_1_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_6_destination_1_drag",
			gesture_function="recognize_gesture_row_6_destination_1_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row6_destination1_select",
			},
			-- ui_text = "Change Row 6 Destination 1 Selection"
        },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_1_Destination_2_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row1_destination2_amount",
		    -- ui_name = "Row 1 Destination 2 Amount"
		    -- short_ui_name = "1 D2 Amt"
		    -- shortest_ui_name = "1D2A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_2_Destination_2_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row2_destination2_amount",
		    -- ui_name = "Row 2 Destination 2 Amount"
		    -- short_ui_name = "2 D2 Amt"
		    -- shortest_ui_name = "2D2A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_3_Destination_2_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row3_destination2_amount",
		    -- ui_name = "Row 3 Destination 2 Amount"
		    -- short_ui_name = "3 D2 Amt"
		    -- shortest_ui_name = "3D2A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_4_Destination_2_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row4_destination2_amount",
		    -- ui_name = "Row 4 Destination 2 Amount"
		    -- short_ui_name = "4 D2 Amt"
		    -- shortest_ui_name = "4D2A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_5_Destination_2_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row5_destination2_amount",
		    -- ui_name = "Row 5 Destination 2 Amount"
		    -- short_ui_name = "5 D2 Amt"
		    -- shortest_ui_name = "5D2A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_6_Destination_2_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row6_destination2_amount",
		    -- ui_name = "Row 6 Destination 2 Amount"
		    -- short_ui_name = "6 D2 Amt"
		    -- shortest_ui_name = "6D2A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		--jbox.number{
			-- value = "/custom_properties/row1_destination2_select",
			-- ui_name = "Row 1 Destination 2 Selection"
			-- short_ui_name = "1 D2 Sel"
			-- shortest_ui_name = "1D2S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Destination_2_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row1_destination2_select",
			values={
				"/custom_properties/row1_destination2_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row2_destination2_select",
			-- ui_name = "Row 2 Destination 2 Selection"
			-- short_ui_name = "2 D2 Sel"
			-- shortest_ui_name = "2D2S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Destination_2_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row2_destination2_select",
			values={
				"/custom_properties/row2_destination2_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row3_destination2_select",
			-- ui_name = "Row 3 Destination 2 Selection"
			-- short_ui_name = "3 D2 Sel"
			-- shortest_ui_name = "3D2S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Destination_2_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row3_destination2_select",
			values={
				"/custom_properties/row3_destination2_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row4_destination2_select",
			-- ui_name = "Row 4 Destination 2 Selection"
			-- short_ui_name = "4 D2 Sel"
			-- shortest_ui_name = "4D2S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Destination_2_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row4_destination2_select",
			values={
				"/custom_properties/row4_destination2_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row5_destination2_select",
			-- ui_name = "Row 5 Destination 2 Selection"
			-- short_ui_name = "5 D2 Sel"
			-- shortest_ui_name = "5D2S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Destination_2_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row5_destination2_select",
			values={
				"/custom_properties/row5_destination2_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row6_destination2_select",
			-- ui_name = "Row 6 Destination 2 Selection"
			-- short_ui_name = "6 D2 Sel"
			-- shortest_ui_name = "6D2S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Destination_2_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row6_destination2_select",
			values={
				"/custom_properties/row6_destination2_select",
			},
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Destination_2_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_1_destination_2_drag",
			gesture_function="recognize_gesture_row_1_destination_2_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row1_destination2_select",
			},
			-- ui_text = "Change Row 1 Destination 2 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Destination_2_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_2_destination_2_drag",
			gesture_function="recognize_gesture_row_2_destination_2_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row2_destination2_select",
			},
			-- ui_text = "Change Row 2 Destination 2 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Destination_2_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_3_destination_2_drag",
			gesture_function="recognize_gesture_row_3_destination_2_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row3_destination2_select",
			},
			-- ui_text = "Change Row 3 Destination 2 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Destination_2_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_4_destination_2_drag",
			gesture_function="recognize_gesture_row_4_destination_2_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row4_destination2_select",
			},
			-- ui_text = "Change Row 4 Destination 2 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Destination_2_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_5_destination_2_drag",
			gesture_function="recognize_gesture_row_5_destination_2_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row5_destination2_select",
			},
			-- ui_text = "Change Row 5 Destination 2 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Destination_2_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_6_destination_2_drag",
			gesture_function="recognize_gesture_row_6_destination_2_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row6_destination2_select",
			},
			-- ui_text = "Change Row 6 Destination 2 Selection"
        },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_1_Destination_3_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row1_destination3_amount",
		    -- ui_name = "Row 1 Destination 3 Amount"
		    -- short_ui_name = "1 D3 Amt"
		    -- shortest_ui_name = "1D3A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_2_Destination_3_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row2_destination3_amount",
		    -- ui_name = "Row 2 Destination 3 Amount"
		    -- short_ui_name = "2 D3 Amt"
		    -- shortest_ui_name = "2D3A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_3_Destination_3_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row3_destination3_amount",
		    -- ui_name = "Row 3 Destination 3 Amount"
		    -- short_ui_name = "3 D3 Amt"
		    -- shortest_ui_name = "3D3A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_4_Destination_3_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row4_destination3_amount",
		    -- ui_name = "Row 4 Destination 3 Amount"
		    -- short_ui_name = "4 D3 Amt"
		    -- shortest_ui_name = "4D3A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_5_Destination_3_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row5_destination3_amount",
		    -- ui_name = "Row 5 Destination 3 Amount"
		    -- short_ui_name = "5 D3 Amt"
		    -- shortest_ui_name = "5D3A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		jbox.zero_snap_knob{
		    graphics={
			    main_node="/root/gui/Mod_Matrix/Row_6_Destination_3_Amount",
			    boundaries={left=-5, right=5, bottom=-4.8, top=4.8},
		    },
		    value = "/custom_properties/row6_destination3_amount",
		    -- ui_name = "Row 6 Destination 3 Amount"
		    -- short_ui_name = "6 D3 Amt"
		    -- shortest_ui_name = "6D3A"
			-- min = -100
			-- max = 100
			-- units = "%"
			-- decimals = 1
			-- default = 0
			-- iir = 0.012
	    },
		--jbox.number{
			-- value = "/custom_properties/row1_destination3_select",
			-- ui_name = "Row 1 Destination 3 Selection"
			-- short_ui_name = "1 D3 Sel"
			-- shortest_ui_name = "1D3S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Destination_3_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row1_destination3_select",
			values={
				"/custom_properties/row1_destination3_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row2_destination3_select",
			-- ui_name = "Row 2 Destination 3 Selection"
			-- short_ui_name = "2 D3 Sel"
			-- shortest_ui_name = "2D3S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Destination_3_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row2_destination3_select",
			values={
				"/custom_properties/row2_destination3_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row3_destination3_select",
			-- ui_name = "Row 3 Destination 3 Selection"
			-- short_ui_name = "3 D3 Sel"
			-- shortest_ui_name = "3D3S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Destination_3_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row3_destination3_select",
			values={
				"/custom_properties/row3_destination3_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row4_destination3_select",
			-- ui_name = "Row 4 Destination 3 Selection"
			-- short_ui_name = "4 D3 Sel"
			-- shortest_ui_name = "4D3S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Destination_3_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row4_destination3_select",
			values={
				"/custom_properties/row4_destination2_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row5_destination3_select",
			-- ui_name = "Row 5 Destination 3 Selection"
			-- short_ui_name = "5 D3 Sel"
			-- shortest_ui_name = "5D3S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Destination_3_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row5_destination3_select",
			values={
				"/custom_properties/row5_destination3_select",
			},
        },
		--jbox.number{
			-- value = "/custom_properties/row6_destination3_select",
			-- ui_name = "Row 6 Destination 3 Selection"
			-- short_ui_name = "6 D3 Sel"
			-- shortest_ui_name = "6D3S"
			-- min = 0
			-- max = 147
			-- stepped = true
			-- midi_cc = remote_only
		--},
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Destination_3_Selection",
			},
			display_width_pixels = 51,
			display_height_pixels = 110,
			draw_function="display_destination_select",
			gesture_function="recognize_gesture_row6_destination3_select",
			values={
				"/custom_properties/row6_destination3_select",
			},
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_1_Destination_3_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_1_destination_3_drag",
			gesture_function="recognize_gesture_row_1_destination_3_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row1_destination3_select",
			},
			-- ui_text = "Change Row 1 Destination 3 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_2_Destination_3_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_2_destination_3_drag",
			gesture_function="recognize_gesture_row_2_destination_3_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row2_destination3_select",
			},
			-- ui_text = "Change Row 2 Destination 3 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_3_Destination_3_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_3_destination_3_drag",
			gesture_function="recognize_gesture_row_3_destination_3_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row3_destination3_select",
			},
			-- ui_text = "Change Row 3 Destination 3 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_4_Destination_3_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_4_destination_3_drag",
			gesture_function="recognize_gesture_row_4_destination_3_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row4_destination3_select",
			},
			-- ui_text = "Change Row 4 Destination 3 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_5_Destination_3_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_5_destination_3_drag",
			gesture_function="recognize_gesture_row_5_destination_3_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row5_destination3_select",
			},
			-- ui_text = "Change Row 5 Destination 3 Selection"
        },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Mod_Matrix/Row_6_Destination_3_Drag",
			},
			display_width_pixels = 12,
			display_height_pixels = 14,
			draw_function="display_row_6_destination_3_drag",
			gesture_function="recognize_gesture_row_6_destination_3_drag",
			values={
				"/custom_properties/main_display_select",
				"/custom_properties/osc_select",
				"/custom_properties/effects_select",
				"/custom_properties/lfo_select",
				"/custom_properties/mod_env_select",
				"/custom_properties/amp_env_select",
				"/custom_properties/drag_select_row",
				"/custom_properties/drag_select_dest",
				"/custom_properties/row6_destination3_select",
			},
			-- ui_text = "Change Row 6 Destination 3 Selection"
        },
		-- ui_group = "none"
        --jbox.sample{
			-- value="/custom_properties/osc1_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/osc1_native_object",
            -- callback = osc1_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/osc2_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/osc2_native_object",
            -- callback = osc2_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/osc3_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/osc3_native_object",
            -- callback = osc3_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/osc4_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/osc4_native_object",
            -- callback = osc4_native_object_change
		--},
        --jbox.sample{
			-- value="/custom_properties/lfo_sample",
		--},
        --jbox.native_object{
			-- value="/custom_properties/lfo_native_object",
            -- callback = lfo_native_object_change
		--},
		--jbox.user_sample{
			-- value = "/user_samples/0"
			-- ui_name = "OSC 1 User Sample"
		--},
		--jbox.user_sample{
			-- value = "/user_samples/1"
			-- ui_name = "OSC 2 User Sample"
		--},
		--jbox.user_sample{
			-- value = "/user_samples/2"
			-- ui_name = "OSC 3 User Sample"
		--},
		--jbox.user_sample{
			-- value = "/user_samples/3"
			-- ui_name = "OSC 4 User Sample"
		--},
        --jbox.native_object{
			-- value="/custom_properties/user_sample_native_object_osc1",
		--},
        --jbox.native_object{
			-- value="/custom_properties/user_sample_native_object_osc2",
		--},
        --jbox.native_object{
			-- value="/custom_properties/user_sample_native_object_osc3",
		--},
        --jbox.native_object{
			-- value="/custom_properties/user_sample_native_object_osc4",
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env12_native_object_morph_off",
			-- callback = mod_env12_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env12_native_object_morph_fade",
			-- callback = mod_env12_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env12_native_object_morph_spec",
			-- callback = mod_env12_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env23_native_object_morph_off",
			-- callback = mod_env23_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env23_native_object_morph_fade",
			-- callback = mod_env23_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env23_native_object_morph_spec",
			-- callback = mod_env23_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env123_native_object_morph_off",
			-- callback = mod_env123_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env123_native_object_morph_fade",
			-- callback = mod_env123_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/mod_env123_native_object_morph_spec",
			-- callback = mod_env123_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/amp_env12_native_object_morph_off",
			-- callback = amp_env12_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/amp_env12_native_object_morph_fade",
			-- callback = amp_env12_native_object_change
		--},
        --jbox.native_object{
			-- value="/custom_properties/amp_env12_native_object_morph_spec",
			-- callback = amp_env12_native_object_change
		--},
	},
}

back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Placeholder
		jbox.placeholder{
			graphics={
				main_node="/root/Placeholder",
			},
		},
		-- Performance CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_Gate",
			},
			socket = "/cv_inputs/cv_in_gate",
			-- ui_name = "CV Input Gate"
            -- routing_target = gate
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_Note",
			},
			socket = "/cv_inputs/cv_in_note",
			-- ui_name = "CV Input Note"
            -- routing_target = pitch
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_PW",
			},
			socket = "/cv_inputs/cv_in_pw",
			-- ui_name = "CV Input Pitch Bend"
            -- value = "/custom_properties/pitch_bend"
            -- routing_target = pitch_wheel
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_PW_Trim",
			},
			socket = "/cv_inputs/cv_in_pw",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_MW",
			},
			socket = "/cv_inputs/cv_in_mw",
			-- ui_name = "CV Input Mod Wheel"
            -- value = "/custom_properties/mod_wheel"
            -- routing_target = mod_wheel
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_MW_Trim",
			},
			socket = "/cv_inputs/cv_in_mw",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_AT",
			},
			socket = "/cv_inputs/cv_in_at",
			-- ui_name = "CV Input Aftertouch"
            -- value = "/custom_properties/aftertouch"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_AT_Trim",
			},
			socket = "/cv_inputs/cv_in_at",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Performance/CV_In_Sust",
			},
			socket = "/cv_inputs/cv_in_sust",
			-- ui_name = "CV Input Sustain Pedal"
            -- value = "/custom_properties/sustain_pedal"
		},
        -- Global CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_Pitch",
			},
			socket = "/cv_inputs/cv_in_pitch",
			-- ui_name = "CV Input Pitch"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_Pitch_Trim",
			},
			socket = "/cv_inputs/cv_in_pitch",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_Pan",
			},
			socket = "/cv_inputs/cv_in_pan",
			-- ui_name = "CV Input Pan"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_Pan_Trim",
			},
			socket = "/cv_inputs/cv_in_pan",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_Amp",
			},
			socket = "/cv_inputs/cv_in_amp",
			-- ui_name = "CV Input Amp"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_Amp_Trim",
			},
			socket = "/cv_inputs/cv_in_amp",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_1",
			-- ui_name = "CV Input 1"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_1_Trim",
			},
			socket = "/cv_inputs/cv_in_1",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_2",
			},
			socket = "/cv_inputs/cv_in_2",
			-- ui_name = "CV Input 2"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_2_Trim",
			},
			socket = "/cv_inputs/cv_in_2",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_3",
			},
			socket = "/cv_inputs/cv_in_3",
			-- ui_name = "CV Input 3"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_In/CV_In_3_Trim",
			},
			socket = "/cv_inputs/cv_in_3",
		},
        -- Filter CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Freq",
			},
			socket = "/cv_inputs/cv_in_freq",
			-- ui_name = "CV Input Cutoff"
			-- value = "/custom_properties/filter1_frequency"
			-- value = "/custom_properties/filter2_frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Freq_Trim",
			},
			socket = "/cv_inputs/cv_in_freq",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Freq_1",
			},
			socket = "/cv_inputs/cv_in_freq_1",
			-- ui_name = "CV Input Cutoff 1"
			-- value = "/custom_properties/filter1_frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Freq_1_Trim",
			},
			socket = "/cv_inputs/cv_in_freq_1",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Freq_2",
			},
			socket = "/cv_inputs/cv_in_freq_2",
			-- ui_name = "CV Input Cutoff 2"
			-- value = "/custom_properties/filter2_frequency"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Freq_2_Trim",
			},
			socket = "/cv_inputs/cv_in_freq_2",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Res",
			},
			socket = "/cv_inputs/cv_in_res",
			-- ui_name = "CV Input Resonance"
			-- value = "/custom_properties/filter1_resonance"
			-- value = "/custom_properties/filter2_resonance"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Res_Trim",
			},
			socket = "/cv_inputs/cv_in_res",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Res_1",
			},
			socket = "/cv_inputs/cv_in_res_1",
			-- ui_name = "CV Input Resonance 1"
			-- value = "/custom_properties/filter1_resonance"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Res_1_Trim",
			},
			socket = "/cv_inputs/cv_in_res_1",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Res_2",
			},
			socket = "/cv_inputs/cv_in_res_2",
			-- ui_name = "CV Input Cutoff 2"
			-- value = "/custom_properties/filter2_resonance"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Filter/CV_In_Res_2_Trim",
			},
			socket = "/cv_inputs/cv_in_res_2",
		},
        -- Oscillator 1 CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Pitch",
			},
			socket = "/cv_inputs/cv_in_osc1_pitch",
			-- ui_name = "CV Input Oscillator 1 Pitch"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Pitch_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_pitch",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Pos",
			},
			socket = "/cv_inputs/cv_in_osc1_position",
			-- ui_name = "CV Input Oscillator 1 Wavetable Position"
			-- value = "/custom_properties/osc1_wavetable_position"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Pos_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_position",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Mod_1",
			},
			socket = "/cv_inputs/cv_in_osc1_mod_1",
			-- ui_name = "CV Input Oscillator 1 Mod 1 Amount"
			-- value = "/custom_properties/osc1_mod1_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Mod_1_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_mod_1",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Mod_2",
			},
			socket = "/cv_inputs/cv_in_osc1_mod_2",
			-- ui_name = "CV Input Oscillator 1 Mod 2 Amount"
			-- value = "/custom_properties/osc1_mod2_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Mod_2_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_mod_2",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Mod_3",
			},
			socket = "/cv_inputs/cv_in_osc1_mod_3",
			-- ui_name = "CV Input Oscillator 1 Mod 3 Amount"
			-- value = "/custom_properties/osc1_mod3_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_1/CV_In_Mod_3_Trim",
			},
			socket = "/cv_inputs/cv_in_osc1_mod_3",
		},
        -- Oscillator 2 CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Pitch",
			},
			socket = "/cv_inputs/cv_in_osc2_pitch",
			-- ui_name = "CV Input Oscillator 2 Pitch"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Pitch_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_pitch",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Pos",
			},
			socket = "/cv_inputs/cv_in_osc2_position",
			-- ui_name = "CV Input Oscillator 2 Wavetable Position"
			-- value = "/custom_properties/osc2_wavetable_position"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Pos_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_position",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Mod_1",
			},
			socket = "/cv_inputs/cv_in_osc2_mod_1",
			-- ui_name = "CV Input Oscillator 2 Mod 1 Amount"
			-- value = "/custom_properties/osc2_mod1_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Mod_1_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_mod_1",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Mod_2",
			},
			socket = "/cv_inputs/cv_in_osc2_mod_2",
			-- ui_name = "CV Input Oscillator 2 Mod 2 Amount"
			-- value = "/custom_properties/osc2_mod2_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Mod_2_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_mod_2",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Mod_3",
			},
			socket = "/cv_inputs/cv_in_osc2_mod_3",
			-- ui_name = "CV Input Oscillator 2 Mod 3 Amount"
			-- value = "/custom_properties/osc2_mod3_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_2/CV_In_Mod_3_Trim",
			},
			socket = "/cv_inputs/cv_in_osc2_mod_3",
		},
        -- Oscillator 3 CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Pitch",
			},
			socket = "/cv_inputs/cv_in_osc3_pitch",
			-- ui_name = "CV Input Oscillator 3 Pitch"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Pitch_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_pitch",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Pos",
			},
			socket = "/cv_inputs/cv_in_osc3_position",
			-- ui_name = "CV Input Oscillator 3 Wavetable Position"
			-- value = "/custom_properties/osc3_wavetable_position"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Pos_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_position",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Mod_1",
			},
			socket = "/cv_inputs/cv_in_osc3_mod_1",
			-- ui_name = "CV Input Oscillator 3 Mod 1 Amount"
			-- value = "/custom_properties/osc3_mod1_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Mod_1_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_mod_1",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Mod_2",
			},
			socket = "/cv_inputs/cv_in_osc3_mod_2",
			-- ui_name = "CV Input Oscillator 3 Mod 2 Amount"
			-- value = "/custom_properties/osc3_mod2_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Mod_2_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_mod_2",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Mod_3",
			},
			socket = "/cv_inputs/cv_in_osc3_mod_3",
			-- ui_name = "CV Input Oscillator 3 Mod 3 Amount"
			-- value = "/custom_properties/osc3_mod3_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_3/CV_In_Mod_3_Trim",
			},
			socket = "/cv_inputs/cv_in_osc3_mod_3",
		},
        -- Oscillator 4 CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Pitch",
			},
			socket = "/cv_inputs/cv_in_osc4_pitch",
			-- ui_name = "CV Input Oscillator 4 Pitch"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Pitch_Trim",
			},
			socket = "/cv_inputs/cv_in_osc4_pitch",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Pos",
			},
			socket = "/cv_inputs/cv_in_osc4_position",
			-- ui_name = "CV Input Oscillator 4 Wavetable Position"
			-- value = "/custom_properties/osc4_wavetable_position"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Pos_Trim",
			},
			socket = "/cv_inputs/cv_in_osc4_position",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Mod_1",
			},
			socket = "/cv_inputs/cv_in_osc4_mod_1",
			-- ui_name = "CV Input Oscillator 4 Mod 1 Amount"
			-- value = "/custom_properties/osc4_mod1_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Mod_1_Trim",
			},
			socket = "/cv_inputs/cv_in_osc4_mod_1",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Mod_2",
			},
			socket = "/cv_inputs/cv_in_osc4_mod_2",
			-- ui_name = "CV Input Oscillator 4 Mod 2 Amount"
			-- value = "/custom_properties/osc4_mod2_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Mod_2_Trim",
			},
			socket = "/cv_inputs/cv_in_osc4_mod_2",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Mod_3",
			},
			socket = "/cv_inputs/cv_in_osc4_mod_3",
			-- ui_name = "CV Input Oscillator 4 Mod 3 Amount"
			-- value = "/custom_properties/osc4_mod3_amount"
			-- assymetrical = true
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Oscillator/CV_Sockets_Oscillator_4/CV_In_Mod_3_Trim",
			},
			socket = "/cv_inputs/cv_in_osc4_mod_3",
		},
		-- CV Envelope Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Env/CV_Out_M1",
			},
			socket = "/cv_outputs/cv_out_mod_env1",
			-- ui_name = "CV Ouptut Mod 1 Envelope"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Env/CV_Out_M2",
			},
			socket = "/cv_outputs/cv_out_mod_env2",
			-- ui_name = "CV Ouptut Mod 2 Envelope"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Env/CV_Out_M3",
			},
			socket = "/cv_outputs/cv_out_mod_env3",
			-- ui_name = "CV Ouptut Mod 3 Envelope"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Env/CV_Out_A1",
			},
			socket = "/cv_outputs/cv_out_amp_env1",
			-- ui_name = "CV Ouptut Amp 1 Envelope"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Env/CV_Out_A2",
			},
			socket = "/cv_outputs/cv_out_amp_env2",
			-- ui_name = "CV Ouptut Amp 2 Envelope"
		},
		-- CV LFO Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_LFO/CV_Out_LFO_1",
			},
			socket = "/cv_outputs/cv_out_lfo_1",
			-- ui_name = "CV Ouptut LFO 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_LFO/CV_Out_LFO_2",
			},
			socket = "/cv_outputs/cv_out_lfo_2",
			-- ui_name = "CV Ouptut LFO 2"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_LFO/CV_Out_LFO_3",
			},
			socket = "/cv_outputs/cv_out_lfo_3",
			-- ui_name = "CV Ouptut LFO 3"
		},
		-- Sequencer CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Sequencer_Out/CV_Out_Gate",
			},
			socket = "/cv_outputs/cv_out_seq_gate",
			-- ui_name = "CV Ouptut Sequencer Gate"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Sequencer_Out/CV_Out_Note",
			},
			socket = "/cv_outputs/cv_out_seq_note",
			-- ui_name = "CV Ouptut Sequencer Note"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Sequencer_Out/CV_Out_CC1",
			},
			socket = "/cv_outputs/cv_out_cc1",
			-- ui_name = "CV Ouptut CC 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Sequencer_Out/CV_Out_CC2",
			},
			socket = "/cv_outputs/cv_out_cc2",
			-- ui_name = "CV Ouptut CC 2"
		},
		-- CV Global Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_Out/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_1",
			-- ui_name = "CV Ouptut 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_Out/CV_Out_2",
			},
			socket = "/cv_outputs/cv_out_2",
			-- ui_name = "CV Ouptut 2"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Global_Out/CV_Out_3",
			},
			socket = "/cv_outputs/cv_out_3",
			-- ui_name = "CV Ouptut 3"
		},
		-- Audio Inputs
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input/Audio_In_L",
			},
			socket = "/audio_inputs/audio_in_l",
			-- ui_name = "Audio Input Left"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Input/Audio_In_R",
			},
			socket = "/audio_inputs/audio_in_r",
			-- ui_name = "Audio Input Right"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Sidechain/Audio_In_L",
			},
			socket = "/audio_inputs/sidechain_in_l",
			-- ui_name = "Sidechain Input Left"
		},
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Sidechain/Audio_In_R",
			},
			socket = "/audio_inputs/sidechain_in_r",
			-- ui_name = "Sidechain Input Right"
		},
		-- Audio Outputs
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_L",
			},
			socket = "/audio_outputs/audio_out_l",
			-- ui_name = "Audio Output Left"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_R",
			},
			socket = "/audio_outputs/audio_out_r",
			-- ui_name = "Audio Output Right"
		},
	    --jbox.number{
			-- value = "/custom_properties/oversampling",
			-- ui_name = "Oversampling"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
            -- default = 0
            -- midi_cc = none
		--},
	    --jbox.number{
			-- value = "/custom_properties/version",
			-- ui_name = "Version"
			-- ui_selector_text = "1"
            -- ui_selector_text = "2"
            -- default = 1
            -- midi_cc = none
		--},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/CPU_Usage/Table_Size",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 1.3,
			inset2 = 1.3,
			handle_size_mm = 5.5,
			value = "/custom_properties/table_size",
			-- ui_name = "Wavetable CPU Usage"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "Medium"
			-- ui_selector_text = "High"
			-- default = 1
			-- midi_cc = none
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/CPU_Usage/Filter_Oversampling",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 1.3,
			inset2 = 1.3,
			handle_size_mm = 5.5,
			value = "/custom_properties/filter_oversampling",
			-- ui_name = "Filter CPU Usage"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "Medium"
			-- ui_selector_text = "High"
			-- default = 1
			-- midi_cc = none
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/CPU_Usage/Distortion_Oversampling",
				boundaries={left=-3.5, right=3.5, bottom=-7.2, top=7.2},
			},
			inset1 = 1.3,
			inset2 = 1.3,
			handle_size_mm = 5.5,
			value = "/custom_properties/distortion_oversampling",
			-- ui_name = "Distortion CPU Usage"
			-- ui_selector_text = "Low"
			-- ui_selector_text = "Medium"
			-- ui_selector_text = "High"
			-- default = 1
			-- midi_cc = none
		},
	}
}

folded_front = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Patch Browser
		jbox.patch_browse_group{
			graphics={
				main_node="/root/Patch_Browse_Group",
			},
		},
		jbox.patch_name{
			graphics={
				main_node="/root/Patch_Display",
				boundaries={left=-45, right=45, bottom=-6, top=6}
			},
			text_style = "Small LCD font",
			fg_color = {0.9*55, 0.9*171, 0.9*200, 255},
			loader_alt_color = {0,0,0},
			center = true,
		},
		-- Note On LED
        jbox.sequence_meter{
			graphics={
				main_node="/root/Note_On_LED"
			},
			value = "/custom_properties/note_on",
        },
	}
}

folded_back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	},
	cable_origin = { main_node="/root/Cable_Origin" }
}

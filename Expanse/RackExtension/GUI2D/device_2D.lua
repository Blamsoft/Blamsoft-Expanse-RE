format_version = "1.0"
Q=5
source_x_offset=-18
destination_x_offset=-18
front = {
--    backdrop = jbox.image{path = "Reason_GUI_front_root_Panel"},
    S_backdrop = {{path = "Reason_GUI_front_root_Panel"}},
--    widgets = {
    {
--        jbox.device_name{
        S_device_name = {
--            transform = {Q*14,Q*410},
            offset = {Q*14,Q*410},
            {path="TapeVert"}
--            orientation = "vertical",
        },
--        jbox.patch_browse_group{
        S_patch_browse_group = {
--            transform = {Q*270,Q*24},
            offset = {Q*270,Q*24},
            {path="PatchBrowseGroup"}
        },
--        jbox.patch_name{
        S_patch_name = {
--            transform = {Q*334,Q*24},
            offset = {Q*334,Q*24},
            {path="142x20_5x5"}
--            center = true,
--            fg_color = { 49, 153, 180, 255 },
----            height = 20.000000,
--            loader_alt_color = { 0, 0, 0 },
--            text_style = "Small LCD font",
--            width = 142.000000,
        },
--        jbox.sequence_meter{
        S_sequence_meter_note_on = {
--            transform = {Q*184,Q*31},
            offset = {Q*184,Q*31},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Performance_Note_On_LED", frames = 2},
            {path = "Reason_GUI_front_root_gui_Performance_Note_On_LED", frames = 2},
--            value = "/custom_properties/note_on",
        },
--        jbox.pitch_wheel{
        S_pitch_wheel_pitch_bend = {
--            transform = {Q*39,Q*9},
            offset = {Q*39,Q*9},
--            margins = {left = 4, top = 7, right = 3, bottom = 7},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Performance_Pitch_Wheel", frames = 64},
            {path = "Reason_GUI_front_root_gui_Performance_Pitch_Wheel", frames = 64},
--            value = "/custom_properties/pitch_bend",
        },
--        jbox.analog_knob{
        S_analog_knob_mod_wheel = {
--            transform = {Q*68,Q*9},
            offset = {Q*68,Q*9},
--            margins = {left = 4, top = 7, right = 3, bottom = 7},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Performance_Mod_Wheel", frames = 64},
            {path = "Reason_GUI_front_root_gui_Performance_Mod_Wheel", frames = 64},
--            value = "/custom_properties/mod_wheel",
        },
--        jbox.value_display{
        S_value_display_pitch_wheel_range = {
--            transform = {Q*111,Q*23},
            offset = {Q*111,Q*23},
            {path="29x19_5x5"},
--            height = 19.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value = "/custom_properties/pitch_wheel_range",
--            width = 29.000000,
        },
--        jbox.value_display{
        S_value_display_polyphony = {
--            transform = {Q*111,Q*51},
            offset = {Q*111,Q*51},
            {path="29x19_5x5"},
--            height = 19.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value = "/custom_properties/polyphony",
--            width = 29.000000,
        },
--        jbox.sequence_fader{
        S_sequence_fader_legato = {
--            transform = {Q*193,Q*49},
            offset = {Q*193,Q*49},
--            margins = {left = 0, top = 1, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Performance_Keyboard_Mode", frames = 3},
            {path = "Reason_GUI_front_root_gui_Performance_Keyboard_Mode", frames = 3},
--            handle_size = 8.000000,
--            inset1 = 4.000000,
--            inset2 = 4.000000,
--            value = "/custom_properties/legato",
        },
--        jbox.analog_knob{
        S_analog_knob_portamento_amount = {
--            transform = {Q*512,Q*20},
            offset = {Q*512,Q*20},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Portamento_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Portamento_Amount", frames = 63},
--            value = "/custom_properties/portamento_amount",
        },
--        jbox.sequence_fader{
        S_sequence_fader_portamento_mode = {
--            transform = {Q*505,Q*49},
            offset = {Q*505,Q*49},
--            margins = {left = 1, top = 1, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Portamento_On_Mode", frames = 3},
            {path = "Reason_GUI_front_root_gui_Portamento_On_Mode", frames = 3},
--            handle_size = 8.000000,
--            inset1 = 4.000000,
--            inset2 = 4.000000,
--            value = "/custom_properties/portamento_mode",
        },
--        jbox.sequence_fader{
        S_sequence_fader_portamento_glide_mode = {
--            transform = {Q*552,Q*49},
            offset = {Q*552,Q*49},
--            margins = {left = 0, top = 1, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Portamento_Glide_Mode", frames = 3},
            {path = "Reason_GUI_front_root_gui_Portamento_Glide_Mode", frames = 3},
--            handle_size = 8.000000,
--            inset1 = 4.000000,
--            inset2 = 4.000000,
--            value = "/custom_properties/portamento_glide_mode",
        },
--        jbox.sequence_fader{
        S_sequence_fader_portamento_time_mode = {
--            transform = {Q*599,Q*49},
            offset = {Q*599,Q*49},
--            margins = {left = 0, top = 1, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Portamento_Time_Mode", frames = 3},
            {path = "Reason_GUI_front_root_gui_Portamento_Time_Mode", frames = 3},
--            handle_size = 8.000000,
--            inset1 = 4.000000,
--            inset2 = 4.000000,
--            value = "/custom_properties/portamento_time_mode",
        },
--        jbox.analog_knob{
        S_analog_knob_volume = {
--            transform = {Q*659,Q*20},
            offset = {Q*659,Q*20},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Volume", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume", frames = 63},
--            value = "/custom_properties/volume",
        },
        --[[
--        jbox.radio_button{
        S_radio_button_osc_select_1 = {
--            transform = {Q*37,Q*108},
            offset = {Q*37,Q*108},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Oscillators_Osc_1_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Oscillators_Osc_1_Button", frames = 2},
--            index = 0.000000,
--            value = "/custom_properties/osc_select",
        },
--        jbox.radio_button{
        S_radio_button_osc_select_2 = {
--            transform = {Q*37,Q*141},
            offset = {Q*37,Q*141},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Oscillators_Osc_2_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Oscillators_Osc_2_Button", frames = 2},
--            index = 1.000000,
--            value = "/custom_properties/osc_select",
        },
--        jbox.radio_button{
        S_radio_button_osc_select_3 = {
--            transform = {Q*37,Q*174},
            offset = {Q*37,Q*174},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Oscillators_Osc_3_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Oscillators_Osc_3_Button", frames = 2},
--            index = 2.000000,
--            value = "/custom_properties/osc_select",
        },
--        jbox.radio_button{
        S_radio_button_osc_select_4 = {
--            transform = {Q*37,Q*207},
            offset = {Q*37,Q*207},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Oscillators_Osc_4_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Oscillators_Osc_4_Button", frames = 2},
--            index = 3.000000,
--            value = "/custom_properties/osc_select",
        },
        --]]
        S_custom_display_osc_select = {
            offset = {Q*34,Q*109},
            {path = "osc_select", frames = 1},
        },
--        jbox.value_display{
        S_value_display_wavetable_select = {
--            transform = {Q*63,Q*172},
            offset = {Q*63,Q*172},
            {path="114x19_5x5"},
--            height = 19.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_wavetable_select", "/custom_properties/osc2_wavetable_select", "/custom_properties/osc3_wavetable_select", "/custom_properties/osc4_wavetable_select" },
--            width = 114.000000,
        },
	Surface_SampleBrowseGroup = {
	    offset = {910,1060},
	    { path = "SampleBrowseGroup" },
	},
--        jbox.analog_knob{
        S_analog_knob_osc_wavetable_position = {
--            transform = {Q*70,Q*195},
            offset = {Q*67,Q*195},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Waveform_Position", frames = 63},
            {path = "Reason_GUI_front_root_gui_Waveform_Position", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_wavetable_position", "/custom_properties/osc2_wavetable_position", "/custom_properties/osc3_wavetable_position", "/custom_properties/osc4_wavetable_position" },
        },
--        jbox.custom_display{
        S_custom_display_display_waveform = {
--            transform = {Q*64,Q*115},
            offset = {Q*61,Q*115},
            {path="53x112_5x5"},
--            display_height_pixels = 53.000000,
--            display_width_pixels = 112.000000,
--            draw_function = "display_waveform",
              {path="112x53_5x5"},
--            gesture_function = "recognize_gesture_waveform",
--            height = 53.000000,
--            values = { "/custom_properties/osc_select", "/custom_properties/osc1_wavetable_position", "/custom_properties/osc2_wavetable_position", "/custom_properties/osc3_wavetable_position", "/custom_properties/osc4_wavetable_position", "/custom_properties/waveform_1", "/custom_properties/waveform_2", "/custom_properties/waveform_3", "/custom_properties/waveform_4", "/custom_properties/waveform_5", "/custom_properties/waveform_6", "/custom_properties/waveform_7", "/custom_properties/waveform_8", "/custom_properties/waveform_9", "/custom_properties/waveform_10", "/custom_properties/waveform_11", "/custom_properties/waveform_12", "/custom_properties/waveform_13", "/custom_properties/waveform_14", "/custom_properties/waveform_15", "/custom_properties/waveform_16", "/custom_properties/waveform_17", "/custom_properties/waveform_18", "/custom_properties/waveform_19", "/custom_properties/waveform_20", "/custom_properties/waveform_21", "/custom_properties/waveform_22", "/custom_properties/waveform_23", "/custom_properties/waveform_24", "/custom_properties/waveform_25", "/custom_properties/waveform_26", "/custom_properties/waveform_27", "/custom_properties/waveform_28", "/custom_properties/waveform_29", "/custom_properties/waveform_30", "/custom_properties/waveform_31", "/custom_properties/waveform_32", "/custom_properties/waveform_33", "/custom_properties/waveform_34", "/custom_properties/waveform_35", "/custom_properties/waveform_36", "/custom_properties/waveform_37", "/custom_properties/waveform_38", "/custom_properties/waveform_39", "/custom_properties/waveform_40", "/custom_properties/waveform_41", "/custom_properties/waveform_42", "/custom_properties/waveform_43", "/custom_properties/waveform_44", "/custom_properties/waveform_45", "/custom_properties/waveform_46", "/custom_properties/waveform_47", "/custom_properties/waveform_48", "/custom_properties/waveform_49", "/custom_properties/waveform_50", "/custom_properties/waveform_51", "/custom_properties/waveform_52", "/custom_properties/waveform_53", "/custom_properties/waveform_54", "/custom_properties/waveform_55", "/custom_properties/waveform_56" },
--            width = 112.000000,
        },
--        jbox.analog_knob{
        S_analog_knob_osc_random = {
--            transform = {Q*105,Q*195},
            offset = {Q*102,Q*195},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Waveform_Random", frames = 63},
            {path = "Reason_GUI_front_root_gui_Waveform_Random", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_random", "/custom_properties/osc2_random", "/custom_properties/osc3_random", "/custom_properties/osc4_random" },
        },
--        jbox.analog_knob{
        S_analog_knob_osc_noise = {
--            transform = {Q*141,Q*195},
            offset = {Q*138,Q*195},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Waveform_Noise", frames = 63},
            {path = "Reason_GUI_front_root_gui_Waveform_Noise", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_noise", "/custom_properties/osc2_noise", "/custom_properties/osc3_noise", "/custom_properties/osc4_noise" },
        },
--        jbox.value_display{
        S_value_display_osc_mod1_select = {
--            transform = {Q*183,Q*122},
            offset = {935,587},
            {path="45x23_5x5"},
--            height = 23.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod1_select", "/custom_properties/osc2_mod1_select", "/custom_properties/osc3_mod1_select", "/custom_properties/osc4_mod1_select" },
--            width = 45.000000,
        },
--        jbox.value_display{
        S_value_display_osc_mod2_select = {
--            transform = {Q*183,Q*158},
            offset = {935,750},
            {path="45x23_5x5"},
--            height = 23.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod2_select", "/custom_properties/osc2_mod2_select", "/custom_properties/osc3_mod2_select", "/custom_properties/osc4_mod2_select" },
--            width = 45.000000,
        },
--        jbox.value_display{
        S_value_display_osc_mod3_select = {
--            transform = {Q*183,Q*194},
            offset = {935,914},
            {path="45x23_5x5"},
--            height = 21.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod3_select", "/custom_properties/osc2_mod3_select", "/custom_properties/osc3_mod3_select", "/custom_properties/osc4_mod3_select" },
--            width = 45.000000,
        },
--        jbox.analog_knob{
        S_analog_knob_osc_mod1_amount = {
--            transform = {Q*228,Q*119},
            offset = {Q*228,Q*109},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Mod_1_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_1_Mix", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod1_amount", "/custom_properties/osc2_mod1_amount", "/custom_properties/osc3_mod1_amount", "/custom_properties/osc4_mod1_amount" },
        },
--        jbox.analog_knob{
        S_analog_knob_osc_mod2_amount = {
--            transform = {Q*228,Q*155},
            offset = {Q*228,Q*142},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Mod_2_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_2_Mix", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod2_amount", "/custom_properties/osc2_mod2_amount", "/custom_properties/osc3_mod2_amount", "/custom_properties/osc4_mod2_amount" },
        },
--        jbox.analog_knob{
        S_analog_knob_osc_mod3_amount = {
--            transform = {Q*228,Q*190},
            offset = {Q*228,Q*175},
--            margins = {left = 0, top = 0, right = 0, bottom = 4},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Mod_3_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_3_Mix", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod3_amount", "/custom_properties/osc2_mod3_amount", "/custom_properties/osc3_mod3_amount", "/custom_properties/osc4_mod3_amount" },
        },
--        jbox.sequence_fader{
        S_sequence_fader_mod1_post = {
--            transform = {Q*259,Q*122},
            offset = {Q*259,Q*113},
--            margins = {left = 0, top = 1, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Mod_1_Post", frames = 3},
            {path = "Reason_GUI_front_root_gui_Mod_Mod_1_Post", frames = 3},
--            handle_size = 8.000000,
--            inset1 = 4.000000,
--            inset2 = 4.000000,
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod1_post", "/custom_properties/osc2_mod1_post", "/custom_properties/osc3_mod1_post", "/custom_properties/osc4_mod1_post" },
        },
--        jbox.sequence_fader{
        S_sequence_fader_osc_mod2_post = {
--            transform = {Q*259,Q*158},
            offset = {Q*259,Q*146},
--            margins = {left = 0, top = 0, right = 0, bottom = 1},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Mod_2_Post", frames = 3},
            {path = "Reason_GUI_front_root_gui_Mod_Mod_2_Post", frames = 3},
--            handle_size = 8.000000,
--            inset1 = 4.000000,
--            inset2 = 4.000000,
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod2_post", "/custom_properties/osc2_mod2_post", "/custom_properties/osc3_mod2_post", "/custom_properties/osc4_mod2_post" },
        },
--        jbox.sequence_fader{
        S_sequence_fader_mod3_post = {
--            transform = {Q*259,Q*193},
            offset = {Q*259,Q*179},
--            margins = {left = 0, top = 1, right = 0, bottom = 1},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Mod_3_Post", frames = 3},
            {path = "Reason_GUI_front_root_gui_Mod_Mod_3_Post", frames = 3},
--            handle_size = 8.000000,
--            inset1 = 4.000000,
--            inset2 = 4.000000,
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_mod3_post", "/custom_properties/osc2_mod3_post", "/custom_properties/osc3_mod3_post", "/custom_properties/osc4_mod3_post" },
        },
--        jbox.analog_knob{
        S_analog_knob_osc_octave = {
--            transform = {Q*478,Q*195},
            offset = {Q*478,Q*195},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Tune_Octave", frames = 63},
            {path = "Reason_GUI_front_root_gui_Tune_Octave", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_octave", "/custom_properties/osc2_octave", "/custom_properties/osc3_octave", "/custom_properties/osc4_octave" },
        },
--        jbox.analog_knob{
        S_analog_knob_osc_semi = {
--            transform = {Q*478,Q*153},
            offset = {Q*478,Q*153},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Tune_Semi", frames = 63},
            {path = "Reason_GUI_front_root_gui_Tune_Semi", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_semi", "/custom_properties/osc2_semi", "/custom_properties/osc3_semi", "/custom_properties/osc4_semi" },
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc_fine = {
--            transform = {Q*478,Q*111},
            offset = {Q*478,Q*111},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Tune_Fine", frames = 63},
            {path = "Reason_GUI_front_root_gui_Tune_Fine", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_fine", "/custom_properties/osc2_fine", "/custom_properties/osc3_fine", "/custom_properties/osc4_fine" },
        },
--        jbox.value_display{
        S_value_display_unison_tuning = {
--            transform = {Q*516,Q*114},
            offset = {2600,583},
            {path="79x23_5x5"},
--            height = 23.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_unison_tuning", "/custom_properties/osc2_unison_tuning", "/custom_properties/osc3_unison_tuning", "/custom_properties/osc4_unison_tuning" },
--            width = 79.000000,
        },
--        jbox.value_display{
        S_value_display_unison_density = {
--            transform = {Q*517,Q*156},
            offset = {Q*517+17,Q*156+12},
            {path="39x23_5x5"},
--            height = 23.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_unison_density", "/custom_properties/osc2_unison_density", "/custom_properties/osc3_unison_density", "/custom_properties/osc4_unison_density" },
--            width = 39.000000,
        },
--        jbox.analog_knob{
        S_analog_knob_unison_blend = {
--            transform = {Q*559,Q*153},
            offset = {Q*559,Q*153},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Unison_Blend", frames = 63},
            {path = "Reason_GUI_front_root_gui_Unison_Blend", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_unison_blend", "/custom_properties/osc2_unison_blend", "/custom_properties/osc3_unison_blend", "/custom_properties/osc4_unison_blend" },
        },
--        jbox.analog_knob{
        S_analog_knob_unison_detune = {
--            transform = {Q*522,Q*195},
            offset = {Q*522,Q*195},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Unison_Detune", frames = 63},
            {path = "Reason_GUI_front_root_gui_Unison_Detune", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_unison_detune", "/custom_properties/osc2_unison_detune", "/custom_properties/osc3_unison_detune", "/custom_properties/osc4_unison_detune" },
        },
--        jbox.analog_knob{
        S_analog_knob_unison_spread = {
--            transform = {Q*559,Q*195},
            offset = {Q*559,Q*195},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Unison_Spread", frames = 63},
            {path = "Reason_GUI_front_root_gui_Unison_Spread", frames = 63},
--            value_switch = "/custom_properties/osc_select",
--            values = { "/custom_properties/osc1_unison_spread", "/custom_properties/osc2_unison_spread", "/custom_properties/osc3_unison_spread", "/custom_properties/osc4_unison_spread" },
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc1_pan = {
--            transform = {Q*606,Q*109},
            offset = {Q*606,Q*109},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Pan_Osc_1_Pan", frames = 63},
            {path = "Reason_GUI_front_root_gui_Pan_Osc_1_Pan", frames = 63},
--            value = "/custom_properties/osc1_pan",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc2_pan = {
--            transform = {Q*606,Q*142},
            offset = {Q*606,Q*142},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Pan_Osc_2_Pan", frames = 63},
            {path = "Reason_GUI_front_root_gui_Pan_Osc_2_Pan", frames = 63},
--            value = "/custom_properties/osc2_pan",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc3_pan = {
--            transform = {Q*606,Q*175},
            offset = {Q*606,Q*175},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Pan_Osc_3_Pan", frames = 63},
            {path = "Reason_GUI_front_root_gui_Pan_Osc_3_Pan", frames = 63},
--            value = "/custom_properties/osc3_pan",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc4_pan = {
--            transform = {Q*606,Q*208},
            offset = {Q*606,Q*208},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Pan_Osc_4_Pan", frames = 63},
            {path = "Reason_GUI_front_root_gui_Pan_Osc_4_Pan", frames = 63},
--            value = "/custom_properties/osc4_pan",
        },
--        jbox.analog_knob{
        S_analog_knob_osc1_mix = {
--            transform = {Q*637,Q*109},
            offset = {Q*637,Q*109},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_1_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_1_Mix", frames = 63},
--            value = "/custom_properties/osc1_mix",
        },
--        jbox.analog_knob{
        S_analog_knob_osc2_mix = {
--            transform = {Q*637,Q*142},
            offset = {Q*637,Q*142},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_2_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_2_Mix", frames = 63},
--            value = "/custom_properties/osc2_mix",
        },
--        jbox.analog_knob{
        S_analog_knob_osc3_mix = {
--            transform = {Q*637,Q*175},
            offset = {Q*637,Q*175},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_3_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_3_Mix", frames = 63},
--            value = "/custom_properties/osc3_mix",
        },
--        jbox.analog_knob{
        S_analog_knob_osc4_mix = {
--            transform = {Q*637,Q*208},
            offset = {Q*637,Q*208},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_4_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Volume_Mix_Osc_4_Mix", frames = 63},
--            value = "/custom_properties/osc4_mix",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc1_filter12_mix = {
--            transform = {Q*669,Q*109},
            offset = {Q*669,Q*109},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_1_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_1_Mix", frames = 63},
--            value = "/custom_properties/osc1_filter12_mix",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc2_filter12_mix = {
--            transform = {Q*669,Q*142},
            offset = {Q*669,Q*142},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_2_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_2_Mix", frames = 63},
--            value = "/custom_properties/osc2_filter12_mix",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc3_filter12_mix = {
--            transform = {Q*669,Q*175},
            offset = {Q*669,Q*175},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_3_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_3_Mix", frames = 63},
--            value = "/custom_properties/osc3_filter12_mix",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_osc4_filter12_mix = {
--            transform = {Q*669,Q*208},
            offset = {Q*669,Q*208},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_4_Mix", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_Mix_Osc_4_Mix", frames = 63},
--            value = "/custom_properties/osc4_filter12_mix",
        },
--        jbox.toggle_button{
        S_toggle_button_osc1_solo = {
--            transform = {Q*700,Q*115},
            offset = {Q*700,Q*115},
--            margins = {left = 2, top = 3, right = 3, bottom = 2},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Solo_Osc_1_Solo", frames = 2},
            {path = "Reason_GUI_front_root_gui_Solo_Osc_1_Solo", frames = 2},
--            value = "/custom_properties/osc1_solo",
        },
--        jbox.toggle_button{
        S_toggle_button_osc2_solo = {
--            transform = {Q*701,Q*150},
            offset = {Q*701,Q*150},
--            margins = {left = 1, top = 1, right = 1, bottom = 0},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Solo_Osc_2_Solo", frames = 2},
            {path = "Reason_GUI_front_root_gui_Solo_Osc_2_Solo", frames = 2},
--            value = "/custom_properties/osc2_solo",
        },
--        jbox.toggle_button{
        S_toggle_button_osc3_solo = {
--            transform = {Q*700,Q*181},
            offset = {Q*700,Q*181},
--            margins = {left = 2, top = 3, right = 3, bottom = 2},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Solo_Osc_3_Solo", frames = 2},
            {path = "Reason_GUI_front_root_gui_Solo_Osc_3_Solo", frames = 2},
--            value = "/custom_properties/osc3_solo",
        },
--        jbox.toggle_button{
        S_toggle_button_osc4_solo = {
--            transform = {Q*700,Q*215},
            offset = {Q*700,Q*215},
--            margins = {left = 2, top = 2, right = 3, bottom = 2},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Solo_Osc_4_Solo", frames = 2},
            {path = "Reason_GUI_front_root_gui_Solo_Osc_4_Solo", frames = 2},
--            value = "/custom_properties/osc4_solo",
        },
--        jbox.custom_display{
        S_custom_display_display_main = {
--            transform = {Q*283,Q*116},
            offset = {Q*283,Q*116},
--            display_height_pixels = 115.000000,
--            display_width_pixels = 188.000000,
--            draw_function = "display_main",
              {path="188x115_5x5"},
--            gesture_function = "recognize_gesture_main",
--            height = 115.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/note_seq_mode", "/custom_properties/note_seq_rate", "/custom_properties/note_seq_swing", "/custom_properties/note_seq_direction", "/custom_properties/note_seq_select", "/custom_properties/note_seq_num_steps", "/custom_properties/note_seq_cur_step", "/custom_properties/note_seq_notes", "/custom_properties/note_seq_gates", "/custom_properties/note_seq_velocities", "/custom_properties/cc_seq_mode", "/custom_properties/cc_seq_rate", "/custom_properties/cc_seq_swing", "/custom_properties/cc_seq_direction", "/custom_properties/cc_seq_select", "/custom_properties/cc_seq_num_steps", "/custom_properties/cc_seq_cur_step", "/custom_properties/cc_seq_cc1", "/custom_properties/cc_seq_cc2", "/custom_properties/cc_seq_cc1_lag", "/custom_properties/cc_seq_cc2_lag", "/custom_properties/osc_select", "/custom_properties/osc1_magnitudes", "/custom_properties/osc1_phases", "/custom_properties/osc2_magnitudes", "/custom_properties/osc2_phases", "/custom_properties/osc3_magnitudes", "/custom_properties/osc3_phases", "/custom_properties/osc4_magnitudes", "/custom_properties/osc4_phases", "/custom_properties/harmonics_updating_string", "/custom_properties/osc_copy_buffer", "/custom_properties/osc1_wavetable_select", "/custom_properties/osc2_wavetable_select", "/custom_properties/osc3_wavetable_select", "/custom_properties/osc4_wavetable_select", "/custom_properties/osc1_wavetable_position", "/custom_properties/osc2_wavetable_position", "/custom_properties/osc3_wavetable_position", "/custom_properties/osc4_wavetable_position", "/custom_properties/osc1_random", "/custom_properties/osc2_random", "/custom_properties/osc3_random", "/custom_properties/osc4_random", "/custom_properties/osc1_noise", "/custom_properties/osc2_noise", "/custom_properties/osc3_noise", "/custom_properties/osc4_noise", "/custom_properties/osc1_mod1_select", "/custom_properties/osc2_mod1_select", "/custom_properties/osc3_mod1_select", "/custom_properties/osc4_mod1_select", "/custom_properties/osc1_mod2_select", "/custom_properties/osc2_mod2_select", "/custom_properties/osc3_mod2_select", "/custom_properties/osc4_mod2_select", "/custom_properties/osc1_mod3_select", "/custom_properties/osc2_mod3_select", "/custom_properties/osc3_mod3_select", "/custom_properties/osc4_mod3_select", "/custom_properties/osc1_mod1_amount", "/custom_properties/osc2_mod1_amount", "/custom_properties/osc3_mod1_amount", "/custom_properties/osc4_mod1_amount", "/custom_properties/osc1_mod2_amount", "/custom_properties/osc2_mod2_amount", "/custom_properties/osc3_mod2_amount", "/custom_properties/osc4_mod2_amount", "/custom_properties/osc1_mod3_amount", "/custom_properties/osc2_mod3_amount", "/custom_properties/osc3_mod3_amount", "/custom_properties/osc4_mod3_amount", "/custom_properties/osc1_mod1_post", "/custom_properties/osc2_mod1_post", "/custom_properties/osc3_mod1_post", "/custom_properties/osc4_mod1_post", "/custom_properties/osc1_mod2_post", "/custom_properties/osc2_mod2_post", "/custom_properties/osc3_mod2_post", "/custom_properties/osc4_mod2_post", "/custom_properties/osc1_mod3_post", "/custom_properties/osc2_mod3_post", "/custom_properties/osc3_mod3_post", "/custom_properties/osc4_mod3_post", "/custom_properties/osc1_octave", "/custom_properties/osc2_octave", "/custom_properties/osc3_octave", "/custom_properties/osc4_octave", "/custom_properties/osc1_semi", "/custom_properties/osc2_semi", "/custom_properties/osc3_semi", "/custom_properties/osc4_semi", "/custom_properties/osc1_fine", "/custom_properties/osc2_fine", "/custom_properties/osc3_fine", "/custom_properties/osc4_fine", "/custom_properties/osc1_unison_tuning", "/custom_properties/osc2_unison_tuning", "/custom_properties/osc3_unison_tuning", "/custom_properties/osc4_unison_tuning", "/custom_properties/osc1_unison_density", "/custom_properties/osc2_unison_density", "/custom_properties/osc3_unison_density", "/custom_properties/osc4_unison_density", "/custom_properties/osc1_unison_blend", "/custom_properties/osc2_unison_blend", "/custom_properties/osc3_unison_blend", "/custom_properties/osc4_unison_blend", "/custom_properties/osc1_unison_detune", "/custom_properties/osc2_unison_detune", "/custom_properties/osc3_unison_detune", "/custom_properties/osc4_unison_detune", "/custom_properties/osc1_unison_spread", "/custom_properties/osc2_unison_spread", "/custom_properties/osc3_unison_spread", "/custom_properties/osc4_unison_spread", "/custom_properties/osc1_pan", "/custom_properties/osc2_pan", "/custom_properties/osc3_pan", "/custom_properties/osc4_pan", "/custom_properties/osc1_mix", "/custom_properties/osc2_mix", "/custom_properties/osc3_mix", "/custom_properties/osc4_mix", "/custom_properties/osc1_filter12_mix", "/custom_properties/osc2_filter12_mix", "/custom_properties/osc3_filter12_mix", "/custom_properties/osc4_filter12_mix", "/custom_properties/osc1_kbd", "/custom_properties/osc2_kbd", "/custom_properties/osc3_kbd", "/custom_properties/osc4_kbd", "/custom_properties/osc1_drift", "/custom_properties/osc2_drift", "/custom_properties/osc3_drift", "/custom_properties/osc4_drift" },
--            width = 188.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_filter1_type = {
--            transform = {Q*41,Q*268},
            offset = {Q*41,Q*268},
--            display_height_pixels = 19.000000,
--            display_width_pixels = 84.000000,
--            draw_function = "display_filter1_type",
              {path="84x19_5x5"},
--            gesture_function = "recognize_gesture_filter1_type",
--            height = 19.000000,
--            values = { "/custom_properties/filter1_type" },
--            width = 84.000000,
        },
--        jbox.popup_button{
        S_popup_button_filter1_type = {
--            transform = {Q*43,Q*291},
            offset = {Q*43,Q*291},
            {path="18x18_5x5"},
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Big bold LCD font",
--            value = "/custom_properties/filter1_type",
--            width = 18.000000,
        },
--        jbox.analog_knob{
        S_analog_knob_filter1_frequency = {
--            transform = {Q*134,Q*262},
            offset = {Q*134,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_1_Knob_Cutoff", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_1_Knob_Cutoff", frames = 63},
--            value = "/custom_properties/filter1_frequency",
        },
--        jbox.analog_knob{
        S_analog_knob_filter1_resonance = {
--            transform = {Q*173,Q*262},
            offset = {Q*173,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_1_Knob_Resonance", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_1_Knob_Resonance", frames = 63},
--            value = "/custom_properties/filter1_resonance",
        },
--        jbox.analog_knob{
        S_analog_knob_filter1_kbd_amount = {
--            transform = {Q*212,Q*262},
            offset = {Q*212,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_1_Knob_Kbd_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_1_Knob_Kbd_Amount", frames = 63},
--            value = "/custom_properties/filter1_kbd_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_filter1_env_amount = {
--            transform = {Q*252,Q*262},
            offset = {Q*252,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_1_Knob_Env_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_1_Knob_Env_Amount", frames = 63},
--            value = "/custom_properties/filter1_env_amount",
        },
--        jbox.custom_display{
        S_custom_display_display_filter1_env_select = {
--            transform = {Q*295,Q*269},
            offset = {Q*295,Q*269},
--            display_height_pixels = 18.000000,
--            display_width_pixels = 32.000000,
--            draw_function = "display_filter1_env_select",
              {path="32x18_5x5"},
--            gesture_function = "recognize_gesture_filter1_env_select",
--            height = 18.000000,
--            values = { "/custom_properties/filter1_env_select" },
--            width = 32.000000,
        },
--        jbox.toggle_button{
        S_toggle_button_filter_1_to_2 = {
--            transform = {Q*361,Q*262},
            offset = {Q*361,Q*262},
--            margins = {left = 0, top = 6, right = 0, bottom = 6},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Routing_F1_to_F2", frames = 2},
            {path = "Reason_GUI_front_root_gui_Routing_F1_to_F2", frames = 2},
--            value = "/custom_properties/filter_1_to_2",
        },
--        jbox.custom_display{
        S_custom_display_display_filter2_type = {
--            transform = {Q*629,Q*268},
            offset = {Q*629,Q*268},
--            display_height_pixels = 19.000000,
--            display_width_pixels = 84.000000,
--            draw_function = "display_filter2_type",
              {path="84x19_5x5"},
--            gesture_function = "recognize_gesture_filter2_type",
--            height = 19.000000,
--            values = { "/custom_properties/filter2_type" },
--            width = 84.000000,
        },
--        jbox.popup_button{
        S_popup_button_filter2_type = {
--            transform = {Q*693,Q*291},
            offset = {Q*693,Q*291},
            {path="19x18_5x5"},
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Big bold LCD font",
--            value = "/custom_properties/filter2_type",
--            width = 19.000000,
        },
--        jbox.analog_knob{
        S_analog_knob_filter2_frequency = {
--            transform = {Q*426,Q*262},
            offset = {Q*426,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_2_Knob_Cutoff", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_2_Knob_Cutoff", frames = 63},
--            value = "/custom_properties/filter2_frequency",
        },
--        jbox.analog_knob{
        S_analog_knob_filter2_resonance = {
--            transform = {Q*466,Q*262},
            offset = {Q*466,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_2_Knob_Resonance", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_2_Knob_Resonance", frames = 63},
--            value = "/custom_properties/filter2_resonance",
        },
--        jbox.analog_knob{
        S_analog_knob_filter2_kbd_amount = {
--            transform = {Q*505,Q*262},
            offset = {Q*505,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_2_Knob_Kbd_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_2_Knob_Kbd_Amount", frames = 63},
--            value = "/custom_properties/filter2_kbd_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_filter2_env_amount = {
--            transform = {Q*544,Q*262},
            offset = {Q*544,Q*262},
--            margins = {left = 0, top = 0, right = 0, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Filter_2_Knob_Env_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Filter_2_Knob_Env_Amount", frames = 63},
--            value = "/custom_properties/filter2_env_amount",
        },
--        jbox.custom_display{
        S_custom_display_display_filter2_env_select = {
--            transform = {Q*589,Q*269},
            offset = {Q*589,Q*269},
--            display_height_pixels = 18.000000,
--            display_width_pixels = 32.000000,
--            draw_function = "display_filter2_env_select",
              {path="32x18_5x5"},
--            gesture_function = "recognize_gesture_filter2_env_select",
--            height = 18.000000,
--            values = { "/custom_properties/filter2_env_select" },
--            width = 32.000000,
        },
--        jbox.radio_button{
        S_radio_button_lfo_select_1 = {
--            transform = {Q*325,Q*329},
            offset = {Q*325,Q*329},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_LFO_Buttons_LFO_1_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_LFOs_LFO_Buttons_LFO_1_Button", frames = 2},
--            index = 0.000000,
--            value = "/custom_properties/lfo_select",
        },
--        jbox.radio_button{
        S_radio_button_lfo_select_2 = {
--            transform = {Q*362,Q*329},
            offset = {Q*362,Q*329},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_LFO_Buttons_LFO_2_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_LFOs_LFO_Buttons_LFO_2_Button", frames = 2},
--            index = 1.000000,
--            value = "/custom_properties/lfo_select",
        },
--        jbox.radio_button{
        S_radio_button_lfo_select_3 = {
--            transform = {Q*399,Q*329},
            offset = {Q*399,Q*329},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_LFO_Buttons_LFO_3_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_LFOs_LFO_Buttons_LFO_3_Button", frames = 2},
--            index = 2.000000,
--            value = "/custom_properties/lfo_select",
        },
--        jbox.value_display{
        S_value_display_lfo_rate = {
--            transform = {Q*269,Q*344},
            offset = {Q*269,Q*344},
            {path="51x20_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_rate", "/custom_properties/lfo2_rate", "/custom_properties/lfo3_rate" },
--            width = 51.000000,
        },
--        jbox.value_display{
        S_value_display_lfo_fade = {
--            transform = {Q*269,Q*378},
            offset = {Q*269,Q*378},
            {path="51x19_5x5"},
--            height = 19.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_fade", "/custom_properties/lfo2_fade", "/custom_properties/lfo3_fade" },
--            width = 51.000000,
        },
--        jbox.value_display{
        S_value_display_lfo_lag = {
--            transform = {Q*269,Q*411},
            offset = {Q*269,Q*411},
            {path="51x20_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_lag", "/custom_properties/lfo2_lag", "/custom_properties/lfo3_lag" },
--            width = 51.000000,
        },
--        jbox.value_display{
        S_value_display_lfo_sync = {
--            transform = {Q*434,Q*344},
            offset = {Q*434,Q*344},
            {path="51x20_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_sync", "/custom_properties/lfo2_sync", "/custom_properties/lfo3_sync" },
--            width = 51.000000,
        },
--        jbox.value_display{
        S_value_display_lfo_scale = {
--            transform = {Q*434,Q*378},
            offset = {Q*434,Q*378},
            {path="51x19_5x5"},
--            height = 19.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_scale", "/custom_properties/lfo2_scale", "/custom_properties/lfo3_scale" },
--            width = 51.000000,
        },
--        jbox.value_display{
        S_value_display_lfo_scale_amount = {
--            transform = {Q*434,Q*411},
            offset = {Q*434,Q*411},
            {path="51x20_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_scale_amt", "/custom_properties/lfo2_scale_amt", "/custom_properties/lfo3_scale_amt" },
--            width = 51.000000,
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_lfo_target_1 = {
--            transform = {Q*287,Q*436},
            offset = {Q*287,Q*436},
--            margins = {left = 1, top = 0, right = 0, bottom = 1},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_1", frames = 63},
            {path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_1", frames = 63},
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_target_1", "/custom_properties/lfo2_target_1", "/custom_properties/lfo3_target_1" },
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_lfo_target_2 = {
--            transform = {Q*338,Q*436},
            offset = {Q*338,Q*436},
--            margins = {left = 1, top = 0, right = 0, bottom = 1},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_2", frames = 63},
            {path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_2", frames = 63},
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_target_2", "/custom_properties/lfo2_target_2", "/custom_properties/lfo3_target_2" },
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_lfo_target_3 = {
--            transform = {Q*390,Q*436},
            offset = {Q*390,Q*436},
--            margins = {left = 0, top = 0, right = 1, bottom = 1},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_3", frames = 63},
            {path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_3", frames = 63},
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_target_3", "/custom_properties/lfo2_target_3", "/custom_properties/lfo3_target_3" },
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_lfo_target_4 = {
--            transform = {Q*441,Q*436},
            offset = {Q*441,Q*436},
--            margins = {left = 0, top = 0, right = 1, bottom = 1},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_4", frames = 63},
            {path = "Reason_GUI_front_root_gui_LFOs_Knob_Target_4", frames = 63},
--            value_switch = "/custom_properties/lfo_select",
--            values = { "/custom_properties/lfo1_target_4", "/custom_properties/lfo2_target_4", "/custom_properties/lfo3_target_4" },
        },
--        jbox.sequence_fader{
        S_sequence_fader_lfo_select = {
--            transform = {Q*273,Q*463},
            offset = {Q*273,Q*463},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_LFOs_Target_Labels", frames = 3},
            {path = "Reason_GUI_front_root_gui_LFOs_Target_Labels", frames = 3},
--            handle_size = 0.000000,
--            value = "/custom_properties/lfo_select",
        },
--        jbox.custom_display{
        S_custom_display_display_lfo = {
--            transform = {Q*321,Q*351},
            offset = {Q*321,Q*351},
            {path="77x112_5x5"},
--            display_height_pixels = 77.000000,
--            display_width_pixels = 112.000000,
--            draw_function = "display_lfo",
              {path="112x77_5x5"},
--            gesture_function = "recognize_gesture_lfo",
--            height = 77.000000,
--            values = { "/custom_properties/lfo_select", "/custom_properties/lfo1_waveform", "/custom_properties/lfo2_waveform", "/custom_properties/lfo3_waveform", "/custom_properties/lfo_waveform_1", "/custom_properties/lfo_waveform_2", "/custom_properties/lfo_waveform_3", "/custom_properties/lfo_waveform_4", "/custom_properties/lfo_waveform_5", "/custom_properties/lfo_waveform_6", "/custom_properties/lfo_waveform_7", "/custom_properties/lfo_waveform_8", "/custom_properties/lfo_waveform_9", "/custom_properties/lfo_waveform_10", "/custom_properties/lfo_waveform_11", "/custom_properties/lfo_waveform_12", "/custom_properties/lfo_waveform_13", "/custom_properties/lfo_waveform_14", "/custom_properties/lfo_waveform_15", "/custom_properties/lfo_waveform_16", "/custom_properties/lfo_waveform_17", "/custom_properties/lfo_waveform_18", "/custom_properties/lfo_waveform_19", "/custom_properties/lfo_waveform_20", "/custom_properties/lfo_waveform_21", "/custom_properties/lfo_waveform_22", "/custom_properties/lfo_waveform_23", "/custom_properties/lfo_waveform_24", "/custom_properties/lfo_waveform_25", "/custom_properties/lfo_waveform_26", "/custom_properties/lfo_waveform_27", "/custom_properties/lfo_waveform_28", "/custom_properties/lfo_waveform_29", "/custom_properties/lfo_waveform_30", "/custom_properties/lfo_waveform_31", "/custom_properties/lfo_waveform_32", "/custom_properties/lfo_waveform_33", "/custom_properties/lfo_waveform_34", "/custom_properties/lfo_waveform_35", "/custom_properties/lfo_waveform_36", "/custom_properties/lfo_waveform_37", "/custom_properties/lfo_waveform_38", "/custom_properties/lfo_waveform_39", "/custom_properties/lfo_waveform_40", "/custom_properties/lfo_waveform_41", "/custom_properties/lfo_waveform_42", "/custom_properties/lfo_waveform_43", "/custom_properties/lfo_waveform_44", "/custom_properties/lfo_waveform_45", "/custom_properties/lfo_waveform_46", "/custom_properties/lfo_waveform_47", "/custom_properties/lfo_waveform_48", "/custom_properties/lfo_waveform_49", "/custom_properties/lfo_waveform_50", "/custom_properties/lfo_waveform_51", "/custom_properties/lfo_waveform_52", "/custom_properties/lfo_waveform_53", "/custom_properties/lfo_waveform_54", "/custom_properties/lfo_waveform_55", "/custom_properties/lfo_waveform_56" },
--            width = 112.000000,
        },
--        jbox.radio_button{
        S_radio_button_mod_env_select_1 = {
--            transform = {Q*40,Q*328},
            offset = {Q*40,Q*328},
--            margins = {left = 0, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Envelope_Mod_Env_1_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Envelope_Mod_Env_1_Button", frames = 2},
--            index = 0.000000,
--            value = "/custom_properties/mod_env_select",
        },
--        jbox.radio_button{
        S_radio_button_mod_env_select_2 = {
--            transform = {Q*65,Q*328},
            offset = {Q*65,Q*328},
--            margins = {left = 0, top = 1, right = 0, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Envelope_Mod_Env_2_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Envelope_Mod_Env_2_Button", frames = 2},
--            index = 1.000000,
--            value = "/custom_properties/mod_env_select",
        },
--        jbox.radio_button{
        S_radio_button_mod_env_select_3 = {
--            transform = {Q*89,Q*328},
            offset = {Q*89,Q*328},
--            margins = {left = 1, top = 1, right = 0, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Envelope_Mod_Env_3_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Envelope_Mod_Env_3_Button", frames = 2},
--            index = 2.000000,
--            value = "/custom_properties/mod_env_select",
        },
--        jbox.value_display{
        S_value_display_mod_env_mode = {
--            transform = {Q*40,Q*454},
            offset = {Q*40,Q*455},
            {path="42x18_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/mod_env_select",
--            values = { "/custom_properties/mod_env1_mode", "/custom_properties/mod_env2_mode", "/custom_properties/mod_env3_mode" },
--            width = 42.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_mod_env_units = {
--            transform = {Q*82,Q*455},
            offset = {Q*82,Q*455},
--            display_height_pixels = 18.000000,
--            display_width_pixels = 42.000000,
--            draw_function = "display_mod_env_units",
              {path="42x18_5x5"},
--            gesture_function = "recognize_gesture_mod_env_units",
--            height = 18.000000,
--            values = { "/custom_properties/mod_env_select", "/custom_properties/mod_env1_units", "/custom_properties/mod_env2_units", "/custom_properties/mod_env3_units" },
--            width = 42.000000,
        },
--        jbox.value_display{
        S_value_display_mod_env_loop = {
--            transform = {Q*124,Q*454},
            offset = {Q*124,Q*455},
            {path="42x18_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/mod_env_select",
--            values = { "/custom_properties/mod_env1_loop", "/custom_properties/mod_env2_loop", "/custom_properties/mod_env3_loop" },
--            width = 43.000000,
        },
--        jbox.value_display{
        S_value_display_mod_env_scale = {
--            transform = {Q*167,Q*454},
            offset = {Q*167,Q*455},
            {path="42x18_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/mod_env_select",
--            values = { "/custom_properties/mod_env1_scale", "/custom_properties/mod_env2_scale", "/custom_properties/mod_env3_scale" },
--            width = 42.000000,
        },
--        jbox.value_display{
        S_value_display_mod_env_scale_amount = {
--            transform = {Q*209,Q*454},
            offset = {Q*209,Q*454},
            {path="42x20_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/mod_env_select",
--            values = { "/custom_properties/mod_env1_scale_amount", "/custom_properties/mod_env2_scale_amount", "/custom_properties/mod_env3_scale_amount" },
--            width = 42.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_mod_env = {
--            transform = {Q*39,Q*346},
            offset = {Q*39,Q*346},
--            display_height_pixels = 101.000000,
--            display_width_pixels = 213.000000,
--            draw_function = "display_mod_env",
              {path="213x101_5x5"},
--            gesture_function = "recognize_gesture_mod_env",
--            height = 101.000000,
--            values = { "/custom_properties/env_updating_string", "/custom_properties/mod_env_select", "/custom_properties/mod_env1_mode", "/custom_properties/mod_env1_units", "/custom_properties/mod_env1_loop", "/custom_properties/mod_env1_loop_start", "/custom_properties/mod_env1_loop_end", "/custom_properties/mod_env1_level0", "/custom_properties/mod_env1_level1", "/custom_properties/mod_env1_level2", "/custom_properties/mod_env1_level3", "/custom_properties/mod_env1_level4", "/custom_properties/mod_env1_curve1", "/custom_properties/mod_env1_curve2", "/custom_properties/mod_env1_curve3", "/custom_properties/mod_env1_curve4", "/custom_properties/mod_env1_time1_sec", "/custom_properties/mod_env1_time2_sec", "/custom_properties/mod_env1_time3_sec", "/custom_properties/mod_env1_time4_sec", "/custom_properties/mod_env1_time1_div", "/custom_properties/mod_env1_time2_div", "/custom_properties/mod_env1_time3_div", "/custom_properties/mod_env1_time4_div", "/custom_properties/mod_env2_mode", "/custom_properties/mod_env2_units", "/custom_properties/mod_env2_loop", "/custom_properties/mod_env2_loop_start", "/custom_properties/mod_env2_loop_end", "/custom_properties/mod_env2_level0", "/custom_properties/mod_env2_level1", "/custom_properties/mod_env2_level2", "/custom_properties/mod_env2_level3", "/custom_properties/mod_env2_level4", "/custom_properties/mod_env2_curve1", "/custom_properties/mod_env2_curve2", "/custom_properties/mod_env2_curve3", "/custom_properties/mod_env2_curve4", "/custom_properties/mod_env2_time1_sec", "/custom_properties/mod_env2_time2_sec", "/custom_properties/mod_env2_time3_sec", "/custom_properties/mod_env2_time4_sec", "/custom_properties/mod_env2_time1_div", "/custom_properties/mod_env2_time2_div", "/custom_properties/mod_env2_time3_div", "/custom_properties/mod_env2_time4_div", "/custom_properties/mod_env3_mode", "/custom_properties/mod_env3_units", "/custom_properties/mod_env3_loop", "/custom_properties/mod_env3_loop_start", "/custom_properties/mod_env3_loop_end", "/custom_properties/mod_env3_level0", "/custom_properties/mod_env3_level1", "/custom_properties/mod_env3_level2", "/custom_properties/mod_env3_level3", "/custom_properties/mod_env3_level4", "/custom_properties/mod_env3_curve1", "/custom_properties/mod_env3_curve2", "/custom_properties/mod_env3_curve3", "/custom_properties/mod_env3_curve4", "/custom_properties/mod_env3_time1_sec", "/custom_properties/mod_env3_time2_sec", "/custom_properties/mod_env3_time3_sec", "/custom_properties/mod_env3_time4_sec", "/custom_properties/mod_env3_time1_div", "/custom_properties/mod_env3_time2_div", "/custom_properties/mod_env3_time3_div", "/custom_properties/mod_env3_time4_div" },
--            width = 213.000000,
        },
--        jbox.radio_button{
        S_radio_button_amp_env_select_amp_env_select = {
--            transform = {Q*503,Q*328},
            offset = {Q*503,Q*328},
--            margins = {left = 1, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Amp_Envelope_Amp_Env_1_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Amp_Envelope_Amp_Env_1_Button", frames = 2},
--            index = 0.000000,
--            value = "/custom_properties/amp_env_select",
        },
--        jbox.radio_button{
        S_radio_button_amp_env_select = {
--            transform = {Q*528,Q*328},
            offset = {Q*528,Q*328},
--            margins = {left = 1, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Amp_Envelope_Amp_Env_2_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Amp_Envelope_Amp_Env_2_Button", frames = 2},
--            index = 1.000000,
--            value = "/custom_properties/amp_env_select",
        },
--        jbox.toggle_button{
        S_toggle_button_amp_env_1_2_connect = {
--            transform = {Q*553,Q*328},
            offset = {Q*553,Q*328},
--            margins = {left = 0, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Amp_Envelope_Amp_Env_12_Button", frames = 2},
            {path = "Reason_GUI_front_root_gui_Amp_Envelope_Amp_Env_12_Button", frames = 2},
--            value = "/custom_properties/amp_env_1_2_connect",
        },
--        jbox.value_display{
        S_value_display_amp_env_mode = {
--            transform = {Q*503,Q*454},
            offset = {Q*503,Q*455},
            {path="42x18_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/amp_env_select",
--            values = { "/custom_properties/amp_env1_mode", "/custom_properties/amp_env2_mode" },
--            width = 43.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_amp_env_units = {
--            transform = {Q*546,Q*455},
            offset = {Q*546,Q*455},
--            display_height_pixels = 18.000000,
--            display_width_pixels = 42.000000,
--            draw_function = "display_amp_env_units",
              {path="42x18_5x5"},
--            gesture_function = "recognize_gesture_amp_env_units",
--            height = 18.000000,
--            values = { "/custom_properties/amp_env_select", "/custom_properties/amp_env1_units", "/custom_properties/amp_env2_units" },
--            width = 42.000000,
        },
--        jbox.value_display{
        S_value_display_amp_env_loop = {
--            transform = {Q*588,Q*454},
            offset = {Q*588,Q*455},
            {path="42x18_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/amp_env_select",
--            values = { "/custom_properties/amp_env1_loop", "/custom_properties/amp_env2_loop" },
--            width = 42.000000,
        },
--        jbox.value_display{
        S_value_display_amp_env_scale = {
--            transform = {Q*630,Q*454},
            offset = {Q*630,Q*455},
            {path="42x18_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/amp_env_select",
--            values = { "/custom_properties/amp_env1_scale", "/custom_properties/amp_env2_scale" },
--            width = 42.000000,
        },
--        jbox.value_display{
        S_value_display_amp_env_scale_amount = {
--            transform = {Q*672,Q*454},
            offset = {Q*672,Q*454},
            {path="42x20_5x5"},
--            height = 20.000000,
----            text_color = { 49, 153, 180, 255 },
----            text_style = "Small LCD font",
--            value_switch = "/custom_properties/amp_env_select",
--            values = { "/custom_properties/amp_env1_scale_amount", "/custom_properties/amp_env2_scale_amount" },
--            width = 42.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_amp_env = {
--            transform = {Q*503,Q*346},
            offset = {Q*503,Q*346},
--            display_height_pixels = 101.000000,
--            display_width_pixels = 212.000000,
--            draw_function = "display_amp_env",
              {path="212x101_5x5"},
--            gesture_function = "recognize_gesture_amp_env",
--            height = 101.000000,
--            values = { "/custom_properties/env_updating_string", "/custom_properties/amp_env_select", "/custom_properties/amp_env1_mode", "/custom_properties/amp_env1_units", "/custom_properties/amp_env1_loop", "/custom_properties/amp_env1_loop_start", "/custom_properties/amp_env1_loop_end", "/custom_properties/amp_env1_level0", "/custom_properties/amp_env1_level1", "/custom_properties/amp_env1_level2", "/custom_properties/amp_env1_level3", "/custom_properties/amp_env1_level4", "/custom_properties/amp_env1_curve1", "/custom_properties/amp_env1_curve2", "/custom_properties/amp_env1_curve3", "/custom_properties/amp_env1_curve4", "/custom_properties/amp_env1_time1_sec", "/custom_properties/amp_env1_time2_sec", "/custom_properties/amp_env1_time3_sec", "/custom_properties/amp_env1_time4_sec", "/custom_properties/amp_env1_time1_div", "/custom_properties/amp_env1_time2_div", "/custom_properties/amp_env1_time3_div", "/custom_properties/amp_env1_time4_div", "/custom_properties/amp_env2_mode", "/custom_properties/amp_env2_units", "/custom_properties/amp_env2_loop", "/custom_properties/amp_env2_loop_start", "/custom_properties/amp_env2_loop_end", "/custom_properties/amp_env2_level0", "/custom_properties/amp_env2_level1", "/custom_properties/amp_env2_level2", "/custom_properties/amp_env2_level3", "/custom_properties/amp_env2_level4", "/custom_properties/amp_env2_curve1", "/custom_properties/amp_env2_curve2", "/custom_properties/amp_env2_curve3", "/custom_properties/amp_env2_curve4", "/custom_properties/amp_env2_time1_sec", "/custom_properties/amp_env2_time2_sec", "/custom_properties/amp_env2_time3_sec", "/custom_properties/amp_env2_time4_sec", "/custom_properties/amp_env2_time1_div", "/custom_properties/amp_env2_time2_div", "/custom_properties/amp_env2_time3_div", "/custom_properties/amp_env2_time4_div" },
--            width = 212.000000,
        },
--        jbox.radio_button{
        S_radio_button_effects_select_comp = {
--            transform = {Q*94,Q*497},
            offset = {Q*94,Q*497},
--            margins = {left = 0, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Button_Comp", frames = 2},
            {path = "Reason_GUI_front_root_gui_Effects_Button_Comp", frames = 2},
--            index = 0.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.sequence_fader{
        S_sequence_fader_effects_select_upper = {
--            transform = {Q*103,Q*549},
            offset = {Q*103,Q*549},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Labels_Upper", frames = 6},
            {path = "Reason_GUI_front_root_gui_Effects_Labels_Upper", frames = 6},
--            handle_size = 0.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.sequence_fader{
        S_sequence_fader_effects_select_lower = {
--            transform = {Q*103,Q*593},
            offset = {Q*103,Q*593},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Labels_Lower", frames = 6},
            {path = "Reason_GUI_front_root_gui_Effects_Labels_Lower", frames = 6},
--            handle_size = 0.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.radio_button{
        S_radio_button_effects_select_eq = {
--            transform = {Q*133,Q*497},
            offset = {Q*133,Q*497},
--            margins = {left = 1, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Button_EQ", frames = 2},
            {path = "Reason_GUI_front_root_gui_Effects_Button_EQ", frames = 2},
--            index = 1.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.radio_button{
        S_radio_button_effects_select_dist = {
--            transform = {Q*159,Q*497},
            offset = {Q*159,Q*497},
--            margins = {left = 1, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Button_Dist", frames = 2},
            {path = "Reason_GUI_front_root_gui_Effects_Button_Dist", frames = 2},
--            index = 2.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.radio_button{
        S_radio_button_effects_select_phsr = {
--            transform = {Q*191,Q*497},
            offset = {Q*191,Q*497},
--            margins = {left = 2, top = 1, right = 2, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Button_Phsr", frames = 2},
            {path = "Reason_GUI_front_root_gui_Effects_Button_Phsr", frames = 2},
--            index = 3.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.radio_button{
        S_radio_button_effects_select_del = {
--            transform = {Q*226,Q*497},
            offset = {Q*226,Q*497},
--            margins = {left = 2, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Button_Del", frames = 2},
            {path = "Reason_GUI_front_root_gui_Effects_Button_Del", frames = 2},
--            index = 4.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.radio_button{
        S_radio_button_effects_select_rev = {
--            transform = {Q*255,Q*497},
            offset = {Q*255,Q*497},
--            margins = {left = 2, top = 1, right = 1, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Button_Rev", frames = 2},
            {path = "Reason_GUI_front_root_gui_Effects_Button_Rev", frames = 2},
--            index = 5.000000,
--            value = "/custom_properties/effects_select",
        },
--        jbox.custom_display{
        S_custom_display_display_effects = {
--            transform = {Q*39,Q*499},
            offset = {Q*39,Q*499},
--            display_height_pixels = 110.000000,
--            display_width_pixels = 51.000000,
--            draw_function = "display_effects",
              {path="51x110_5x5"},
--            gesture_function = "recognize_gesture_effects",
--            height = 110.000000,
--            values = { "/custom_properties/fx_comp_enable", "/custom_properties/fx_eq_enable", "/custom_properties/fx_dist_enable", "/custom_properties/fx_phaser_enable", "/custom_properties/fx_delay_enable", "/custom_properties/fx_reverb_enable", "/custom_properties/fx_comp_slot", "/custom_properties/fx_eq_slot", "/custom_properties/fx_dist_slot", "/custom_properties/fx_phaser_slot", "/custom_properties/fx_delay_slot", "/custom_properties/fx_reverb_slot" },
--            width = 51.000000,
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_1 = {
--            transform = {Q*112,Q*523},
            offset = {Q*112,Q*523},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_1", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_1", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_input_gain", "/custom_properties/fx_eq_low_freq", "/custom_properties/fx_dist_mode_1", "/custom_properties/fx_phaser_num_stages", "/custom_properties/fx_delay_mode", "/custom_properties/fx_reverb_low_time" },
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_2 = {
--            transform = {Q*156,Q*523},
            offset = {Q*156,Q*523},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_2", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_2", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_threshold", "/custom_properties/fx_eq_mid_freq", "/custom_properties/fx_dist_amount_1", "/custom_properties/fx_phaser_rate", "/custom_properties/fx_delay_left_time", "/custom_properties/fx_reverb_mid_time" },
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_3 = {
--            transform = {Q*200,Q*523},
            offset = {Q*200,Q*523},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_3", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_3", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_knee", "/custom_properties/fx_eq_high_freq", "/custom_properties/fx_dist_tone_1", "/custom_properties/fx_phaser_freq", "/custom_properties/fx_delay_right_time", "/custom_properties/fx_reverb_crossover" },
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_4 = {
--            transform = {Q*244,Q*523},
            offset = {Q*244,Q*523},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_4", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_4", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_ratio", "/custom_properties/fx_eq_mid_q", "/custom_properties/fx_dist_balance", "/custom_properties/fx_phaser_feedback", "/custom_properties/fx_delay_feedback", "/custom_properties/fx_reverb_damping" },
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_5 = {
--            transform = {Q*112,Q*566},
            offset = {Q*112,Q*566},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_5", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_5", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_attack", "/custom_properties/fx_eq_low_gain", "/custom_properties/fx_dist_mode_2", "/custom_properties/fx_phaser_shape", "/custom_properties/fx_delay_tone", "/custom_properties/fx_reverb_delay" },
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_6 = {
--            transform = {Q*156,Q*566},
            offset = {Q*156,Q*566},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_6", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_6", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_release", "/custom_properties/fx_eq_mid_gain", "/custom_properties/fx_dist_amount_2", "/custom_properties/fx_phaser_offset", "/custom_properties/fx_delay_mod_amt", "/custom_properties/fx_reverb_mod_amt" },
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_7 = {
--            transform = {Q*200,Q*566},
            offset = {Q*200,Q*566},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_7", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_7", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_output_gain", "/custom_properties/fx_eq_high_gain", "/custom_properties/fx_dist_tone_2", "/custom_properties/fx_phaser_spread", "/custom_properties/fx_delay_mod_rate", "/custom_properties/fx_reverb_mod_rate" },
        },
--        jbox.analog_knob{
        S_analog_knob_fx_param_8 = {
--            transform = {Q*244,Q*566},
            offset = {Q*244,Q*566},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Effects_Knob_Param_8", frames = 63},
            {path = "Reason_GUI_front_root_gui_Effects_Knob_Param_8", frames = 63},
--            value_switch = "/custom_properties/effects_select",
--            values = { "/custom_properties/fx_comp_mix", "/custom_properties/fx_eq_mix", "/custom_properties/fx_dist_mix", "/custom_properties/fx_phaser_mix", "/custom_properties/fx_delay_mix", "/custom_properties/fx_reverb_mix" },
        },
--        jbox.toggle_button{
        S_toggle_button_row1_unipolar = {
--            transform = {Q*297,Q*512},
            offset = {Q*297,Q*512},
--            margins = {left = 0, top = 1, right = 0, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Unipolar", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Unipolar", frames = 2},
--            value = "/custom_properties/row1_unipolar",
        },
--        jbox.toggle_button{
        S_toggle_button_row2_unipolar = {
--            transform = {Q*297,Q*528},
            offset = {Q*297,Q*528},
--            margins = {left = 0, top = 1, right = 0, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Unipolar", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Unipolar", frames = 2},
--            value = "/custom_properties/row2_unipolar",
        },
--        jbox.toggle_button{
        S_toggle_button_row3_unipolar = {
--            transform = {Q*297,Q*544},
            offset = {Q*297,Q*544},
--            margins = {left = 0, top = 1, right = 0, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Unipolar", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Unipolar", frames = 2},
--            value = "/custom_properties/row3_unipolar",
        },
--        jbox.toggle_button{
        S_toggle_button_row4_unipolar = {
--            transform = {Q*297,Q*561},
            offset = {Q*297,Q*561},
--            margins = {left = 0, top = 0, right = 0, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Unipolar", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Unipolar", frames = 2},
--            value = "/custom_properties/row4_unipolar",
        },
--        jbox.toggle_button{
        S_toggle_button_row5_unipolar = {
--            transform = {Q*297,Q*577},
            offset = {Q*297,Q*577},
--            margins = {left = 0, top = 1, right = 0, bottom = 0},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Unipolar", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Unipolar", frames = 2},
--            value = "/custom_properties/row5_unipolar",
        },
--        jbox.toggle_button{
        S_toggle_button_row6_unipolar = {
--            transform = {Q*297,Q*593},
            offset = {Q*297,Q*593},
--            margins = {left = 0, top = 1, right = 0, bottom = 1},
--            background = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Unipolar", frames = 2},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Unipolar", frames = 2},
--            value = "/custom_properties/row6_unipolar",
        },
--        jbox.popup_button{
        S_popup_button_row1_source_select = {
--            transform = {Q*322,Q*513},
            offset = {Q*322+source_x_offset,Q*513},
            {path="79x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row1_source_select",
--            width = 79.000000,
        },
--        jbox.popup_button{
        S_popup_button_row2_source_select = {
--            transform = {Q*322,Q*529},
            offset = {Q*322+source_x_offset,Q*529},
            {path="79x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row2_source_select",
--            width = 79.000000,
        },
--        jbox.popup_button{
        S_popup_button_row3_source_select = {
--            transform = {Q*322,Q*545},
            offset = {Q*322+source_x_offset,Q*545},
            {path="79x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row3_source_select",
--            width = 79.000000,
        },
--        jbox.popup_button{
        S_popup_button_row4_source_select = {
--            transform = {Q*322,Q*561},
            offset = {Q*322+source_x_offset,Q*561},
            {path="79x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row4_source_select",
--            width = 79.000000,
        },
--        jbox.popup_button{
        S_popup_button_row5_source_select = {
--            transform = {Q*322,Q*578},
            offset = {Q*322+source_x_offset,Q*578},
            {path="79x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row5_source_select",
--            width = 79.000000,
        },
--        jbox.popup_button{
        S_popup_button_row6_source_select = {
--            transform = {Q*322,Q*594},
            offset = {Q*322+source_x_offset,Q*594},
            {path="79x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row6_source_select",
--            width = 79.000000,
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row1_destination1_amount = {
--            transform = {Q*403,Q*510},
            offset = {Q*403,Q*510},
--            margins = {left = 3, top = 2, right = 3, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Destination_1_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Destination_1_Amount", frames = 63},
--            value = "/custom_properties/row1_destination1_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row2_destination1_amount = {
--            transform = {Q*403,Q*526},
            offset = {Q*403,Q*526},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Destination_1_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Destination_1_Amount", frames = 63},
--            value = "/custom_properties/row2_destination1_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row3_destination1_amount = {
--            transform = {Q*403,Q*542},
            offset = {Q*403,Q*542},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Destination_1_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Destination_1_Amount", frames = 63},
--            value = "/custom_properties/row3_destination1_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row4_destination1_amount = {
--            transform = {Q*403,Q*559},
            offset = {Q*403,Q*559},
--            margins = {left = 3, top = 2, right = 3, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Destination_1_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Destination_1_Amount", frames = 63},
--            value = "/custom_properties/row4_destination1_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row5_destination1_amount = {
--            transform = {Q*403,Q*575},
            offset = {Q*403,Q*575},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Destination_1_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Destination_1_Amount", frames = 63},
--            value = "/custom_properties/row5_destination1_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row6_destination1_amount = {
--            transform = {Q*403,Q*591},
            offset = {Q*403,Q*591},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Destination_1_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Destination_1_Amount", frames = 63},
--            value = "/custom_properties/row6_destination1_amount",
        },
--        jbox.popup_button{
        S_popup_button_row1_destination1_select = {
--            transform = {Q*426,Q*513},
            offset = {Q*426+destination_x_offset,Q*513},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row1_destination1_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row2_destination1_select = {
--            transform = {Q*426,Q*529},
            offset = {Q*426+destination_x_offset,Q*529},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row2_destination1_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row3_destination1_select = {
--            transform = {Q*426,Q*545},
            offset = {Q*426+destination_x_offset,Q*545},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row3_destination1_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row4_destination1_select = {
--            transform = {Q*426,Q*561},
            offset = {Q*426+destination_x_offset,Q*561},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row4_destination1_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row5_destination1_select = {
--            transform = {Q*426,Q*578},
            offset = {Q*426+destination_x_offset,Q*578},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row5_destination1_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row6_destination1_select = {
--            transform = {Q*426,Q*594},
            offset = {Q*426+destination_x_offset,Q*594},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row6_destination1_select",
--            width = 66.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_1_destination_1_drag = {
--            transform = {Q*492,Q*512},
            offset = {Q*492,Q*512},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_1_destination_1_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_1_destination_1_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row1_destination1_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_2_destination_1_drag = {
--            transform = {Q*492,Q*528},
            offset = {Q*492,Q*528},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_2_destination_1_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_2_destination_1_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row2_destination1_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_3_destination_1_drag = {
--            transform = {Q*492,Q*544},
            offset = {Q*492,Q*544},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_3_destination_1_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_3_destination_1_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row3_destination1_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_4_destination_1_drag = {
--            transform = {Q*492,Q*560},
            offset = {Q*492,Q*560},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_4_destination_1_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_4_destination_1_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row4_destination1_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_5_destination_1_drag = {
--            transform = {Q*492,Q*577},
            offset = {Q*492,Q*577},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_5_destination_1_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_5_destination_1_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row5_destination1_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_displaydisplay_row_6_destination_1_drag = {
--            transform = {Q*492,Q*593},
            offset = {Q*492,Q*593},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_6_destination_1_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_6_destination_1_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row6_destination1_select" },
--            width = 12.000000,
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row1_destination2_amount = {
--            transform = {Q*506,Q*510},
            offset = {Q*506,Q*510},
--            margins = {left = 3, top = 2, right = 3, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Destination_2_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Destination_2_Amount", frames = 63},
--            value = "/custom_properties/row1_destination2_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row2_destination2_amount = {
--            transform = {Q*506,Q*526},
            offset = {Q*506,Q*526},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Destination_2_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Destination_2_Amount", frames = 63},
--            value = "/custom_properties/row2_destination2_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row3_destination2_amount = {
--            transform = {Q*506,Q*542},
            offset = {Q*506,Q*542},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Destination_2_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Destination_2_Amount", frames = 63},
--            value = "/custom_properties/row3_destination2_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row4_destination2_amount = {
--            transform = {Q*506,Q*559},
            offset = {Q*506,Q*559},
--            margins = {left = 3, top = 2, right = 3, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Destination_2_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Destination_2_Amount", frames = 63},
--            value = "/custom_properties/row4_destination2_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row5_destination2_amount = {
--            transform = {Q*506,Q*575},
            offset = {Q*506,Q*575},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Destination_2_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Destination_2_Amount", frames = 63},
--            value = "/custom_properties/row5_destination2_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row6_destination2_amount = {
--            transform = {Q*506,Q*591},
            offset = {Q*506,Q*591},
--            margins = {left = 3, top = 2, right = 3, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Destination_2_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Destination_2_Amount", frames = 63},
--            value = "/custom_properties/row6_destination2_amount",
        },
--        jbox.popup_button{
        S_popup_button_row1_destination2_select = {
--            transform = {Q*529,Q*513},
            offset = {Q*529+destination_x_offset,Q*513},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row1_destination2_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row2_destination2_select = {
--            transform = {Q*529,Q*529},
            offset = {Q*529+destination_x_offset,Q*529},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row2_destination2_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row3_destination2_select = {
--            transform = {Q*529,Q*545},
            offset = {Q*529+destination_x_offset,Q*545},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row3_destination2_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row4_destination2_select = {
--            transform = {Q*529,Q*561},
            offset = {Q*529+destination_x_offset,Q*561},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row4_destination2_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row5_destination2_select = {
--            transform = {Q*529,Q*578},
            offset = {Q*529+destination_x_offset,Q*578},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row5_destination2_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row6_destination2_select = {
--            transform = {Q*529,Q*594},
            offset = {Q*529+destination_x_offset,Q*594},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row6_destination2_select",
--            width = 66.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_1_destination_2_drag = {
--            transform = {Q*595,Q*512},
            offset = {Q*595,Q*512},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_1_destination_2_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_1_destination_2_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row1_destination2_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_2_destination_2_drag = {
--            transform = {Q*595,Q*528},
            offset = {Q*595,Q*528},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_2_destination_2_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_2_destination_2_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row2_destination2_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_3_destination_2_drag = {
--            transform = {Q*595,Q*544},
            offset = {Q*595,Q*544},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_3_destination_2_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_3_destination_2_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row3_destination2_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_4_destination_2_drag = {
--            transform = {Q*595,Q*560},
            offset = {Q*595,Q*560},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_4_destination_2_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_4_destination_2_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row4_destination2_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_5_destination_2_drag = {
--            transform = {Q*595,Q*577},
            offset = {Q*595,Q*577},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_5_destination_2_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_5_destination_2_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row5_destination2_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_6_destination_2_drag = {
--            transform = {Q*595,Q*593},
            offset = {Q*595,Q*593},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_6_destination_2_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_6_destination_2_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row6_destination2_select" },
--            width = 12.000000,
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row1_destination3_amount = {
--            transform = {Q*611,Q*510},
            offset = {Q*611,Q*510},
--            margins = {left = 3, top = 2, right = 2, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Destination_3_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_1_Destination_3_Amount", frames = 63},
--            value = "/custom_properties/row1_destination3_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row2_destination3_amount = {
--            transform = {Q*611,Q*526},
            offset = {Q*611,Q*526},
--            margins = {left = 3, top = 2, right = 2, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Destination_3_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_2_Destination_3_Amount", frames = 63},
--            value = "/custom_properties/row2_destination3_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row3_destination3_amount = {
--            transform = {Q*611,Q*542},
            offset = {Q*611,Q*542},
--            margins = {left = 3, top = 2, right = 2, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Destination_3_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_3_Destination_3_Amount", frames = 63},
--            value = "/custom_properties/row3_destination3_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row4_destination3_amount = {
--            transform = {Q*611,Q*559},
            offset = {Q*611,Q*559},
--            margins = {left = 3, top = 2, right = 2, bottom = 3},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Destination_3_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_4_Destination_3_Amount", frames = 63},
--            value = "/custom_properties/row4_destination3_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row5_destination3_amount = {
--            transform = {Q*611,Q*575},
            offset = {Q*611,Q*575},
--            margins = {left = 3, top = 2, right = 2, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Destination_3_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_5_Destination_3_Amount", frames = 63},
--            value = "/custom_properties/row5_destination3_amount",
        },
--        jbox.zero_snap_knob{
        S_zero_snap_knob_row6_destination3_amount = {
--            transform = {Q*611,Q*591},
            offset = {Q*611,Q*591},
--            margins = {left = 3, top = 2, right = 2, bottom = 2},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Destination_3_Amount", frames = 63},
            {path = "Reason_GUI_front_root_gui_Mod_Matrix_Row_6_Destination_3_Amount", frames = 63},
--            value = "/custom_properties/row6_destination3_amount",
        },
--        jbox.popup_button{
        S_popup_button_row1_destination3_select = {
--            transform = {Q*634,Q*513},
            offset = {Q*634+destination_x_offset,Q*513},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row1_destination3_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row2_destination3_select = {
--            transform = {Q*634,Q*529},
            offset = {Q*634+destination_x_offset,Q*529},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row2_destination3_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row3_destination3_select = {
--            transform = {Q*634,Q*545},
            offset = {Q*634+destination_x_offset,Q*545},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row3_destination3_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row4_destination3_select = {
--            transform = {Q*634,Q*561},
            offset = {Q*634+destination_x_offset,Q*561},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row4_destination3_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row5_destination3_select = {
--            transform = {Q*634,Q*578},
            offset = {Q*634+destination_x_offset,Q*578},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row5_destination3_select",
--            width = 66.000000,
        },
--        jbox.popup_button{
        S_popup_button_row6_destination3_select = {
--            transform = {Q*634,Q*594},
            offset = {Q*634+destination_x_offset,Q*594},
            {path="66x18_5x5"},
--            text_color = { 49, 153, 180, 255 },
--            text_style = "Small LCD font",
--            value = "/custom_properties/row6_destination3_select",
--            width = 66.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_1_destination_3_drag = {
--            transform = {Q*700,Q*512},
            offset = {Q*700,Q*512},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_1_destination_3_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_1_destination_3_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row1_destination3_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_2_destination_3_drag = {
--            transform = {Q*700,Q*528},
            offset = {Q*700,Q*528},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_2_destination_3_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_2_destination_3_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row2_destination3_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_3_destination_3_drag = {
--            transform = {Q*700,Q*544},
            offset = {Q*700,Q*544},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_3_destination_3_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_3_destination_3_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row3_destination3_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_4_destination_3_drag = {
--            transform = {Q*700,Q*560},
            offset = {Q*700,Q*560},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_4_destination_3_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_4_destination_3_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row4_destination3_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_5_destination_3_drag = {
--            transform = {Q*700,Q*577},
            offset = {Q*700,Q*577},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_5_destination_3_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_5_destination_3_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row5_destination3_select" },
--            width = 12.000000,
        },
--        jbox.custom_display{
        S_custom_display_display_row_6_destination_3_drag = {
--            transform = {Q*700,Q*593},
            offset = {Q*700,Q*593},
--            display_height_pixels = 14.000000,
--            display_width_pixels = 12.000000,
--            draw_function = "display_row_6_destination_3_drag",
              {path="12x14_5x5"},
--            gesture_function = "recognize_gesture_row_6_destination_3_drag",
--            height = 14.000000,
--            values = { "/custom_properties/main_display_select", "/custom_properties/osc_select", "/custom_properties/effects_select", "/custom_properties/lfo_select", "/custom_properties/mod_env_select", "/custom_properties/amp_env_select", "/custom_properties/drag_select_row", "/custom_properties/drag_select_dest", "/custom_properties/row6_destination3_select" },
--            width = 12.000000,
        },
    }
}

--folded_front = jbox.panel{
folded_front = {
--    backdrop = jbox.image{path = "Reason_GUI_front_folded_root_Panel"},
    S_backdrop = {{path = "Reason_GUI_front_folded_root_Panel"}},
--    widgets = {
    {
--        jbox.device_name{
        S_device_name = {
--            transform = {Q*490,Q*8},
            offset = {Q*490,Q*8},
            {path="TapeHorz"}
        },
--        jbox.patch_browse_group{
        S_patch_browse_group = {
--            transform = {Q*270,Q*4},
            offset = {Q*270,Q*4},
        },
--        jbox.patch_name{
        S_patch_name = {
--            transform = {Q*334,Q*5},
            offset = {Q*334,Q*5},
            {path="142x20_5x5"}
--            center = true,
--            fg_color = { 49, 153, 180, 255 },
----            height = 20.000000,
--            loader_alt_color = { 0, 0, 0 },
----            text_style = "Small LCD font",
----            width = 142.000000,
        },
--        jbox.sequence_meter{
        S_sequence_meter_note_on = {
--            transform = {Q*238,Q*12},
            offset = {Q*238,Q*12},
--            animation = jbox.image_sequence{path = "Reason_GUI_front_folded_root_Note_On_LED", frames = 2},
            {path = "Reason_GUI_front_folded_root_Note_On_LED", frames = 2},
--            value = "/custom_properties/note_on",
        },
    }
}

--back = jbox.panel{
back = {
--    backdrop = jbox.image{path = "Reason_GUI_back_root_Panel"},
    S_backdrop = {{path = "Reason_GUI_back_root_Panel"}},
--    widgets = {
    {
--        jbox.device_name{
        S_device_name = {
--            transform = {Q*42,Q*374},
            offset = {Q*42,Q*374},
            {path="TapeVert"}
--            orientation = "vertical",
        },
--        jbox.placeholder{
        S_placeholder = {
--            transform = {Q*627,Q*564},
            offset = {Q*627,Q*564},
            {path="Placeholder"}
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_gate = {
--            transform = {Q*88,Q*54},
            offset = {Q*88,Q*54},
--            socket = "/cv_inputs/cv_in_gate",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_note = {
--            transform = {Q*120,Q*54},
            offset = {Q*120,Q*54},
--            socket = "/cv_inputs/cv_in_note",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_pw = {
--            transform = {Q*151,Q*54},
            offset = {Q*151,Q*54},
--            socket = "/cv_inputs/cv_in_pw",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_pw = {
--            transform = {Q*147,Q*75},
            offset = {Q*147,Q*75},
--            socket = "/cv_inputs/cv_in_pw",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_mw = {
--            transform = {Q*182,Q*54},
            offset = {Q*182,Q*54},
--            socket = "/cv_inputs/cv_in_mw",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_mw = {
--            transform = {Q*178,Q*75},
            offset = {Q*178,Q*75},
--            socket = "/cv_inputs/cv_in_mw",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_at = {
--            transform = {Q*213,Q*54},
            offset = {Q*213,Q*54},
--            socket = "/cv_inputs/cv_in_at",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_at = {
--            transform = {Q*209,Q*75},
            offset = {Q*209,Q*75},
--            socket = "/cv_inputs/cv_in_at",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_sust = {
--            transform = {Q*245,Q*54},
            offset = {Q*245,Q*54},
--            socket = "/cv_inputs/cv_in_sust",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_pitch = {
--            transform = {Q*88,Q*159},
            offset = {Q*88,Q*159},
--            socket = "/cv_inputs/cv_in_pitch",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_pitch = {
--            transform = {Q*84,Q*181},
            offset = {Q*84,Q*181},
--            socket = "/cv_inputs/cv_in_pitch",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_pan = {
--            transform = {Q*120,Q*159},
            offset = {Q*120,Q*159},
--            socket = "/cv_inputs/cv_in_pan",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_pan = {
--            transform = {Q*116,Q*181},
            offset = {Q*116,Q*181},
--            socket = "/cv_inputs/cv_in_pan",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_amp = {
--            transform = {Q*151,Q*159},
            offset = {Q*151,Q*159},
--            socket = "/cv_inputs/cv_in_amp",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_amp = {
--            transform = {Q*147,Q*181},
            offset = {Q*147,Q*181},
--            socket = "/cv_inputs/cv_in_amp",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_1 = {
--            transform = {Q*182,Q*159},
            offset = {Q*182,Q*159},
--            socket = "/cv_inputs/cv_in_1",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_1 = {
--            transform = {Q*178,Q*181},
            offset = {Q*178,Q*181},
--            socket = "/cv_inputs/cv_in_1",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_2 = {
--            transform = {Q*213,Q*159},
            offset = {Q*213,Q*159},
--            socket = "/cv_inputs/cv_in_2",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_2 = {
--            transform = {Q*209,Q*181},
            offset = {Q*209,Q*181},
--            socket = "/cv_inputs/cv_in_2",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_3 = {
--            transform = {Q*245,Q*159},
            offset = {Q*245,Q*159},
--            socket = "/cv_inputs/cv_in_3",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_3 = {
--            transform = {Q*241,Q*181},
            offset = {Q*241,Q*181},
--            socket = "/cv_inputs/cv_in_3",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_freq = {
--            transform = {Q*88,Q*265},
            offset = {Q*88,Q*265},
--            socket = "/cv_inputs/cv_in_freq",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_freq = {
--            transform = {Q*84,Q*287},
            offset = {Q*84,Q*287},
--            socket = "/cv_inputs/cv_in_freq",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_freq_1 = {
--            transform = {Q*120,Q*265},
            offset = {Q*120,Q*265},
--            socket = "/cv_inputs/cv_in_freq_1",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_freq_1 = {
--            transform = {Q*116,Q*287},
            offset = {Q*116,Q*287},
--            socket = "/cv_inputs/cv_in_freq_1",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_freq_2 = {
--            transform = {Q*151,Q*265},
            offset = {Q*151,Q*265},
--            socket = "/cv_inputs/cv_in_freq_2",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_freq_2 = {
--            transform = {Q*147,Q*287},
            offset = {Q*147,Q*287},
--            socket = "/cv_inputs/cv_in_freq_2",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_res = {
--            transform = {Q*182,Q*265},
            offset = {Q*182,Q*265},
--            socket = "/cv_inputs/cv_in_res",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_res = {
--            transform = {Q*178,Q*287},
            offset = {Q*178,Q*287},
--            socket = "/cv_inputs/cv_in_res",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_res_1 = {
--            transform = {Q*213,Q*265},
            offset = {Q*213,Q*265},
--            socket = "/cv_inputs/cv_in_res_1",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_res_1 = {
--            transform = {Q*209,Q*287},
            offset = {Q*209,Q*287},
--            socket = "/cv_inputs/cv_in_res_1",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_res_2 = {
--            transform = {Q*245,Q*265},
            offset = {Q*245,Q*265},
--            socket = "/cv_inputs/cv_in_res_2",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_res_2 = {
--            transform = {Q*241,Q*287},
            offset = {Q*241,Q*287},
--            socket = "/cv_inputs/cv_in_res_2",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc1_pitch = {
--            transform = {Q*366,Q*96},
            offset = {Q*366,Q*96},
--            socket = "/cv_inputs/cv_in_osc1_pitch",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc1_pitch = {
--            transform = {Q*362,Q*116},
            offset = {Q*362,Q*116},
--            socket = "/cv_inputs/cv_in_osc1_pitch",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc1_position = {
--            transform = {Q*397,Q*96},
            offset = {Q*397,Q*96},
--            socket = "/cv_inputs/cv_in_osc1_position",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc1_position = {
--            transform = {Q*393,Q*116},
            offset = {Q*393,Q*116},
--            socket = "/cv_inputs/cv_in_osc1_position",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc1_mod_1 = {
--            transform = {Q*428,Q*96},
            offset = {Q*428,Q*96},
--            socket = "/cv_inputs/cv_in_osc1_mod_1",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc1_mod_1 = {
--            transform = {Q*424,Q*116},
            offset = {Q*424,Q*116},
--            socket = "/cv_inputs/cv_in_osc1_mod_1",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc1_mod_2 = {
--            transform = {Q*460,Q*96},
            offset = {Q*460,Q*96},
--            socket = "/cv_inputs/cv_in_osc1_mod_2",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc1_mod_2 = {
--            transform = {Q*456,Q*116},
            offset = {Q*456,Q*116},
--            socket = "/cv_inputs/cv_in_osc1_mod_2",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc1_mod_3 = {
--            transform = {Q*491,Q*96},
            offset = {Q*491,Q*96},
--            socket = "/cv_inputs/cv_in_osc1_mod_3",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc1_mod_3 = {
--            transform = {Q*487,Q*116},
            offset = {Q*487,Q*116},
--            socket = "/cv_inputs/cv_in_osc1_mod_3",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc2_pitch = {
--            transform = {Q*366,Q*149},
            offset = {Q*366,Q*149},
--            socket = "/cv_inputs/cv_in_osc2_pitch",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc2_pitch = {
--            transform = {Q*362,Q*169},
            offset = {Q*362,Q*169},
--            socket = "/cv_inputs/cv_in_osc2_pitch",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc2_position = {
--            transform = {Q*397,Q*149},
            offset = {Q*397,Q*149},
--            socket = "/cv_inputs/cv_in_osc2_position",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc2_position = {
--            transform = {Q*393,Q*169},
            offset = {Q*393,Q*169},
--            socket = "/cv_inputs/cv_in_osc2_position",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc2_mod_1 = {
--            transform = {Q*428,Q*149},
            offset = {Q*428,Q*149},
--            socket = "/cv_inputs/cv_in_osc2_mod_1",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc2_mod_1 = {
--            transform = {Q*424,Q*169},
            offset = {Q*424,Q*169},
--            socket = "/cv_inputs/cv_in_osc2_mod_1",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc2_mod_2 = {
--            transform = {Q*460,Q*149},
            offset = {Q*460,Q*149},
--            socket = "/cv_inputs/cv_in_osc2_mod_2",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc2_mod_2 = {
--            transform = {Q*456,Q*169},
            offset = {Q*456,Q*169},
--            socket = "/cv_inputs/cv_in_osc2_mod_2",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc2_mod_3 = {
--            transform = {Q*491,Q*149},
            offset = {Q*491,Q*149},
--            socket = "/cv_inputs/cv_in_osc2_mod_3",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc2_mod_3 = {
--            transform = {Q*487,Q*169},
            offset = {Q*487,Q*169},
--            socket = "/cv_inputs/cv_in_osc2_mod_3",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc3_pitch = {
--            transform = {Q*366,Q*201},
            offset = {Q*366,Q*201},
--            socket = "/cv_inputs/cv_in_osc3_pitch",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc3_pitch = {
--            transform = {Q*362,Q*221},
            offset = {Q*362,Q*221},
--            socket = "/cv_inputs/cv_in_osc3_pitch",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc3_position = {
--            transform = {Q*397,Q*201},
            offset = {Q*397,Q*201},
--            socket = "/cv_inputs/cv_in_osc3_position",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc3_position = {
--            transform = {Q*393,Q*221},
            offset = {Q*393,Q*221},
--            socket = "/cv_inputs/cv_in_osc3_position",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc3_mod_1 = {
--            transform = {Q*428,Q*201},
            offset = {Q*428,Q*201},
--            socket = "/cv_inputs/cv_in_osc3_mod_1",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc3_mod_1 = {
--            transform = {Q*424,Q*221},
            offset = {Q*424,Q*221},
--            socket = "/cv_inputs/cv_in_osc3_mod_1",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc3_mod_2 = {
--            transform = {Q*460,Q*201},
            offset = {Q*460,Q*201},
--            socket = "/cv_inputs/cv_in_osc3_mod_2",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc3_mod_2 = {
--            transform = {Q*456,Q*221},
            offset = {Q*456,Q*221},
--            socket = "/cv_inputs/cv_in_osc3_mod_2",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc3_mod_3 = {
--            transform = {Q*491,Q*201},
            offset = {Q*491,Q*201},
--            socket = "/cv_inputs/cv_in_osc3_mod_3",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc3_mod_3 = {
--            transform = {Q*487,Q*221},
            offset = {Q*487,Q*221},
--            socket = "/cv_inputs/cv_in_osc3_mod_3",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc4_pitch = {
--            transform = {Q*366,Q*254},
            offset = {Q*366,Q*254},
--            socket = "/cv_inputs/cv_in_osc4_pitch",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc4_pitch = {
--            transform = {Q*362,Q*274},
            offset = {Q*362,Q*274},
--            socket = "/cv_inputs/cv_in_osc4_pitch",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc4_position = {
--            transform = {Q*397,Q*254},
            offset = {Q*397,Q*254},
--            socket = "/cv_inputs/cv_in_osc4_position",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc4_position = {
--            transform = {Q*393,Q*274},
            offset = {Q*393,Q*274},
--            socket = "/cv_inputs/cv_in_osc4_position",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc4_mod_1 = {
--            transform = {Q*428,Q*254},
            offset = {Q*428,Q*254},
--            socket = "/cv_inputs/cv_in_osc4_mod_1",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc4_mod_1 = {
--            transform = {Q*424,Q*274},
            offset = {Q*424,Q*274},
--            socket = "/cv_inputs/cv_in_osc4_mod_1",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc4_mod_2 = {
--            transform = {Q*460,Q*254},
            offset = {Q*460,Q*254},
--            socket = "/cv_inputs/cv_in_osc4_mod_2",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc4_mod_2 = {
--            transform = {Q*456,Q*274},
            offset = {Q*456,Q*274},
--            socket = "/cv_inputs/cv_in_osc4_mod_2",
        },
--        jbox.cv_input_socket{
        S_cv_input_socket_osc4_mod_3 = {
--            transform = {Q*491,Q*254},
            offset = {Q*491,Q*254},
--            socket = "/cv_inputs/cv_in_osc4_mod_3",
        },
--        jbox.cv_trim_knob{
        S_cv_trim_knob_osc4_mod_3 = {
--            transform = {Q*487,Q*274},
            offset = {Q*487,Q*274},
--            socket = "/cv_inputs/cv_in_osc4_mod_3",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_mod_env1 = {
--            transform = {Q*389,Q*367},
            offset = {Q*389,Q*367},
--            socket = "/cv_outputs/cv_out_mod_env1",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_mod_env2 = {
--            transform = {Q*420,Q*367},
            offset = {Q*420,Q*367},
--            socket = "/cv_outputs/cv_out_mod_env2",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_mod_env3 = {
--            transform = {Q*452,Q*367},
            offset = {Q*452,Q*367},
--            socket = "/cv_outputs/cv_out_mod_env3",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_amp_env1 = {
--            transform = {Q*483,Q*367},
            offset = {Q*483,Q*367},
--            socket = "/cv_outputs/cv_out_amp_env1",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_amp_env2 = {
--            transform = {Q*514,Q*367},
            offset = {Q*514,Q*367},
--            socket = "/cv_outputs/cv_out_amp_env2",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_lfo_1 = {
--            transform = {Q*586,Q*367},
            offset = {Q*586,Q*367},
--            socket = "/cv_outputs/cv_out_lfo_1",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_lfo_2 = {
--            transform = {Q*617,Q*367},
            offset = {Q*617,Q*367},
--            socket = "/cv_outputs/cv_out_lfo_2",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_lfo_3 = {
--            transform = {Q*649,Q*367},
            offset = {Q*649,Q*367},
--            socket = "/cv_outputs/cv_out_lfo_3",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_seq_gate = {
--            transform = {Q*91,Q*367},
            offset = {Q*91,Q*367},
--            socket = "/cv_outputs/cv_out_seq_gate",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_seq_note = {
--            transform = {Q*122,Q*367},
            offset = {Q*122,Q*367},
--            socket = "/cv_outputs/cv_out_seq_note",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_cc1 = {
--            transform = {Q*153,Q*367},
            offset = {Q*153,Q*367},
--            socket = "/cv_outputs/cv_out_cc1",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_cc2 = {
--            transform = {Q*185,Q*367},
            offset = {Q*185,Q*367},
--            socket = "/cv_outputs/cv_out_cc2",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_1 = {
--            transform = {Q*255,Q*367},
            offset = {Q*255,Q*367},
--            socket = "/cv_outputs/cv_out_1",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_2 = {
--            transform = {Q*286,Q*367},
            offset = {Q*286,Q*367},
--            socket = "/cv_outputs/cv_out_2",
        },
--        jbox.cv_output_socket{
        S_cv_output_socket_3 = {
--            transform = {Q*317,Q*367},
            offset = {Q*317,Q*367},
--            socket = "/cv_outputs/cv_out_3",
        },
--        jbox.audio_input_socket{
        S_audio_input_socket_l = {
--            transform = {Q*599,Q*158},
            offset = {Q*599,Q*158},
--            socket = "/audio_inputs/audio_in_l",
        },
--        jbox.audio_input_socket{
        S_audio_input_socket_r = {
--            transform = {Q*630,Q*158},
            offset = {Q*630,Q*158},
--            socket = "/audio_inputs/audio_in_r",
        },
--        jbox.audio_input_socket{
        S_audio_input_socket_sidechain_l = {
--            transform = {Q*599,Q*205},
            offset = {Q*599,Q*205},
--            socket = "/audio_inputs/sidechain_in_l",
        },
--        jbox.audio_input_socket{
        S_audio_input_socket_sidechain_r = {
--            transform = {Q*630,Q*205},
            offset = {Q*630,Q*205},
--            socket = "/audio_inputs/sidechain_in_r",
        },
--        jbox.audio_output_socket{
        S_audio_output_socket_l = {
--            transform = {Q*599,Q*91},
            offset = {Q*599,Q*91},
--            socket = "/audio_outputs/audio_out_l",
        },
--        jbox.audio_output_socket{
        S_audio_output_socket_r = {
--            transform = {Q*630,Q*91},
            offset = {Q*630,Q*91},
--            socket = "/audio_outputs/audio_out_r",
        },
--        jbox.sequence_fader{
        S_sequence_fader_table_size = {
--            transform = {Q*580,Q*286},
            offset = {Q*580,Q*286},
--            margins = {left = 0, top = 0, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_back_root_gui_CPU_Usage_Table_Size", frames = 3},
            {path = "Reason_GUI_back_root_gui_CPU_Usage_Table_Size", frames = 3},
--            handle_size = 9.000000,
--            inset1 = 3.000000,
--            inset2 = 3.000000,
--            value = "/custom_properties/table_size",
        },
--        jbox.sequence_fader{
        S_sequence_fader_filter_oversampling = {
--            transform = {Q*615,Q*286},
            offset = {Q*615,Q*286},
--            margins = {left = 0, top = 0, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_back_root_gui_CPU_Usage_Filter_Oversampling", frames = 3},
            {path = "Reason_GUI_back_root_gui_CPU_Usage_Filter_Oversampling", frames = 3},
--            handle_size = 9.000000,
--            inset1 = 3.000000,
--            inset2 = 3.000000,
--            value = "/custom_properties/filter_oversampling",
        },
--        jbox.sequence_fader{
        S_sequence_fader_distortion_oversampling = {
--            transform = {Q*649,Q*286},
            offset = {Q*649,Q*286},
--            margins = {left = 0, top = 0, right = 0, bottom = 0},
--            animation = jbox.image_sequence{path = "Reason_GUI_back_root_gui_CPU_Usage_Distortion_Oversampling", frames = 3},
            {path = "Reason_GUI_back_root_gui_CPU_Usage_Distortion_Oversampling", frames = 3},
--            handle_size = 9.000000,
--            inset1 = 3.000000,
--            inset2 = 3.000000,
--            value = "/custom_properties/distortion_oversampling",
        },
    }
}

--folded_back = jbox.panel{
folded_back = {
--    backdrop = jbox.image{path = "Reason_GUI_back_folded_root_Panel"},
    S_backdrop = {{path = "Reason_GUI_back_folded_root_Panel"}},
    S_cable_origin = {offset = {Q*377,Q*15} },
--    widgets = {
    {
--        jbox.device_name{
        S_device_name = {
--            transform = {Q*221,Q*8},
            offset = {Q*221,Q*8},
            {path="TapeHorz"}
        },
    }
}


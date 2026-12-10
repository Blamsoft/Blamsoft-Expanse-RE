-- Expanse Hyperwave Synthesizer Controller
-- Copyright 2015 Blamsoft, Inc.
format_version = "1.0"

sample_rate_setup = {
	native = {
		22050,
		44100,
		48000,
		88200,
		96000,
		192000
	}
}

rt_input_setup = {
	notify = {
		"/environment/*",
		"/note_states/*",
		"/transport/play_pos",
		"/transport/tempo",
		"/transport/request_reset_audio",
		"/custom_properties/*",
		"/user_samples/0/*",
		"/user_samples/1/*",
		"/user_samples/2/*",
		"/user_samples/3/*",
        "/audio_inputs/audio_in_l/*",
        "/audio_inputs/audio_in_r/*",
        "/audio_inputs/sidechain_in_l/*",
        "/audio_inputs/sidechain_in_r/*",
        "/audio_outputs/audio_out_l/*",
        "/audio_outputs/audio_out_r/*",
        "/cv_inputs/cv_in_gate/*",
        "/cv_inputs/cv_in_note/*",
        "/cv_inputs/cv_in_pw/*",
        "/cv_inputs/cv_in_mw/*",
        "/cv_inputs/cv_in_at/*",
        "/cv_inputs/cv_in_sust/*",
        "/cv_inputs/cv_in_pitch/*",
        "/cv_inputs/cv_in_pan/*",
        "/cv_inputs/cv_in_amp/*",
        "/cv_inputs/cv_in_1/*",
        "/cv_inputs/cv_in_2/*",
        "/cv_inputs/cv_in_3/*",
        "/cv_inputs/cv_in_freq/*",
        "/cv_inputs/cv_in_freq_1/*",
        "/cv_inputs/cv_in_freq_2/*",
        "/cv_inputs/cv_in_res/*",
        "/cv_inputs/cv_in_res_1/*",
        "/cv_inputs/cv_in_res_2/*",
        "/cv_inputs/cv_in_osc1_pitch/*",
        "/cv_inputs/cv_in_osc1_position/*",
        "/cv_inputs/cv_in_osc1_mod_1/*",
        "/cv_inputs/cv_in_osc1_mod_2/*",
        "/cv_inputs/cv_in_osc1_mod_3/*",
        "/cv_inputs/cv_in_osc2_pitch/*",
        "/cv_inputs/cv_in_osc2_position/*",
        "/cv_inputs/cv_in_osc2_mod_1/*",
        "/cv_inputs/cv_in_osc2_mod_2/*",
        "/cv_inputs/cv_in_osc2_mod_3/*",
        "/cv_inputs/cv_in_osc3_pitch/*",
        "/cv_inputs/cv_in_osc3_position/*",
        "/cv_inputs/cv_in_osc3_mod_1/*",
        "/cv_inputs/cv_in_osc3_mod_2/*",
        "/cv_inputs/cv_in_osc3_mod_3/*",
        "/cv_inputs/cv_in_osc4_pitch/*",
        "/cv_inputs/cv_in_osc4_position/*",
        "/cv_inputs/cv_in_osc4_mod_1/*",
        "/cv_inputs/cv_in_osc4_mod_2/*",
        "/cv_inputs/cv_in_osc4_mod_3/*",
        "/cv_outputs/cv_out_mod_env1/*",
        "/cv_outputs/cv_out_mod_env2/*",
        "/cv_outputs/cv_out_mod_env3/*",
        "/cv_outputs/cv_out_amp_env1/*",
        "/cv_outputs/cv_out_amp_env2/*",
        "/cv_outputs/cv_out_lfo_1/*",
        "/cv_outputs/cv_out_lfo_2/*",
        "/cv_outputs/cv_out_lfo_3/*",
        "/cv_outputs/cv_out_seq_gate/*",
        "/cv_outputs/cv_out_seq_note/*",
        "/cv_outputs/cv_out_cc1/*",
        "/cv_outputs/cv_out_cc2/*",
        "/cv_outputs/cv_out_1/*",
        "/cv_outputs/cv_out_2/*",
        "/cv_outputs/cv_out_3/*",
	}
}

-- user_code
rtc_bindings = {
	-- Samples
    { source = "/custom_properties/osc1_wavetable_select", dest = "/global_rtc/osc1_load_sample" },
	{ source = "/custom_properties/osc1_wavetable_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc1_morph_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc1_sample", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc2_wavetable_select", dest = "/global_rtc/osc2_load_sample" },
	{ source = "/custom_properties/osc2_wavetable_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc2_morph_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc2_sample", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc3_wavetable_select", dest = "/global_rtc/osc3_load_sample" },
	{ source = "/custom_properties/osc3_wavetable_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc3_morph_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc3_sample", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc4_wavetable_select", dest = "/global_rtc/osc4_load_sample" },
	{ source = "/custom_properties/osc4_wavetable_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc4_morph_select", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/osc4_sample", dest = "/global_rtc/on_sample_sound_progress" },
	{ source = "/custom_properties/instance", dest = "/global_rtc/lfo_load_sample" },
	{ source = "/custom_properties/lfo_sample", dest = "/global_rtc/lfo_sample_progress" },
    { source = "/user_samples/0/item", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/1/item", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/2/item", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/3/item", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/0/play_range_start", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/1/play_range_start", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/2/play_range_start", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/3/play_range_start", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/0/play_range_end", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/1/play_range_end", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/2/play_range_end", dest = "/global_rtc/on_sample_sound_progress" },
    { source = "/user_samples/3/play_range_end", dest = "/global_rtc/on_sample_sound_progress" },

	-- Mod Envelopes
	{ source = "/custom_properties/osc1_wavetable_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/osc2_wavetable_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/osc3_wavetable_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/osc4_wavetable_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/osc1_env_morph_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/osc2_env_morph_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/osc3_env_morph_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/osc4_env_morph_select", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/mod_env1_draw_points", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/mod_env2_draw_points", dest = "/global_rtc/osc_load_mod_env" },
	{ source = "/custom_properties/mod_env3_draw_points", dest = "/global_rtc/osc_load_mod_env" },

	-- Amp Envelopes
	{ source = "/custom_properties/osc1_wavetable_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/osc2_wavetable_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/osc3_wavetable_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/osc4_wavetable_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/osc1_env_morph_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/osc2_env_morph_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/osc3_env_morph_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/osc4_env_morph_select", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/amp_env1_draw_points", dest = "/global_rtc/osc_load_amp_env" },
	{ source = "/custom_properties/amp_env2_draw_points", dest = "/global_rtc/osc_load_amp_env" },
}

global_rtc = {
	osc_load_mod_env = function (source_property_path, new_property_value)		
		local osc1_wavetable_select = jbox.load_property("/custom_properties/osc1_wavetable_select")
		local osc2_wavetable_select = jbox.load_property("/custom_properties/osc2_wavetable_select")
		local osc3_wavetable_select = jbox.load_property("/custom_properties/osc3_wavetable_select")
		local osc4_wavetable_select = jbox.load_property("/custom_properties/osc4_wavetable_select")
		if (osc1_wavetable_select >= 996 or osc2_wavetable_select >= 996 or osc3_wavetable_select >= 996 or osc4_wavetable_select >= 996) then
			local mod_env1_draw_points = jbox.load_property("/custom_properties/mod_env1_draw_points")
			local mod_env2_draw_points = jbox.load_property("/custom_properties/mod_env2_draw_points")
			local mod_env3_draw_points = jbox.load_property("/custom_properties/mod_env3_draw_points")
			if (osc1_wavetable_select == 996 or osc2_wavetable_select == 996 or osc3_wavetable_select == 996 or osc4_wavetable_select == 996) then
				local new_no_morph_off = jbox.make_native_object_ro("3", {
																0,
																0,
																0,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env12_native_object_morph_off"
				jbox.store_property(no_property, new_no_morph_off);

				local new_no_morph_fade = jbox.make_native_object_ro("3", {
																1,
																0,
																0,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env12_native_object_morph_fade"
				jbox.store_property(no_property, new_no_morph_fade);

				local new_no_morph_spec = jbox.make_native_object_ro("3", {
																2,
																0,
																0,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env12_native_object_morph_spec"
				jbox.store_property(no_property, new_no_morph_spec);
			end
			if (osc1_wavetable_select == 997 or osc2_wavetable_select == 997 or osc3_wavetable_select == 997 or osc4_wavetable_select == 997) then
				local new_no_morph_off = jbox.make_native_object_ro("4", {
																0,
																0,
																0,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env23_native_object_morph_off"
				jbox.store_property(no_property, new_no_morph_off);

				local new_no_morph_fade = jbox.make_native_object_ro("4", {
																0,
																1,
																0,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env23_native_object_morph_fade"
				jbox.store_property(no_property, new_no_morph_fade);

				local new_no_morph_spec = jbox.make_native_object_ro("4", {
																0,
																2,
																0,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env23_native_object_morph_spec"
				jbox.store_property(no_property, new_no_morph_spec);
			end
			if (osc1_wavetable_select == 998 or osc2_wavetable_select == 998 or osc3_wavetable_select == 998 or osc4_wavetable_select == 998) then
				local new_no_morph_off = jbox.make_native_object_ro("5", {
																0,
																0,
																0,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env123_native_object_morph_off"
				jbox.store_property(no_property, new_no_morph_off);

				local new_no_morph_fade = jbox.make_native_object_ro("5", {
																0,
																0,
																1,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env123_native_object_morph_fade"
				jbox.store_property(no_property, new_no_morph_fade);

				local new_no_morph_spec = jbox.make_native_object_ro("5", {
																0,
																0,
																2,
																mod_env1_draw_points,
																mod_env2_draw_points,
																mod_env3_draw_points,
																})
				local no_property = "/custom_properties/mod_env123_native_object_morph_spec"
				jbox.store_property(no_property, new_no_morph_spec);
			end
		end
	end,
	osc_load_amp_env = function (source_property_path, new_property_value)		
		local osc1_wavetable_select = jbox.load_property("/custom_properties/osc1_wavetable_select")
		local osc2_wavetable_select = jbox.load_property("/custom_properties/osc2_wavetable_select")
		local osc3_wavetable_select = jbox.load_property("/custom_properties/osc3_wavetable_select")
		local osc4_wavetable_select = jbox.load_property("/custom_properties/osc4_wavetable_select")
		if (osc1_wavetable_select >= 996 or osc2_wavetable_select >= 996 or osc3_wavetable_select >= 996 or osc4_wavetable_select >= 996) then
			local amp_env1_draw_points = jbox.load_property("/custom_properties/amp_env1_draw_points")
			local amp_env2_draw_points = jbox.load_property("/custom_properties/amp_env2_draw_points")
			if (osc1_wavetable_select == 999 or osc2_wavetable_select == 999 or osc3_wavetable_select == 999 or osc4_wavetable_select == 999) then
				local new_no_morph_off = jbox.make_native_object_ro("6", {
																0,
																amp_env1_draw_points,
																amp_env2_draw_points,
																})
				local no_property = "/custom_properties/amp_env12_native_object_morph_off"
				jbox.store_property(no_property, new_no_morph_off);

				local new_no_morph_fade = jbox.make_native_object_ro("6", {
																1,
																amp_env1_draw_points,
																amp_env2_draw_points,
																})
				local no_property = "/custom_properties/amp_env12_native_object_morph_fade"
				jbox.store_property(no_property, new_no_morph_fade);

				local new_no_morph_spec = jbox.make_native_object_ro("6", {
																2,
																amp_env1_draw_points,
																amp_env2_draw_points,
																})
				local no_property = "/custom_properties/amp_env12_native_object_morph_spec"
				jbox.store_property(no_property, new_no_morph_spec);
			end
		end
	end,
	on_sample_sound_progress = function (source_property_path, new_sample)		
		local osc = 0
		if (string.sub(source_property_path, 2, 2) == "u") then
			osc = string.sub(source_property_path, 15, 15)+1
		else
			osc = string.sub(source_property_path, 23, 23)
		end
		local osc_user_sample = jbox.load_property("/user_samples/".. osc-1 .. "/item");
		local osc_old_sample = jbox.load_property("/custom_properties/osc".. osc .. "_sample");
		local osc_user_sample_metadata = jbox.get_sample_meta_data(osc_user_sample)
		local osc_old_sample_metadata = jbox.get_sample_meta_data(osc_old_sample)
		local no_property = "/custom_properties/osc".. osc .. "_native_object"

		local wavetable_select = jbox.load_property("/custom_properties/osc".. osc .. "_wavetable_select");
		if (wavetable_select >= 996 and wavetable_select < 1000) then
			return
		end
		if osc_user_sample_metadata.load_status == "resident" and wavetable_select == 1000 then
			-- Use user sample
			local morph_select = jbox.load_property("/custom_properties/osc".. osc .. "_morph_select");
			local play_range_start = jbox.load_property("/user_samples/".. osc-1 .. "/play_range_start");
			local play_range_end = jbox.load_property("/user_samples/".. osc-1 .. "/play_range_end");
			local new_no = jbox.make_native_object_ro("2", {osc_user_sample, morph_select, play_range_start, play_range_end})
			jbox.store_property(no_property, new_no);
		elseif osc_user_sample_metadata.load_status == "partially_resident" then
			-- Loading user sample, do nothing
		elseif osc_old_sample_metadata.load_status == "resident" then
			-- Use legacy sample
			local new_no = jbox.make_native_object_ro("1", {osc_old_sample, wavetable_select})
			jbox.store_property(no_property, new_no);
		end
	end,
	osc1_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample --= jbox.load_sample_async("/Private/Basic Waves.wav")
		local i = 0

		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic PWM.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 7.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 1-2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 2-1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Babel.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Chatter.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Plasma.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Rotor.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Vosim.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Wubbly.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Yai.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Zero.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Double-Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw-Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Video Game.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Viking.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Actinium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Bohrium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Chip.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Digger.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Formant.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Gnat.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Growler.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Metazoa.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Overwatch.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Spectral.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Squarer.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 3.wav") end i = i + 1
		if (new_waveform_selection == 1000) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1

		if (new_sample ~= nil) then
			jbox.store_property("/custom_properties/osc1_sample", new_sample)
		end				
	end,
	osc2_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample --= jbox.load_sample_async("/Private/Basic Waves.wav")
		local i = 0
		
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic PWM.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 7.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 1-2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 2-1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Babel.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Chatter.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Plasma.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Rotor.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Vosim.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Wubbly.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Yai.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Zero.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Double-Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw-Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Video Game.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Viking.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Actinium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Bohrium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Chip.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Digger.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Formant.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Gnat.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Growler.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Metazoa.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Overwatch.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Spectral.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Squarer.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 3.wav") end i = i + 1
		if (new_waveform_selection == 1000) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1

		if (new_sample ~= nil) then
			jbox.store_property("/custom_properties/osc2_sample", new_sample)
		end
	end,
	osc3_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample --= jbox.load_sample_async("/Private/Basic Waves.wav")
		local i = 0
		
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic PWM.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 7.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 1-2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 2-1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Babel.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Chatter.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Plasma.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Rotor.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Vosim.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Wubbly.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Yai.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Zero.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Double-Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw-Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Video Game.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Viking.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Actinium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Bohrium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Chip.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Digger.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Formant.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Gnat.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Growler.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Metazoa.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Overwatch.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Spectral.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Squarer.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 3.wav") end i = i + 1
		if (new_waveform_selection == 1000) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1

		if (new_sample ~= nil) then
			jbox.store_property("/custom_properties/osc3_sample", new_sample)
		end
	end,
	osc4_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample --= jbox.load_sample_async("/Private/Basic Waves.wav")
		local i = 0
		
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Basic PWM.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Digital 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode PWM 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 6.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Exode Table 7.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 1-2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/FM Ratio 2-1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Babel.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Chatter.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Plasma.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Rotor.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Vosim.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Wubbly.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Yai.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Modern Zero.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Double-Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Res 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw-Pulse.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/PD Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Saw.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Sine.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sinc Square.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Harmonics 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 4.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Sine Table 5.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Video Game.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/Viking.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/VS Waves 3.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Actinium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Bohrium.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Chip.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Digger.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Formant.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Gnat.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Growler.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Metazoa.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Overwatch.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Spectral.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable Squarer.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 1.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 2.wav") end i = i + 1
		if (new_waveform_selection == i) then new_sample = jbox.load_sample_async("/Private/XTable PWM 3.wav") end i = i + 1
		if (new_waveform_selection == 1000) then new_sample = jbox.load_sample_async("/Private/Basic Waves.wav") end i = i + 1

		if (new_sample ~= nil) then
			jbox.store_property("/custom_properties/osc4_sample", new_sample)
		end
	end,
	lfo_load_sample = function (source_property_path, new_waveform_selection)
		local new_sample = jbox.load_sample_async("/Private/LFO Shapes.wav")
		jbox.store_property("/custom_properties/lfo_sample", new_sample)
	end,
    lfo_sample_progress = function (source_property_path, new_sample)
        local info = jbox.get_sample_info(new_sample)
        if info.state == 2 then -- 2 means fully loaded
			local new_no = jbox.make_native_object_ro("l", {new_sample})
			jbox.store_property("/custom_properties/lfo_native_object", new_no);
        end
    end,
}



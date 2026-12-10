# Copyright 2016 Blamsoft, Inc.

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;

my $routing_cpp = "./routing.cpp";
my $routing_h = "./routing.h";

if (-e $routing_cpp and  (stat($0))[9] <= (stat($routing_cpp))[9]) {
	print "Mod Matrix up to date\n";
	exit 0;
}

print "Generating...\n";

my $space4 = "    ";
my $space8 = "        ";
my $space12 = "            ";
my $space16 = "                ";

############################################### routing.cpp

open (MYFILE, $routing_cpp);
my $header_done = false;
my $generated_section = false;
my @routing_cpp_header = ();
my @routing_cpp_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @routing_cpp_header, $line;
	}
	elsif (!$generated_section) {
		push @routing_cpp_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @routing_cpp_generated = ();

push @routing_cpp_generated, "// Sources";

for (my $row = 1; $row <= 6; $row++) {
	my $index = $row - 1;
	my $code = <<"END_CODE";
TJBox_Float32 routing_t::row${row}_source(int voice) {
    TJBox_Float32 source = 0.0;
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_WHEEL) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->mod_wheel_with_cv_filtered;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_PITCH_BEND) {
        if (properties->row${row}_unipolar) {
			source = properties->pitch_bend_with_cv_filtered;
		}
		else {
			source = -1.0f + 2.0f*properties->pitch_bend_with_cv_filtered;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AFTERTOUCH) {
		if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered;	
		}
		else {
			source = -1.0f + 2.0f*properties->aftertouch_with_cv_filtered;
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_KEYBOARD) {
		TJBox_Float32 source_note = note_number[voice]/127;
		if (properties->row${row}_unipolar) {
			source = source_note;
		}
		else {
			source = -1.0f + 2.0f*source_note;
		}
			
	}
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_VELOCITY) {
        if (properties->row${row}_unipolar) {
			source = velocity[voice]/127.0f;
		}
		else {
			source = -1.0f + 2.0f*velocity[voice]/127.0f;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_RANDOM) {
        if (properties->row${row}_unipolar) {
			source = random[voice][${index}];
		}
		else {
			source = -1.0f + 2.0f*random[voice][${index}];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_NOISE) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*noise->tick();
		}
		else {
			source = noise->tick();
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_1) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 1);
		}
		else {
			source = lfos->waveform_sample(voice, 1);
		}	
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_1_SCALED) {
        if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 1))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo1_scale_amt_value) + 0.01f*my_fabs(properties->lfo1_scale_amt_value)*scale_help(properties->lfo1_scale_amt_value, lfo_1_scale(voice));
			source = lfos->waveform_sample(voice, 1)*scale;
		}	
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_1TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_1TIMESAT) {
        if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 1);
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_1TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 1));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 1);
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_2) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 2);
		}
		else {
			source = lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_2_SCALED) {    
        if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice));
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 2))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo2_scale_amt_value) + 0.01f*my_fabs(properties->lfo2_scale_amt_value)*scale_help(properties->lfo2_scale_amt_value, lfo_2_scale(voice)); 
			source = lfos->waveform_sample(voice, 2)*scale;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_2TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));	
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 2);	
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_2TIMESAT) {
        if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 2);
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_2TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 2));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 2);
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_3) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*lfos->waveform_sample(voice, 3);
		}
		else {
			source = lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_3_SCALED) {       
		if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = (0.5f + 0.5f*lfos->waveform_sample(voice, 3))*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->lfo3_scale_amt_value) + 0.01f*my_fabs(properties->lfo3_scale_amt_value)*scale_help(properties->lfo3_scale_amt_value, lfo_3_scale(voice)); 
			source = lfos->waveform_sample(voice, 3)*scale;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_3TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_3TIMESAT) {
        if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = properties->aftertouch_with_cv_filtered*lfos->waveform_sample(voice, 3);
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_LFO_3TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*lfos->waveform_sample(voice, 3));
		}
		else {
			source = (velocity[voice]/127.0f)*lfos->waveform_sample(voice, 3);
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_1) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][0];
		}
		else {
			source = mod_env_storage[voice][0];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_1_SCALED) {       
        if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env1_scale_amount_value) + 0.01f*my_fabs(properties->mod_env1_scale_amount_value)*scale_help(properties->mod_env1_scale_amount_value, mod_env1_scale(voice)); 
			source = mod_env_storage[voice][0]*scale;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_1TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_1TIMESAT) {
        if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][0];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_1TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][0];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_2) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][1];
		}
		else {
			source = mod_env_storage[voice][1];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_2_SCALED) {        
		if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = (0.5f + 0.5f*mod_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env2_scale_amount_value) + 0.01f*my_fabs(properties->mod_env2_scale_amount_value)*scale_help(properties->mod_env2_scale_amount_value, mod_env2_scale(voice));
			source = mod_env_storage[voice][1]*scale;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_2TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_2TIMESAT) {
        if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][1];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_2TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][1];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_3) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*mod_env_storage[voice][2];
		}
		else {
			source = mod_env_storage[voice][2];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_3_SCALED) {       
		if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = (0.5f + 0.5f*mod_env_storage[voice][2])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->mod_env3_scale_amount_value) + 0.01f*my_fabs(properties->mod_env3_scale_amount_value)*scale_help(properties->mod_env3_scale_amount_value, mod_env3_scale(voice)); 
			source = mod_env_storage[voice][2]*scale;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_3TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_3TIMESAT) {
        if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*mod_env_storage[voice][2];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_MOD_ENV_3TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*mod_env_storage[voice][2]);
		}
		else {
			source = (velocity[voice]/127.0f)*mod_env_storage[voice][2];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_1) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][0];
		}
		else {
			source = amp_env_storage[voice][0];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_1_SCALED) {       
		if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = (0.5f + 0.5f*amp_env_storage[voice][0])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env1_scale_amount_value) + 0.01f*my_fabs(properties->amp_env1_scale_amount_value)*scale_help(properties->amp_env1_scale_amount_value, amp_env1_scale(voice)); 
			source = amp_env_storage[voice][0]*scale;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_1TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_1TIMESAT) {
        if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][0];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_1TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][0]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][0];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_2) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*amp_env_storage[voice][1];
		}
		else {
			source = amp_env_storage[voice][1];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_2_SCALED) {        
		if (properties->row${row}_unipolar) {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = (0.5f + 0.5f*amp_env_storage[voice][1])*scale;
		}
		else {
			TJBox_Float32 scale = 1.0f - 0.01f*my_fabs(properties->amp_env2_scale_amount_value) + 0.01f*my_fabs(properties->amp_env2_scale_amount_value)*scale_help(properties->amp_env2_scale_amount_value, amp_env2_scale(voice));
			source = amp_env_storage[voice][1]*scale;
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_2TIMESMW) {
        if (properties->row${row}_unipolar) {
			source = properties->mod_wheel_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->mod_wheel_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_2TIMESAT) {
		if (properties->row${row}_unipolar) {
			source = properties->aftertouch_with_cv_filtered*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = properties->aftertouch_with_cv_filtered*amp_env_storage[voice][1];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_ENV_2TIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = (velocity[voice]/127.0f)*(0.5f + 0.5f*amp_env_storage[voice][1]);
		}
		else {
			source = (velocity[voice]/127.0f)*amp_env_storage[voice][1];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_SEQ_GATETIMESVEL) {
        if (properties->row${row}_unipolar) {
			source = seq_gate;
		}
		else {
			source = -1.0f + 2.0f*seq_gate;
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_SEQ_NOTE) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*seq_note;
		}
		else {
			source = seq_note;
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_CC_1) {
        if (properties->row${row}_unipolar) {
			source = seq_cc1[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc1[voice];
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_CC_2) {
        if (properties->row${row}_unipolar) {
			source = seq_cc2[voice];
		}
		else {
			source = -1.0f + 2.0f*seq_cc2[voice];
		}
    }
    if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_AMP_LEVEL) {
        TJBox_Float32 amp_level = -1.0f;
        for (int i = 0; i < NUM_VOICES; i++) {
            if (amp_env_storage[i][0] > amp_level) {
                amp_level = amp_env_storage[i][0];
            }
            if (amp_env_storage[i][1] > amp_level) {
                amp_level = amp_env_storage[i][1];
            }
        }
        if (properties->row${row}_unipolar) {
            source = 0.5f + 0.5f*amp_level;
        }
        else {
            source = amp_level;
        }
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_CV_IN_1) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_1_value;
		}
		else {
			source = properties->cv_in_1_value;
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_CV_IN_2) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_2_value;
		}
		else {
			source = properties->cv_in_2_value;
		}
    }
	if (properties->row${row}_source_select == ROW${row}_SOURCE_SELECT_CV_IN_3) {
        if (properties->row${row}_unipolar) {
			source = 0.5f + 0.5f*properties->cv_in_3_value;
		}
		else {
			source = properties->cv_in_3_value;
		}
    }
	return source;
}
END_CODE
	push @routing_cpp_generated, $code;
}

open (MYFILE, ">$routing_cpp");
print MYFILE @routing_cpp_header;
foreach my $line (@routing_cpp_generated) {
	print MYFILE $line."\n";
}
print MYFILE @routing_cpp_footer;
close MYFILE;

############################################### routing.h

open (MYFILE, $routing_h);
$header_done = false;
$generated_section = false;
my @routing_h_header = ();
my @routing_h_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @routing_h_header, $line;
	}
	elsif (!$generated_section) {
		push @routing_h_footer, $line;
	}
	if ($line =~ /%GENERATE%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @routing_h_generated = ();

push @routing_h_generated, "    // Destinations";

my $code = "";

my @auto_destinations = ();
push @auto_destinations, "Fine";
push @auto_destinations, "Res";
push @auto_destinations, "Filt 1 Res";
push @auto_destinations, "Filt 1 Env Amt";
push @auto_destinations, "Filt 2 Res";
push @auto_destinations, "Filt 2 Env Amt";
push @auto_destinations, "OSC1 Fine";
push @auto_destinations, "OSC1 Noise Amt";
push @auto_destinations, "OSC1 Mod 2 Amt";
push @auto_destinations, "OSC1 Mod 3 Amt";
push @auto_destinations, "OSC1 Detune";
push @auto_destinations, "OSC1 Spread";
push @auto_destinations, "OSC1 Blend";
push @auto_destinations, "OSC1 Pan";
push @auto_destinations, "OSC1 Level";
push @auto_destinations, "OSC1 Filt Bal";
push @auto_destinations, "OSC2 Fine";
push @auto_destinations, "OSC2 Noise Amt";
push @auto_destinations, "OSC2 Mod 2 Amt";
push @auto_destinations, "OSC2 Mod 3 Amt";
push @auto_destinations, "OSC2 Detune";
push @auto_destinations, "OSC2 Spread";
push @auto_destinations, "OSC2 Blend";
push @auto_destinations, "OSC2 Pan";
push @auto_destinations, "OSC2 Level";
push @auto_destinations, "OSC2 Filt Bal";
push @auto_destinations, "OSC3 Pitch";
push @auto_destinations, "OSC3 Fine";
push @auto_destinations, "OSC3 Pos";
push @auto_destinations, "OSC3 Noise Amt";
push @auto_destinations, "OSC3 Mod 1 Amt";
push @auto_destinations, "OSC3 Mod 2 Amt";
push @auto_destinations, "OSC3 Mod 3 Amt";
push @auto_destinations, "OSC3 Detune";
push @auto_destinations, "OSC3 Spread";
push @auto_destinations, "OSC3 Blend";
push @auto_destinations, "OSC3 Pan";
push @auto_destinations, "OSC3 Level";
push @auto_destinations, "OSC3 Filt Bal";
push @auto_destinations, "OSC4 Pitch";
push @auto_destinations, "OSC4 Fine";
push @auto_destinations, "OSC4 Pos";
push @auto_destinations, "OSC4 Noise Amt";
push @auto_destinations, "OSC4 Mod 1 Amt";
push @auto_destinations, "OSC4 Mod 2 Amt";
push @auto_destinations, "OSC4 Mod 3 Amt";
push @auto_destinations, "OSC4 Detune";
push @auto_destinations, "OSC4 Spread";
push @auto_destinations, "OSC4 Blend";
push @auto_destinations, "OSC4 Pan";
push @auto_destinations, "OSC4 Level";
push @auto_destinations, "OSC4 Filt Bal";
push @auto_destinations, "LFO1 Rate";
push @auto_destinations, "LFO2 Rate";
push @auto_destinations, "LFO3 Rate";
push @auto_destinations, "Mod Env 1 Rate";
push @auto_destinations, "Mod Env 2 Rate";
push @auto_destinations, "Mod Env 3 Rate";
push @auto_destinations, "Amp Env 1 Rate";
push @auto_destinations, "Amp Env 2 Rate";
push @auto_destinations, "Comp In Gain";
push @auto_destinations, "Comp Threshold";
push @auto_destinations, "Comp Knee";
push @auto_destinations, "Comp Ratio";
push @auto_destinations, "Comp Attack";
push @auto_destinations, "Comp Release";
push @auto_destinations, "Comp Out Gain";
push @auto_destinations, "Comp Mix";
push @auto_destinations, "EQ Low Freq";
push @auto_destinations, "EQ Low Gain";
push @auto_destinations, "EQ Mid Freq";
push @auto_destinations, "EQ Mid Q";
push @auto_destinations, "EQ Mid Gain";
push @auto_destinations, "EQ High Freq";
push @auto_destinations, "EQ High Gain";
push @auto_destinations, "EQ Mix";
push @auto_destinations, "Dist Amt 1";
push @auto_destinations, "Dist Tone 1";
push @auto_destinations, "Dist Amt 2";
push @auto_destinations, "Dist Tone 2";
push @auto_destinations, "Dist Balance";
push @auto_destinations, "Dist Mix";
push @auto_destinations, "Phaser Rate";
push @auto_destinations, "Phaser Freq";
push @auto_destinations, "Phaser Feedbk";
push @auto_destinations, "Phaser Offset";
push @auto_destinations, "Phaser Spread";
push @auto_destinations, "Phaser Mix";
push @auto_destinations, "Delay L Time";
push @auto_destinations, "Delay R Time";
push @auto_destinations, "Delay Feedbk";
push @auto_destinations, "Delay Tone";
push @auto_destinations, "Delay Spread";
push @auto_destinations, "Delay M. Amt";
push @auto_destinations, "Delay M. Rate";
push @auto_destinations, "Delay Mix";
push @auto_destinations, "Reverb Lo Time";
push @auto_destinations, "Reverb Mid Time";
push @auto_destinations, "Reverb X-Over";
push @auto_destinations, "Reverb Damping";
push @auto_destinations, "Reverb In Delay";
push @auto_destinations, "Reverb M. Amt";
push @auto_destinations, "Reverb M. Rate";
push @auto_destinations, "Reverb Mix";
push @auto_destinations, "Seq Rate";
push @auto_destinations, "CC Rate";
push @auto_destinations, "Matrix 1 Amt 1";
push @auto_destinations, "Matrix 1 Amt 2";
push @auto_destinations, "Matrix 1 Amt 3";
push @auto_destinations, "Matrix 2 Amt 1";
push @auto_destinations, "Matrix 2 Amt 2";
push @auto_destinations, "Matrix 2 Amt 3";
push @auto_destinations, "Matrix 3 Amt 1";
push @auto_destinations, "Matrix 3 Amt 2";
push @auto_destinations, "Matrix 3 Amt 3";
push @auto_destinations, "Matrix 4 Amt 1";
push @auto_destinations, "Matrix 4 Amt 2";
push @auto_destinations, "Matrix 4 Amt 3";
push @auto_destinations, "Matrix 5 Amt 1";
push @auto_destinations, "Matrix 5 Amt 2";
push @auto_destinations, "Matrix 5 Amt 3";
push @auto_destinations, "Matrix 6 Amt 1";
push @auto_destinations, "Matrix 6 Amt 2";
push @auto_destinations, "Matrix 6 Amt 3";
push @auto_destinations, "CV Out 1";
push @auto_destinations, "CV Out 2";
push @auto_destinations, "CV Out 3";
push @auto_destinations, "OSC1 EQ Offset";
push @auto_destinations, "OSC1 EQ Depth";
push @auto_destinations, "OSC2 EQ Offset";
push @auto_destinations, "OSC2 EQ Depth";
push @auto_destinations, "OSC3 EQ Offset";
push @auto_destinations, "OSC3 EQ Depth";
push @auto_destinations, "OSC4 EQ Offset";
push @auto_destinations, "OSC4 EQ Depth";

foreach my $destination (@auto_destinations) {
	push @routing_h_generated, "    // $destination";
	$destination =~ s/ /_/g;
	$destination =~ s/-/_/g;
	$destination =~ s/\.//g;
	$destination = lc($destination);
	my $define = "ROW1_DESTINATION1_SELECT_".uc($destination);
	if ($destination =~ /pitch/i) {
		$code = <<"END_CODE";
    inline TJBox_Float32 destination_${destination}_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[$define] != 0) {
            return value;
        }
        counters[$define]++;
        value += destination_pitch_help(&counters[$define], $define, voice);
        return value;
    }
END_CODE
    }
	elsif ($destination =~ /level/i) {
		$code = <<"END_CODE";
    inline TJBox_Float32 destination_${destination}_value(int voice) {
        TJBox_Float32 value = 1.0f;
        if (counters[$define] != 0) {
            return value;
        }
        counters[$define]++;
        value *= destination_volume_help(&counters[$define], $define, voice);
        return value;
    }
END_CODE
	}
    else {
		$code = <<"END_CODE";
    inline TJBox_Float32 destination_${destination}_value(int voice) {
        TJBox_Float32 value = 0.0f;
        if (counters[$define] != 0) {
            return value;
        }
        counters[$define]++;
        value += destination_standard_help(&counters[$define], $define, voice);
        return value;
    }
END_CODE
	}
	push @routing_h_generated, $code;
	if ($destination =~ /rate/i) {
		$code = <<"END_CODE";
    inline bool destination_${destination}_connected(void) {
        bool connected = destination_connected_help($define);
        return connected;
    }
END_CODE
		push @routing_h_generated, $code;
    }
}

# Pitch Help
push @routing_h_generated, "    // Pitch Help";
$code = <<"END_CODE";
    inline TJBox_Float32 destination_pitch_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 0.0f;
END_CODE
chomp($code);
push @routing_h_generated, $code;

for (my $row = 1; $row <= 6; $row++) {
	for (my $destination = 1; $destination <= 3; $destination++) {
		$code = <<"END_CODE";
        if (properties->row${row}_destination${destination}_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row${row}_destination${destination}_amount_value + destination_matrix_${row}_amt_${destination}_value(voice);
            value += mod_amt_value*row${row}_source(voice);
            *counter = 0;
        }
END_CODE
		chomp($code);
		push @routing_h_generated, $code;
	}
}

$code = <<"END_CODE";
        return value;
    }
END_CODE
push @routing_h_generated, $code;

# Standard Help
push @routing_h_generated, "    // Standard Help";
$code = <<"END_CODE";
    inline TJBox_Float32 destination_standard_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 0.0f;
END_CODE
chomp($code);
push @routing_h_generated, $code;

for (my $row = 1; $row <= 6; $row++) {
	for (my $destination = 1; $destination <= 3; $destination++) {
		$code = <<"END_CODE";
        if (properties->row${row}_destination${destination}_select == select_value) {
            TJBox_Float32 mod_amt_value = 0.01f*properties->row${row}_destination${destination}_amount_value + destination_matrix_${row}_amt_${destination}_value(voice);
            value += mod_amt_value*row${row}_source(voice);
            *counter = 0;
        }
END_CODE
		chomp($code);
		push @routing_h_generated, $code;
	}
}

$code = <<"END_CODE";
        return value;
    }
END_CODE
push @routing_h_generated, $code;

# Mult Help
push @routing_h_generated, "    // Mult Help";
$code = <<"END_CODE";
    inline TJBox_Float32 destination_mult_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 1.0f;
END_CODE
chomp($code);
push @routing_h_generated, $code;

for (my $row = 1; $row <= 6; $row++) {
	for (my $destination = 1; $destination <= 3; $destination++) {
		$code = <<"END_CODE";
        if (properties->row${row}_destination${destination}_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row${row}_destination${destination}_amount_value + destination_matrix_${row}_amt_${destination}_value(voice);
			TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
            value *= 1.0f - mod_amt_value_abs + mod_amt_value_abs*sign(mod_amt_value)*(0.5f + 0.5f*row${row}_source(voice));
            *counter = 0;
        }
END_CODE
		chomp($code);
		push @routing_h_generated, $code;
	}
}

$code = <<"END_CODE";
        return value;
    }
END_CODE
push @routing_h_generated, $code;

# Volume Help
push @routing_h_generated, "    // Volume Help";
$code = <<"END_CODE";
    inline TJBox_Float32 destination_volume_help(int *counter, int select_value, int voice) {
        TJBox_Float32 value = 1.0f;
END_CODE
chomp($code);
push @routing_h_generated, $code;

for (my $row = 1; $row <= 6; $row++) {
	for (my $destination = 1; $destination <= 3; $destination++) {
		$code = <<"END_CODE";
        if (properties->row${row}_destination${destination}_select == select_value) {
			TJBox_Float32 mod_amt_value = 0.01f*properties->row${row}_destination${destination}_amount_value + destination_matrix_${row}_amt_${destination}_value(voice);
            TJBox_Float32 mod_amt_value_abs = clip(my_fabs(mod_amt_value));
			TJBox_Float32 routing_sample = 0.6075f + 0.6075f*mod_amt_value_abs*sign(mod_amt_value)*row${row}_source(voice);
            TJBox_Float32 vol_mult = 1.0f - mod_amt_value_abs + mod_amt_value_abs*routing_sample;
            value *= vol_mult;
            *counter = 0;
        }
END_CODE
		chomp($code);
		push @routing_h_generated, $code;
	}
}

$code = <<"END_CODE";
        return value;
    }
END_CODE
push @routing_h_generated, $code;

# Connected Help
push @routing_h_generated, "    // Connected Help";
$code = <<"END_CODE";
    inline bool destination_connected_help(int select_value) {
        bool connected = false;
END_CODE
chomp($code);
push @routing_h_generated, $code;

for (my $row = 1; $row <= 6; $row++) {
	for (my $destination = 1; $destination <= 3; $destination++) {
		$code = <<"END_CODE";
        if (properties->row${row}_destination${destination}_select == select_value) {
            connected = true;
        }
END_CODE
		chomp($code);
		push @routing_h_generated, $code;
	}
}

$code = <<"END_CODE";
        return connected;
    }
END_CODE
push @routing_h_generated, $code;

# Counters Calc
push @routing_h_generated, "    // Counters Calc";
$code = <<"END_CODE";
    inline void counters_calc(void) {
        reset_lfo_counters();
        bool reset = false;
END_CODE
chomp($code);
push @routing_h_generated, $code;

for (my $row = 1; $row <= 6; $row++) {
	for (my $destination = 1; $destination <= 3; $destination++) {
		$code = <<"END_CODE";
        if (properties->row${row}_destination${destination}_select != row${row}_destination${destination}_select_prev) {
            reset = true;
        }
        row${row}_destination${destination}_select_prev = properties->row${row}_destination${destination}_select;
END_CODE
		chomp($code);
		push @routing_h_generated, $code;
	}
}

$code = <<"END_CODE";
        if (reset) {
            reset_counters();
        }
    }
END_CODE
push @routing_h_generated, $code;

open (MYFILE, ">$routing_h");
print MYFILE @routing_h_header;
foreach my $line (@routing_h_generated) {
	print MYFILE $line."\n";
}
print MYFILE @routing_h_footer;
close MYFILE;


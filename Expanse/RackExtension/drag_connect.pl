# Copyright 2016 Blamsoft, Inc.

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;
use XML::LibXML;
use Data::Dumper;

my $display_lua = "./display.lua";

if (-e $display_lua and  (stat($0))[9] <= (stat($display_lua))[9]) {
	print "Lua up to date\n";
	#exit 0;
}

print "Generating...\n";

my $space4 = "    ";
my $space8 = "        ";
my $space12 = "            ";
my $space16 = "                ";

############################################### routing.cpp

open (MYFILE, $display_lua);
my $header_done = false;
my $generated_section = false;
my @display_lua_header = ();
my @display_lua_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE_DRAG%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @display_lua_header, $line;
	}
	elsif (!$generated_section) {
		push @display_lua_footer, $line;
	}
	if ($line =~ /%GENERATE_DRAG%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @display_lua_generated = ();

push @display_lua_generated, "-- Drag to Destination";

my $file = './GUI/resources/scenegraphs/front.sg';
my $parser = XML::LibXML->new();
my $doc = $parser->parse_file($file);

my $x_pixel_ratio = 754/482.6;
my $y_pixel_ratio = 69/44.45;
my $x = 0;
my $y = 0;
my $id = "";
my %knobs = ();
my %displays = ();
sub traverse {
	my $root = shift;
	my $translation_x = 0;
	my $translation_y = 0;
	my $id_restore = $id;
	foreach my $node ($root->childNodes()) {
		if ($node->nodeName eq 'translation') {
    		my $distance = $node->getAttribute('distance');
			$distance =~ /([-+]?[0-9]*\.?[0-9]+) ([-+]?[0-9]*\.?[0-9]+) ([-+]?[0-9]*\.?[0-9]+)/;
			$translation_x = $1;
			$translation_y = $2;
			$x = $x + $translation_x;
			$y = $y + $translation_y;
		}
		if ($node->nodeName eq 'translationNode') {
    		my $sub_id = $node->getAttribute('id');
			if ($id_restore eq "") {
				$id = $sub_id;
			}
			else {
				$id = $id_restore . "_" . $sub_id;
			}
		}
		if ($node->nodeName eq 'scenegraph') {
    		my $file = $node->getAttribute('file');
			my $real_x = $x_pixel_ratio*$x;
			my $real_y = $y_pixel_ratio*$y;
			if ($file =~ /Knob.*sg/ 
			 or $file =~ /Wheel/ 
			 or $file =~ /LFO_Value_Display/ 
			 or $file =~ /Mod_Display/ 
			 or $file =~ /LFO_Display/ 
			 or $file =~ /Envelope_Display/
			 or $file =~ /Harmonics_Display/) {
				$id =~ s/root_gui_//;
				my $match = false;
				my $wheel = false;
				my $largest_knob = false;
				my $osc_select = false;
				my $fx_select = false;
				my $lfo_select = false;
				my $mod_env_select = false;
				my $amp_env_select = false;
				my $main_display_select = false;
				if ($id eq "Performance_Pitch_Wheel") {
					$id = "Pitch";
					$match = true;
					$wheel = true;
				}
				if ($id eq "Volume") {
					$id = "Amp";
					$match = true;
					$largest_knob = true;
				}
				if ($id eq "Waveform_Position") {
					$id = "Pos";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Waveform_Noise") {
					$id = "Noise Amt";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Mod_Mod_1_Selection") {
					$id = "Mod 1 Amt";
					$match = true;
					$osc_select= true;
				}
				if ($id eq "Mod_Mod_2_Selection") {
					$id = "Mod 2 Amt";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Mod_Mod_3_Selection") {
					$id = "Mod 3 Amt";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Mod_Mod_1_Amount") {
					$id = "Mod 1 Amt";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Mod_Mod_2_Amount") {
					$id = "Mod 2 Amt";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Mod_Mod_3_Amount") {
					$id = "Mod 3 Amt";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Tune_Fine") {
					$id = "Fine";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Tune_Semi") {
					$id = "Pitch";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Tune_Octave") {
					$id = "Pitch";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Unison_Blend") {
					$id = "Blend";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Unison_Detune") {
					$id = "Detune";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Unison_Spread") {
					$id = "Spread";
					$match = true;
					$osc_select = true;
				}
				if ($id eq "Pan_Osc_1_Pan") {
					$id = "OSC1 Pan";
					$match = true;
				}
				if ($id eq "Pan_Osc_2_Pan") {
					$id = "OSC2 Pan";
					$match = true;
				}
				if ($id eq "Pan_Osc_3_Pan") {
					$id = "OSC3 Pan";
					$match = true;
				}
				if ($id eq "Pan_Osc_4_Pan") {
					$id = "OSC4 Pan";
					$match = true;
				}
				if ($id eq "Volume_Mix_Osc_1_Mix") {
					$id = "OSC1 Level";
					$match = true;
				}
				if ($id eq "Volume_Mix_Osc_2_Mix") {
					$id = "OSC2 Level";
					$match = true;
				}
				if ($id eq "Volume_Mix_Osc_3_Mix") {
					$id = "OSC3 Level";
					$match = true;
				}
				if ($id eq "Volume_Mix_Osc_4_Mix") {
					$id = "OSC4 Level";
					$match = true;
				}
				if ($id eq "Filter_Mix_Osc_1_Mix") {
					$id = "OSC1 Filt Bal";
					$match = true;
				}
				if ($id eq "Filter_Mix_Osc_2_Mix") {
					$id = "OSC2 Filt Bal";
					$match = true;
				}
				if ($id eq "Filter_Mix_Osc_3_Mix") {
					$id = "OSC3 Filt Bal";
					$match = true;
				}
				if ($id eq "Filter_Mix_Osc_4_Mix") {
					$id = "OSC4 Filt Bal";
					$match = true;
				}
				if ($id eq "Filter_1_Knob_Cutoff") {
					$id = "Filt 1 Cutoff";
					$match = true;
				}
				if ($id eq "Filter_1_Knob_Resonance") {
					$id = "Filt 1 Res";
					$match = true;
				}
				if ($id eq "Filter_1_Knob_Env_Amount") {
					$id = "Filt 1 Env Amt";
					$match = true;
				}
				if ($id eq "Filter_2_Knob_Cutoff") {
					$id = "Filt 2 Cutoff";
					$match = true;
				}
				if ($id eq "Filter_2_Knob_Resonance") {
					$id = "Filt 2 Res";
					$match = true;
				}
				if ($id eq "Filter_2_Knob_Env_Amount") {
					$id = "Filt 2 Env Amt";
					$match = true;
				}
				if ($id eq "Effects_Knob_Param_1") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "Effects_Knob_Param_2") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "Effects_Knob_Param_3") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "Effects_Knob_Param_4") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "Effects_Knob_Param_5") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "Effects_Knob_Param_6") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "Effects_Knob_Param_7") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "Effects_Knob_Param_8") {
					$match = true;
					$fx_select = true;
				}
				if ($id eq "LFOs_Knob_Target_1") {
					$match = true;
					$lfo_select = true;
				}
				if ($id eq "LFOs_Knob_Target_2") {
					$match = true;
					$lfo_select = true;
				}
				if ($id eq "LFOs_Knob_Target_3") {
					$match = true;
					$lfo_select = true;
				}
				if ($id eq "LFOs_Knob_Target_4") {
					$match = true;
					$lfo_select = true;
				}
				if ($id eq "LFOs_Rate_Value") {
					$match = true;
					$lfo_select = true;
				}
				if ($id eq "LFOs_Sync_Value") {
					$match = true;
					$lfo_select = true;
				}
				if ($id eq "LFOs_LFO_Display") {
					$match = true;
					$lfo_select = true;
				}
				if ($id eq "Mod_Envelope_Envelope_Display") {
					$match = true;
					$mod_env_select = true;
				}
				if ($id eq "Amp_Envelope_Envelope_Display") {
					$match = true;
					$amp_env_select = true;
				}
				if ($id eq "Harmonics_Harmonics_Display") {
					$match = true;
					$main_display_select = true;
				}
				if ($id =~ /Mod_Matrix.*Amount/) {
					$id =~ /Mod_Matrix_Row_(\d)_Destination_(\d)_Amount/;
					$id = "Matrix $1 Amt $2";
					$match = true;
				}
				if ($match == true) {
    				print "    $id: $real_x, $real_y\n";
				}
				else {
					print "$id: $real_x, $real_y\n";
				}
				if ($osc_select) {
					for (my $osc = 1; $osc <= 4; $osc++) { 
						my $table = {};
						$table->{'osc'} = $osc;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						push @{$knobs{"OSC$osc $id"}}, $table;
					}
				}
				elsif ($mod_env_select) {
					my $table = {};
					if ($id eq "Mod_Envelope_Envelope_Display") {
						$table = {};
						$table->{'mod_env'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$table->{'y'} = $real_y;
						$id = "Mod Env 1 Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'mod_env'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "Mod Env 2 Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'mod_env'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "Mod Env 3 Rate";
						push @{$knobs{$id}}, $table;						
					}
				}
				elsif ($amp_env_select) {
					my $table = {};
					if ($id eq "Amp_Envelope_Envelope_Display") {
						$table = {};
						$table->{'amp_env'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$table->{'y'} = $real_y;
						$id = "Amp Env 1 Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'amp_env'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "Amp Env 2 Rate";
						push @{$knobs{$id}}, $table;						
					}
				}
				elsif ($main_display_select) {
					my $table = {};
					if ($id eq "Harmonics_Harmonics_Display") {
						$table = {};
						$table->{'main_display'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$table->{'y'} = $real_y;
						$id = "Seq Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'main_display'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "CC Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'main_display+osc'} = true;
						$table->{'main_display'} = 4;
						$table->{'osc'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "OSC1 EQ Offset";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'main_display+osc'} = true;
						$table->{'main_display'} = 4;
						$table->{'osc'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "OSC2 EQ Offset";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'main_display+osc'} = true;
						$table->{'main_display'} = 4;
						$table->{'osc'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "OSC3 EQ Offset";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'main_display+osc'} = true;
						$table->{'main_display'} = 4;
						$table->{'osc'} = 4;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 200;
						$table->{'height'} = 100;
						$id = "OSC4 EQ Offset";
						push @{$knobs{$id}}, $table;						
					}
				}
				elsif ($lfo_select) {
					my $table = {};
					if ($id eq "LFOs_Rate_Value" or $id eq "LFOs_Sync_Value") {
						$table = {};
						$table->{'lfo'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 20;
						$table->{'height'} = 10;
						$id = "LFO1 Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 20;
						$table->{'height'} = 10;
						$id = "LFO2 Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 20;
						$table->{'height'} = 10;
						$id = "LFO3 Rate";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "LFOs_LFO_Display") {
						$table = {};
						$table->{'lfo'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 100;
						$table->{'height'} = 70;
						$table->{'y'} = $real_y;
						$id = "LFO1 Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 100;
						$table->{'height'} = 70;
						$id = "LFO2 Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$table->{'width'} = 100;
						$table->{'height'} = 70;
						$id = "LFO3 Rate";
						push @{$knobs{$id}}, $table;						
					}
					if ($id eq "LFOs_Knob_Target_1") {
						$table = {};
						$table->{'lfo'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Pitch";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "OSC1 Pitch";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Filt 1 Cutoff";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "LFOs_Knob_Target_2") {
						$table = {};
						$table->{'lfo'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Cutoff";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "OSC1 Pos";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Filt 2 Cutoff";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "LFOs_Knob_Target_3") {
						$table = {};
						$table->{'lfo'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Amp";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "OSC2 Pitch";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "OSC1 Mod 1 Amt";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "LFOs_Knob_Target_4") {
						$table = {};
						$table->{'lfo'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Pan";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "OSC2 Pos";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'lfo'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "OSC2 Mod 1 Amt";
						push @{$knobs{$id}}, $table;
					}
				}
				elsif ($fx_select) {
					my $table = {};
					if ($id eq "Effects_Knob_Param_1") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp In Gain";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ Low Freq";
						push @{$knobs{$id}}, $table;
						#
						#
						#
						#
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Spread";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb Low Time";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "Effects_Knob_Param_2") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp Threshold";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ Mid Freq";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Dist Amt 1";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 4;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Phaser Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Left Time";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb Mid Time";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "Effects_Knob_Param_3") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp Knee";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ High Freq";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Dist Tone 1";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 4;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Phaser Freq";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Right Time";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb X-Over";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "Effects_Knob_Param_4") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp Ratio";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ Mid Q";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Dist Balance";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 4;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Phaser Feedback";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Feedback";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb Damping";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "Effects_Knob_Param_5") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp Attack";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ Low Gain";
						push @{$knobs{$id}}, $table;
						#
						#
						#
						#
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Tone";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb In Delay";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "Effects_Knob_Param_6") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp Release";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ Mid Gain";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Dist Amt 2";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 4;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Phaser Offset";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Mod Amt";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb Mod Amt";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "Effects_Knob_Param_7") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp Out Gain";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ High Gain";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Dist Tone 2";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 4;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Phaser Spread";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Mod Rate";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb Mod Rate";
						push @{$knobs{$id}}, $table;
					}
					if ($id eq "Effects_Knob_Param_8") {
						$table = {};
						$table->{'effect'} = 1;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Comp Mix";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 2;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "EQ Mix";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 3;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Dist Mix";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 4;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Phaser Mix";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 5;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Delay Mix";
						push @{$knobs{$id}}, $table;
						$table = {};
						$table->{'effect'} = 6;
						$table->{'x'} = $real_x;
						$table->{'y'} = $real_y;
						$id = "Reverb Mix";
						push @{$knobs{$id}}, $table;
					}
				}
				else {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = $real_y;
					if ($id =~ /Matrix/) {
						$table->{'width'} = 10;
						$table->{'height'} = 10;
					}
					if ($wheel) {
						$table->{'width'} = 20;
						$table->{'height'} = 60;
					}
					if ($largest_knob) {
						$table->{'width'} = 30;
						$table->{'height'} = 30;
					}
					push @{$knobs{$id}}, $table;
				}
			}
			if ($file =~ /Mod_Matrix_Drag_Display/) {
				$id =~ s/root_gui_//;
    			#print "$id: $real_x, $real_y\n";
				$displays{$id}{'x'} = $real_x;
				$displays{$id}{'y'} = $real_y;
			}
		}
		traverse($node);		
	}
	$id = $id_restore;
	$x = $x - $translation_x;
	$y = $y - $translation_y;
}

traverse($doc->documentElement());

my @destinations = ();
push @destinations, "                                        Off";
push @destinations, "Pitch";
push @destinations, "Fine";
push @destinations, "Cutoff";
push @destinations, "Res";
push @destinations, "Amp";
push @destinations, "Pan";
push @destinations, "Filt 1 Cutoff";
push @destinations, "Filt 1 Res";
push @destinations, "Filt 1 Env Amt";
push @destinations, "Filt 2 Cutoff";
push @destinations, "Filt 2 Res";
push @destinations, "Filt 2 Env Amt";
push @destinations, "OSC1 Pitch";
push @destinations, "OSC1 Fine";
push @destinations, "OSC1 Pos";
push @destinations, "OSC1 Noise Amt";
push @destinations, "OSC1 Mod 1 Amt";
push @destinations, "OSC1 Mod 2 Amt";
push @destinations, "OSC1 Mod 3 Amt";
push @destinations, "OSC1 Detune";
push @destinations, "OSC1 Spread";
push @destinations, "OSC1 Blend";
push @destinations, "OSC1 Pan";
push @destinations, "OSC1 Level";
push @destinations, "OSC1 Filt Bal";
push @destinations, "OSC2 Pitch";
push @destinations, "OSC2 Fine";
push @destinations, "OSC2 Pos";
push @destinations, "OSC2 Noise Amt";
push @destinations, "OSC2 Mod 1 Amt";
push @destinations, "OSC2 Mod 2 Amt";
push @destinations, "OSC2 Mod 3 Amt";
push @destinations, "OSC2 Detune";
push @destinations, "OSC2 Spread";
push @destinations, "OSC2 Blend";
push @destinations, "OSC2 Pan";
push @destinations, "OSC2 Level";
push @destinations, "OSC2 Filt Bal";
push @destinations, "OSC3 Pitch";
push @destinations, "OSC3 Fine";
push @destinations, "OSC3 Pos";
push @destinations, "OSC3 Noise Amt";
push @destinations, "OSC3 Mod 1 Amt";
push @destinations, "OSC3 Mod 2 Amt";
push @destinations, "OSC3 Mod 3 Amt";
push @destinations, "OSC3 Detune";
push @destinations, "OSC3 Spread";
push @destinations, "OSC3 Blend";
push @destinations, "OSC3 Pan";
push @destinations, "OSC3 Level";
push @destinations, "OSC3 Filt Bal";
push @destinations, "OSC4 Pitch";
push @destinations, "OSC4 Fine";
push @destinations, "OSC4 Pos";
push @destinations, "OSC4 Noise Amt";
push @destinations, "OSC4 Mod 1 Amt";
push @destinations, "OSC4 Mod 2 Amt";
push @destinations, "OSC4 Mod 3 Amt";
push @destinations, "OSC4 Detune";
push @destinations, "OSC4 Spread";
push @destinations, "OSC4 Blend";
push @destinations, "OSC4 Pan";
push @destinations, "OSC4 Level";
push @destinations, "OSC4 Filt Bal";
push @destinations, "LFO1 Rate";
push @destinations, "LFO2 Rate";
push @destinations, "LFO3 Rate";
push @destinations, "Mod Env 1 Rate";
push @destinations, "Mod Env 2 Rate";
push @destinations, "Mod Env 3 Rate";
push @destinations, "Amp Env 1 Rate";
push @destinations, "Amp Env 2 Rate";
push @destinations, "Seq Rate";
push @destinations, "CC Rate";
push @destinations, "Comp In Gain";
push @destinations, "Comp Threshold";
push @destinations, "Comp Knee";
push @destinations, "Comp Ratio";
push @destinations, "Comp Attack";
push @destinations, "Comp Release";
push @destinations, "Comp Out Gain";
push @destinations, "Comp Mix";
push @destinations, "EQ Low Freq";
push @destinations, "EQ Low Gain";
push @destinations, "EQ Mid Freq";
push @destinations, "EQ Mid Q";
push @destinations, "EQ Mid Gain";
push @destinations, "EQ High Freq";
push @destinations, "EQ High Gain";
push @destinations, "EQ Mix";
push @destinations, "Dist Amt 1";
push @destinations, "Dist Tone 1";
push @destinations, "Dist Amt 2";
push @destinations, "Dist Tone 2";
push @destinations, "Dist Balance";
push @destinations, "Dist Mix";
push @destinations, "Phaser Rate";
push @destinations, "Phaser Freq";
push @destinations, "Phaser Feedback";
push @destinations, "Phaser Offset";
push @destinations, "Phaser Spread";
push @destinations, "Phaser Mix";
push @destinations, "Delay Left Time";
push @destinations, "Delay Right Time";
push @destinations, "Delay Feedback";
push @destinations, "Delay Tone";
push @destinations, "Delay Spread";
push @destinations, "Delay Mod Amt";
push @destinations, "Delay Mod Rate";
push @destinations, "Delay Mix";
push @destinations, "Reverb Low Time";
push @destinations, "Reverb Mid Time";
push @destinations, "Reverb X-Over";
push @destinations, "Reverb Damping";
push @destinations, "Reverb In Delay";
push @destinations, "Reverb Mod Amt";
push @destinations, "Reverb Mod Rate";
push @destinations, "Reverb Mix";
push @destinations, "Matrix 1 Amt 1";
push @destinations, "Matrix 1 Amt 2";
push @destinations, "Matrix 1 Amt 3";
push @destinations, "Matrix 2 Amt 1";
push @destinations, "Matrix 2 Amt 2";
push @destinations, "Matrix 2 Amt 3";
push @destinations, "Matrix 3 Amt 1";
push @destinations, "Matrix 3 Amt 2";
push @destinations, "Matrix 3 Amt 3";
push @destinations, "Matrix 4 Amt 1";
push @destinations, "Matrix 4 Amt 2";
push @destinations, "Matrix 4 Amt 3";
push @destinations, "Matrix 5 Amt 1";
push @destinations, "Matrix 5 Amt 2";
push @destinations, "Matrix 5 Amt 3";
push @destinations, "Matrix 6 Amt 1";
push @destinations, "Matrix 6 Amt 2";
push @destinations, "Matrix 6 Amt 3";
push @destinations, "CV Out 1";
push @destinations, "CV Out 2";
push @destinations, "CV Out 3";
push @destinations, "OSC1 EQ Offset";
push @destinations, "OSC1 EQ Depth";
push @destinations, "OSC2 EQ Offset";
push @destinations, "OSC2 EQ Depth";
push @destinations, "OSC3 EQ Offset";
push @destinations, "OSC3 EQ Depth";
push @destinations, "OSC4 EQ Offset";
push @destinations, "OSC4 EQ Depth";

my @display_keys = sort keys %displays;
for my $display (@display_keys) {
	my $i = 0;
	$display =~ /Mod_Matrix_Row_(\d)_Destination_(\d)_Drag/;
	my $row = $1;
	my $dest = $2;
	print "row: $row, dest: $dest\n";
	my $code = <<"END_CODE";

function display_row_${row}_destination_${dest}_drag(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
    -- Arrow
    local vertices = {
        {x=math.floor(width/2)+0.5+0, y=0.4*height-4},
        {x=math.floor(width/2)+0.5+3.5, y=0.4*height},
        {x=math.floor(width/2)+0.5-3.5, y=0.4*height},
    }
	if (property_values[row_${row}_destination_${dest}_drag_offsets.drag_select_row_offset] == $row and property_values[row_${row}_destination_${dest}_drag_offsets.drag_select_dest_offset] == $dest) then
    	jbox_display.draw_line({x=math.floor(width/2)+0.5, y=0.4*height}, {x=math.floor(width/2)+0.5, y=0.8*height}, blue)
    	jbox_display.draw_polygon(vertices, blue)
	else
		local gray = {r=80, g=80, b=80}
    	jbox_display.draw_line({x=math.floor(width/2)+0.5, y=0.4*height}, {x=math.floor(width/2)+0.5, y=0.8*height}, gray)
		jbox_display.draw_polygon(vertices, gray)
	end
end

function recognize_gesture_row_${row}_destination_${dest}_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_row_${row}_destination_${dest}_drag",
			on_release = "release_row_${row}_destination_${dest}_drag",
        }
    }
    return gesture_definition
end

function release_row_${row}_destination_${dest}_drag(property_values, display_properties, gesture_info, custom_data)
	local changes = {}
    changes[row_${row}_destination_${dest}_drag_offsets.drag_select_row_offset] = 0
	changes[row_${row}_destination_${dest}_drag_offsets.drag_select_dest_offset] = 0
    local undo_string = string.format("Row ${row} Destination ${dest} Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function update_row_${row}_destination_${dest}_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + $displays{$display}{'x'} - 12/2
    local new_y = gesture_info.current_point.y - $displays{$display}{'y'} - 14/2
    local destination = 0
END_CODE
	push @display_lua_generated, $code;
	for my $destination (@destinations) {
		if ($knobs{$destination}) {
			for my $coordinates (@{$knobs{$destination}}) {
				my $width = 20;
				my $height = 20;
				if ($coordinates->{'width'}) {
					$width = $coordinates->{'width'};
					$height = $coordinates->{'height'};
				}
				#print "$destination: $i\n";
				if ($coordinates->{'main_display+osc'}) {
					$code = <<"END_CODE";
	if (property_values[row_${row}_destination_${dest}_drag_offsets.main_display_select_offset]+1 == $coordinates->{'main_display'}) then
		if (property_values[row_${row}_destination_${dest}_drag_offsets.osc_select_offset]+1 == $coordinates->{'osc'}) then
			if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
				if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
					-- $destination
					destination = $i
				end
			end
		end
	end
END_CODE
				}
				elsif ($coordinates->{'osc'}) {
					$code = <<"END_CODE";
	if (property_values[row_${row}_destination_${dest}_drag_offsets.osc_select_offset]+1 == $coordinates->{'osc'}) then
		if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
			if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
				-- $destination
				destination = $i
			end
		end
	end
END_CODE
				}
				elsif ($coordinates->{'mod_env'}) {
					$code = <<"END_CODE";
	if (property_values[row_${row}_destination_${dest}_drag_offsets.mod_env_select_offset]+1 == $coordinates->{'mod_env'}) then
		if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
			if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
				-- $destination
				destination = $i
			end
		end
	end
END_CODE
				}
				elsif ($coordinates->{'amp_env'}) {
					$code = <<"END_CODE";
	if (property_values[row_${row}_destination_${dest}_drag_offsets.amp_env_select_offset]+1 == $coordinates->{'amp_env'}) then
		if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
			if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
				-- $destination
				destination = $i
			end
		end
	end
END_CODE
				}
				elsif ($coordinates->{'main_display'}) {
					$code = <<"END_CODE";
	if (property_values[row_${row}_destination_${dest}_drag_offsets.main_display_select_offset]+1 == $coordinates->{'main_display'}) then
		if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
			if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
				-- $destination
				destination = $i
			end
		end
	end
END_CODE
				}
				elsif ($coordinates->{'lfo'}) {
					$code = <<"END_CODE";
	if (property_values[row_${row}_destination_${dest}_drag_offsets.lfo_select_offset]+1 == $coordinates->{'lfo'}) then
		if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
			if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
				-- $destination
				destination = $i
			end
		end
	end
END_CODE
				}
				elsif ($coordinates->{'effect'}) {
					$code = <<"END_CODE";
	if (property_values[row_${row}_destination_${dest}_drag_offsets.effects_select_offset]+1 == $coordinates->{'effect'}) then
		if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
			if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
				-- $destination
				destination = $i
			end
		end
	end
END_CODE
				}
				else {
					$code = <<"END_CODE";
	if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
        if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
			-- $destination
            destination = $i
        end
    end
END_CODE
				}
				push @display_lua_generated, $code;
			}
		}
		$i++;
	}
	$code = <<"END_CODE";
	local changes = {}
    changes[row_${row}_destination_${dest}_drag_offsets.drag_select_row_offset] = $row
	changes[row_${row}_destination_${dest}_drag_offsets.drag_select_dest_offset] = $dest
	changes[row_${row}_destination_${dest}_drag_offsets.row${row}_destination${dest}_select_offset] = destination
    local undo_string = string.format("Row ${row} Destination ${dest} Selection")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end
END_CODE
	push @display_lua_generated, $code;
}

#print Dumper(%knobs);
#print Dumper(%displays);

open (MYFILE, ">$display_lua");
print MYFILE @display_lua_header;
foreach my $line (@display_lua_generated) {
	print MYFILE $line."\n";
}
print MYFILE @display_lua_footer;
close MYFILE;

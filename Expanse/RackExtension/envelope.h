#define BATCH_SIZE 64
#define SPECTRUM_SIZE 2048

#define ID_MOD1 0
#define ID_MOD2 1
#define ID_MOD3 2
#define ID_AMP1 3
#define ID_AMP2 4
#define ID_OSC1 5
#define ID_OSC2 6
#define ID_OSC3 7
#define ID_OSC4 8

#define ENV_PROPERTIES_DIVIDER 4

class envelope_t {
private:
	// data
    int num_draw_points;
    TJBox_Float32 draw_x[100];
    TJBox_Float32 draw_y[100];
    TJBox_Float32 draw_curve[100];
    my_rand_t *my_rand;
	int id;
	int waveform_counter;
	int properties_counter;
	TJBox_Float32 output;
	TJBox_Float32 output_filtered;
	TJBox_Float32 iir_new_amount;
	TJBox_Float32 waveform;
	TJBox_Float32 time_values[100];
	int stage_number;
	TJBox_Float32 now;
	TJBox_Float32 stage_fraction;
	TJBox_Float32 curve_prev;
	TJBox_Float32 exp_c_prev;
	TJBox_Float32 exp_neg_c_prev;
	TJBox_Float32 start_time_prev;
	TJBox_Float32 exp_opt;
	bool held_prev;
	TJBox_Float32 my_init_level;
	TJBox_Float32 next_init_level;
	TJBox_Float32 now_prev;
	TJBox_Float32 my_sustain_level;
	TJBox_Float32 incr_mod_value;
    bool incr_mod_connected;
	// properties
    TJBox_Float32 properties_level_0;
    TJBox_Float32 properties_level_1;
    TJBox_Float32 properties_level_2;
    TJBox_Float32 properties_level_3;
    TJBox_Float32 properties_level_4;
    TJBox_Float32 properties_time_1_value;
    TJBox_Float32 properties_time_2_value;
    TJBox_Float32 properties_time_3_value;
    TJBox_Float32 properties_time_4_value;
    int properties_time_1_synced;
    int properties_time_2_synced;
    int properties_time_3_synced;
    int properties_time_4_synced;
    TJBox_Float32 properties_curve_1_value;
    TJBox_Float32 properties_curve_2_value;
    TJBox_Float32 properties_curve_3_value;
    TJBox_Float32 properties_curve_4_value;
    int properties_sustain_stage_value;
    int properties_end_stage_value;
    int properties_time_mode;
    int properties_loop_mode;
    int properties_loop_sync;
    int properties_loop_start;
    int properties_loop_end;
    int properties_mode;
    int properties_draw_time_synced;
    TJBox_Float32 properties_draw_time_value;
	int mod_env1_mode_prev;
	int mod_env2_mode_prev;
	int mod_env3_mode_prev;
	int amp_env1_mode_prev;
	int amp_env2_mode_prev;
	// functions
	void check_mode_change(void);
	void refresh_properties(void);
	void refresh_incr_mod(int voice);
	TJBox_Float32 get_time_synced(int time_synced);
	TJBox_Float32 get_loop_time(int setting);
	TJBox_Float32 start_time_lookup(void);
	TJBox_Float32 start_time_lookup(int stage);
	TJBox_Float32 end_time_lookup(void);
	TJBox_Float32 end_time_lookup(int stage);
	int stage_lookup(void);
	TJBox_Float32 start_level_lookup(int stage);
	TJBox_Float32 finish_level_lookup(int stage);
	TJBox_Float32 waveform_lookup(TJBox_Float32 sustain_level=-1, TJBox_Float32 init_level=-1);
	void get_time_values(void);
	void unpack_curves(const char *curves);
	void unpack_times_synced(const char *times_synced);
	void unpack_settings(const char *settings);
    void unpack_points(const char *points);
	// GUI Interface
	class data_t const *const properties;
	class routing_t *const routing;
public:
	// data
	int phase;
	// Public Interface
	void reset(void);
    void reset_random(void);
	envelope_t(data_t const *const properties_init, routing_t *const routing_init, int id);
	TJBox_Float32 tick(bool held, int ext_divider, int waveform_divider, int voice);
};

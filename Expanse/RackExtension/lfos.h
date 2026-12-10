#define LFO_UPDATE_DIVIDER 64

class lfos_t {
private:
	// data
    my_rand_t *my_rand;
    int update_counter;
    lag_t *lag[NUM_VOICES][3];
	TJBox_Float32 lfo_1_sample[NUM_VOICES];
	TJBox_Float32 lfo_2_sample[NUM_VOICES];
    TJBox_Float32 lfo_3_sample[NUM_VOICES];
	bool lfo_1_calculated[NUM_VOICES];
	bool lfo_2_calculated[NUM_VOICES];
    bool lfo_3_calculated[NUM_VOICES];
	float4x32 my_x[NUM_VOICES];
    float4x32 fader[NUM_VOICES];
    TJBox_Float32 mod_value[NUM_VOICES][3];
    bool mod_connected[3];
	// functions
	TJBox_Float32 triangle_sample(TJBox_Float32 duty, TJBox_Float32 x);
	TJBox_Float32 sawtooth_sample(TJBox_Float32 x);
	TJBox_Float32 pwm_sample(TJBox_Float32 duty, TJBox_Float32 x);
    TJBox_Float32 waveform_sample_calc(int voice, int lfo_num);
    TJBox_Float32 raw_waveform_interp(int pos, TJBox_Float32 index);
    // GUI Interface
	class data_t const *const properties;
    class outputs_t *const outputs;
public:
	// data
    TJBox_Float32 *raw_waveforms;
	// Public Interface
    class routing_t *routing;
    void display_raw_waveform(int pos);
    TJBox_Float32 waveform_sample(int voice, int lfo_num);
	void key_reset(int voice);
	void waveform_tick(int cur_voice);
	void reset(void);
	lfos_t(data_t const *const properties_init, outputs_t *const outputs_init);
};



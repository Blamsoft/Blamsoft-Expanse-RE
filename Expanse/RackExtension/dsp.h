#define BATCH_SIZE 64
#define NUM_VOICES 12
#define NUM_MIDI_NOTES 128
#define INTERNAL_SAMPLE_RATE 44100
#define NUM_MOD_MATRIX_ROWS 6
#define KNOB_AT_ZERO 2e-3
#define PI 3.14159265358979323846f

#define my_floor(a) (((a) < 0) ? ((int)(a) - 1) : ((int)(a)))

inline TJBox_Float32 clip(TJBox_Float32 num) {
    num = (num < 0) ? 0 : num;
    num = (num > 1) ? 1 : num;
    return num;
}

inline TJBox_Float32 clip_bi(TJBox_Float32 num) {
    num = (num < -1) ? -1 : num;
    num = (num > +1) ? +1 : num;
    return num;
}

//#ifndef atanh
//inline TJBox_Float32 atanh(TJBox_Float32 x) {
//   return (log(1+x) - log(1-x))/2;
//}
//#endif

class my_rand_t {
private:
    int waveform;
public:
    my_rand_t(void) {
        waveform = 0;
    }
    inline void seed(int seed) {
        waveform = 1234567*seed*seed*seed;
    }
    inline void reset(void) {
        waveform = 0;
    }
    inline TJBox_Float32 tick(void) {
        waveform += 12345;
        waveform *= 1103515245;
        return 0.5f + 0.5f*waveform/2147483647.0f;
    }
};

class noise_t {
private:
    int waveform;
public:
    noise_t(void) {
        waveform = rand() % 2147483647;
    }
    inline TJBox_Float32 tick(void) {
        waveform += 12345;
        waveform *= 1103515245;
        return waveform/2147483647.0f;
    }
};

class lag_t {
private:
    TJBox_Float32 a, output, lag_time_prev;
    int system_sample_rate_prev;
public:
    
    lag_t(void) {
        a = 0.999f;
        output = 0.0;
        lag_time_prev = -1.0f;
        system_sample_rate_prev = 0;
    }
    
    inline TJBox_Float32 tick(int system_sample_rate, int divider, TJBox_Float32 lag_time, TJBox_Float32 input) {
        if (lag_time != lag_time_prev || system_sample_rate != system_sample_rate_prev) {
            a = exp(-1.0f*divider/(system_sample_rate*lag_time));
            lag_time_prev = lag_time;
            system_sample_rate_prev = system_sample_rate;
        }
        output = a*output + (1.0f - a)*input;
        return output;
    }
    
    inline TJBox_Float32 tick_a(TJBox_Float32 my_a, TJBox_Float32 input) {
        output = my_a*output + (1.0f - my_a)*input;
        return output;
    }
    
    inline void reset(void) {
        output = 0.0;
    }
};

class random_walk_t {
private:
    TJBox_Float32 counter;
    TJBox_Float32 waveform;
    lag_t *smoother;
    my_rand_t *my_rand;
public:
    random_walk_t(int seed) {
        waveform = 2.0f*seed-3.0f;
        counter = 0.0;
        smoother = new lag_t();
        my_rand = new my_rand_t();
        my_rand->seed(seed);
    }
    
    inline TJBox_Float32 tick(int system_sample_rate, TJBox_Float32 freq) {
        TJBox_Float32 P = system_sample_rate/freq;
        if (counter > P) {
            counter -= P;
            int rand_int = (int)(1000*my_rand->tick());
            waveform += rand_int%3 - 1;
        }
        if (waveform > 10) {
            waveform = 10;
        }
        else if (waveform < -10) {
            waveform = -10;
        }
        counter += 1.0f;
        return smoother->tick_a(1.0f - 0.05f*(44100.0f/system_sample_rate), waveform);
    }
    
    void reset(int seed) {
        my_rand->seed(seed);
        waveform = 0;
    }
};

typedef struct note {
    int midi_num;
    int velocity;
    bool is_on;
    struct note *next;
    struct note *prev;
} note_t;

typedef struct note_change {
    bool change;
    int velocity;
    int start_index;
} note_change_t;

class dsp_t {
private:
    // data
    TJBox_Float32 double_click_snapshot_prev;
    TJBox_Float32 double_click_timer_timer;
    class note_seq_t *note_sequencer;
    class cc_seq_t *cc_sequencer;
    class effects_t *effects;
    class circular_buffer_t *in_samples;
    class circular_buffer_t *out_samples;
    class circular_buffer_t *ext_in_samples;
    class circular_buffer_t *ext_re_samples;
    class circular_buffer_t *sidechain_in_samples;
    class circular_buffer_t *sidechain_re_samples;
    class resample_t *resampler;
	int my_counter;
    int display_voice_prev;
    note_change_t note_on_array[NUM_MIDI_NOTES];
    note_change_t note_off_array[NUM_MIDI_NOTES];
    bool note_changed;
    note_t *head;
    note_t *tail;
    note_t note_list[NUM_MIDI_NOTES];
    int cur_voice;
    class voice_t *voices[NUM_VOICES];
    int routing_velocity[NUM_VOICES];
    TJBox_Float32 routing_random[NUM_VOICES][NUM_MOD_MATRIX_ROWS];
    TJBox_Float32 routing_note_number[NUM_VOICES];
    class wavetables_t *wavetables;
    class lfos_t *lfos;
    // previous
    int table_size_prev;
    int osc_select_prev;
    int osc1_mod1_amount_prev;
    int osc1_mod2_amount_prev;
    int osc1_mod3_amount_prev;
    int osc2_mod1_amount_prev;
    int osc2_mod2_amount_prev;
    int osc2_mod3_amount_prev;
    int osc3_mod1_amount_prev;
    int osc3_mod2_amount_prev;
    int osc3_mod3_amount_prev;
    int osc4_mod1_amount_prev;
    int osc4_mod2_amount_prev;
    int osc4_mod3_amount_prev;
    int osc1_wavetable_position_prev;
    int osc2_wavetable_position_prev;
    int osc3_wavetable_position_prev;
    int osc4_wavetable_position_prev;
    // gate/note
    class PolyCV_receiver_t *polycv_receiver;
    bool polygate_valid_prev;
    bool polynote_valid_prev;
    TJBox_Float32 gate_value_prev;
    int cv_midi_num_prev;
    // functions
    static double period_estimation(TJBox_Float32 *samples, int chunk_size, int num_channels, int min, int max, bool use_max, bool use_slope);
    void update_current_display_waveform(int my_voice);
    void note_change(int midi_num, int velocity);
    void process_notes(int index);
    void process_gate_note(void);
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// Public Interface
    class routing_t *routing;
	dsp_t(data_t const *const properties_init, outputs_t *const outputs_init);
	void reset(void);
	void init(dsp_t const *const prev);
	void process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size);
	void note(int startIndex, int midiNum, int velocity);
	void transport(TJBox_Float32 play_position);
	static void *create_native_object(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount);
    void wavetable_select_change(void);
    void osc1_native_object_change(void);
    void osc2_native_object_change(void);
    void osc3_native_object_change(void);
    void osc4_native_object_change(void);
    void env_morph_select_change(void);
    void mod_env12_native_object_change(void);
    void mod_env23_native_object_change(void);
    void mod_env123_native_object_change(void);
    void amp_env12_native_object_change(void);
    void lfo_native_object_change(void);
    void lfo_waveform_change(void);
    void osc1_waveform_change(void);
    void osc2_waveform_change(void);
    void osc3_waveform_change(void);
    void osc4_waveform_change(void);
    void osc1_mod_select_change(void);
    void osc2_mod_select_change(void);
    void osc3_mod_select_change(void);
    void osc4_mod_select_change(void);
    void osc1_harmonics_change(void);
    void osc2_harmonics_change(void);
    void osc3_harmonics_change(void);
    void osc4_harmonics_change(void);
    void osc1_eq_draw_points_change(void);
    void osc2_eq_draw_points_change(void);
    void osc3_eq_draw_points_change(void);
    void osc4_eq_draw_points_change(void);
    void osc1_eq_dirty(void);
    void osc2_eq_dirty(void);
    void osc3_eq_dirty(void);
    void osc4_eq_dirty(void);
    void note_seq_string_change(void);
    void cc_seq_string_change(void);
};

// code.google.com/p/fastapprox/source/browse/trunk/fastapprox
static inline float fastpow2(float p) {
    float offset = (p < 0) ? 1.0f : 0.0f;
    float clipp = (p < -126) ? -126.0f : p;
    int w = (int)clipp;
    float z = clipp - w + offset;
    union { unsigned int i; float f; } v = { (unsigned int) ( (1 << 23) * (clipp + 121.2740575f + 27.7280233f / (4.84252568f - z) - 1.49012907f * z) ) };
    return v.f;
}

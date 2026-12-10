#define NUM_STEPS 16
#define PEND_STATE_GO_FORWARD 0
#define PEND_STATE_GO_REVERSE 1
#define PEND_STATE_WAIT_FORWARD 2
#define PEND_STATE_WAIT_REVERSE 3

class cc_seq_t {
private:
    // data
    int step[NUM_VOICES];
    int swing_state[NUM_VOICES];
    int pend_state[NUM_VOICES];
    TJBox_Float32 x_prev[NUM_VOICES];
    int cc_seq_mode_prev[NUM_VOICES];
    int step_counter[NUM_VOICES];
    lag_t *lag[NUM_VOICES][2];
    TJBox_Float32 cc1[NUM_STEPS];
    TJBox_Float32 cc2[NUM_STEPS];
    // GUI Interface
    class data_t const *const properties;
    class routing_t *const routing;
    class outputs_t *const outputs;
public:
    // Public Interface
    my_rand_t *my_rand;
    cc_seq_t(data_t const *const properties_init, routing_t *const routing_init, outputs_t *const outputs_init);
    void tick(voice_t **voices);
    void change_step(int voice);
    void unpack_strings(void);
    void reset(int voice);
    void reinitialize(void);
};

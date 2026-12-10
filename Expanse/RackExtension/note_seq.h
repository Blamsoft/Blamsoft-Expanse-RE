#define NUM_STEPS 16
#define PEND_STATE_GO_FORWARD 0
#define PEND_STATE_GO_REVERSE 1
#define PEND_STATE_WAIT_FORWARD 2
#define PEND_STATE_WAIT_REVERSE 3
#define SHOT_STATE_GO 0
#define SHOT_STATE_WILL_END 1
#define SHOT_STATE_ENDED 2

class note_seq_t {
private:
    // data
    int step;
    int swing_state;
    int shot_state;
    int step_counter;
    int pend_state;
    TJBox_Float32 x_prev;
    int note_seq_mode_prev;
    int midi_num_offsets[NUM_STEPS];
    TJBox_Float32 gates[NUM_STEPS];
    int velocities[NUM_STEPS];
    // GUI Interface
    class data_t const *const properties;
    class routing_t *const routing;
    class outputs_t *const outputs;
public:
    // Public Interface
    my_rand_t *my_rand;
    note_seq_t(data_t const *const properties_init, routing_t *const routing_init, outputs_t *const outputs_init);
    void tick(voice_t **voices);
    int change_step(void);
    void unpack_strings(void);
    void reset(void);
    void reinitialize(void);
};

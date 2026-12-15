//
//  main.cpp
//  Resampler
//
//  Created by Andrew John Best on 4/8/16.
//  Copyright © 2016 Blamsoft, Inc. Released under the MIT License (see LICENSE).
//

#include <iostream>
#include <math.h>
#include "JukeboxTypes.h"
#include "simd.h"
#include "circular.h"
#include "oversample.h"

#define SYSTEM_SAMPLE_RATE 48000

int main(int argc, const char * argv[]) {
    resample_t *resampler = new resample_t();
    circular_buffer_t *in_samples = new circular_buffer_t();
    circular_buffer_t *up_samples = new circular_buffer_t();
    circular_buffer_t *out_samples = new circular_buffer_t();
    
    printf("Resampler!\n");
    
    int size = SYSTEM_SAMPLE_RATE/100;
    float *input = new float[size];
    
    // Create the input sinusoid
    for (int i = 0; i < size; i++) {
        float t = (float)i/SYSTEM_SAMPLE_RATE;
        input[i] = 1.0f*sin(2000*2*PI*t);
    }
    
    // Write output
    FILE *f = fopen("output.txt", "w");
    if (f == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    
    fprintf(f, "output.txt\n");
    for (int i = 0; i < size; i++) {
        float4x32 input_vec = {input[i], input[i], input[i], input[i]};
        in_samples->pushSample(input_vec);
        resampler->upsample(in_samples, up_samples, 8);
        while (up_samples->offset() > 0) {
            resampler->downsample(up_samples, out_samples, 8);
            //float4x32 output_vec = up_samples->popSample();
            //fprintf(f, "%.9e\n", output_vec[0]);
        }
        float4x32 output_vec = out_samples->popSample();
        fprintf(f, "%.9e\n", output_vec[0]);
    }
    
    fclose(f);
    
    size = 1*SYSTEM_SAMPLE_RATE/100;
    float *test_output = new float[size];
    
    // Create the ideal output
    for (int i = 0; i < size; i++) {
        float t = (float)i/SYSTEM_SAMPLE_RATE;
        test_output[i] = 1.0f*sin(2000*2*PI*t);
    }
    
    f = fopen("ideal.txt", "w");
    if (f == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    
    in_samples->clear();
    out_samples->clear();
    
    fprintf(f, "ideal.txt\n");
    for (int i = 0; i < size; i++) {
        float4x32 ideal_vec = {test_output[i], test_output[i], test_output[i], test_output[i]};
        in_samples->pushSample(ideal_vec);
        resampler->test(in_samples, out_samples);
        while (out_samples->offset() > 0) {
            float4x32 output_vec = out_samples->popSample();
            fprintf(f, "%.9e\n", output_vec[0]);
        }
    }
    
    fclose(f);
    
    return 0;
}

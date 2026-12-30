/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * INFERENCE ENGINE                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include "../include/INCLUDES.c"
#include "../include/inference.h"

#define MODEL_SZ 256
#define DATASET_MAX_SZ 65536
#define SOURCE_DATASET_MAX_SZ 65536



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * MODEL STRUCT                                                                                    *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

typedef struct {
    float b;
    float value;
} Node;


// structure: 80 input nodes -> 16 hidden nodes -> 1 output node
typedef struct {
    Node hidden[16];
    float w1[16][80]; // input to hidden connections
    Node output;
    float w2[16]; // hidden to output connections
} Model;
Model model;




/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * TRAIN MODEL                                                                                     *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */


float UseModel(float input[80])
{
    // 1. load input[]
    //NormalizeInput(); // NOTE: normalized input is expected.

    // 2. forward pass

        // input -> hidden
    for (int nodeID = 0; nodeID < 16; nodeID++)
    {
        float sum = model.hidden[nodeID].b;
        for (int i = 0; i < 80; i++)
            sum += input[i] * model.w1[nodeID][i];
        model.hidden[nodeID].value = sum;
    }

        // hidden -> output
    float sum = model.output.b;
    for (int i = 0; i < 16; i++)
        sum += model.hidden[i].value * model.w2[i];
    model.output.value = sum;

    // 3. final output

    float finalOutput = model.output.value;
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * IMPORT WEIGHTS                                                                                  *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

void ImportWeights(char* filename)
{
    FILE *fp;

    // Read structure from file
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return;
    }
    fread(&model, sizeof(Model), 1, fp);
    fclose(fp);
}

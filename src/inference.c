/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * INFERENCE ENGINE                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include "../include/INCLUDES.c"

#define MODEL_SZ 256
#define DATASET_MAX_SZ 65536
#define SOURCE_DATASET_MAX_SZ 65536


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * CONVERT WORDS TO TOKEN IDs AND VICE-VERSA                                                       *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

typedef unsigned _BitInt(12) HashID;
HashID dataset[DATASET_MAX_SZ];
long datasetDepth = 0;


int CharInToken(char c)
{
    return (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') || 
            c == '!' || c == '?';
}


void SetWordTo0(char word[], int len)
{
    for (int i = 0; i < len; i++)
        word[i] = 0;
}


HashID HashTokenID(char word[8])
{
    // This hash is very simple, but it does work for BahawiSLM tokens
    // if the words stop working, consider changing `HashID` to `uint16_t`:
    HashID out = 0; 
    for (int i = 0; i < 8; i++)
        out = (HashID)(out * 31 + word[i]);
    return out;
}

 // WARNING: HashTokenID generates big numbers, so model computes small numbers instead
 // TO EVENTUALLY CONVERT BACK TO WORDS; MULTIPLY RESULT BY 4095 FIRST
#define TOKEN_COMPUTED_SCALE 4095.0f

// input too big! tokens used will be smaller.
void NormalizeInput(void)
{
    for (int i = 0; i < 80; i++)
        input[i] /= TOKEN_COMPUTED_SCALE;
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * TRAIN MODEL                                                                                     *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

typedef struct {
    float b;
    float value;
} Node;


// structure: 80 input nodes -> 16 hidden nodes -> 1 output node
float input[80];
typedef struct {
    Node hidden[16];
    float w1[16][80]; // input to hidden connections
    Node output;
    float w2[16]; // hidden to output connections
} Model;
Model model;


void UseModel(void)
{
    if (datasetDepth < 2) {
        Say(0b10, "WARNING: need at least 2 tokens from dataset, spkipping training", 0);
        return;
    }
    int times = datasetDepth > 80 ? (int)(datasetDepth - 80) : datasetDepth;

    for (int repeat = 0; repeat < times && repeat + 1 < datasetDepth; repeat++)
    {
        // 1. load input[]

        long targetIndex = repeat + 1;
        long available = targetIndex < 80 ? targetIndex : 80;
        long padding = 80 - available; // DIFF

        for (int i = 0; i < 80; i++) input[i] = 0;
        for (long i = 0; i < available; i++)
            input[padding + i] = (float) dataset[targetIndex - available + i];
        NormalizeInput();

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
        Say(0b11, "Model predicts: ", sum * TOKEN_COMPUTED_SCALE);

        // 3. compare output to target

        float target = dataset[targetIndex] / TOKEN_COMPUTED_SCALE;
        float error = target - model.output.value;

        printf(
            "target=%f prediction=%f error=%f\n",
            (float)target,
            model.output.value,
            error
        );

        // 4. backprop

            // nah

        // 5. update weights

        float learningRate = 0.001f; // TODO: figure out

        // output
        for (int i = 0; i < 16; i++) {
            model.w2[i] += learningRate * error * model.hidden[i].value;
        }
        model.output.b += learningRate * error;

        // hidden
        for (int i = 0; i < 16; i++) {
            float errorHidden = error * model.w2[i];

            for (int j = 0; j < 80; j++) {
                model.w1[i][j] += learningRate * errorHidden * input[j];
            }
            model.hidden[i].b += learningRate * errorHidden;
        }
    }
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
        Say(0b10, "Couldn't open file", 0);
        return;
    }
    fread(&model, sizeof(Model), 1, fp);
    fclose(fp);
    Say(0b10, "Imported previous weights!", 0);
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * MAIN ENTRY POINT                                                                                *

int main(int argc, char** argv) {

    char optChar;
    while ((optChar = getopt(argc, argv, "w:h")) != -1) {
        switch (optChar) {
            case 'w': ImportWeights(optarg); break;
            case 'h': PrintHelp(); return 0;
        }
    }

    UseModel();

    return 0;
}
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

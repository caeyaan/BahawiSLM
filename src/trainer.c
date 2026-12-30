/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * SLM TRAINER                                                                                     *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include "../include/INCLUDES.c"
#define VERSION 0.01 // creative, aint it? :D

#define MODEL_SZ 256
#define DATASET_MAX_SZ 65536
#define SOURCE_DATASET_MAX_SZ 85536


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * COMMAND-LINE INTERFACE                                                                          *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

int timesToTrain        = 0,
outputWeightsFilenmame  = 0,
verbose                 = 0;

void Say(int format, char* msg, float val)
{
    if (!verbose) return;
    if (format != 0b01)
        printf("[x.x]» %s", msg);
    if (format != 0b10)
        printf("%f", val);
    putchar(10);
}

void PrintHelp()
{
    printf("SLM trainer v%.2f\n", VERSION);
    puts("parameters:");
    puts(" -t X\t\t\t\t\ttrain X times");
    puts(" -d <filename>\t\t\t\tdataset source filename");
    puts(" -w <filename>\t\t\t\tprevious weights source filename (optional)");
    puts(" -o <filename>\t\t\t\toutput weights filename (by default -w if -w is included)");
    puts(" -v\t\t\t\t\tverbose output");
    puts(" -h\t\t\t\t\tprint this help text");
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * IMPORT AND PARSE DATASET                                                                        *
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


int ImportDataset(char* filename)
{
    Say(0b10, "Importing dataset...", 0);
    unsigned char rawSource[SOURCE_DATASET_MAX_SZ];
    {
        FILE *fp = fopen(filename, "r");
        int ch;

        if (fp == NULL){
            Say(0b10, "Unable to open dataset source file.", 0);
            return -1;
        }

        int i = 0;
        while ((ch = fgetc(fp)) != EOF)
            rawSource[i++] = ch;

        fclose(fp);
        rawSource[i] = 0;
    }

    int r = 0;
    int w = 0;

    while (r < SOURCE_DATASET_MAX_SZ && rawSource[r] && w < DATASET_MAX_SZ)
    {
        unsigned char c = rawSource[r++];
        if (CharInToken(c))
        {
            char word[8];
            SetWordTo0(word, 8);
            for (int i = 0; i < 8 && CharInToken(c); i++)
            {
                word[i] = c;
                if (verbose) putchar(c);
                c = rawSource[r++];
            }
            // then, after for loop, push word to float
            dataset[datasetDepth++] = HashTokenID(word);
            if (verbose) putchar(' ');
        }
        // else just repeat search
    }
    if (verbose) {
        putchar(10);
        Say(0b10, "Imported dataset token IDs:", 0);
        for (int i = 0; i < datasetDepth; i++)
            printf("%d ", (int) dataset[i]);
        puts("\n");
    }
    return w;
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


void TrainModel(int times)
{
    if (datasetDepth < 2) {
        Say(0b10, "WARNING: need at least 2 tokens from dataset, spkipping training", 0);
        return;
    }

    for (int repeat = 0; repeat < times && repeat + 1 < datasetDepth; repeat++)
    {
        Say(0b11, "Loop: ", repeat);

        // 1. load input[]

        long targetIndex = repeat + 1;
        long available = targetIndex < 80 ? targetIndex : 80;
        long padding = 80 - available; // DIFF

        for (int i = 0; i < 80; i++) input[i] = 0;
        for (long i = 0; i < available; i++)
            input[padding + i] = (float) dataset[targetIndex - available + i];

        // 2. forward pass

            // input -> hidden
        for (int nodeID = 0; nodeID < 16; nodeID++)
        {
            float sum = model.hidden[nodeID].b;
            for (int i = 0; i < 80; i++)
                sum += model.hidden[i].value * model.w1[nodeID][i];
            model.hidden[nodeID].value = sum;
            Say(0b11, "input->hidden ", sum);
        }

            // hidden -> output
        float sum = model.output.b;
        for (int i = 0; i < 16; i++)
            sum += model.output.value * model.w2[i];
        model.output.value = sum;
        Say(0b11, "hidden->output ", sum);

        // 3. compare output to target

        float error = dataset[targetIndex] - model.output.value;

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
            float h = model.hidden[i].value;
            float errorHidden = error * model.w2[i] * h * (1.0f - h);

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

void ImportPreviousWeights(char* filename)
{
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * EXPORT WEIGHTS                                                                                  *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * MAIN ENTRY POINT                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

int main(int argc, char** argv) {
    // set every value to 1

    char optChar;
    while ((optChar = getopt (argc, argv, "t:d:w:o:vh")) != -1) {
        switch (optChar) {
            case 't': timesToTrain = atoi(optarg);          break;
            case 'd': ImportDataset(optarg);                break;
            case 'w': ImportPreviousWeights(optarg);        break;
            case 'o': outputWeightsFilenmame = optarg[0];   break;
            case 'v': verbose = 1;                          break;
            case 'h': PrintHelp(); return 0;
        }
    }


    Say(0b10, "Time to train some SLM! :D", 0);
    putchar(10);

    if (!timesToTrain) timesToTrain = datasetDepth > 80 ? (int)(datasetDepth - 80) : 0;
    TrainModel(timesToTrain);
    return 0;
}

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * SLM TRAINER                                                                                     *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include "../include/INCLUDES.c"
#define VERSION 0.01 // creative, aint it? :D

#define MODEL_SZ 256


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * COMMAND-LINE INTERFACE                                                                          *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

int timesToTrain        = 0,
dataSourceFilename      = 0,
previousWeightsFilename = 0,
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



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * IMPORT WEIGHTS                                                                                  *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */




/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * TRAIN MODEL                                                                                     *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

typedef struct {
    float i;
    float w;
    float b;
} Node;

Node model[MODEL_SZ];


void TrainNode(Node* node, float expected)
{
    float result = node->i * node->w + node->b;
    if (result < expected) {
        node->w += 0.01f;
        node->b += 0.01f;
    } else {
        node->w -= 0.01f;
        node->b -= 0.01f;
    }
}


void TrainModel(int times)
{
    for (int repeat = 0; repeat < times; repeat++)
    {
        Say(0b11, "Loop: ", repeat);
        for (int i = 0; i < MODEL_SZ; i++)
        {
            TrainNode(&model[i], 1.0f);
        }
    }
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
            case 't': timesToTrain = atoi(optarg); break;
            case 'd': timesToTrain = atoi(optarg); break;
            case 'w': timesToTrain = atoi(optarg); break;
            case 'o': timesToTrain = atoi(optarg); break;
            case 'v': verbose = 1; break;
            case 'h': PrintHelp(); return 0;
        }
    }

    Say(0b10, "Hello there! :D", 0);
    putchar(10);

    for (int i = 0; i < MODEL_SZ; i++)
        model[i].i = 1.0f;

    TrainModel(timesToTrain);
    return 0;
}

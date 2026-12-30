/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * SIMPLE INFERENCE COMMAND-LINE INTERFACE                                                         *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include "../include/INCLUDES.c"
#include "../include/inference.h"


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * HELPER FUNCTIONS                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

void Say(int format, char* msg, float val)
{
    if (format != 0b01)
        printf(ANSI_COLOR_GREEN "[x.x]» %s" ANSI_COLOR_RESET, msg);
    if (format != 0b10)
        printf(ANSI_COLOR_CYAN "%f" ANSI_COLOR_RESET, val);
    putchar(10);
}

void PrintHelp()
{
    printf("Inference cli v%.2f\n", VERSION);
    puts("parameters:");
    puts(" -w <filename>\t\t\t\tweights source filename");
    puts(" -h\t\t\t\t\tprint this help text (optional)");
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * WORDS TO TOKEN IDs AND VICE-VERSA                                                               *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */


float input[80];

// input too big! tokens used will be smaller.
void NormalizeInput()
{
    for (int i = 0; i < 80; i++)
        input[i] /= TOKEN_COMPUTED_SCALE;
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * MAIN ENTRY POINT                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

int main(int argc, char** argv) {

    char optChar;
    while ((optChar = getopt(argc, argv, "w:h")) != -1) {
        switch (optChar) {
            case 'w': ImportWeights(optarg); break;
            case 'h': PrintHelp(); return 0;
        }
    }

    UseModel(input);

    return 0;
}

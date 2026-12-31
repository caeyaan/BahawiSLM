/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * SIMPLE INFERENCE COMMAND-LINE INTERFACE                                                         *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include "../include/INCLUDES.c"
#include "../include/inference.h"


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * HELPER FUNCTIONS                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

int maxOutput = 100;

void USER   (char* msg) { printf(ANSI_COLOR_BLUE    "[You]» " ANSI_COLOR_RESET "%s", msg); }
void AI     (char* msg) { printf(ANSI_COLOR_GREEN   "[^.^]» " ANSI_COLOR_RESET "%s", msg); }

void PrintHelp()
{
    printf("Inference cli v%.2f\n", VERSION);
    puts("parameters:");
    puts(" -w <filename>\t\t\t\tweights source filename");
    puts(" -l 20\t\t\t\t\tset max token output to 20");
    puts(" -h\t\t\t\t\tprint this help text (optional)");
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * WORDS TO TOKEN IDs                                                                              *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

typedef unsigned _BitInt(12) HashID;
float inputTokens[80];
long inputDepth = 0;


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
    HashID out = 0; 
    for (int i = 0; i < 8; i++)
        out = (HashID)(out * 31 + word[i]);
    return out;
}


float input[80];
void NormalizeInput()
{
    for (int i = 0; i < 80; i++)
        input[i] /= TOKEN_COMPUTED_SCALE;
}


#define MAX_INPUT_CHARS 560
int ParseInput()
{
    char rawInput[MAX_INPUT_CHARS];
    fgets(rawInput, sizeof(rawInput), stdin);

    long r = 0;
    long w = 0;

    while (r < MAX_INPUT_CHARS && rawInput[r] && w < 80)
    {
        unsigned char c = rawInput[r++];
        if (CharInToken(c))
        {
            char word[8];
            SetWordTo0(word, 8);
            for (int i = 0; i < 8 && CharInToken(c); i++)
            {
                word[i] = c;
                c = rawInput[r++];
            }
            // then, after for loop, push word to float
            inputTokens[inputDepth++] = (float) HashTokenID(word);
        }
        // else just repeat search
    }
    NormalizeInput();
    return w;
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * TOKEN IDs TO WORDS                                                                              *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

typedef struct {
    const char *name;
    HashID value;
} Entry;

static const Entry tokenTable[] = {
    { "BEGIN",  1751 },
    { "END",  37 },
    { "USER",  1611 },
    { "AI",  2600 },
    { "ti",  693 },
    { "da",  2749 },
    { "ma",  3732 },
    { "ka",  1238 },
    { "le",  3769 },
    { "ta",  2221 },
    { "sha",  3796 },
    { "mala",  2441 },
    { "tasha",  3201 },
    { "kawa",  3744 },
    { "hatala",  603 },
    { "tike",  603 },
    { "kilini",  214 },
    { "tehika",  2568 },
    { "shide",  2987 },
    { "lani",  2544 },
    { "lame",  845 },
    { "laka",  1035 },
    { "timi",  593 },
    { "dima",  2137 },
    { "naba",  50 },
    { "tapali",  2139 },
    { "dala",  1458 },
    { "pe",  565 },
    { "teba",  2672 },
    { "lahe",  2098 },
    { "haha",  1714 },
    { "neta",  2148 },
    { "basha",  1235 },
    { "hako",  2461 },
    { "pata",  1319 },
    { "beshe",  851 },
    { "na",  2931 },
    { "ba",  255 },
    { "ra",  3823 },
    { "!",  2239 },
    { "?",  2785 },
    { "ENOUGH",  368 },
};

const char* LookupTable(HashID token, int* success)
{
    for (long unsigned int i = 0; i < sizeof(tokenTable) / sizeof(tokenTable[0]); i++)
    {
        if (tokenTable[i].value == token)
        {
            *success = 1;
            return tokenTable[i].name;
        }

    }

    *success = 0;
    return "NULL";
}

const char* ConvertTokenToWord(HashID token)
{
    int maxError = /* ± */ 50;
    const char* result;

    HashID incrementingToken = token;
    HashID decrementingToken = token;

    for (int i = 0; i < maxError; i++)
    {
        int success = 0;
        result = LookupTable(incrementingToken++, &success);
        if (success) break;
        result = LookupTable(decrementingToken--, &success);
        if (success) break;
    }

    return result;
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * CONVERSATION MANAGEMENT                                                                         *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

void ModelTalkSequence()
{
    float result = 0;
    for (
        int i = 0; i < maxOutput &&
        result != 37 && // "END"
        result != 368; // "ENOUGH"
        i++
    ) {
        result = UseModel(inputTokens) * TOKEN_COMPUTED_SCALE;
        const char* word = ConvertTokenToWord(result);
        printf("%s ", word);
    }
}


int main(int argc, char** argv)
{
    char optChar;
    while ((optChar = getopt(argc, argv, "w:l:h")) != -1) {
        switch (optChar) {
            case 'w': ImportWeights(optarg); break;
            case 'l': maxOutput = atoi(optarg); break;
            case 'h': PrintHelp(); return 0;
        }
    }

    while (1)
    {
        USER("");
        ParseInput();
        AI("");
        ModelTalkSequence();
        puts("\n");
    }

    return 0;
}

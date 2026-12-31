/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * SIMPLE INFERENCE COMMAND-LINE INTERFACE                                                         *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#include "../include/INCLUDES.c"
#include "../include/inference.h"


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * HELPER FUNCTIONS                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

void USER   (char* msg) { printf(ANSI_COLOR_BLUE    "[You]» " ANSI_COLOR_RESET "%s", msg); }
void AI     (char* msg) { printf(ANSI_COLOR_GREEN   "[^.^]» " ANSI_COLOR_RESET "%s", msg); }

void PrintHelp()
{
    printf("Inference cli v%.2f\n", VERSION);
    puts("parameters:");
    puts(" -w <filename>\t\t\t\tweights source filename");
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
    HashID value;
    const char *name;
} Entry;

static const Entry tokenTable[] = {
    { 2600,  "AI" },
    { 2500,  "ONE" },
    { 2200,  "TWO5" },
    { 2300,  "THREE" }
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
    int maxError = /* ± */ 500;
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
 * MAIN ENTRY POINT                                                                                *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

int main(int argc, char** argv)
{
    char optChar;
    while ((optChar = getopt(argc, argv, "w:h")) != -1) {
        switch (optChar) {
            case 'w': ImportWeights(optarg); break;
            case 'h': PrintHelp(); return 0;
        }
    }

    while (1)
    {
        USER("");
        ParseInput();
        float rawResult = UseModel(inputTokens) * TOKEN_COMPUTED_SCALE;
        const char* word = ConvertTokenToWord(rawResult);
        AI(""); printf("%s\n\n", word);
    }

    return 0;
}

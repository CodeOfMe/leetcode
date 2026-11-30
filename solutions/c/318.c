// 318. Maximum Product of Word Lengths
#include "common.h"

// Each word is encoded as a 26-bit mask (bit k set if letter 'a'+k appears).
typedef struct { int mask; int len; } Word;

static int cmpWord(const void* a, const void* b) {
    // Sort by word length descending
    return ((const Word*)b)->len - ((const Word*)a)->len;
}

int maxProduct(char** words, int wordsSize) {
    Word* ws = (Word*)malloc(sizeof(Word) * wordsSize);
    // Build the character-set mask and length for each word
    for (int i = 0; i < wordsSize; i++) {
        int mask = 0;
        for (int k = 0; words[i][k]; k++)
            mask |= 1 << (words[i][k] - 'a');
        ws[i].mask = mask;
        ws[i].len = (int)strlen(words[i]);
    }
    // Sort words by length descending
    qsort(ws, wordsSize, sizeof(Word), cmpWord);

    int mx = 0;
    // Double loop over all possible word pairs
    for (int i = 0; i < wordsSize - 1; i++) {
        for (int j = i + 1; j < wordsSize; j++) {
            int prod = ws[i].len * ws[j].len;
            // If the current product can't beat the best, break the inner loop
            if (prod <= mx) break;
            // If the two words share no common character
            else if ((ws[i].mask & ws[j].mask) == 0)
                mx = prod;   // update the maximum product
        }
    }
    free(ws);
    return mx;
}

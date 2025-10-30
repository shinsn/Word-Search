#include <stdio.h>
#include <string.h>
#include <ctype.h>      //  For toupper
#include <time.h>    
#include <stdlib.h>    
#include "wordsearch.h"

//  Reads words from the standard input stream and places them
//  into an array. (You can use redirection to load them from 
//  a file.)
//  Returns the number of words.
int get_words(WordList words) {
    char buffer[MAX_WORD_LENGTH];  // Buffer for input word
    int i;
    for (i = 0; i < NUMBER_OF_WORDS; i++) {
        fgets(buffer, sizeof buffer, stdin);
        buffer[strcspn(buffer, "\n")] = 0;  // Replace newline with null
        for (char *ch = buffer; *ch; ch++)
            *ch = (char)toupper(*ch);
        strncpy(words[i], buffer, MAX_WORD_LENGTH);
    }
    return i; 
}

// Prints the word search puzzle.
// p: the 2D array of letters.
// size: the number of rows and columns of the puzzle.
void print_puzzle(Puzzle p, int size) {
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            printf("%c ", p[row][col]);
        }
        printf("\n");
    }
}

// Prints the list of words the player is the find.
// words: the list of words.
// size: the number of words.
void print_word_list(WordList words, int size) {
    for (int i = 0; i < size; i++)
        printf("%s\n", words[i]);
}


int main() {
    // Randomize the random generator seed.
    srand((unsigned)time(NULL));
    WordList word_list;
    get_words(word_list);
    //  Build a 20 x 20 word search key
    Puzzle key, puz;
    make_key(word_list, NUMBER_OF_WORDS, key, PUZZLE_SIZE);
    //  Build a corresponding puzzle from the key
    make_puzzle(key, puz, PUZZLE_SIZE);
    puts("\n-----------------------------------------\n");
    //  Print the puzzle
    print_puzzle(puz, PUZZLE_SIZE);
    //  Print the list of words
    puts("\n-----------------------------------------\n");
    print_word_list(word_list, NUMBER_OF_WORDS);
    //  Print the key
    puts("\n-----------------------------------------\n");
    print_puzzle(key, PUZZLE_SIZE);
    puts("\n-----------------------------------------\n");
}
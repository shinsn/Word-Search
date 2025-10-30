// Name: Shinny No
// Assignment Number: 1
// Assignment: Word Search Puzzle
// File Name: wordsearch.c
// Date Last Modified: 9/14/25
// Honor Statement: I have neither given nor received any unauthorized help on this assignment.

// resources:
// getting random negative numbers (-1, 0, 1): https://cplusplus.com/forum/general/34772/
// do/while statement for checking valid numbers : fund. of C programming section 7.3 (Halterman)
// random letter picker: https://stackoverflow.com/questions/19724346/generate-random-characters-in-c

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "wordsearch.h"

#define BLANK '.'

// Constructs a puzzle from a given key.
// key: the key from which the puzzle is to be created.
// Assigns the puz parameter.
// Note: The function's behavior is undefined if all the words
// in its list cannot be placed.
void make_key(WordList words, int word_count, Puzzle puz, int size)
{
    // first set board into BLANKs
    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            puz[row][col] = BLANK;
        }
    }

    for (int w = 0; w < word_count; w++)
    {
        // we want to take the actual word, not the memory position
        char *word = words[w];
        int len = strlen(word);
        int placing = 1; // true

        while (placing)
        {
            int dr, dc;
            // finding range from -1 to 1 for row and col change; will give us 8 diff possibilities/parings
            do
            {
                dr = (rand() % 3) - 1;
                dc = (rand() % 3) - 1;
            } while (dr == 0 && dc == 0); // must not be (0,0) --> starting pos/meaning no change

            int start_row = rand() % size;
            int start_col = rand() % size;

            // make sure the end row/col num are in bounds of grid, if not: find new numbers
            int end_row = start_row + dr * (len - 1);
            int end_col = start_col + dc * (len - 1);
            if (end_row < 0 || end_row >= size || end_col < 0 || end_col >= size)
            {
                continue; // GO BACK TO BEGINNING OF LOOP; FIND NEW RAND NUMBERS
            }

            // see if placing is valid (only iff BLANK OR same letter already placed)
            int valid_placement = 1; // true
            for (int letter_pos = 0; letter_pos < len; letter_pos++)
            {
                int try_row = start_row + dr * letter_pos;
                int try_col = start_col + dc * letter_pos;
                if (puz[try_row][try_col] != BLANK && puz[try_row][try_col] != word[letter_pos])
                {
                    valid_placement = 0;
                    break; // no more looping, cannot place letters
                }
            }
            if (!valid_placement)
                continue; // GO BACK TO START; NEW RAND NUMBERS

            // finally, if the rand numbers are valid--place on puz board
            for (int letter_pos_place = 0; letter_pos_place < len; letter_pos_place++)
            {
                int row_place = start_row + dr * letter_pos_place;
                int col_place = start_col + dc * letter_pos_place;
                puz[row_place][col_place] = word[letter_pos_place];
            }

            placing = 0; // successfully placed, move on to next word
        }
    }
}

// Constructs a puzzle from a given key.
// key: the key from which the puzzle is to be created.
// Assigns the puz parameter.
void make_puzzle(Puzzle key, Puzzle puz, int size)
{
    // copy 
    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            puz[row][col] = key[row][col];
        }
    }
    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            if (puz[row][col] == BLANK) {
                char randomletter = 'A' + (random() % 26); // generate a randome UPERCASE letter
                puz[row][col] = randomletter;
            }
        }
    }
}
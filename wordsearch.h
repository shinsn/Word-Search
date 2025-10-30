#ifndef WORDSEARCH_H_
#define WORDSEARCH_H_

#define NUMBER_OF_WORDS 10  // Number of words to search for.
#define PUZZLE_SIZE 20      // Size of the puzzle square.
#define MAX_WORD_LENGTH 16  // 15 chars + null terminator

// Puzzle is a PUZZLE_SIZE x PUZZLE_SIZE 2-D array of letters.
typedef char Puzzle[PUZZLE_SIZE][PUZZLE_SIZE];

// An array of words to place in a puzzle.
typedef char WordList[NUMBER_OF_WORDS][MAX_WORD_LENGTH];

// Constructs a puzzle key from a word list.
// words: the array of words to put into the puzzle.
// word_count: the number of words to put into the puzzle.
// size: the number of rows and columns in the puzzle.
// Assigns the letters in puzzle key.
// The method's behavior is undefined if all the words 
// in its list cannot be placed.
void make_key(WordList words, int word_count, Puzzle puz, int size);

// Constructs a puzzle from a given key.
// key: the key from which the puzzle is to be created.
// puz: the matrix which receives he puzzle contents.
// size: the number of rows and columns in the puzzle.
void make_puzzle(Puzzle key, Puzzle puz, int size);


#endif
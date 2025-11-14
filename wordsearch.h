#ifndef WORDSEARCH_H_INC
#define WORDSEARCH_H_INC

#include <string>

const size_t MAX_TRIES = 100;
const size_t MAX_WORDS = 20;

enum Orientation
{
    HORIZONTAL_FORWARD,
    HORIZONTAL_BACKWARD,
    VERTICAL_FORWARD,
    VERTICAL_BACKWARD,
    DIAGONAL_FORWARD_DOWN,
    DIAGONAL_FORWARD_UP,
    DIAGONAL_BACKWARD_DOWN,
    DIAGONAL_BACKWARD_UP,
    NUM_ORIENTATIONS
};

class WordSearch
{
private:
    char** grid;
    size_t grid_size;
    std::string* word_list;
    bool* word_found;
    size_t num_words;
    size_t words_remaining;

    bool can_place_word(const std::string& word, size_t row, 
        size_t col, Orientation orient) const;
    void place_word(const std::string& word, size_t row, 
        size_t col, Orientation orient);
    void fill_random_letters();
    void get_orientation_delta(Orientation orient, 
        short& row_delta, short& col_delta) const;

public:
    WordSearch(const std::string words[], size_t count);
    ~WordSearch();

    void display() const;
    void display_word_list() const;
    bool mark_word_found(size_t start_row, 
        size_t start_col, size_t end_row, size_t end_col);
    bool is_complete() const;
    size_t get_words_remaining() const;
    size_t get_grid_size() const;

    WordSearch(const WordSearch&) = delete;
    WordSearch& operator=(const WordSearch&) = delete;
};

#endif

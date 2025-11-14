#include "wordsearch.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

WordSearch::WordSearch(const std::string words[], size_t count)
    : grid(nullptr),
      grid_size(0),
      word_list(nullptr),
      word_found(nullptr),
      num_words(0),
      words_remaining(0)
{
    num_words = (count > MAX_WORDS) ? MAX_WORDS : count;
    words_remaining = num_words;

    word_list = new string[num_words];
    word_found = new bool[num_words];

    size_t longest = 0;
    for (size_t i = 0; i < num_words; ++i)
    {
        word_list[i] = words[i];
        word_found[i] = false;
        if (words[i].length() > longest)
        {
            longest = words[i].length();
        }
    }
    grid_size = longest + 4;

    grid = new char*[grid_size];
    for (size_t i = 0; i < grid_size; ++i)
    {
        grid[i] = new char[grid_size];
        for (size_t j = 0; j < grid_size; ++j)
        {
            grid[i][j] = ' ';
        }
    }

    for (size_t i = 0; i < num_words; ++i)
    {
        bool placed = false;
        size_t tries = 0;

        while (!placed && tries < MAX_TRIES)
        {
            size_t row = static_cast<size_t>(rand()) % grid_size;
            size_t col = static_cast<size_t>(rand()) % grid_size;

            Orientation orient = static_cast<Orientation>
            (rand() % NUM_ORIENTATIONS);

            if (can_place_word(word_list[i], row, col, orient))
            {
                place_word(word_list[i], row, col, orient);
                placed = true;
            }
            ++tries;
        }
    }

    fill_random_letters();
}

WordSearch::~WordSearch()
{
    for (size_t i = 0; i < grid_size; ++i)
    {
        delete[] grid[i];
    }
    delete[] grid;
    delete[] word_list;
    delete[] word_found;
}

void WordSearch::get_orientation_delta(Orientation orient, 
    short& row_delta, short& col_delta) const
{
    switch (orient)
    {
        case HORIZONTAL_FORWARD:
        {
            row_delta = 0;
            col_delta = 1;
            break;
        }
        case HORIZONTAL_BACKWARD:
        {
            row_delta = 0;
            col_delta = -1;
            break;
        }
        case VERTICAL_FORWARD:
        {
            row_delta = 1;
            col_delta = 0;
            break;
        }
        case VERTICAL_BACKWARD:
        {
            row_delta = -1;
            col_delta = 0;
            break;
        }
        case DIAGONAL_FORWARD_DOWN:
        {
            row_delta = 1;
            col_delta = 1;
            break;
        }
        case DIAGONAL_FORWARD_UP:
        {
            row_delta = -1;
            col_delta = 1;
            break;
        }
        case DIAGONAL_BACKWARD_DOWN:
        {
            row_delta = 1;
            col_delta = -1;
            break;
        }
        case DIAGONAL_BACKWARD_UP:
        {
            row_delta = -1;
            col_delta = -1;
            break;
        }
        default:
        {
            row_delta = 0;
            col_delta = 0;
            break;
        }
    }
}

bool WordSearch::can_place_word(const std::string& word, 
    size_t row, size_t col, Orientation orient) const
{
    short row_delta = 0, col_delta = 0;
    get_orientation_delta(orient, row_delta, col_delta);

    size_t len = word.length();

    for (size_t i = 0; i < len; ++i)
    {
        size_t r = row + i * row_delta;
        size_t c = col + i * col_delta;

        if (r >= grid_size || c >= grid_size)
        {
            return false;
        }

        char existing = static_cast<char>
        (tolower(static_cast<unsigned char>(grid[r][c])));

        if (existing != ' ' && existing != tolower(word[i]))
        {
            return false;
        }
    }
    return true;
}

void WordSearch::place_word(const std::string& word, 
    size_t row, size_t col, Orientation orient)
{
    short row_delta = 0, col_delta = 0;
    get_orientation_delta(orient, row_delta, col_delta);

    size_t len = word.length();

    for (size_t i = 0; i < len; ++i)
    {
        size_t r = row + i * row_delta;
        size_t c = col + i * col_delta;
        grid[r][c] = static_cast<char>
        (tolower(word[i]));
    }
}

void WordSearch::fill_random_letters()
{
    for (size_t i = 0; i < grid_size; ++i)
    {
        for (size_t j = 0; j < grid_size; ++j)
        {
            if (grid[i][j] == ' ')
            {
                grid[i][j] = static_cast<char>('a' + rand() % 26);
            }
        }
    }
}

void WordSearch::display() const
{
    cout << "\n   ";
    for (size_t j = 0; j < grid_size; ++j)
    {
        cout << j << " ";
    }
    cout << "\n";

    for (size_t i = 0; i < grid_size; ++i)
    {
        cout << i << "  ";
        for (size_t j = 0; j < grid_size; ++j)
        {
            cout << grid[i][j] << " ";
        }
        cout << "\n";
    }
}

void WordSearch::display_word_list() const
{
    cout << "\nWords to find (" << words_remaining << " remaining):\n";
    cout << "******************************\n";

    for (size_t i = 0; i < num_words; ++i)
    {
        if (word_found[i])
        {
            cout << "  [FOUND] " << word_list[i] << "\n";
        }
        else
        {
            cout << "  " << word_list[i] << "\n";
        }
    }
    cout << "******************************\n";
}

bool WordSearch::mark_word_found(size_t start_row, 
    size_t start_col, size_t end_row, size_t end_col)
{
    short row_delta = 0, col_delta = 0;

    if (end_row > start_row)
    {
        row_delta = 1;
    }
    else if (end_row < start_row)
    {
        row_delta = -1;
    }

    if (end_col > start_col)
    {
        col_delta = 1;
    }
    else if (end_col < start_col)
    {
        col_delta = -1;
    }

    string candidate = "";
    size_t r = start_row;
    size_t c = start_col;

    while (true)
    {
        if (r >= grid_size || c >= grid_size)
        {
            break;
        }

        candidate += static_cast<char>(tolower(grid[r][c]));

        if (r == end_row && c == end_col)
        {
            break;
        }

        r += row_delta;
        c += col_delta;
    }

    for (size_t i = 0; i < num_words; ++i)
    {
        if (!word_found[i] && word_list[i] == candidate)
        {
            word_found[i] = true;
            --words_remaining;

            r = start_row;
            c = start_col;

            while (true)
            {
                grid[r][c] = static_cast<char>(toupper(grid[r][c]));
                if (r == end_row && c == end_col)
                {
                    break;
                }
                r += row_delta;
                c += col_delta;
            }
            return true;
        }
    }

    return false;
}

bool WordSearch::is_complete() const
{
    return words_remaining == 0;
}

size_t WordSearch::get_words_remaining() const
{
    return words_remaining;
}

size_t WordSearch::get_grid_size() const
{
    return grid_size;
}







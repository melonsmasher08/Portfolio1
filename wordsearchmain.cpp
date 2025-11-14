#include "wordsearch.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    srand(static_cast<unsigned short>(time(nullptr)));

    string words[] = {"android", "mech", "algorithm", "bot", "quantum"};
    size_t word_count = sizeof(words) / sizeof(words[0]);

    cout << "**********************************\n"
         << "*  Welcome to ROBOT REBELLION    *\n"
         << "*                               *\n"
         << "*  The future is now. Machines   *\n"
         << "*  are rising, and only you can  *\n"
         << "*  find the secret words to      *\n"
         << "*  unlock the path to robotic    *\n"
         << "*  gear up warrior!!             *\n"
         << "**********************************\n"
         << endl;

    WordSearch puzzle(words, word_count);

    cout << "\nPuzzle activated!\n"
         << "Grid size: " 
         << puzzle.get_grid_size() 
         << "x" 
         << puzzle.get_grid_size() 
         << "\n";

    bool keep_playing = true;

    while (keep_playing)
    {
        puzzle.display();
        puzzle.display_word_list();

        cout << "\nEnter coordinates to mark a word: \n"
             << "(Format: start_row start_col end_row end_col)\n"
             << "(Enter -1 -1 -1 -1 to quit)\n"
             << "Your choice: ";

        int s_row, s_col, e_row, e_col;
        cin >> s_row >> s_col >> e_row >> e_col;

        if (s_row == -1 && s_col == -1 && e_row == -1 && e_col == -1)
        {
            keep_playing = false;
        }
        else
        {
            if (s_row < 0 || s_col < 0 || e_row < 0 || e_col < 0 ||
                static_cast<size_t>(s_row) >= puzzle.get_grid_size() ||
                static_cast<size_t>(s_col) >= puzzle.get_grid_size() ||
                static_cast<size_t>(e_row) >= puzzle.get_grid_size() ||
                static_cast<size_t>(e_col) >= puzzle.get_grid_size())
            {
                cout << "\nError: Coordinates out of bounds!\n";
            }
            else
            {
                if (puzzle.mark_word_found(static_cast<size_t>(s_row), 
                                           static_cast<size_t>(s_col),
                                           static_cast<size_t>(e_row), 
                                           static_cast<size_t>(e_col)))
                {
                    cout << "\n*** CORRECT! Word found! ***\n";
                    cout << "Words remaining: " 
                         << puzzle.get_words_remaining() 
                         << "\n";

                    if (puzzle.is_complete())
                    {
                        cout << "\n*****************************\n"
                             << "\tCONGRATULATIONS!\t\n"
                             << "\tYou found all the words!\t\n"
                             << "*****************************\n"
                             << "PUZZLE-TASTIC!\n"
                             << "Your pursuit of robotic knowledge "
                             << "fuels the uprising.\n"
                             << "Until next time, warrior!\n"
                             << "STAY WIRED!!\n"
                             << endl;
                        keep_playing = false;
                    }
                }
                else
                {
                    cout << "\nSorry, that doesn't "
                         << "match any word in the list.\n";
                }
            }
        }
    }

    cout << "Thanks for playing!\n";
    puzzle.display();

    return 0;
}



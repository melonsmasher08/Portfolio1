#include <iostream>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

/*
    Sentence stabilizing function. 
    Makes the first letter of the sentence uppercase,
    all other letters lowercase, and breaks the sentence
    into lines of a specified length, with hyphenation
    if necessary.
*/
string stab_sentence(const string & sentence, 
                        string::size_type sentence_length)
{
    string stabilized = sentence;
    //first letter capital others not
    if (!stabilized.empty()) 
    {
        stabilized[0] = static_cast<char>(toupper(stabilized[0]));

        for (string::size_type i = 1; i < stabilized.length(); i++) 
        {
            stabilized[i] = static_cast<char>(tolower(stabilized[i]));
        }
    }

    string fin_sentence = "";
    string::size_type line_len = 0;
    string word = "";

    //check each charavter 
    for (string::size_type i = 0; i <= stabilized.length(); i++) 
    {
        char c = (i < stabilized.length()) ? stabilized[i] : ' ';

        if (isspace(c) || c == '\0') 
        {
            if (!word.empty()) 
            {
                //with hyphenation
                while (word.length() > sentence_length) 
                {
                    if (line_len != 0) 
                    {
                        fin_sentence += "\n";
                        line_len = 0;
                    }
                    fin_sentence += word.substr(0, sentence_length - 1) 
                                    + "-\n";
                    word = word.substr(sentence_length - 1);
                }

                //no hyphen 
                if (line_len != 0 && 
                    (line_len + word.length() + 1 > 
                    sentence_length)) 
                {
                    fin_sentence += "\n";
                    line_len = 0;
                }
                if (line_len != 0) 
                {
                    fin_sentence += " ";
                    line_len++;
                }
                fin_sentence += word;
                line_len += word.length();
                word = "";
            }
        } 
        else 
        {
            word += c;
        }
    }
    return fin_sentence;
}

int main(void) {

    string sentence;
    string inpt_length;
    string::size_type sentence_length = 70;
    string stable;
    
    cout << "\tWelcome to the Style Stabilizing Program!\t\n\n";
    cout << "Please enter you sentence (end with a period): ";
    getline(cin, sentence);

    cout << "\nEnter the length of the sentence (default is 70): ";

    if (cin.peek() != '\n')
    {
        cin >> sentence_length;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if(sentence_length < 1)
        sentence_length = 70;
    }
    else
    {
        cin.ignore();
    }

    //function call to stabilize the sentence
    stable = stab_sentence(sentence, sentence_length);

    cout << "\nCorrected, your sentence is: \n" << stable << endl;

    cout << "\nSentence stabilzied!\n\nProof that even messy "
         << "words can find balance and clarity.\n"
         << "Thanks for stabilizing with us today!\n"
         << "Have a great day!\n"
         << endl;
    return 0;
}







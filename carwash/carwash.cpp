#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

/*   Generates a random 7 digit code.
     The code does not start with 0.
*/
long generate_code() 
{
    
    long code = 1 + rand() % 9;

    for (short i = 1; i < 7; i++) 
    {
        code *= 10;
        code += rand() % 10;
    }
    return code;
}

//helper function to lower case
void make_lower (string  & str)
{
    for (char & ch : str )
    {
        ch = static_cast<char>(tolower(ch));
    }
}

int main (void)
{
    string choice;
    string wash_type;
    string pay_agree;
    bool wash_purchased = false; 
    srand(static_cast<unsigned short>(time(0)));

    cout << "\tWelcome to Marnel's Sparkly Clean Carwash!\t\n\n";

    while (!wash_purchased)
    {
        cout  << "Carwash? Sparkly Clean? (yes/no): ";
        getline (cin, choice);

       make_lower(choice);

        if(choice.find("no") != string::npos ||
           choice.find("n") != string::npos)
        {
            cout << "\nI'm sorry... \n\n";
            wash_purchased = true; 
        }
        else if(choice.find("yes") != string::npos ||
                choice.find("y") != string::npos)
        {
            cout << "Which wash would you like: "
                 << "Super, Premium, or Ultra? ";
            getline(cin, wash_type);

            make_lower(wash_type);
            bool yes_wash = true;
            if (wash_type.find("super") != string::npos)
            {
                cout << "SUPER! That will be $5.00, "
                     << "is that okay? ";
                getline (cin, pay_agree);
            }
            else if (wash_type.find("premium") !=string::npos)
            {
                cout << "PREMIUM! That will be "
                     << "$6.00, is that okay? ";
                getline(cin, pay_agree);
            }
            else if(wash_type.find("ultra") != string::npos)
            {
                cout << "ULTRA! That will be $7.00, is that okay? ";
                getline(cin, pay_agree);
            }
            else
            {
                cout << "\nI didn't understand that wash type. "
                     << "Please try again. \n\n";
                yes_wash = false;
            }

           if(yes_wash)
           {

           make_lower(pay_agree);

            if(pay_agree.find("yes") != string::npos ||
               pay_agree.find("y") != string::npos)
            {
                long code = generate_code();
                cout << "\nGood, your wash code is " << code
                     << ". It will be good until noon on Friday. \n";
                wash_purchased = true;
            }
            else
            {
                cout << "\nMaybe next time!\n\n";
            }
            }
        }
        else
        {
            cout << "\nI didn't understand that. "
                 << "Please try again. \n\n";
        }
    }

    if (wash_purchased)
    {
        cout << "\nThank you for choosing Marnel's Sparkly " 
             << "Clean Carwash! \n"
             <<"We hope your ride shines as bright as your day. \n"
             << "Drive safely and remember, "
             << "a clean car is a happy car! \n";
    }

    return 0;
}



#include <iostream>
#include<string>
#include <iomanip>
#include <cmath>


using namespace std;

int main(void)
{
    string userinpt;
    double first_x, second_x;
    double first_y, second_y;
    long double midpoint_xout;
    long double midpoint_yout;
    long double dist_out;
    char repeat;
    bool inpt_correct1, inpt_correct2;

    do {
        cout << "\tWelcome to the 2D Point Program!!!\t\n"
             << "\t the sharpest place in 2D space\t\n\n";

        //input validation for first coordinates
        inpt_correct1 = false;
        while (!inpt_correct1)
        {
            cout << "What is your first point? ";
            getline (cin, userinpt);

            bool correct = true;

            //open parenthesis
            if (userinpt.empty() || userinpt[0] != '(')
            {
                cout << "\nYou were missing the open parenthesis "
                     << "before the x coordinate!\n";
                correct = false;
            }
            //comma
            size_t commapos = userinpt.find(',');
            if (commapos == string::npos || commapos == 0 || 
                commapos >= userinpt.length() - 1)
            {
                cout << "\nYou were missing the comma "
                     << "to separate the coordinates \n";
                correct = false;
            }
            //clos parenthesis
            if (userinpt.empty() || userinpt.back() != ')')
            {
                cout << "\nYou were missing the close parenthesis "
                     << "after the y coordinate!\n";
                correct = false;
            }
            if (correct)
            {
            //convert string input to number
            string x_str = userinpt.substr(1, commapos - 1);
            string y_str = userinpt.substr(commapos + 1, 
                                    userinpt.length() - commapos - 2);
            try
            {
                first_x = stod(x_str);
                first_y = stod(y_str);
                inpt_correct1 = true;
            }
            catch (...)
            {
                correct = false;
                
            }
            }
            if (!correct)
            {
                cout << "\nPlease use proper notation...  \n\n";
            }
            
        }

        /*
        This input validation was hard I had to ask 
        google, opera browser, stack oveflow, AI about this 
        ;-; (I was about to cry). I initialy used the basic cin input
        and the just input validate based on the specific char's but no
        it wouldn't work so getline was the best thing to do so had 
        to find out how to make string into numbers, input
        validation was pretty ok tho.
        */

        //input validation for second coordinate
        inpt_correct2 = false;
        while (!inpt_correct2)
        {
            cout << "\nWhat is your second point? ";
            getline (cin, userinpt);

            bool correct = true;

            if (userinpt.empty() || userinpt[0] != '(')
            {
                cout << "\nYou were missing the open parenthesis "
                     << "before the x coordinate!\n";
                correct = false;
            }
             size_t commapos = userinpt.find(',');
            if (commapos == string::npos || commapos == 0 || 
                            commapos >= userinpt.length() - 1)
            {
                cout << "\nYou were missing the comma to "
                     << "separate the coordinates!\n";
                correct = false;
            }
            if (userinpt.empty() || userinpt.back() != ')')
            {
                cout << "\nYou were missing the close parenthesis "
                     << "after the y coordinate\n";
                correct = false;
            }
            if(correct)
            {
               string x_str = userinpt.substr(1, commapos - 1);
               string y_str = userinpt.substr(commapos + 1, 
                            userinpt.length() - commapos - 2);
            
                try
                {
                    second_x = stod (x_str);
                    second_y = stod (y_str);
                    inpt_correct2 = true;
                }
                catch(...)
                {
                    correct = false;
                }
                
            }
            if (!correct)
            {
                cout << "\nPlease use proper notation... \n\n";
            }

            
        }

        cout << "\nThank you!! Calculating... DONE.\n";

        //midpoint camculation
        midpoint_xout = (first_x + second_x) / 2;
        midpoint_yout = (first_y + second_y) / 2;

        //distance between point calculation
        dist_out = 
        sqrt(pow(second_x - first_x, 2) + pow(second_y - first_y, 2));

        cout << "(" << first_x << ", " << first_y << ") is "
             << fixed << setprecision(1) << dist_out 
             << " units away from "
             << "(" << second_x << ", " << second_y << ")." << endl;

        cout << "The midpoint of the line segment between (" 
             << first_x << ", " << first_y << ") and (" 
             << second_x << ", " << second_y << ") \nis "
             << "(" << midpoint_xout << ", " << midpoint_yout << ")." 
             << endl;

        cout << "\nThank you for using the 2PP \n"
             << "Always remember, even the longest of journeys "
             << "start at (0, 0). \n" 
             << "Until next time! STAY PRECISE, STAY POSITIVE "
             << endl;

        cout << "\nWould you like to use 2PP again? (Y/N): ";
        cin >> repeat;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (repeat == 'Y' || repeat == 'y');

    return 0;
}





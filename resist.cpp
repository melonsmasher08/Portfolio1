#include <iostream>
#include <limits>

using namespace std;

int main (void)
{
    double r1;//first user input resistances
    double r2; //second user input resistances
    long double series_rout; //series calculation result
    long double parallel_rout; //parallel calculation result

    cout << "\t Welcome to the Resistor Calculator Program \t\n\n"
         << "Please enter your first resistance: ";
    cin >> r1;
    //ignores stuff typed after the number
    cin.ignore (numeric_limits<streamsize>::max(), '\n');
    
    cout << "\nPlease enter your second resistance: ";
    cin >> r2;
    //ignores stuff typed after the number
    cin.ignore (numeric_limits<streamsize>::max(), '\n');

    cout << "\nThank you!! You've entered " << r1
         << " ohms and " << r2 << " ohms !";
    cout << " Calculating...\n"
         << "Done\n";

    series_rout = r1 + r2; //series formula
    parallel_rout = 1 / (1/r1 + 1/r2); //parallel formula

    //series output statemanet
    cout << "If your resistors are placed in series, they'll total to "
         << series_rout << " ohms" << "\n";
    
    //parallel output statement
    cout << "If your resistors are placed in parallel, they'll total "
         << parallel_rout << " ohms" << "\n";

    //closing
    cout << "Thank you for using the RCP!!\n"
         << "Hope you *resist* the urge to short-circuit your day :)"
         << endl;

    return 0;

}

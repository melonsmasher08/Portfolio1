#include <iostream>
#include <cctype>
#include "input_prot.h"

using namespace std;

int main(void)
{
    cout << "\t\n INPUT PROTECTION TESTER\t\n";

    cout << "TEST 1: Enter a grade between 0 and 100.\n";
    double grade = input_protect("Grade : ", 
                            "Error: Grade must be between 0 and 100.\n",
                                 0.0, 100.0);

    cout << "You entered: " << grade << "\n";

    cout << "\nTEST 2: Enter a positive time value: \n";
    double time = input_protect("Time : ", 
                            "Error: Time must be positive.\n",
                                 0.01);

    cout << "You entered: " << time << "\n";

    cout << "TEST 3: Enter a correlation coefficient (max 1.0):\n";
    double correlation = input_protect_max("Correlation (max 1.0): ", 
                                "Error: Correlation must be <= 1.0!\n", 
                                          1.0);
    cout << "You entered: " << correlation << "\n\n";
    
    //long bothe bounds
    cout << "TEST 4: Enter a menu choice (1-5):\n";
    long menu_choice = input_protect("Menu choice: ", 
                        "Error: Choice must be between 1 and 5!\n", 
                                    1L, 5L);
    cout << "You entered: " << menu_choice << "\n\n";
    
    //long lower bound
    cout << "TEST 5: Enter a positive integer:\n";
    long positive_int = input_protect("Positive integer: ", 
                                     "Error: Must be positive!\n", 
                                     1L);
    cout << "You entered: " << positive_int << "\n\n";
    
    //long upper bound
    cout << "TEST 6: Enter age (max 120):\n";
    long age = input_protect_max("Age (max 120): ", 
                                "Error: Age must be <= 120!\n", 
                                120L);
    cout << "You entered: " << age << "\n\n";
    
    //Yes/No char
    cout << "TEST 7: Yes/No question:\n";
    char answer = input_protect("Continue? (Y/y/N/n): ", 
                        "Error: Please enter Y, y, N, or n only!\n", 
                               "YyNn");
    cout << "You entered: " << answer << "\n";
    
    //Boolean 
    bool continue_flag = (toupper(answer) == 'Y');
    cout << "Boolean result: " 
         << (continue_flag ? "true" : "false") 
         << "\n\n";
    
    //Char
    cout << "TEST 8: Multiple choice question (A-D):\n";
    char choice = input_protect("Choose A, B, C, or D: ", 
                        "Error: Please enter A, B, C, or D only!\n", 
                               "ABCDabcd");
    cout << "You entered: " << choice << "\n";
    cout << "Uppercase: " << static_cast<char>(toupper(choice)) 
         << "\n\n";
    
    //double bounds
    cout << "TEST 9: Temperature in Celsius (-273 to 1000):\n";
    double temp = input_protect("Temperature: ", 
                "Error: Temperature must be between -273 and 1000!\n", 
                               -273.0, 1000.0);
    cout << "You entered: " << temp << "\n\n";
    
    //edge case
    cout << "TEST 10: Enter exactly 0 (testing edge case):\n";
    long zero_test = input_protect("Enter 0: ", 
                                  "Error: Must be between -1 and 1!\n", 
                                  -1L, 1L);

    cout << "You entered: " << zero_test << "\n\n";
    
    cout << "===== ALL TESTS COMPLETED SUCCESSFULLY! =====\n";
    cout << "The input protection library is working correctly.\n";
    
    return 0;
}

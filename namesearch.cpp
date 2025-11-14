#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <cctype>

using namespace std;

size_t strcmp_ncase(const string & a, const string & b)
{
    size_t len = max(a.length(), b.length());
    for(size_t i = 0; i < len; ++i)
    {
        char c_a = (i < a.length()) ? 
        static_cast<char>
        (tolower (static_cast<unsigned char>(a[i]))) : '\0';
        char c_b = (i < b.length()) ? 
        static_cast<char>
        (tolower(static_cast<unsigned char>(b[i]))) : '\0';
        if(c_a != c_b)
        {
            return c_a - c_b;
        }

    }

    return 0;

}

string num_suffix(size_t num)
{
    if(num % 100 >= 11 && num % 100 <= 13)
        return "th";

    switch(num % 10)
    {
        case 1: return "st";
        case 2: return "nd";
        case 3: return "rd";    
        default: return "th";
    }
}

int main(void)
{
    string filename, target, line, response;

    cout << "\n\tWelcome to the Name Searching Program!!!\n";

    cout << "Please enter the name of your names file: ";
    getline(cin, filename);

    ifstream in_file(filename);
    while (!in_file)
    {
        cerr << "Could not open '" 
             << filename 
             << "'. Please enter another name: ";
        getline(cin, filename);
        in_file.open(filename);
    }
    cout << "File '" 
         << filename 
         << "' opened successfully!\n" 
         << endl;

    bool continue_search = true;
    while (continue_search)
    {
        cout << "What name would you like to find in this file? ";
        getline(cin, target);

        in_file.clear();
        in_file.seekg(0, ios::beg);

        size_t pos = 0;
        bool found = false;
        while (getline(in_file, line))
        {
            while(!line.empty() && isspace(line.back()))
            {
                line.pop_back();
            }
            
            ++pos;
            if (strcmp_ncase(line, target) == 0)
            {
                cout << "'" 
                     << line 
                     << "' is the " 
                     << pos 
                     << num_suffix(pos) 
                     << " name in the file!" 
                     << endl;
                found = true;
                break;
            }
        }
        if (!found)
        {
            cout << "'" 
                 << target 
                 << "' was not found in the file." 
                 << endl;
        }

        cout << "\nDo you want to search for another name? (yes/no): ";
        string more;
        getline(cin, more);
        if (more != "yes" && more != "y") 
        {
            continue_search = false;
        }
    }
    in_file.close();

    cout << "\nThank you for using the NSP!!\n"
         << "Where names are never forgotten, "
         << "just waiting to be found again.\n"
         << "See ya later alligator!" 
         << endl;

    return 0;
}



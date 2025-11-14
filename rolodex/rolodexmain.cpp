#include "rolodex.h"
#include <iostream>

using namespace std;

int main()
{
    RolodexEntry entries[MAX_ENTRIES];
    size_t count = 0;
    short choice;

    cout << "Welcome to Your Digital Rolodex!\n";

    do {
        display_main_menu();
        choice = get_main_menu_choice();

        switch (choice) {
            case 1: add_entry(entries, count); 
            break;
            case 2: edit_entry(entries, count); 
            break;
            case 3: delete_entry(entries, count); 
            break;
            case 4: find_entries(entries, count); 
            break;
            case 5: print_all_entries(entries, count); 
            break;
            case 6: save_to_file(entries, count); 
            break;
            case 7: load_from_file(entries, count); 
            break;
            case 8: cout << "\nThank you for using Digital Rolodex!\n"; 
            break;
            default: cout << "\nInvalid choice. Please try again.\n"; 
            break;
        }
    } while (choice != 8);

    return 0;
}

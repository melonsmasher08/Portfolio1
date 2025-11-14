#include "rolodex.h"
#include <iostream>
#include <cstring>
#include <cctype>
#include <iomanip>
#include <fstream>
#include <string>

using namespace std;

const char empty_char = '\0';

RolodexEntry::RolodexEntry() : zip(0), zip_4(0)
{
    strcpy(fName, "");
    strcpy(lname, "");
    strcpy(street, "");
    strcpy(town, "");
    strcpy(state, "");
    strcpy(phone, "");
    strcpy(email, "");
}

RolodexEntry::RolodexEntry(const char* fName_, const char* lName_, 
                           const char* str, const char* town_, 
                           const char* st, long zip_, short zip4_,
                           const char* phone_, const char* email_)
    : zip(zip_), zip_4(zip4_)
{
    strncpy(fName, fName_, MAX_NAME - 1);
    fName[MAX_NAME - 1] = '\0';
    strncpy(lname, lName_, MAX_NAME - 1);
    lname[MAX_NAME - 1] = '\0';
    strncpy(street, str, MAX_STREET - 1);
    street[MAX_STREET - 1] = '\0';
    strncpy(town, town_, MAX_TOWN - 1);
    town[MAX_TOWN - 1] = '\0';
    strncpy(state, st, MAX_STATE - 1);
    state[MAX_STATE - 1] = '\0';
    strncpy(phone, phone_, MAX_PHONE - 1);
    phone[MAX_PHONE - 1] = '\0';
    strncpy(email, email_, MAX_EMAIL - 1);
    email[MAX_EMAIL - 1] = '\0';
}

// Accessors
const char* RolodexEntry::get_FirstName() const { return fName; }
const char* RolodexEntry::get_LastName() const { return lname; }
const char* RolodexEntry::get_Street() const { return street; }
const char* RolodexEntry::get_Town() const { return town; }
const char* RolodexEntry::get_State() const { return state; }
long RolodexEntry::get_Zip() const { return zip; }
short RolodexEntry::get_Zip4() const { return zip_4; }
const char* RolodexEntry::get_Phone() const { return phone; }
const char* RolodexEntry::get_Email() const { return email; }

// Mutators
void RolodexEntry::set_FirstName(const char* fName_)
{
    strncpy(fName, fName_, MAX_NAME - 1);
    fName[MAX_NAME - 1] = '\0';
}

void RolodexEntry::set_LastName(const char* lName_)
{
    strncpy(lname, lName_, MAX_NAME - 1);
    lname[MAX_NAME - 1] = '\0';
}

void RolodexEntry::set_Street(const char* str)
{
    strncpy(street, str, MAX_STREET - 1);
    street[MAX_STREET - 1] = '\0';
}

void RolodexEntry::set_Town(const char* town_)
{
    strncpy(town, town_, MAX_TOWN - 1);
    town[MAX_TOWN - 1] = '\0';
}

void RolodexEntry::set_State(const char* st)
{
    strncpy(state, st, MAX_STATE - 1);
    state[MAX_STATE - 1] = '\0';
}

void RolodexEntry::set_Zip(long zip_) { zip = zip_; }
void RolodexEntry::set_Zip4(short zip4_) { zip_4 = zip4_; }

void RolodexEntry::set_Phone(const char* phone_)
{
    strncpy(phone, phone_, MAX_PHONE - 1);
    phone[MAX_PHONE - 1] = '\0';
}

void RolodexEntry::set_Email(const char* email_)
{
    strncpy(email, email_, MAX_EMAIL - 1);
    email[MAX_EMAIL - 1] = '\0';
}

// Display
void RolodexEntry::show() const
{
    cout << left << setw(15) << fName << setw(15) << lname
         << setw(25) << street << setw(15) << town << setw(5) << state;

    if (zip > 0)
    {
        cout << setw(6) << zip;
        if (zip_4 > 0)
        {
            cout << "-" << setw(4) << setfill('0') << zip_4 
            << setfill(' ');
        }
        else
        {
            cout << setw(6) << "";
        }
    }
    else
    {
        cout << setw(11) << "";
    }

    cout << setw(15) << phone << setw(25) << email << endl;
}

// Search function
bool RolodexEntry::match_Search(const char* search_term, 
                                short search_type) const
{
    auto case_insensitive_search = [](const char* haystack, 
                                      const char* needle) 
    {
        if (strlen(needle) == 0) return true;
        if (strlen(haystack) == 0) return false;
        
        char hay_lower[1000], needle_lower[1000];
        strcpy(hay_lower, haystack);
        strcpy(needle_lower, needle);
        
        for (size_t i = 0; i < strlen(hay_lower); i++)
            hay_lower[i] = static_cast<char>(tolower(hay_lower[i]));
        for (size_t i = 0; i < strlen(needle_lower); i++)
            needle_lower[i] = static_cast<char>(tolower(needle_lower[i]));
        
        return strstr(hay_lower, needle_lower) != nullptr;
    };

    switch (search_type)
    {
    case 1:
    {
        char full_name[MAX_NAME * 2 + 2];
        strcpy(full_name, fName);
        strcat(full_name, " ");
        strcat(full_name, lname);
        return case_insensitive_search(full_name, search_term);
    }
    case 2:
    {
        char full_address[MAX_STREET + MAX_TOWN + MAX_STATE + 50];
        strcpy(full_address, street);
        strcat(full_address, " ");
        strcat(full_address, town);
        strcat(full_address, " ");
        strcat(full_address, state);
        return case_insensitive_search(full_address, search_term);
    }
    case 3:
        return case_insensitive_search(phone, search_term);
    case 4:
        return case_insensitive_search(email, search_term);
    default:
        return false;
    }
}

// Utility functions
void print_all_entries(RolodexEntry entries[], size_t count)
{
    if (count == 0)
    {
        cout << "\nNo entries in rolodex.\n";
        return;
    }
    cout << "\n--- All Rolodex Entries ---\n";
    cout << left 
         << setw(15) 
         << "First Name" 
         << setw(15) 
         << "Last Name" 
         << setw(25) 
         << "Street" 
         << setw(15) 
         << "Town" 
         << setw(5) 
         << "State" 
         << setw(11) 
         << "ZIP" 
         << setw(15) 
         << "Phone" 
         << setw(25) 
         << "Email" 
         << endl;
    cout << string(125, '-') << endl;
    for (size_t i = 0; i < count; i++)
    {
        entries[i].show();
    }
    cout << "\nTotal entries: " << count << "/" << MAX_ENTRIES << endl;
}

short select_entry(RolodexEntry entries[], size_t count, 
                   const std::string &prompt)
{
    (void)entries;
    short choice;
    do
    {
        cout << prompt << " (1-" << count << "): ";
        cin >> choice;
        cin.ignore();
        if (choice < 1 || choice > static_cast<short>(count))
            cout << "Invalid choice. Please enter a number between 1 and " 
                 << count << ".\n";
        else
            return choice - 1;
    } while (true);
}

// Menu functions implementation
void display_main_menu()
{
    cout << "\n*************************\n"
         << "Digital Rolodex Menu\n"
         << "****************************\n"
         << "1) Add entry\n"
         << "2) Edit entry\n"
         << "3) Delete entry\n"
         << "4) Find entry\n"
         << "5) Print all entries\n"
         << "6) Save to file\n"
         << "7) Load from file\n"
         << "8) Quit\n"
         << "*******************************************\n"
         << "Choose by number (1-8) or letter (A/E/D/F/P/S/L/Q)"
         << endl;
}   

void display_find_menu()
{
    cout << "\n==========================================\n";
    cout << "              FIND ENTRY MENU\n";
    cout << "==========================================\n";
    cout << "1) find by Name\n"
         << "2) find by Address\n"
         << "3) find by Phone number\n"
         << "4) find by Email address\n"
         << "5) Return to Main Menu\n"
         << "==========================================\n"
         << "Choose by number (1-5) or letter (N/A/P/E/R)";
}

short get_main_menu_choice()
{
    string input;
    cout << "\nYour choice: ";
    getline(cin, input);
    
    if (input.empty()) return -1;
    
    if (isdigit(input[0])) 
    {
        short choice = input[0] - '0';
        if (choice >= 1 && choice <= 8) 
        {
            return choice;
        }
    }

    char first_char = static_cast<char>(toupper(input[0]));
    switch (first_char)
    {
        case 'A': return 1;  
        case 'E': return 2;  
        case 'D': return 3;  
        case 'F': return 4;  
        case 'P': return 5;  
        case 'S': return 6;  
        case 'L': return 7;  
        case 'Q': return 8;  
        default: return -1;
    }
}

short get_find_menu_choice()
{
    string input;
    cout << "\nYour choice: ";
    getline(cin, input);
    
    if (input.empty()) return -1;
    
    if (isdigit(input[0])) {
        short choice = input[0] - '0';
        if (choice >= 1 && choice <= 5) {
            return choice;
        }
    }
    
    char first_char = static_cast<char>(toupper(input[0]));
    switch (first_char) {
        case 'N': return 1;  
        case 'A': return 2;  
        case 'P': return 3;  
        case 'E': return 4;  
        case 'R': return 5;  
        default: return -1;
    }
}

void add_entry(RolodexEntry entries[], size_t& count)
{
    if (count >= MAX_ENTRIES) 
    {
        cout << "\nRolodex is full (" 
             << MAX_ENTRIES 
             << " entries maximum)!\n";

        cout << "You can either:\n";
        cout << "1) Return to main menu\n";
        cout << "2) Overwrite an existing entry\n";
        cout << "Your choice (1 or 2): ";
        
        short choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 2) 
        {
            print_all_entries(entries, count);
            short index = select_entry(entries, count, 
                        "Which entry do you want to overwrite? ");
            if (index >= 0) 
            {
                // Will be handled below
            } 
            else 
            {
                return;
            }
        } 
        else 
        {
            return;
        }
    }
    
    cout << "\n--- Add New Entry ---\n";
    string fname, lname, street, town, state, phone, email;
    long zip;
    short zip4;
    
    cout << "First Name: ";
    getline(cin, fname);
    cout << "Last Name: ";
    getline(cin, lname);
    cout << "Street Address: ";
    getline(cin, street);
    cout << "Town: ";
    getline(cin, town);
    cout << "State: ";
    getline(cin, state);
    cout << "ZIP Code (0 if none): ";
    cin >> zip;
    cout << "ZIP+4 (0 if none): ";
    cin >> zip4;
    cin.ignore();
    cout << "Phone: ";
    getline(cin, phone);
    cout << "Email: ";
    getline(cin, email);
    
    if (count < MAX_ENTRIES) 
    {
        entries[count] = RolodexEntry(fname.c_str(), lname.c_str(), 
                                      street.c_str(), town.c_str(), 
                                      state.c_str(), zip, zip4,
                                      phone.c_str(), email.c_str());
        count++;
        cout << "Entry added successfully!\n";
    } 
    else 
    {
        short index = select_entry(entries, count, 
                            "Which entry do you want to overwrite? ");
        if (index >= 0) {
            entries[index] = RolodexEntry(fname.c_str(), lname.c_str(), 
                                          street.c_str(), town.c_str(), 
                                          state.c_str(), zip, zip4,
                                          phone.c_str(), email.c_str());
            cout << "Entry overwritten successfully!\n";
        }
    }
}

void edit_entry(RolodexEntry entries[], size_t count)
{
    if (count == 0) {
        cout << "\nNo entries to edit.\n";
        return;
    }
    
    cout << "\n--- Edit Entry ---\n";
    cout << "1) Select entry to edit\n";
    cout << "2) Return to main menu\n";
    cout << "Your choice (1 or 2): ";
    
    short choice;
    cin >> choice;
    cin.ignore();
    
    if (choice != 1) 
    {
        return;
    }
    
    print_all_entries(entries, count);
    short index = select_entry(entries, count, 
                               "Which entry do you want to edit? ");
    
    if (index < 0) 
    {
        return;
    }
    
    cout << "\n--- Editing Entry ---\n";
    cout << "Press ENTER to keep current value, or type new value:\n";
    
    string input;
    
    cout << "First Name [" << entries[index].get_FirstName() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_FirstName(input.c_str());
    }
    
    cout << "Last Name [" << entries[index].get_LastName() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_LastName(input.c_str());
    }
    
    cout << "Street [" << entries[index].get_Street() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_Street(input.c_str());
    }
    
    cout << "Town [" << entries[index].get_Town() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_Town(input.c_str());
    }
    
    cout << "State [" << entries[index].get_State() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_State(input.c_str());
    }
    
    cout << "ZIP [" << entries[index].get_Zip() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_Zip(stol(input));
    }
    
    cout << "ZIP+4 [" << entries[index].get_Zip4() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_Zip4(static_cast<short>(stoi(input)));
    }
    
    cout << "Phone [" << entries[index].get_Phone() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_Phone(input.c_str());
    }
    
    cout << "Email [" << entries[index].get_Email() << "]: ";
    getline(cin, input);
    if (!input.empty()) 
    {
        entries[index].set_Email(input.c_str());
    }
    
    cout << "Entry updated successfully!\n";
}

void delete_entry(RolodexEntry entries[], size_t& count)
{
    if (count == 0) {
        cout << "\nNo entries to delete.\n";
        return;
    }
    cout << "\n--- Delete Entry ---\n"
         << "1) Select entry to delete\n"
         << "2) Return to main menu\nYour choice (1 or 2): ";
    short choice; cin >> choice; cin.ignore();
    if (choice != 1) return;

    print_all_entries(entries, count);
    short index = select_entry(entries, count, 
                               "Which entry do you want to delete? ");
    if (index < 0) return;

    for (size_t i = index; i < count - 1; i++) {
        entries[i] = entries[i + 1];
    }
    count--;

    cout << "Entry deleted successfully!\n";
}

void find_entries(RolodexEntry entries[], size_t count)
{
    if (count == 0) {
        cout << "\nNo entries to search.\n";
        return;
    }

    short choice;
    string search_term;

    do {
        display_find_menu();
        choice = get_find_menu_choice();

        if (choice >= 1 && choice <= 4) 
        {
            cout << "Enter search term: ";
            getline(cin, search_term);

            cout << "\nSearch results:\n";
            print_header();

            bool found = false;
            for (size_t i = 0; i < count; i++) 
            {
                if (entries[i].match_Search(search_term.c_str(), choice)) 
                {
                    entries[i].show();
                    found = true;
                }
            }
            if (!found) cout << "No matches found.\n";
        } 
        else if (choice != 5) 
        {
            cout << "\nInvalid choice. Please try again.\n";
        }
    } while (choice != 5);
}

void save_to_file(RolodexEntry entries[], size_t count)
{
    if (count == 0) 
    {
        cout << "\nNo entries to save.\n";
        return;
    }
    string filename;
    cout << "Enter filename to save to: ";
    getline(cin, filename);

    FILE* file = fopen(filename.c_str(), "w");
    if (!file) 
    {
        cout << "Error: Could not open file for writing.\n";
        return;
    }

    fprintf(file, "%zu\n", count);

    for (size_t i = 0; i < count; i++) 
    {
        fprintf(file, "%s|%s|%s|%s|%s|%ld|%hd|%s|%s\n",
                entries[i].get_FirstName(),
                entries[i].get_LastName(),
                entries[i].get_Street(),
                entries[i].get_Town(),
                entries[i].get_State(),
                entries[i].get_Zip(),
                entries[i].get_Zip4(),
                entries[i].get_Phone(),
                entries[i].get_Email());
    }
    fclose(file);
    cout << "Successfully saved " 
         << count 
         << " entries to " 
         << filename 
         << endl;
}

void load_from_file(RolodexEntry entries[], size_t& count)
{
    string filename;
    cout << "Enter filename to load from: ";
    getline(cin, filename);

    FILE* file = fopen(filename.c_str(), "r");
    if (!file) 
    {
        cout << "Error: Could not open file for reading.\n";
        return;
    }

    if (count > 0) 
    {
        cout << "You currently have " << count << " entries.\n"
             << "1) Overwrite current entries\n"
             << "2) Merge with current entries (if room)\n"
             << "3) Cancel loading\n"
             << "Your choice (1-3): ";
        short choice; 
        cin >> choice; cin.ignore();
        if (choice == 3) 
        {
            fclose(file);
            return;
        }
        else if (choice == 1) 
        {
            count = 0;
        }
    }
    size_t file_count;
    fscanf(file, "%zu\n", &file_count);

    size_t loaded = 0;
    char fname[MAX_NAME], lname[MAX_NAME], street[MAX_STREET],
         town[MAX_TOWN], state[MAX_STATE], phone[MAX_PHONE], 
         email[MAX_EMAIL];
    long zip; short zip4;

    for (size_t i = 0; i < file_count && count < MAX_ENTRIES; i++) 
    {
        if (fscanf(file, 
    "%49[^|]|%49[^|]|%49[^|]|%29[^|]|%2[^|]|%ld|%hd|%14[^|]|%49[^\n]\n",
                   fname, lname, street, town, state, &zip, &zip4, 
                   phone, email) == 9) 
        {
            entries[count] = RolodexEntry(fname, lname, street, 
                                          town, state, zip, zip4, 
                                          phone, email);
            count++;
            loaded++;
        }
    }
    fclose(file);
    cout << "Successfully loaded " 
         << loaded 
         << " entries from " 
         << filename 
         << endl;
    if (loaded < file_count) {
        cout << "Note: " 
             << (file_count - loaded) 
             << " entries were not loaded due to space limitations.\n";
    }
}

// Add missing print_header function
void print_header()
{
   cout << "\n" << left << setw(15) << "First Name" << setw(15) 
        << "Last Name" << setw(25) << "Street" << setw(15) << "Town"
        << setw(5) << "State" << setw(11) << "ZIP"
        << setw(15) << "Phone" << setw(25) << "Email" << endl;
   cout << string(125, '-') << endl; 
}

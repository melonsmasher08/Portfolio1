#ifndef ROLODEX_H
#define ROLODEX_H

#include <cstddef>
#include <string>

inline constexpr size_t MAX_ENTRIES = 100;
const size_t MAX_NAME = 50;
const size_t MAX_STREET = 50;
const size_t MAX_TOWN = 30;
const size_t MAX_STATE = 3;
const size_t MAX_PHONE = 15;
const size_t MAX_EMAIL = 50;

class RolodexEntry
{
private:
    char fName[MAX_NAME];
    char lname[MAX_NAME];
    char street[MAX_STREET];
    char town[MAX_TOWN];
    char state[MAX_STATE];
    long zip;
    short zip_4;
    char phone[MAX_PHONE];
    char email[MAX_EMAIL];

public:
    // Constructors
    RolodexEntry();
    RolodexEntry(const char* fname, const char* lname, const char* str,
                 const char* town, const char* st, long z, short z4, 
                 const char* ph, const char* em);

    // Accessors
    const char* get_FirstName() const;
    const char* get_LastName() const;
    const char* get_Street() const;
    const char* get_Town() const;
    const char* get_State() const;
    long get_Zip() const;
    short get_Zip4() const;
    const char* get_Phone() const;
    const char* get_Email() const;

    // Mutators
    void set_FirstName(const char* fname);
    void set_LastName(const char* lname);
    void set_Street(const char* str);
    void set_Town(const char* town);
    void set_State(const char* st);
    void set_Zip(long z);
    void set_Zip4(short z4);
    void set_Phone(const char* ph);
    void set_Email(const char* em);

    // Display and search
    void show() const;
    bool match_Search(const char* search_term, short search_type) const;
};

// Utility functions
void print_header();
void print_all_entries(RolodexEntry entries[], size_t count);
short select_entry(RolodexEntry entries[], size_t count, 
                   const std::string & prompt);


// Menu functions
void display_main_menu();
void display_find_menu();
short get_main_menu_choice();
short get_find_menu_choice();
void add_entry(RolodexEntry entries[], size_t& count);
void edit_entry(RolodexEntry entries[], size_t count);
void delete_entry(RolodexEntry entries[], size_t& count);
void find_entries(RolodexEntry entries[], size_t count);
void save_to_file(RolodexEntry entries[], size_t count);
void load_from_file(RolodexEntry entries[], size_t& count);

#endif

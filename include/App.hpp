#pragma once

#include <iostream>
#include <string>
#include <limits>

#include "ContactList.hpp"


namespace App
{
    constexpr const char* BLOCK_SEP = "#######################################";
    constexpr const char* LINE_SEP  = "----------------------------------------";
    constexpr const char* FIELD_SEP  = "----";
    
    std::string waitInput();
    void pause();
    void clearScreen();
    void welcome();
    void menu();
    void displayAll(const ContactList& ls);
    Contact* findConfirm(ContactList& ls, const std::string& action);
    void addContact(ContactList& ls);
    void delContact(ContactList& ls);
    void editContact(ContactList& ls);
    void findContact(ContactList& ls);
    void sortContact(ContactList& ls);
    void displayGroup(ContactList& ls);
    void manageGroups(ContactList& ls);
    void exitApp();
}
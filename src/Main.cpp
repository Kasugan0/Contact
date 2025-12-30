#include <iostream>

#include "App.hpp"
#include "ContactList.hpp"


int main()
{
    ContactList contactLs;
    const std::string filename = "contacts.txt";
    contactLs.loadFrom(filename);
    
    App::welcome();
    while (true)
    {
        App::menu();
        std::string choice = App::waitInput();
        if (choice == "0")
        {
            contactLs.saveTo(filename);
            App::exitApp();
            break;
        }
        else if (choice == "1") App::displayAll(contactLs);
        else if (choice == "2") App::addContact(contactLs);
        else if (choice == "3") App::delContact(contactLs);
        else if (choice == "4") App::editContact(contactLs);
        else if (choice == "5") App::findContact(contactLs);
        else if (choice == "6") App::sortContact(contactLs);
        else if (choice == "7") App::displayGroup(contactLs);
        else if (choice == "8") App::manageGroups(contactLs);
        else std::cout << "输入有误！" << std::endl;
        App::pause();
    }
    return 0;
}
#pragma once

#include <functional>
#include <iostream>
#include <string>


struct Contact
{
    std::string name;
    std::string number;
    std::string note;
    std::string group;

    Contact(const std::string& name, const std::string& number, const std::string& note = "", const std::string& group = "")
        : name(name), number(number), note(note), group(group) {}
};


struct Node
{
    Contact data;
    Node* nxt;

    Node(const Contact& contact) : data(contact), nxt(nullptr) {}
};


class ContactList
{
private:
    Node* head;
    size_t sz;
    Node* merge(Node* l, Node* r, const std::function<bool(const Contact&, const Contact&)>& lessEq);
    Node* mergeSort(Node* head, size_t sz, const std::function<bool(const Contact&, const Contact&)>& lessEq);
    
public:
    ContactList();
    ~ContactList();

    ContactList(const ContactList& other);
    ContactList(ContactList&& other) noexcept;
    ContactList& operator=(const ContactList& other);
    ContactList& operator=(ContactList&& other) noexcept;

    size_t size() const;

    static void displayOne(const Contact& one);
    void displayAll() const;

    void insert(const Contact& contact);
    void pushFront(const Contact& contact);
    bool remove(Contact* ptr);
    ContactList find(const std::string& mode, const std::string& query) const;
    Contact* match(const std::string& mode, const std::string& query) const;
    bool edit(Contact* oldCont, const std::string& mode, const std::string& data);
    bool sort(const std::string& mode);

    void forEachGroup(const std::function<void(const std::string&, size_t)>& callback) const;
    bool saveTo(const std::string& filename) const;
    bool loadFrom(const std::string& filename);
};



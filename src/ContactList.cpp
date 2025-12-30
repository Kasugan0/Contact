#include <cctype>
#include <functional>
#include <fstream>

#include "ContactList.hpp"
#include "App.hpp"


Node *ContactList::merge(Node *l, Node *r, const std::function<bool(const Contact &, const Contact &)> &lessEq)
{
    if (!l) return r;
    if (!r) return l;

    Node dummy(Contact("", ""));
    Node *tail = &dummy;

    while (l && r)
    {
        if (lessEq(l->data, r->data))
        {
            tail->nxt = l;
            tail = l;
            l = l->nxt;
        }
        else
        {
            tail->nxt = r;
            tail = r;
            r = r->nxt;
        }
    }

    tail->nxt = l ? l : r;
    return dummy.nxt;
}

Node *ContactList::mergeSort(Node *head, size_t sz, const std::function<bool(const Contact &, const Contact &)> &lessEq)
{
    if (sz <= 1) return head;

    Node *mid = head;
    for (size_t i = 0; i < sz / 2 - 1; i++) mid = mid->nxt;

    Node *r = mid->nxt;
    mid->nxt = nullptr;

    Node *l = mergeSort(head, sz / 2, lessEq);
    r = mergeSort(r, sz - sz / 2, lessEq);

    return merge(l, r, lessEq);
}

ContactList::ContactList()
{
    head = nullptr, sz = 0;
}

ContactList::~ContactList()
{
    Node *cur = head;
    while (cur != nullptr)
    {
        Node *t = cur;
        cur = cur->nxt;
        delete t;
    }
}

ContactList::ContactList(const ContactList &other) : head(nullptr), sz(0)
{
    Node *cur = other.head;
    Node **tail = &head;
    while (cur)
    {
        *tail = new Node(cur->data);
        tail = &((*tail)->nxt);
        cur = cur->nxt;
        sz++;
    }
}

ContactList &ContactList::operator=(const ContactList &other)
{
    if (this == &other) return *this;
    ContactList t(other);
    std::swap(head, t.head);
    std::swap(sz, t.sz);
    return *this;
}

ContactList::ContactList(ContactList &&other) noexcept : head(other.head), sz(other.sz)
{
    other.head = nullptr;
    other.sz = 0;
}

ContactList &ContactList::operator=(ContactList &&other) noexcept
{
    if (this == &other) return *this;

    ContactList tmp(std::move(other));
    std::swap(head, tmp.head);
    std::swap(sz, tmp.sz);
    return *this;
}

size_t ContactList::size() const
{
    return sz;
}

void ContactList::displayOne(const Contact &one)
{
    std::cout << App::LINE_SEP << std::endl;
    std::cout << "姓名：" << one.name << std::endl;
    std::cout << "电话：" << one.number << std::endl;
    if (!one.note.empty()) std::cout << "备注：" << one.note << std::endl;
    if (!one.group.empty()) std::cout << "分组：" << one.group << std::endl;
    std::cout << App::LINE_SEP << std::endl;
}

void ContactList::displayAll() const
{
    if (!sz)
    {
        std::cout << App::LINE_SEP << std::endl;
        std::cout << "无联系人" << std::endl;
        std::cout << App::LINE_SEP << std::endl;
        return;
    }
    for (auto cur = head; cur != nullptr; cur = cur->nxt) displayOne(cur->data);
}

void ContactList::insert(const Contact &contact)
{
    Node *newNode = new Node(contact);

    if (head == nullptr || contact.name < head->data.name)
    {
        newNode->nxt = head;
        head = newNode;
        sz++;
        return;
    }

    Node *prev = head, *cur = head;

    while (cur != nullptr && cur->data.name < contact.name)
    {
        prev = cur;
        cur = cur->nxt;
    }

    if (cur != nullptr && cur->data.name == contact.name)
    {
        cur->data = contact;
        delete newNode;
        return;
    }

    newNode->nxt = cur;
    prev->nxt = newNode;
    sz++;
}

void ContactList::pushFront(const Contact &contact)
{
    Node *newNode = new Node(contact);
    newNode->nxt = head;
    head = newNode;
    sz++;
}

bool ContactList::remove(Contact *ptr)
{
    if (ptr == nullptr || head == nullptr) return false;

    Node *toDel = nullptr;
    if (&(head->data) == ptr)
    {
        toDel = head;
        head = head->nxt;
    }
    else
        for (Node *cur = head; cur->nxt != nullptr; cur = cur->nxt)
            if (&(cur->nxt->data) == ptr)
            {
                toDel = cur->nxt;
                cur->nxt = cur->nxt->nxt;
                break;
            }

    if (toDel == nullptr) return false;

    sz--;
    delete toDel;
    return true;
}

ContactList ContactList::find(const std::string &mode, const std::string &query) const
{
    ContactList res;
    Node *tail = nullptr;

    std::function<bool(const Contact &)> match = [](const Contact &)
    { return false; };
    if (mode == "name")
        match = [&query](const Contact &c) { return c.name.find(query) != std::string::npos; };
    else if (mode == "number")
        match = [&query](const Contact &c) { return c.number.find(query) != std::string::npos; };
    else if (mode == "note")
        match = [&query](const Contact &c) { return c.note.find(query) != std::string::npos; };
    else if (mode == "group")
        match = [&query](const Contact &c) { return c.group.find(query) != std::string::npos; };
    else if (mode == "short")
    {
        if (query.empty()) return res;
        char queryChar = std::toupper(query[0]);
        match = [queryChar](const Contact &c)
        {
            if (c.name.empty()) return false;
            return std::toupper(c.name[0]) == queryChar;
        };
    }
    else return res;

    for (Node *cur = head; cur != nullptr; cur = cur->nxt)
        if (match(cur->data))
        {
            Node *newNode = new Node(cur->data);
            if (tail == nullptr) res.head = newNode;
            else tail->nxt = newNode;
            tail = newNode;
            res.sz++;
        }

    return res;
}

Contact *ContactList::match(const std::string &mode, const std::string &query) const
{
    std::function<bool(const Contact &)> match = [](const Contact &)
    { return false; };
    if (mode == "name")
        match = [&query](const Contact &c) { return c.name == query; };
    else if (mode == "number")
        match = [&query](const Contact &c) { return c.number == query; };
    else if (mode == "note")
        match = [&query](const Contact &c) { return c.note == query; };
    else return nullptr;

    for (Node *cur = head; cur != nullptr; cur = cur->nxt)
        if (match(cur->data)) return &(cur->data);

    return nullptr;
}

// 调用方的 matched 指针在函数返回后变为悬空指针，不应再使用
bool ContactList::edit(Contact *oldCont, const std::string &mode, const std::string &data)
{
    if (oldCont == nullptr) return false;

    if (mode == "name")
    {
        Contact newCont = *oldCont;
        newCont.name = data;
        remove(oldCont);
        insert(newCont);
    }
    else if (mode == "number") oldCont->number = data;
    else if (mode == "note") oldCont->note = data;
    else if (mode == "group") oldCont->group = data;
    else return false;

    return true;
}

bool ContactList::sort(const std::string &mode)
{
    std::function<bool(const Contact &, const Contact &)> lessEq = [](const Contact &, const Contact &)
    { return false; };
    if (mode == "name")
        lessEq = [](const Contact &a, const Contact &b) { return a.name <= b.name; };
    else if (mode == "number")
        lessEq = [](const Contact &a, const Contact &b) { return a.number <= b.number; };
    else if (mode == "note")
        lessEq = [](const Contact &a, const Contact &b) { return a.note <= b.note; };
    else return false;

    head = mergeSort(head, sz, lessEq);
    return true;
}

void ContactList::forEachGroup(const std::function<void(const std::string &, size_t)> &callback) const
{
    struct GrpNode
    {
        std::string group;
        GrpNode *nxt;
        GrpNode(const std::string &g) : group(g), nxt(nullptr) {}
    };

    GrpNode *doneHead = nullptr;

    for (Node *cur = head; cur != nullptr; cur = cur->nxt)
    {
        if (!cur->data.group.empty())
        {
            bool done = false;
            for (GrpNode *p = doneHead; p != nullptr; p = p->nxt)
                if (p->group == cur->data.group)
                {
                    done = true;
                    break;
                }

            if (!done)
            {
                ContactList grouped = find("group", cur->data.group);
                callback(cur->data.group, grouped.size());

                GrpNode *newGroup = new GrpNode(cur->data.group);
                newGroup->nxt = doneHead;
                doneHead = newGroup;
            }
        }
    }

    while (doneHead != nullptr)
    {
        GrpNode *t = doneHead;
        doneHead = doneHead->nxt;
        delete t;
    }
}

bool ContactList::saveTo(const std::string &filename) const
{
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    for (Node *cur = head; cur != nullptr; cur = cur->nxt)
    {
        file << cur->data.name << std::endl;
        file << cur->data.number << std::endl;
        file << cur->data.note << std::endl;
        file << cur->data.group << std::endl;
        file << App::FIELD_SEP << std::endl;
    }

    file.close();
    return true;
}

bool ContactList::loadFrom(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string line;
    std::string name, number, note, group;
    int field = 0;

    while (std::getline(file, line))
    {
        if (line == App::FIELD_SEP)
        {
            if (!name.empty())
            {
                Contact contact(name, number, note, group);
                insert(contact);
            }
            name.clear();
            number.clear();
            note.clear();
            group.clear();
            field = 0;
        }
        else
            switch (field++)
            {
            case 0:
                name = line;
                break;
            case 1:
                number = line;
                break;
            case 2:
                note = line;
                break;
            case 3:
                group = line;
                break;
            }
    }

    if (!name.empty())
    {
        Contact contact(name, number, note, group);
        insert(contact);
    }

    file.close();
    return true;
}

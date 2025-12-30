#include "App.hpp"


namespace App
{
    std::string waitInput()
    {
        std::string input;
        std::getline(std::cin, input);
        size_t l = input.find_first_not_of(" \t\r\n");
        if (l == std::string::npos) return "";
        size_t r = input.find_last_not_of(" \t\r\n");
        return input.substr(l, r - l + 1);
    }


    void pause()
    {
        std::cout << "请按回车键继续……";
        std::cin.get();
    }


    void clearScreen()
    {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }


    void welcome()
    {
        clearScreen();
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "###############  通讯录  ##############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
    }


    void menu()
    {
        clearScreen();
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "###############  主菜单  ##############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "1 - 展示全部联系人" << std::endl;
        std::cout << "2 - 新建联系人" << std::endl;
        std::cout << "3 - 删除联系人" << std::endl;
        std::cout << "4 - 修改联系人" << std::endl;
        std::cout << "5 - 查找联系人" << std::endl;
        std::cout << "6 - 排序联系人" << std::endl;
        std::cout << "7 - 按分组查看" << std::endl;
        std::cout << "8 - 分组管理" << std::endl;
        std::cout << "0 - 退出" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "请输入你的选择：";
    }


    void displayAll(const ContactList& ls)
    {
        clearScreen();
        ls.displayAll();
    }


    Contact* findConfirm(ContactList& ls, const std::string& action)
    {
        std::cout << "请输入要" << action << "的联系人的姓名：";
        std::string name = waitInput();
        Contact* matched = ls.match("name", name);
        if (!matched)
        {
            std::cout << "未找到联系人！" << std::endl;
            return nullptr;
        }
        std::cout << "请再次确认：" << std::endl;
        ContactList::displayOne(*matched);
        return matched;
    }


    void addContact(ContactList& ls)
    {
        clearScreen();

        std::cout << BLOCK_SEP << std::endl;
        std::cout << "#############  新建联系人  ############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;

        std::cout << "姓名：";
        std::string name = waitInput();
        if (name.empty())
        {
            std::cout << "姓名不能为空！" << std::endl;
            return;
        }
        std::cout << "电话：";
        std::string number = waitInput();
        std::cout << "备注：";
        std::string note = waitInput();
        std::cout << "分组（如：家人、同学等，可为空）：";
        std::string group = waitInput();

        Contact newContact(name, number, note, group);
        ls.insert(newContact);
    }


    void delContact(ContactList& ls)
    {
        clearScreen();

        std::cout << BLOCK_SEP << std::endl;
        std::cout << "#############  删除联系人  ############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;

        Contact* matched = findConfirm(ls, "删除");
        if (matched == nullptr) return;

        std::cout << "是否删除 [y/N]?";
        std::string choice = waitInput();
        if (choice == "y" || choice == "Y")
        {
            ls.remove(matched);
            std::cout << "已成功删除！" << std::endl;
        }
        else std::cout << "删除已取消。" << std::endl;
    }


    void editContact(ContactList& ls)
    {
        clearScreen();

        std::cout << BLOCK_SEP << std::endl;
        std::cout << "#############  编辑联系人  ############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;

        Contact* matched = findConfirm(ls, "编辑");
        if (matched == nullptr) return;

        std::cout << "1 - 编辑姓名" << std::endl;
        std::cout << "2 - 编辑电话" << std::endl;
        std::cout << "3 - 编辑备注" << std::endl;
        std::cout << "4 - 编辑分组" << std::endl;
        std::cout << "0 - 退出" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "请输入你的选择：";
        std::string choice = waitInput();

        std::string mode;
        if (choice == "0") return;
        else if (choice == "1") mode = "name";
        else if (choice == "2") mode = "number";
        else if (choice == "3") mode = "note";
        else if (choice == "4") mode = "group";
        else
        {
            std::cout << "输入有误！" << std::endl;
            return;
        }

        std::cout << "请输入新值：";
        ls.edit(matched, mode, waitInput());
    }


    void findContact(ContactList& ls)
    {
        clearScreen();

        std::cout << BLOCK_SEP << std::endl;
        std::cout << "#############  查找联系人  ############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "1 - 通过姓名查找" << std::endl;
        std::cout << "2 - 通过电话查找" << std::endl;
        std::cout << "3 - 通过备注查找" << std::endl;
        std::cout << "4 - 通过姓名首字母查找" << std::endl;
        std::cout << "0 - 退出" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "请输入你的选择：";

        std::string mode, choice = waitInput();
        if (choice == "0") return;
        else if (choice == "1") mode = "name";
        else if (choice == "2") mode = "number";
        else if (choice == "3") mode = "note";
        else if (choice == "4") mode = "short";
        else
        {
            std::cout << "输入有误！" << std::endl;
            return;
        }

        if (mode == "short") std::cout << "请输入姓名首字母：";
        else std::cout << "请输入查找内容：";
        ContactList found = ls.find(mode, waitInput());

        std::cout << "共找到 " << found.size() << " 个匹配的联系人。" << std::endl;
        found.displayAll();
    }


    void sortContact(ContactList& ls)
    {
        clearScreen();

        std::cout << BLOCK_SEP << std::endl;
        std::cout << "#############  排序联系人  ############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "1 - 通过姓名排序" << std::endl;
        std::cout << "2 - 通过电话排序" << std::endl;
        std::cout << "3 - 通过备注排序" << std::endl;
        std::cout << "0 - 退出" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "请输入你的选择：";

        std::string mode, choice = waitInput();
        if (choice == "0") return;
        else if (choice == "1") mode = "name";
        else if (choice == "2") mode = "number";
        else if (choice == "3") mode = "note";
        else
        {
            std::cout << "输入有误！" << std::endl;
            return;
        }

        ls.sort(mode);
        std::cout << "已经重新排序。" << std::endl;
    }


    void displayGroup(ContactList& ls)
    {
        clearScreen();

        std::cout << BLOCK_SEP << std::endl;
        std::cout << "#############  按分组查看  ############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;
        std::cout << "请输入分组名称（留空查看未分组联系人）：";
        std::string groupName = waitInput();

        ContactList found = ls.find("group", groupName);
        std::cout << "共找到 " << found.size() << " 个匹配的联系人。" << std::endl;
        found.displayAll();
    }


    void manageGroups(ContactList& ls)
    {
        clearScreen();

        std::cout << BLOCK_SEP << std::endl;
        std::cout << "#############  分组管理  #############" << std::endl;
        std::cout << BLOCK_SEP << std::endl;

        size_t count = 0;
        ls.forEachGroup([&count](const std::string& group, size_t size)
        {
            std::cout << ++count << " - " << group << "（" << size << " 个联系人）" << std::endl;
        });

        if (count == 0)
        {
            std::cout << "暂无分组。" << std::endl;
            std::cout << "提示：可以在新建或编辑联系人时设置分组。" << std::endl;
        }
        std::cout << BLOCK_SEP << std::endl;
    }


    void exitApp()
    {
        clearScreen();
        std::cout << "谢谢使用！" << std::endl;
    }
}

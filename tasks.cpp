#include "tasks.h"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

int my_find_first_of(char* str, char c, int pos)
{
    int i = pos;
    while (str[i] != '\0')
    {
        if (str[i] == c)
            return i;
        i++;
    }
    return -1;
}

void task1()
{
    string str;
    cout << "Enter string: ";
    getline(cin, str);

    char c;
    cout << "Enter char to find: ";
    cin >> c;
    cin.ignore();

    size_t pos1 = str.find_first_of(c);

    char* cstr = new char[str.size() + 1];
    strcpy_s(cstr, str.size() + 1, str.c_str());

    int pos2 = my_find_first_of(cstr, c);

    cout << "\nstring::find_first_of: ";
    if (pos1 != string::npos)
        cout << pos1 << endl;
    else
        cout << "not found\n";

    cout << "my_find_first_of: ";
    if (pos2 != -1)
        cout << pos2 << endl;
    else
        cout << "not found\n";

    delete[] cstr;
}

int longestWordLength(string str)
{
    int maxLen = 0, curLen = 0;
    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] != ' ')
            curLen++;
        else
        {
            if (curLen > maxLen)
                maxLen = curLen;
            curLen = 0;
        }
    }
    if (curLen > maxLen)
        maxLen = curLen;
    return maxLen;
}

bool isValidString(string str)
{
    for (char c : str)
    {
        if (c != ' ' && !(c >= 'А' && c <= 'я'))
            return false;
    }
    return true;
}

void processFile()
{
    ifstream in("input.txt");
    ofstream out("output.txt");

    if (!in)
    {
        cout << "Cannot open input.txt\n";
        return;
    }

    string line;
    while (getline(in, line))
    {
        if (isValidString(line))
        {
            int len = longestWordLength(line);
            out << line << " -> " << len << endl;
        }
        else
        {
            out << line << " -> invalid string\n";
        }
    }

    in.close();
    out.close();

    cout << "Processing complete. Check output.txt\n";
}

void menu()
{
    int choice;
    do
    {
        cout << "\n===== MENU =====\n";
        cout << "1 - Task 1\n";
        cout << "2 - Task 2 (console)\n";
        cout << "3 - Task 2 (file)\n";
        cout << "0 - Exit\n";
        cout << "Choice: ";

        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
            task1();
            break;
        case 2:
        {
            string str;
            cout << "Enter string: ";
            getline(cin, str);

            if (isValidString(str))
                cout << "Longest word length: "
                     << longestWordLength(str) << endl;
            else
                cout << "Invalid string\n";
            break;
        }
        case 3:
            processFile();
            break;
        }
    } while (choice != 0);
}

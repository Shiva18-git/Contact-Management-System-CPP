#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

struct Contact
{
    string name, phone, email;
};

vector<Contact> contacts;

void loadContacts()
{
    ifstream file("contacts.txt");
    Contact c;

    while(getline(file, c.name) &&
          getline(file, c.phone) &&
          getline(file, c.email))
    {
        contacts.push_back(c);
    }

    file.close();
}

void saveContacts()
{
    ofstream file("contacts.txt");

    for(int i = 0; i < contacts.size(); i++)
    {
        file << contacts[i].name << endl;
        file << contacts[i].phone << endl;
        file << contacts[i].email << endl;
    }

    file.close();
}

void addContact()
{
    Contact c;

    cout << "Enter name: ";
    cin >> ws;
    getline(cin, c.name);

    if(c.name.empty())
    {
        cout << "Name cannot be empty!\n";
        return;
    }

    cout << "Enter phone: ";
    cin >> c.phone;

    if(c.phone.length() != 10)
    {
        cout << "Phone must have 10 digits!\n";
        return;
    }

    for(int i = 0; i < c.phone.length(); i++)
    {
        if(!isdigit(c.phone[i]))
        {
            cout << "Invalid phone number!\n";
            return;
        }
    }

    for(int i = 0; i < contacts.size(); i++)
    {
        if(contacts[i].phone == c.phone)
        {
            cout << "Phone already exists!\n";
            return;
        }
    }

    cout << "Enter email: ";
    cin >> c.email;

    contacts.push_back(c);
    sort(contacts.begin(), contacts.end(),
         [](Contact a, Contact b)
         {
             return a.name < b.name;
         });

    saveContacts();

    cout << "Contact added successfully!\n";
}

void viewContacts()
{
    if(contacts.empty())
    {
        cout << "No contacts found!\n";
        return;
    }

    cout << "\nName\tPhone\t\tEmail\n";

    for(int i = 0; i < contacts.size(); i++)
    {
        cout << contacts[i].name << "\t"
             << contacts[i].phone << "\t"
             << contacts[i].email << endl;
    }
}

void searchContact()
{
    string key;
    bool found = false;

    cout << "Enter name or phone to search: ";
    cin >> ws;
    getline(cin, key);

    for(int i = 0; i < contacts.size(); i++)
    {
        if(contacts[i].name.find(key) != string::npos ||
           contacts[i].phone.find(key) != string::npos)
        {
            cout << contacts[i].name << " "
                 << contacts[i].phone << " "
                 << contacts[i].email << endl;

            found = true;
        }
    }

    if(!found)
        cout << "Contact not found!\n";
}

void deleteContact()
{
    string phone;
    char confirm;

    cout << "Enter phone number to delete: ";
    cin >> phone;

    for(int i = 0; i < contacts.size(); i++)
    {
        if(contacts[i].phone == phone)
        {
            cout << "Contact: " << contacts[i].name << endl;
            cout << "Confirm delete? (Y/N): ";
            cin >> confirm;

            if(confirm == 'Y' || confirm == 'y')
            {
                contacts.erase(contacts.begin() + i);
                saveContacts();
                cout << "Contact deleted!\n";
            }
            else
                cout << "Deletion cancelled!\n";

            return;
        }
    }

    cout << "Contact not found!\n";
}

int main()
{
    int choice;

    loadContacts();

    do
    {
        cout << "\n1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 1)
            addContact();
        else if(choice == 2)
            viewContacts();
        else if(choice == 3)
            searchContact();
        else if(choice == 4)
            deleteContact();
        else if(choice == 5)
            cout << "Thank you!\n";
        else
            cout << "Invalid choice!\n";

    } while(choice != 5);

    return 0;
}

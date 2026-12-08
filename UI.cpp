#include <iostream>
#include "UI.h"
#include "Exceptions.h"
#include <windows.h>
#include <algorithm>
#include <iterator>
using namespace std;

UI::UI(Service& srv) : srv(srv)
{
}


int UI::readInt(string prompt)
{
    int value;
    cout << prompt;
    while (!(cin >> value)) //fail state
    {
        cin.clear();
        cin.ignore(1000, '\n'); //empty buffer
        cout << "Invalid input! Enter a number: ";
    }
    return value;
}



void UI::printAllDogs()
{
    vector<Dog> all = srv.getAll();
    int i = 0;
    for(const auto& d : all)
    {
        cout << i++ << ": "
            << "Breed: " << d.getBreed() << " | "
            << "Name: " << d.getName() << " | "
            << "Age: " << d.getAge() << " | "
            << "Photo: " << d.getPhotograph() << "\n";
    }
}

void UI::addDog()
{
    string breed, name, photo;
    int age;
    cout << "Enter all 4 fields:" << endl;
    cout << "Breed: ";
    cin >> breed;
    cout << "Name: ";
    cin >> name;
    age = readInt("Age: ");
    cout << "Photo: ";
    cin >> photo;
    try
    {
        srv.add(breed, name, age, photo);
        cout << "Dog added successfully!\n";
    }
    catch (const ValidationException& e)
    {
        cout << "Validation error: " << e.what() << "\n";
    }
    catch (const ServiceException& e)
    {
        cout << "Service error: " << e.what() << "\n";
    }
}

void UI::removeDog()
{
    string name, photo;
    cout << "Enter dog's name: ";
    cin >> name;

    vector<Dog> result = srv.getByName(name);
    if (result.size() == 0)
    {
        cout << "No dogs found with that name!\n";
        return;
    }

    else
    {
        if (result.size() == 1)
        {
            photo = result[0].getPhotograph();
            try {
                srv.remove(photo);
                cout << "Dog removed successfully!\n";
            }
            catch (const ServiceException& e) {
                cout << "Service error: " << e.what() << "\n";
            }
        }
        else
        {
            cout << "\n---List of matching dogs---\n";
            for (int i = 0; i < result.size(); i++)
            {
                cout << i << ": "
                    << "Breed: " << result[i].getBreed() << " | "
                    << "Name: " << result[i].getName() << " | "
                    << "Age: " << result[i].getAge() << " | "
                    << "Photo: " << result[i].getPhotograph() << "\n";
            }
            int ok = 1;
            while (ok)
            {
                cout << "Choose the index of the dog you want to remove: ";
                int index;
                index = readInt("Index: ");
                if (index < 0 || index >= result.size())
                    cout << "Index cannot be negative nor out of range!\n";
                else
                {
                    ok = 0;
                    photo = result[index].getPhotograph();
                    try {
                        srv.remove(photo);
                        cout << "Dog removed successfully!\n";
                    }
                    catch (const ServiceException& e) {
                        cout << "Service error: " << e.what() << "\n";
                    }
                }
            }
        }
    }
}

void UI::updateDog()
{
    string name, photo, newName, newPhoto, newBreed;
    int newAge;
    cout << "Enter dog's name: ";
    cin >> name;

    vector<Dog> result = srv.getByName(name);
    if (result.size() == 0)
    {
        cout << "No dogs found with that name!\n";
        return;
    }

    else
    {
        if (result.size() == 1)
        {
            photo = result[0].getPhotograph();
            cout << "Enter the new info for the dog:\n";
            cout << "Breed: ";
            cin >> newBreed;
            cout << "Name: ";
            cin >> newName;
            newAge = readInt("Age: ");
            cout << "Photo: ";
            cin >> newPhoto;
            try {
                srv.update(photo, newBreed, newName, newAge, newPhoto);
                cout << "Dog updated successfully!\n";
            }
            catch (const ValidationException& e) {
                cout << "Validation error: " << e.what() << "\n";
            }
            catch (const ServiceException& e) {
                cout << "Service error: " << e.what() << "\n";
            }
        }
        else
        {
            cout << "\n---List of matching dogs---\n";
            for (int i = 0; i < result.size(); i++)
            {
                cout << i << ": "
                    << "Breed: " << result[i].getBreed() << " | "
                    << "Name: " << result[i].getName() << " | "
                    << "Age: " << result[i].getAge() << " | "
                    << "Photo: " << result[i].getPhotograph() << "\n";
            }
            int ok = 1;
            while (ok)
            {
                cout << "Choose the index of the dog you want to remove: ";
                int index;
                index = readInt("Index: ");
                if (index < 0 || index >= result.size())
                    cout << "Index cannot be negative nor out of range!\n";
                else
                {
                    ok = 0;
                    photo = result[index].getPhotograph();
                    cout << "Enter the new info for the dog:\n";
                    cout << "Breed: ";
                    cin >> newBreed;
                    cout << "Name: ";
                    cin >> newName;
                    newAge = readInt("Age: ");
                    cout << "Photo: ";
                    cin >> newPhoto;
                    try {
                        srv.update(photo, newBreed, newName, newAge, newPhoto);
                        cout << "Dog updated successfully!\n";
                    }
                    catch (const ValidationException& e) {
                        cout << "Validation error: " << e.what() << "\n";
                    }
                    catch (const ServiceException& e) {
                        cout << "Service error: " << e.what() << "\n";
                    }
                }
            }
        }
    }
}

void UI::adminMenu()
{
    int op;
    do
    {
        cout << "\n---MENU---\n";
        cout << "1. Display all dogs.\n";
        cout << "2. Add a dog.\n";
        cout << "3. Remove a dog.\n";
        cout << "4. Update a dog.\n";
        cout << "0. Exit\n";

        op = readInt("Choose an option: ");

        switch (op)
        {
        case 1:
            printAllDogs(); break;
        case 2:
            addDog(); break;
        case 3:
            removeDog(); break;
        case 4:
            updateDog(); break;
        case 0:
            cout << "Bye!"; break;
        default:
            cout << "Invalid option!\n"; break;
        }
    } while (op != 0);
}


// ---------------------- USER -----------------------
void UI::browseDogs(vector<Dog> list)
{
    if (list.size() == 0)
    {
        cout << "No dogs found!\n";
        return;
    }

    int i = 0;
    int op;

    while (i < list.size())
    {
        cout << "Breed: " << list[i].getBreed() << " | "
            << "Name: " << list[i].getName() << " | "
            << "Age: " << list[i].getAge() << " | "
            << "Photo: " << list[i].getPhotograph() << "\n";

        cout<<"\n Open photo?  (1-yes ; 2-no): ";
        op = readInt("");
        if (op == 1)
            ShellExecuteA(0, 0, list[i].getPhotograph().c_str(), 0, 0, SW_SHOW);

        while (true)
        {
            cout << "\n Adopt the dog? (1-yes ; 2-no): ";
            op = readInt("");
            if (op == 1)
            {
                try
                {
                    srv.adopt(list[i].getPhotograph());
                    break;
                }
                catch (const ServiceException& e)
                {
                    cout << "Error: " << e.what() << "\n";
                    break;
                }
            }
            else if (op == 2)
                break;
            else
                cout << "Invalid choice!";
        }

        while (true)
        {
            int c;
            cout << "\n Next? (1-yes ; 2-no): ";
            c = readInt("");
            if (c == 1)
            {
                i++;
                break;
            }
            else
            {
                if (c == 2)
                    return;
                else
                    cout << "Invalid choice!";
            }
        }

        if (i == list.size())
        {
            i = 0;
            cout << "\n --> Remark: You have finished the list!\n";
            cout << endl;
        }
    }
}


void UI::displayAdoptions()
{
    srv.openAdoptionFile();
}

void UI::userMenu()
{
    int op;
    do
    {
        cout << "\n---MENU---\n";
        cout << "1. Display all dogs one by one.\n";
        cout << "2. See all the dogs of a given breed.\n";
        cout << "3. See adoption list.\n";
        cout << "0. Exit\n";

        op = readInt("Choose an option: ");

        switch (op)
        {
        case 1:
            browseDogs(srv.getAll()); break;
        case 2:
        {
            string breed;
            int age;
            cout << "Enter breed (or press Enter for all): ";
            cin.ignore();
            getline(cin, breed);
            age = readInt("Enter max age: ");
            browseDogs(srv.getByBreedAndAge(breed, age));
            break;
        }
        case 3:
            displayAdoptions(); break;
        case 0:
            cout << "Bye!"; break;
        default:
            cout << "Invalid option!\n"; break;
        }
    } while (op != 0);
}

void UI::run()
{
    int op;
    cout << "1. Administrator mode\n";
    cout << "2. User mode\n";
    op = readInt("Choose mode: ");
    switch (op)
    {
    case 1: adminMenu(); break;
    case 2: userMenu(); break;
    default: cout << "Invalid option!\n"; break;
    }
}
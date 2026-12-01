
#include "GuestManager.h"
#include <iostream>
#include <fstream>
#include <limits>

using namespace std;

GuestManager::GuestManager()
{
    guestCount = 0;
    nextTicketId = 1001;
    ticketCount = 0;
    guestInside = 0;

    for (int i = 0; i < MAX; i++)
    {
        guest[i] = Guest();
        registered[i] = false;
    }

    loadGuests();
}

void GuestManager::saveGuests() const
{
    ofstream file("guests.txt");

    if (!file)
    {
        cout << "Error saving guest data!" << endl;
        return;
    }

    file << nextTicketId << endl;
    file << ticketCount << endl;
    file << guestCount << endl;
    file << guestInside << endl;

    for (int i = 0; i < MAX; i++)
    {
        if (registered[i])
        {
            file << guest[i].ID << endl;
            file << guest[i].name << endl;
            file << guest[i].entered << endl;
            file << guest[i].inside << endl;
        }
    }
}

void GuestManager::loadGuests()
{
    ifstream file("guests.txt");

    if (!file)
        return;

    file >> nextTicketId;
    file >> ticketCount;
    file >> guestCount;
    file >> guestInside;

    file.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < ticketCount && i < MAX; i++)
    {
        int id;
        string name;
        bool entered, inside;

        file >> id;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(file, name);

        file >> entered;
        file >> inside;

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        guest[i] = Guest(id, name);
        guest[i].entered = entered;
        guest[i].inside = inside;
        registered[i] = true;
    }
}

int GuestManager::searchByID(int id) const
{
    for (int i = 0; i < MAX; i++)
    {
        if (registered[i] && guest[i].ID == id)
            return i;
    }

    return -1;
}

int GuestManager::searchByName(const string& name) const
{
    for (int i = 0; i < MAX; i++)
    {
        if (registered[i] && guest[i].name == name)
            return i;
    }

    return -1;
}

int GuestManager::searchGuest()
{
    int choice;

    cout << "Search Guest By:" << endl;
    cout << "1. Ticket ID" << endl;
    cout << "2. Name" << endl;
    cout << "Enter choice: ";

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        return -1;
    }

    if (choice == 1)
    {
        int id;

        cout << "Enter Ticket ID: ";

        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!" << endl;
            return -1;
        }

        return searchByID(id);
    }
    else if (choice == 2)
    {
        string name;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Guest Name: ";
        getline(cin, name);

        return searchByName(name);
    }

    cout << "Invalid choice!" << endl;
    return -1;
}

void GuestManager::displayGuestDetail(int index) const
{
    if (index == -1)
    {
        cout << "Guest not found!" << endl;
        return;
    }

    cout << "\nGuest Details" << endl;
    cout << "Ticket ID: " << guest[index].ID << endl;
    cout << "Name: " << guest[index].name << endl;
    cout << "Entered Before: "
         << (guest[index].entered ? "Yes" : "No") << endl;
    cout << "Currently Inside: "
         << (guest[index].inside ? "Yes" : "No") << endl;
}

void GuestManager::registerGuest()
{
    if (ticketCount >= MAX)
    {
        cout << "Maximum capacity reached!" << endl;
        return;
    }

    string name;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Guest Name: ";
    getline(cin, name);

    if (name.empty())
    {
        cout << "Name cannot be empty!" << endl;
        return;
    }

    int index = -1;

    for (int i = 0; i < MAX; i++)
    {
        if (!registered[i])
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "No available registration slot!" << endl;
        return;
    }

    guest[index] = Guest(nextTicketId, name);
    registered[index] = true;

    cout << "\nRegistration Successful!" << endl;
    cout << "Ticket ID: " << nextTicketId << endl;

    nextTicketId++;
    ticketCount++;

    saveGuests();
}

void GuestManager::searchGuestDetails()
{
    int index = searchGuest();
    displayGuestDetail(index);
}

void GuestManager::updateGuest()
{
    int index = searchGuest();

    if (index == -1)
    {
        cout << "Guest not found!" << endl;
        return;
    }

    string newName;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Name: ";
    getline(cin, newName);

    if (newName.empty())
    {
        cout << "Name cannot be empty!" << endl;
        return;
    }

    guest[index].name = newName;

    cout << "Guest information updated successfully!" << endl;

    saveGuests();
}

void GuestManager::deleteGuest()
{
    int index = searchGuest();

    if (index == -1)
    {
        cout << "Guest not found!" << endl;
        return;
    }

    if (guest[index].inside)
        guestInside--;

    guest[index] = Guest();
    registered[index] = false;
    ticketCount--;

    cout << "Guest deleted successfully!" << endl;

    saveGuests();
}

void GuestManager::manageEntry()
{
    int id;

    cout << "Enter Ticket ID: ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Enter a numeric ID." << endl;
        return;
    }

    int index = searchByID(id);

    if (index == -1)
    {
        cout << "Guest not found!" << endl;
        return;
    }

    if (guest[index].inside)
    {
        cout << "Guest is already inside!" << endl;
        return;
    }

    if (guestInside >= MAX)
    {
        cout << "Event is full!" << endl;
        return;
    }

    if (!guest[index].entered)
    {
        guest[index].entered = true;
        guestCount++;
    }

    guest[index].inside = true;
    guestInside++;

    cout << "Entry Successful!" << endl;

    saveGuests();
}

void GuestManager::manageExit()
{
    int id;

    cout << "Enter Ticket ID: ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Enter a numeric ID." << endl;
        return;
    }

    int index = searchByID(id);

    if (index == -1)
    {
        cout << "Guest not found!" << endl;
        return;
    }

    if (!guest[index].inside)
    {
        cout << "Guest is not currently inside!" << endl;
        return;
    }

    int choice;

    cout << "\nExit Options" << endl;
    cout << "1. Temporary Exit" << endl;
    cout << "2. Permanent Exit (Delete Ticket)" << endl;
    cout << "Enter choice: ";

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        return;
    }

    if (choice == 1)
    {
        guest[index].inside = false;
        guestInside--;

        cout << "Temporary exit successful!" << endl;
    }
    else if (choice == 2)
    {
        guest[index] = Guest();
        registered[index] = false;

        guestInside--;
        ticketCount--;

        cout << "Permanent exit successful!" << endl;
    }
    else
    {
        cout << "Invalid choice!" << endl;
        return;
    }

    saveGuests();
}

void GuestManager::displayGuests() const
{
    bool found = false;

    cout << "\nRegistered Guests" << endl;

    for (int i = 0; i < MAX; i++)
    {
        if (registered[i])
        {
            found = true;

            cout << "\nTicket ID: " << guest[i].ID << endl;
            cout << "Name: " << guest[i].name << endl;
            cout << "Entered Before: "
                 << (guest[i].entered ? "Yes" : "No") << endl;
            cout << "Currently Inside: "
                 << (guest[i].inside ? "Yes" : "No") << endl;
        }
    }

    if (!found)
        cout << "No registered guests found!" << endl;
}

void GuestManager::displayStats() const
{
    cout << "\n========== EVENT STATISTICS ==========" << endl;

    cout << "Maximum Capacity: " << MAX << endl;
    cout << "Total Registered Tickets: " << ticketCount << endl;
    cout << "Unique Guests Entered: " << guestCount << endl;
    cout << "Guests Currently Inside: " << guestInside << endl;
    cout << "Available Space: " << MAX - guestInside << endl;

    double crowdPercentage = (guestInside * 100.0) / MAX;

    cout << "Crowd Density: " << crowdPercentage << "%" << endl;

    cout << "======================================" << endl;
}

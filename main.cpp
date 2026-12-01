
#include <iostream>
#include <limits>
#include "GuestManager.h"

using namespace std;

int main()
{
    GuestManager manager;

    int choice;

    while (true)
    {
        cout << "\n====================================" << endl;
        cout << " CROWD DENSITY AND EVENT ENTRY MANAGER" << endl;
        cout << "====================================" << endl;

        cout << "1. Register Guest" << endl;
        cout << "2. Search Guest" << endl;
        cout << "3. Update Guest Information" << endl;
        cout << "4. Delete Guest" << endl;
        cout << "5. Manage Entry" << endl;
        cout << "6. Manage Exit" << endl;
        cout << "7. Display All Guests" << endl;
        cout << "8. Display Event Statistics" << endl;
        cout << "9. Exit" << endl;

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nInvalid input! Enter a numeric choice." << endl;
            continue;
        }

        cout << endl;

        switch (choice)
        {
        case 1:
            manager.registerGuest();
            break;

        case 2:
            manager.searchGuestDetails();
            break;

        case 3:
            manager.updateGuest();
            break;

        case 4:
            manager.deleteGuest();
            break;

        case 5:
            manager.manageEntry();
            break;

        case 6:
            manager.manageExit();
            break;

        case 7:
            manager.displayGuests();
            break;

        case 8:
            manager.displayStats();
            break;

        case 9:
            cout << "Thank you for using the system!" << endl;
            return 0;

        default:
            cout << "Invalid choice! Please try again." << endl;
        }
    }

    return 0;
}

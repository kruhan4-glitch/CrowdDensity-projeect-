
#ifndef GUESTMANAGER_H
#define GUESTMANAGER_H

#include "Guest.h"
#include <string>

class GuestManager
{
private:
    Guest guest[MAX];
    bool registered[MAX];

    int guestCount;
    int nextTicketId;
    int ticketCount;
    int guestInside;

    void saveGuests() const;
    void loadGuests();

    int searchByID(int id) const;
    int searchByName(const std::string& name) const;
    int searchGuest();

    void displayGuestDetail(int index) const;

public:
    GuestManager();

    void registerGuest();
    void searchGuestDetails();
    void updateGuest();
    void deleteGuest();
    void manageEntry();
    void manageExit();
    void displayGuests() const;
    void displayStats() const;
};

#endif

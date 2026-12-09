#include "contact.h"
// Dummy contacts used to initialize the address book
static Contact dummyContacts[] = {
    {"John Doe", "9234567890", "john@example.com"},
    {"Alice Smith", "9987654321", "alice@example.com"},
    {"Bob Johnson", "9112223333", "bob@company.com"},
    {"Carol White", "8445556666", "carol@company.com"},
    {"David Brown", "6778889999", "david@example.com"},
    {"Eve Davis", "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis", "8889990000", "ian@example.com"}
};

void populateAddressBook(AddressBook* addressBook)
{
    //Calculate the number of dummy contacts
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
    //Copy dummy contacts into the address book
    for (int i = 0; i < numDummyContacts && addressBook->contactCount < MAX_CONTACTS; ++i) {
        addressBook->contacts[addressBook->contactCount++] = dummyContacts[i];
    }
}
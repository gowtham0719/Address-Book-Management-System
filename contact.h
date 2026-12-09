#ifndef CONTACT_H
#define CONTACT_H

//Maximum number of contacts that can be stored
#define MAX_CONTACTS 100

//Structure to a store single contact
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

//Structure to store all contacts
typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;//Number of contacts present
} AddressBook;

//Function declaration
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);

#endif

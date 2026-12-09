#ifndef FILE_H
#define FILE_H

#include "contact.h"

//Function to save contacts into a file
void saveContactsToFile(AddressBook *addressBook);
//Function to load contacts from a file
void loadContactsFromFile(AddressBook *addressBook);

#endif

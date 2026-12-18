#ifndef FILE_H
#define FILE_H

#include "contact.h"

int saveContactsToFile(const AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif

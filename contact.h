#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100
#define CONTACT_FIELD_SIZE 50

typedef struct {
    char name[CONTACT_FIELD_SIZE];
    char phone[20];
    char email[CONTACT_FIELD_SIZE];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);

#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

static void readLine(const char *prompt, char *buffer, size_t size)
{
    int ch;
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

static int readChoice(const char *prompt)
{
    char line[32], *end;
    long value;
    readLine(prompt, line, sizeof(line));
    value = strtol(line, &end, 10);
    while (isspace((unsigned char)*end)) end++;
    if (line[0] == '\0' || *end != '\0') return -1;
    return (int)value;
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    (void)sortCriteria;
    if (addressBook->contactCount == 0) {
        printf("Address book is empty.\n");
        return;
    }
    printf("\n%-25s %-20s %s\n", "Name", "Phone Number", "Email ID");
    printf("----------------------------------------------------------------------------\n");
    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("%-25s %-20s %s\n", addressBook->contacts[i].name,
               addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
}

void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full.\n");
        return;
    }
    Contact contact;
    readLine("Enter name: ", contact.name, sizeof(contact.name));
    readLine("Enter phone: ", contact.phone, sizeof(contact.phone));
    readLine("Enter email: ", contact.email, sizeof(contact.email));
    if (!contact.name[0] || !contact.phone[0] || !contact.email[0]) {
        printf("All fields are required. Contact was not added.\n");
        return;
    }
    addressBook->contacts[addressBook->contactCount++] = contact;
    printf("Contact added successfully.\n");
}

void searchContact(AddressBook *addressBook)
{
    int choice = readChoice("\nSearch by: 1. Name  2. Phone  3. Email  4. Back\nEnter choice: ");
    if (choice == 4) return;
    if (choice < 1 || choice > 3) {
        printf("Invalid choice.\n");
        return;
    }
    char key[CONTACT_FIELD_SIZE];
    readLine("Enter search value: ", key, sizeof(key));
    for (int i = 0; i < addressBook->contactCount; i++) {
        Contact *c = &addressBook->contacts[i];
        const char *value = choice == 1 ? c->name : choice == 2 ? c->phone : c->email;
        if (strcmp(value, key) == 0) {
            printf("\nName : %s\nPhone: %s\nEmail: %s\n", c->name, c->phone, c->email);
            return;
        }
    }
    printf("Contact not found.\n");
}

void editContact(AddressBook *addressBook)
{
    char name[CONTACT_FIELD_SIZE];
    readLine("Enter the name of the contact to edit: ", name, sizeof(name));
    for (int i = 0; i < addressBook->contactCount; i++) {
        Contact *c = &addressBook->contacts[i];
        if (strcmp(c->name, name) == 0) {
            int choice = readChoice("1. Edit name  2. Edit phone  3. Edit email  4. Cancel\nEnter choice: ");
            char value[CONTACT_FIELD_SIZE];
            if (choice == 4) return;
            if (choice < 1 || choice > 3) {
                printf("Invalid choice.\n");
                return;
            }
            readLine("Enter new value: ", value, sizeof(value));
            if (!value[0]) {
                printf("Value cannot be empty.\n");
                return;
            }
            if (choice == 1) strcpy(c->name, value);
            else if (choice == 2) strcpy(c->phone, value);
            else strcpy(c->email, value);
            printf("Contact updated successfully.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(AddressBook *addressBook)
{
    char name[CONTACT_FIELD_SIZE];
    readLine("Enter the name of the contact to delete: ", name, sizeof(name));
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, name) == 0) {
            for (int j = i; j < addressBook->contactCount - 1; j++)
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            addressBook->contactCount--;
            printf("Contact deleted successfully.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

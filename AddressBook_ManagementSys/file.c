#include <stdio.h>
#include <string.h>
#include "file.h"

int saveContactsToFile(const AddressBook *addressBook)
{
    FILE *fp = fopen("Addressbook.csv", "w");
    if (fp == NULL) {
        perror("Unable to save Addressbook.csv");
        return 0;
    }
    for (int i = 0; i < addressBook->contactCount; i++) {
        const Contact *c = &addressBook->contacts[i];
        /* The simple CSV format uses commas as field separators. */
        if (fprintf(fp, "%s,%s,%s\n", c->name, c->phone, c->email) < 0) {
            perror("Error writing address book");
            fclose(fp);
            return 0;
        }
    }
    if (fclose(fp) != 0) {
        perror("Error closing address book");
        return 0;
    }
    return 1;
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("Addressbook.csv", "r");
    char line[256];
    if (fp == NULL) return; /* A missing file means a new, empty address book. */

    while (addressBook->contactCount < MAX_CONTACTS && fgets(line, sizeof(line), fp)) {
        char *name = strtok(line, ",\r\n");
        char *phone = strtok(NULL, ",\r\n");
        char *email = strtok(NULL, ",\r\n");
        if (name && phone && email && *name && *phone && *email) {
            Contact *c = &addressBook->contacts[addressBook->contactCount];
            snprintf(c->name, sizeof(c->name), "%s", name);
            snprintf(c->phone, sizeof(c->phone), "%s", phone);
            snprintf(c->email, sizeof(c->email), "%s", email);
            addressBook->contactCount++;
        }
    }
    fclose(fp);
}

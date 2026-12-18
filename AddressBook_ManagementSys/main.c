#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "contact.h"
#include "file.h"

static int getMenuChoice(void)
{
    char line[64];
    char *start, *end;
    long choice;

    printf("Enter your choice: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0; /* EOF: let main exit cleanly. */
    }

    /* Discard the rest of an overlong input line. */
    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }

    start = line;
    while (isspace((unsigned char)*start)) start++;
    errno = 0;
    choice = strtol(start, &end, 10);
    if (start == end || errno == ERANGE) return -1;
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0' && *end != '\n' && *end != '\r') return -1;
    if (choice < 1 || choice > 7) return -1;
    return (int)choice;
}

int main(void)
{
    AddressBook addressBook;
    initialize(&addressBook);
    printf("Loaded %d contact(s).\n", addressBook.contactCount);

    for (;;) {
        printf("\n===== ADDRESS BOOK =====\n");
        printf("1. Create contact\n2. Search contact\n3. Edit contact\n");
        printf("4. Delete contact\n5. List all contacts\n6. Save contacts\n7. Save and exit\n");
        int choice = getMenuChoice();
        if (choice == 0) {
            printf("\nInput closed. Exiting without further changes.\n");
            return EXIT_SUCCESS;
        }
        switch (choice) {
            case 1: createContact(&addressBook); break;
            case 2: searchContact(&addressBook); break;
            case 3: editContact(&addressBook); break;
            case 4: deleteContact(&addressBook); break;
            case 5: listContacts(&addressBook, 0); break;
            case 6:
                if (saveContactsToFile(&addressBook)) printf("Contacts saved successfully.\n");
                break;
            case 7:
                if (saveContactsToFile(&addressBook)) printf("Contacts saved. Goodbye!\n");
                return EXIT_SUCCESS;
            default: printf("Invalid choice. Please enter a number from 1 to 7.\n");
        }
    }
}

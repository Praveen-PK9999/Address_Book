#include <stdio.h>
#include <string.h>
#include "file.h"

#define CONTACTS_FILENAME "contacts.csv"

/* =========================================================
                    SAVE CONTACTS TO FILE
   ========================================================= */

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;
    int i;

    fp = fopen(CONTACTS_FILENAME, "w");

    if(fp == NULL)
    {
        perror("Error opening contacts.csv");
        return;
    }

    /* Excel column headings */
    fprintf(fp, "Name,Phone,Email\n");

    for (i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("\nContacts saved successfully to %s\n", CONTACTS_FILENAME);
}


/* =========================================================
                   LOAD CONTACTS FROM FILE
   ========================================================= */

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;
    char line[150];
    char *token;
    Contact contact;

    fp = fopen(CONTACTS_FILENAME, "r");

    if (fp == NULL)
    {
        return;
    }

    /*
       Skip Excel column headings
       Name,Phone,Email
    */
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL &&
           addressBook->contactCount < MAX_CONTACTS)
    {
        line[strcspn(line, "\r\n")] = '\0';

        if (strlen(line) == 0)
        {
            continue;
        }

        /* Name */
        token = strtok(line, ",");
        if (token == NULL)
            continue;

        strncpy(contact.name, token, sizeof(contact.name) - 1);
        contact.name[sizeof(contact.name) - 1] = '\0';

        /* Phone */
        token = strtok(NULL, ",");
        if (token == NULL)
            continue;

        strncpy(contact.phone, token, sizeof(contact.phone) - 1);
        contact.phone[sizeof(contact.phone) - 1] = '\0';

        /* Email */
        token = strtok(NULL, ",");
        if (token == NULL)
            continue;

        strncpy(contact.email, token, sizeof(contact.email) - 1);
        contact.email[sizeof(contact.email) - 1] = '\0';

        addressBook->contacts[addressBook->contactCount] = contact;
        addressBook->contactCount++;
    }

    fclose(fp);
}
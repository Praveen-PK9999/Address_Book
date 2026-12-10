#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <ctype.h>      

#include "contact.h"    
#include "file.h"       


/* =========================================================
                        LIST CONTACTS
   ========================================================= */

void listContacts(AddressBook *addressBook)
{
    int i;  // loop index over contacts
 
    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n");
        return;  // nothing to list
    }
 
    printf("\n=========================== CONTACT LIST ===========================\n");
 
    /* Column headers */
    printf("%-6s%-20s%-15s%-30s\n", "Sl.No", "Name", "Phone", "Email");
    printf("----------------------------------------------------------------------\n");
 
    for (i = 0; i < addressBook->contactCount; i++)  // print every stored contact as one row
    {
        printf("%-6d%-20s%-15s%-30s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
 
    printf("======================================================================\n");
}


/* =========================================================
                        INITIALIZE
   ========================================================= */

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;  // start with an empty address book

    loadContactsFromFile(addressBook);  // restore any previously saved contacts
}


/* =========================================================
                        SAVE AND EXIT
   ========================================================= */

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);  // persist contacts to disk
    exit(EXIT_SUCCESS);               // terminate the program
}


/* =========================================================
                     CREATE CONTACT
   ========================================================= */

void createContact(AddressBook *addressBook)
{
    char name[50];   // validated name input
    char phone[20];  // validated phone input
    char email[50];  // validated email input

    int i;     
    int valid;  // for input validating

    int at_count;      // number of '@' symbols found in the email
    int dot_count;     // number of '.' symbols found in the email
    int at_position;   // index position  of the '@' symbol in the email
    int dot_position;  // index position of the '.' symbol in the email


    /* -----------------------------------------------------
                         MAX CONTACTS
       ----------------------------------------------------- */

    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("\nAddress Book is full.\n");
        return;  // no space for a new contact
    }


    /* =====================================================
                         NAME VALIDATION
       ===================================================== */

    while (1)  // keep running / asking until a valid name is entered
    {
        valid = 1;

        printf("\nEnter the name: ");
        scanf(" %[^\n]", name);  // read a full line (allows spaces)

        /* Minimum 3 characters */
        if (strlen(name) < 3)
        {
            printf("Error: Name must contain at least 3 characters.\n");
            continue;  // exit fromcurrent itterarion and again ask for input name
        }

        /* Only alphabets and spaces */
        for (i = 0; name[i] != '\0'; i++)  // scan every character of the name
        {
            if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
            {
                valid = 0;  // found a disallowed character
                break;
            }
        }

        if (!valid)
        {
            printf("Error: Name should contain only alphabets.\n");
            continue;  // again ask for input name
        }

        break;  // name accepted
    }


    /* =====================================================
                       PHONE VALIDATION
       ===================================================== */

    while (1)  // keep asking until a valid phone number is entered
    {
        valid = 1;

        printf("\nEnter the phone number: ");
        scanf("%10s", phone);  // read up to 10 chars (no spaces)

        /* Exactly 10 digits */
        if (strlen(phone) != 10)
        {
            printf("Error: Phone number must contain exactly 10 digits.\n");
            continue;
        }

        /* First digit must be 6 to 9 */
        if (phone[0] < '6' || phone[0] > '9')
        {
            printf("Error: First digit must be between 6 and 9.\n");
            continue;
        }

        /* Only digits */
        for (i = 0; phone[i] != '\0'; i++)  // scan every character of the phone number
        {
            if (!isdigit((unsigned char)phone[i]))
            {
                valid = 0;  // found a non-digit character
                break;
            }
        }

        if (!valid)
        {
            printf("Error: Phone number should contain only digits.\n");
            continue;
        }

        /* Phone number must be unique */
        for (i = 0; i < addressBook->contactCount; i++)  // check against existing contacts
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                valid = 0;  // duplicate found
                break;
            }
        }

        if (!valid)
        {
            printf("Error: Phone number already exists.\n");
            continue;
        }

        break;  // phone number accepted
    }


    /* =====================================================
                        EMAIL VALIDATION
       ===================================================== */

    while (1)  // keep asking until a valid email is entered
    {
        at_count = 0;       // reset '@' counter for this attempt
        dot_count = 0;      // reset '.' counter for this attempt
        at_position = -1;   // reset '@' index
        dot_position = -1;  // reset '.' index
        valid = 1;

        printf("\nEnter the email: ");
        scanf("%49s", email);  // read up to 49 chars (no spaces)


        /* Check characters, @ and . */

        for (i = 0; email[i] != '\0'; i++)  // run a loop for scan every character of the email
        {
            if (email[i] == '@')
            {
                at_count++;        // increament the '@' means found another '@'
                at_position = i;   // remember where it is
            }
            else if (email[i] == '.')
            {
                dot_count++;       // increament the '.' meansfound another '.'
                dot_position = i;  // remember where it is
            }
            else if (!islower((unsigned char)email[i]) && !isdigit((unsigned char)email[i]))
            {
                valid = 0;  // anything besides lowercase letters/digits/@/. is invalid
                printf("Error: Invalid symbol.\n");
                break;
            }
        }

        if (!valid)
        {
            continue;  // ask again
        }


        /* Exactly one @ */

        if (at_count == 0)
        {
            printf("Error: Missing @.\n");
            continue;
        }

        if (at_count > 1)
        {
            printf("Error: Multiple @ symbols are not allowed.\n");
            continue;
        }


        /* Exactly one dot */

        if (dot_count == 0)
        {
            printf("Error: Missing dot.\n");
            continue;
        }

        if (dot_count > 1)
        {
            printf("Error: Multiple dots are not allowed.\n");
            continue;
        }


        /* Dot must come after @ */

        if (dot_position < at_position)
        {
            printf("Error: Dot must appear after @.\n");
            continue;
        }


        /* At least one character between @ and . */

        if (dot_position == at_position + 1)
        {
            printf("Error: At least one character must be present between @ and dot.\n");
            continue;
        }


        /* Domain must start with .com right after the dot */

        if (strncmp(&email[dot_position], ".com", 4) != 0)
        {
            printf("Error: Email must end with .com.\n");
            continue;
        }


        /* No extra characters allowed after .com */

        if (email[dot_position + 4] != '\0')  // anything past ".com" is disallowed
        {
            printf("Error: Extra characters after the domain.\n");
            continue;
        }


        /* Email must be unique */

        for (i = 0; i < addressBook->contactCount; i++)  // check against existing contacts
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
                valid = 0;  // duplicate found
                break;
            }
        }

        if (!valid)
        {
            printf("Error: Email already exists.\n");
            continue;
        }

        break;  // email accepted
    }


    /* =====================================================
                       STORE CONTACT
       ===================================================== */

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);   // save name

    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone); // save phone

    strcpy(addressBook->contacts[addressBook->contactCount].email, email); // save email

    addressBook->contactCount++;  // one more contact now exists

    printf("\nContact created successfully!\n");
}


/* =========================================================
                       SEARCH CONTACT
   ========================================================= */

void searchContact(AddressBook *addressBook)
{
    int choice;
    char search[50];
    int i;
    int foundCount = 0;
    int ch;

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n");
        return;
    }

    printf("\n========== SEARCH CONTACT ==========\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");

    /* Get a valid search option */
    while (1)
    {
        printf("Enter your choice: ");

        if (scanf("%d", &choice) == 1)
        {
            if (choice >= 1 && choice <= 3)
            {
                break;
            }

            printf("Invalid search choice.\n");
        }
        else
        {
            printf("Invalid search choice.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* clear invalid input */
            }

            if (ch == EOF)
            {
                return;
            }

            continue;
        }

        /* Remove remaining characters from the input line */
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* clear input */
        }

        if (ch == EOF)
        {
            return;
        }
    }

    /* Read search value */
    printf("Enter search value: ");

    if (choice == 1)
    {
        /* Name can contain spaces */
        scanf(" %49[^\n]", search);
    }
    else
    {
        /* Phone and email do not contain spaces */
        scanf("%49s", search);
    }

    /* Clear the remaining newline/input */
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* clear input */
    }

    printf("\n========== SEARCH RESULTS ==========\n");

    /*
       Check every contact.
       Therefore, if duplicate contacts exist, all duplicates are displayed.
    */
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 &&
             strcmp(addressBook->contacts[i].name, search) == 0) ||
            (choice == 2 &&
             strcmp(addressBook->contacts[i].phone, search) == 0) ||
            (choice == 3 &&
             strcmp(addressBook->contacts[i].email, search) == 0))
        {
            foundCount++;

            printf("\nContact %d\n", foundCount);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
        }
    }

    if (foundCount == 0)
    {
        printf("\nContact not found.\n");
    }
}


/* =========================================================
                        EDIT CONTACT
   ========================================================= */

void editContact(AddressBook *addressBook)
{
    char newName[50];    // replacement name
    char newPhone[20];   // replacement phone number
    char newEmail[50];   // replacement email

    int i;
    int j;
    int index;           // contact index selected by the user
    int choice;          // for which field to edit (1=name, 2=phone, 3=email)
    int valid;

    int at_count;        // number of '@' symbols found in the new email
    int dot_count;       // number of '.' symbols found in the new email
    int at_position;     // index of the '@' symbol in the new email
    int dot_position;    // index of the '.' symbol in the new email

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n");
        return;
    }

    /* Display contacts with index */
    printf("\n========== CONTACT LIST ==========\n");

    for (i = 0; i < addressBook->contactCount; i++)
    {
        printf("\n%d. Name  : %s\n", i + 1, addressBook->contacts[i].name);
        printf("   Phone : %s\n", addressBook->contacts[i].phone);
        printf("   Email : %s\n", addressBook->contacts[i].email);
    }

    /* Select contact only by index */
    printf("\nEnter the contact index to edit: ");

    if (scanf("%d", &index) != 1)
    {
        printf("Invalid contact index.\n");

        while (getchar() != '\n')
        {
            /* clear invalid input */
        }

        return;
    }

    if (index < 1 || index > addressBook->contactCount)
    {
        printf("Invalid contact index.\n");
        return;
    }

    /* Convert 1-based index to array index */
    i = index - 1;

    printf("\n========== CONTACT SELECTED ==========\n");
    printf("Name  : %s\n", addressBook->contacts[i].name);
    printf("Phone : %s\n", addressBook->contacts[i].phone);
    printf("Email : %s\n", addressBook->contacts[i].email);

    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    /* =====================================================
                           EDIT NAME
       ===================================================== */

    if (choice == 1)
    {
        while (1)
        {
            valid = 1;

            printf("Enter new name: ");
            scanf(" %[^\n]", newName);

            if (strlen(newName) < 3)
            {
                printf("Error: Name must contain at least 3 characters.\n");
                continue;
            }

            for (j = 0; newName[j] != '\0'; j++)
            {
                if (!isalpha((unsigned char)newName[j]) &&
                    newName[j] != ' ')
                {
                    valid = 0;
                    break;
                }
            }

            if (!valid)
            {
                printf("Error: Name should contain only alphabets.\n");
                continue;
            }

            break;
        }

        strcpy(addressBook->contacts[i].name, newName);

        printf("\nName updated successfully!\n");
    }

    /* =====================================================
                          EDIT PHONE
       ===================================================== */

    else if (choice == 2)
    {
        while (1)
        {
            valid = 1;

            printf("Enter new phone number: ");
            scanf("%19s", newPhone);

            if (strlen(newPhone) != 10)
            {
                printf("Error: Phone number must contain exactly 10 digits.\n");
                continue;
            }

            if (newPhone[0] < '6' || newPhone[0] > '9')
            {
                printf("Error: First digit must be between 6 and 9.\n");
                continue;
            }

            for (j = 0; newPhone[j] != '\0'; j++)
            {
                if (!isdigit((unsigned char)newPhone[j]))
                {
                    valid = 0;
                    break;
                }
            }

            if (!valid)
            {
                printf("Error: Phone number should contain only digits.\n");
                continue;
            }

            /* Check duplicate phone */
            for (j = 0; j < addressBook->contactCount; j++)
            {
                if (j != i &&
                    strcmp(addressBook->contacts[j].phone, newPhone) == 0)
                {
                    valid = 0;
                    break;
                }
            }

            if (!valid)
            {
                printf("Error: Phone number already exists.\n");
                continue;
            }

            break;
        }

        strcpy(addressBook->contacts[i].phone, newPhone);

        printf("\nPhone number updated successfully!\n");
    }

    /* =====================================================
                          EDIT EMAIL
       ===================================================== */

    else if (choice == 3)
    {
        while (1)
        {
            at_count = 0;
            dot_count = 0;
            at_position = -1;
            dot_position = -1;
            valid = 1;

            printf("Enter new email: ");
            scanf("%49s", newEmail);

            for (j = 0; newEmail[j] != '\0'; j++)
            {
                if (newEmail[j] == '@')
                {
                    at_count++;
                    at_position = j;
                }
                else if (newEmail[j] == '.')
                {
                    dot_count++;
                    dot_position = j;
                }
                else if (!islower((unsigned char)newEmail[j]) && !isdigit((unsigned char)newEmail[j]))
                {
                    valid = 0;
                    printf("Error: Invalid symbol.\n");
                    break;
                }
            }

            if (!valid)
            {
                continue;
            }

            if (at_count == 0)
            {
                printf("Error: Missing @.\n");
                continue;
            }

            if (at_count > 1)
            {
                printf("Error: Multiple @ symbols are not allowed.\n");
                continue;
            }

            if (dot_count == 0)
            {
                printf("Error: Missing dot.\n");
                continue;
            }

            if (dot_count > 1)
            {
                printf("Error: Multiple dots are not allowed.\n");
                continue;
            }

            if (dot_position < at_position)
            {
                printf("Error: Dot must appear after @.\n");
                continue;
            }

            if (dot_position == at_position + 1)
            {
                printf("Error: At least one character must be present between @ and dot.\n");
                continue;
            }

            if (strncmp(&newEmail[dot_position], ".com", 4) != 0)
            {
                printf("Error: Email must end with .com.\n");
                continue;
            }

            if (newEmail[dot_position + 4] != '\0')
            {
                printf("Error: Extra characters after the domain.\n");
                continue;
            }

            /* Check duplicate email */
            for (j = 0; j < addressBook->contactCount; j++)
            {
                if (j != i && strcmp(addressBook->contacts[j].email, newEmail) == 0)
                {
                    valid = 0;
                    break;
                }
            }

            if (!valid)
            {
                printf("Error: Email already exists.\n");
                continue;
            }

            break;
        }

        strcpy(addressBook->contacts[i].email, newEmail);

        printf("\nEmail updated successfully!\n");
    }

    else
    {
        printf("\nInvalid choice.\n");
    }
}

/* =========================================================
                       DELETE CONTACT
   ========================================================= */

void deleteContact(AddressBook *addressBook)
{
    int i;
    int j;
    int index;

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n");
        return;
    }

    /* Display contacts with index */
    printf("\n========== CONTACT LIST ==========\n");

    for (i = 0; i < addressBook->contactCount; i++)
    {
        printf("\n%d. Name  : %s\n", i + 1, addressBook->contacts[i].name);
        printf("   Phone : %s\n", addressBook->contacts[i].phone);
        printf("   Email : %s\n", addressBook->contacts[i].email);
    }

    /* Select contact only by index */
    printf("\nEnter the contact index to delete: ");

    if (scanf("%d", &index) != 1)
    {
        int ch;

        printf("Invalid contact index.\n");

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* clear invalid input */
        }

        return;
    }

    if (index < 1 || index > addressBook->contactCount)
    {
        printf("Invalid contact index.\n");
        return;
    }

    /* Convert 1-based index to array index */
    i = index - 1;

    printf("\n========== CONTACT TO DELETE ==========\n");
    printf("Name  : %s\n", addressBook->contacts[i].name);
    printf("Phone : %s\n", addressBook->contacts[i].phone);
    printf("Email : %s\n", addressBook->contacts[i].email);

    /* Shift contacts to fill the deleted contact's position */
    for (j = i; j < addressBook->contactCount - 1; j++)
    {
        addressBook->contacts[j] = addressBook->contacts[j + 1];
    }

    addressBook->contactCount--;

    printf("\nContact deleted successfully!\n");
}

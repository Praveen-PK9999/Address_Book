/*
Name : K. Praveen Kumar
Batch ID : 26018F
Project Name : Addressbook
Description : The Address Book is a C programming project used to manage contact information. 
It allows the user to create, search, edit, delete, and list contacts. Contact details such as name, phone number, and email address are stored in a file,  
so that the data can be loaded again when the program is restarted.
*/

#include <stdio.h>       
#include "contact.h"     

int main() {
    int choice;               // for the user's menu selection
    AddressBook addressBook;  // the whole in-memory address book
    initialize(&addressBook); // reset the address book and load any saved contacts

    do {
        // display the main menu
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);  // read the menu option as an integer

        switch (choice) {
            case 1:
                createContact(&addressBook);  // add a new contact
                break;
            case 2:
                searchContact(&addressBook);  //search an existing contact
                break;
            case 3:
                editContact(&addressBook);  // modify an existing contact
                break;
            case 4:
                deleteContact(&addressBook);  // remove a contact from contact list
                break;
            case 5:
                listContacts(&addressBook);  // print all contacts
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);  // for save and exit
                break;
            default:
                printf("Invalid choice. Please try again.\n");  // choice was outside 1-6
        }
    } while (choice != 6);  // keep looping until the user chooses to exit

    return 0;  // terminate from the successful program
}

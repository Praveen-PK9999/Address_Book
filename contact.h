#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100  // maximum number of contacts the address book can hold

typedef struct {
    char name[50];   // contact's full name (letters and spaces only)
    char phone[20];  // contact's phone number (exactly 10 digits, stored as a string)
    char email[50];  // contact's email address (lowercase letters/digits, must end in .com)
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];  // fixed-size array holding all contacts
    int contactCount;                // Count of the contacts
} AddressBook;

void createContact(AddressBook *addressBook);        // Functions declaration for create contacts
void searchContact(AddressBook *addressBook);         // function declaration for find a contact by name/phone/email
void editContact(AddressBook *addressBook);            // function declaration for modify an existing contact's details
void deleteContact(AddressBook *addressBook);           // function declaration for remove a contact by phone number
void listContacts(AddressBook *addressBook);             // function declration print every stored contact
void initialize(AddressBook *addressBook);                // function declaration for reset/prepare the address book at startup
void saveContactsToFile(AddressBook *AddressBook);          // function declaration for write all contacts out to file

#endif  

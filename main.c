//Documentation

/*
Name                   : Sidharth M Pillai
Student id             : 26025_133
Batch id               : 26025B  
Start Date             : 30/11/2026
End Date               : 07/12/2026
Description            : To create an addressbook to create,edit,delete and store the name,phone number
                         and email id of a person.

createContact()        : Collects name, mobile number, and email, validates inputs, and stores the
                         new contact in memory.
searchContacts()       : Searches by name, mobile number, or email ID, displays matches, and lets the
                         user select when multiple records appear.
editcontact()          : Updates existing contact details (such as name, mobile number, or email) and
                         validates the new values before saving.
deletecontact()        : Removes a selected contact based on user input (such as name or mobile number)
                         and reorganizes the remaining records.
listcontacts()         : Prints saved contacts in a formatted tabular view based on the criteria
                         choosen by the user.
saveContactsTofile()   : Writes current contact data from memory to a file for permanent storage.
loadContactsFromFile() : Load contacts from the file which is used for saving.
validate_name()        : Check whether the entered name follows all naming validation rules.
validate_phone()       : Check whether the entered phone number follows all naming validation rules.
validate_email()       : Check whether the entered email follows all naming validation rules. 
is_duplicate_nm()      : Checks if the entered name is already ssved in the addressbook.
is_duplucate_phn()     : Checks if the entered phone number is already ssved in the addressbook.
is_duplicate_em()      : Checks if the entered email id is already ssved in the addressbook.
sort_contact()         : Sort the contacts list according to the choosen criteria by the user.
*/

#include <stdio.h>
#include <stdio_ext.h>
#include "contact.h"
#include "file.h"
int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        __fpurge(stdin);
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio_ext.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) // List the contacts based on different
{                                                             // sorting criteria
    // Sort contacts based on the chosen criteria
    sort_contact(addressBook, sortCriteria);
    // List the contacts
    for (int i = 0; i < 110; i++)
    {
        printf("-");
    }
    printf("\n%-8s %-40s %-40s %-50s\n", "No.", "Name", "Number", "Email ID");
    for (int i = 0; i < 110; i++)
    {
        printf("-");
    }
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("\n%-8d %-40s %-40s %-50s", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) // Initialize the addressbook count to 0
{                                         // Also load contacts from file
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook) // Create contact by accepting the name , number and email id
{                                            // Validate and check if there is a duplicate of the input
    // Check whether maximum contact limit is reached
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("The Addressbook is full");
        return;
    }
    // Get name from the user into temporary storage
    char temp[50];
    while (1)
    {
    jump:
        printf("Enter the name or '@' to go back: ");
        temp[0] = '\0';
        scanf("%49[^\n]", temp);
        __fpurge(stdin);

        if (strcmp(temp, "@") == 0)
            return; // back to the main menu
        // Validate the name
        if (!validate_name(temp))
        {
            printf("Enter a valid name\n");
            goto jump;
        }
        else
            break;
    }

    // Get phone number from the user into temporary storage
    char tphone[20];
    while (1)
    {
    phone:
        printf("Enter the phone number or '@' to go back: ");
        tphone[0] = '\0';
        scanf("%19[^\n]", tphone);
        __fpurge(stdin); // replaces getchar()

        if (strcmp(tphone, "@") == 0)
            goto jump; // back to the name prompt
        // Validate the phone number
        if (!validate_phone(tphone))
        {
            printf("Enter a valid phone number\n");
            __fpurge(stdin);
            goto phone;
        }
        if (is_duplicate_phn(addressBook, tphone))
        {
            printf("This Number already exist\n");
            goto phone;
        }
        else
            break;
    }

    // Get email ID from the user into temporary storage
    char temail[30];
    while (1)
    {
    email:
        printf("Enter the email id or '@' to go back: ");
        temail[0] = '\0';
        scanf("%29[^\n]", temail);
        __fpurge(stdin); // replaces getchar()

        if (strcmp(temail, "@") == 0)
            goto phone; // back to the phone prompt
        // Validate the email ID
        if (!validate_email(temail))
        {
            printf("Enter a valid email id\n");
            goto email;
        }
        if (is_duplicate_em(addressBook, temail))
        {
            printf("Mail already exist\n");
            goto email;
        }
        else
            break;
    }
    // Add the validated name, phone number and email ID
    // to the current contact in the address book
    int idx = addressBook->contactCount;
    strcpy(addressBook->contacts[idx].name, temp);
    strcpy(addressBook->contacts[idx].phone, tphone);
    strcpy(addressBook->contacts[idx].email, temail);

    int d = addressBook->contactCount;
    // Display "Contact Created Successfully"
    printf("Contact %d created Successfully", d + 1);

    // Increment contact count
    addressBook->contactCount++;

    // STOP
    return;
}

int searchContact(AddressBook *addressBook) // Search from the saved contacts in the addressbook
{
    /* Define the logic for search */
    if (addressBook->contactCount == 0)
    {
        printf("The addressbook is empty, please create a contact");
        return -1;
    }
s_contact:
    printf("Search by \n 1.name\n 2.phone\n 3.email\n");
    printf("Enter your choice or 0 to go back: ");
    int choice = 0;
    if (scanf("%d", &choice) != 1)
    {
        __fpurge(stdin);
        printf("Invalid choice.Enter a valid choice : \n");
        goto s_contact;
    }
    __fpurge(stdin);
    if (choice == 0)
        return -1;
    if (!(choice >= 1 && choice <= 3))
    {
        printf("Invalid choice.Enter a valid choice : \n");
        goto s_contact;
    }
    while (1)
    {
        if (choice == 1)
        {
            sort_contact(addressBook, choice);
            char tname[20];
            char ch;
        nm_search:
            ch = 0;
            printf("Enter the name to search or '@' to go back: ");
            // Read up to 19 valid chars, then immediately read the next char into 'ch'
            if (scanf(" %19[a-zA-Z @]%c", tname, &ch) != 2 || (ch != '\n' && ch != EOF))
            {
                printf("Invalid input! Please enter letters only.\n");
                __fpurge(stdin);
                goto nm_search;
            }
            if (tname[0] == '@' && tname[1] == '\0')
                goto s_contact;
            for (int i = 0; tname[i] != '\0'; i++)
            {
                if (tname[i] == '@')
                {
                    printf("Invalid input! Please enter letters only.\n");
                    goto nm_search;
                }
            }
            int flag = 0;
            int n = strlen(tname);
            printf("\n%-8s %-40s %-40s %-50s\n", "No.", "Name", "Number", "Email ID");
            for (int i = 0; i < 110; i++)
                printf("-");
            int i;
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strncasecmp(addressBook->contacts[i].name, tname, n) == 0)
                {
                    printf("\n%-8d %-40s %-40s %-50s", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    flag = 1;
                }
            }
            printf("\n");
            if (!flag)
            {
                printf("\nNo contact found with the name: %s", tname);
            E_msg11:
                printf("\nPress (Y/y) to go back or (E/e) to go back to main menu: ");
                char ch;
                scanf("%c", &ch);
                __fpurge(stdin);
                if (ch == 'y' || ch == 'Y')
                    goto nm_search;
                else if (ch == 'e' || ch == 'E')
                    break;
                else
                {
                    printf("Enter (Y/y) or (E/e) only !");
                    goto E_msg11;
                }
            }
            else
            {
                printf("\nIf you have searched the contact for editing or deleting.");
            c_contact1:
                printf("\nChoose the contact (Enter No.) or press 0 to go back: ");
                int choose = -1;
                if (scanf("%d", &choose) != 1)
                {
                    __fpurge(stdin);
                    printf("Invalid input!\n");
                    goto c_contact1;
                }
                __fpurge(stdin);
                if (choose >= 1 && choose <= addressBook->contactCount &&
                    strncasecmp(addressBook->contacts[choose - 1].name, tname, n) == 0)
                {
                    return choose - 1;
                }
                else if (choose == 0)
                    goto nm_search;
                else
                {
                    printf("Invalid selection!\n");
                E_msg12:
                    printf("Press (Y/y) to go back or (E/e) to go back to main menu: ");
                    char ch;
                    scanf("%c", &ch);
                    __fpurge(stdin);
                    if (ch == 'y' || ch == 'Y')
                        goto c_contact1;
                    else if (ch == 'e' || ch == 'E')
                        break;
                    else
                    {
                        printf("Enter (Y/y) or (E/e) only !");
                        goto E_msg12;
                    }
                }
            }
        }
        else if (choice == 2)
        {
            sort_contact(addressBook, choice);
            char tphn[20];
            char line;
            int ch;

        phn_search:
            line = 0;
            printf("Enter the phone number to search or '@' to go back: ");

            // Read up to 19 digits, then immediately grab the very next character into 'trail'
            if (scanf(" %19[0-9 @]%c", tphn, &line) != 2 || (line != '\n' && line != EOF))
            {
                printf("Invalid input! Please enter numbers only.\n");
                __fpurge(stdin);
                goto phn_search;
            }
            if (tphn[0] == '@' && tphn[1] == '\0')
                goto s_contact;
            for (int i = 0; tphn[i] != '\0'; i++)
            {
                if (tphn[i] == '@')
                {
                    printf("Invalid input! Please enter letters only.\n");
                    goto nm_search;
                }
            }
            int flag = 0;
            int n = strlen(tphn);
            printf("\n%-8s %-40s %-40s %-50s\n", "No.", "Name", "Number", "Email ID");
            for (int i = 0; i < 110; i++)
                printf("-");
            int i;
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strncmp(addressBook->contacts[i].phone, tphn, n) == 0)
                {
                    printf("\n%-8d %-40s %-40s %-50s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    flag = 1;
                }
            }
            printf("\n");
            if (!flag)
            {
                printf("\nNo contact found with the phone number: %s", tphn);
            E_msg21:
                printf("\nPress (Y/y) to go back or (E/e) to go back to main menu: ");
                char ch;
                scanf("%c", &ch);
                __fpurge(stdin);
                if (ch == 'y' || ch == 'Y')
                    goto phn_search;
                else if (ch == 'e' || ch == 'E')
                    break;
                else
                {
                    printf("Enter (Y/y) or (E/e) only !");
                    goto E_msg21;
                }
            }
            else
            {
                printf("\nIf you have searched the contact for editing or deleting.");
             c_contact2:
                printf("\nChoose the contact (Enter No.) or press 0 to go back: ");
                int choose = -1;
                scanf("%d", &choose);
                __fpurge(stdin);
                if (choose >= 1 && choose <= addressBook->contactCount &&
                    strncmp(addressBook->contacts[choose - 1].phone, tphn,n) == 0)
                {
                    return choose - 1;
                }
                else if (choose == 0)
                    goto phn_search;
                else
                {
                    printf("Invalid selection!\n");
                E_msg22:
                    printf("\nPress (Y/y) to go back or (E/e) to go back to main menu: ");
                    char ch;
                    scanf("%c", &ch);
                    __fpurge(stdin);
                    if (ch == 'y' || ch == 'Y')
                        goto c_contact2;
                    else if (ch == 'e' || ch == 'E')
                        break;
                    else
                    {
                        printf("Enter (Y/y) or (E/e) only !");
                        goto E_msg22;
                    }
                }
            }
        }
        else if (choice == 3)
        {
            sort_contact(addressBook, choice);
            char teml[20];
        em_search:
            printf("Enter the email to search or '@' to go back: ");
            scanf("%19[^\n]", teml);
            __fpurge(stdin);
            if (teml[0] == '@' && teml[1] == '\0')
                goto s_contact;
            for (int i = 0; teml[i] != '\0'; i++)
            {
                if (teml[i] == '@')
                {
                    printf("Invalid input! Please enter letters only.\n");
                    goto nm_search;
                }
            }
            int flag = 0;
            int n = strlen(teml);
            printf("\n%-8s %-40s %-40s %-50s\n", "No.", "Name", "Number", "Email ID");
            for (int i = 0; i < 110; i++)
                printf("-");
            int i;
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strncasecmp(addressBook->contacts[i].email, teml, n) == 0)
                {
                    printf("\n%-8d %-40s %-40s %-50s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    flag = 1;
                }
            }
            printf("\n");
            if (!flag)
            {
                printf("\nNo contact found with the email: %s", teml);
            E_msg31:
                printf("\nPress (Y/y) to go back or (E/e) to go back to main menu: ");
                char ch;
                scanf("%c", &ch);
                __fpurge(stdin);
                if (ch == 'y' || ch == 'Y')
                    goto em_search;
                else if (ch == 'e' || ch == 'E')
                    break;
                else
                {
                    printf("Enter (Y/y) or (E/e) only !");
                    goto E_msg31;
                }
            }
            else
            {
                printf("\nIf you have searched the contact for editing or deleting.");
            c_contact3:
                printf("\nChoose the contact (Enter No.) or press 0 to go back: ");
                int choose = -1;
                scanf("%d", &choose);
                __fpurge(stdin);
                if (choose >= 1 && choose <= addressBook->contactCount &&
                    strncasecmp(addressBook->contacts[choose - 1].email, teml,n) == 0)
                {
                    return choose - 1;
                }
                else if (choose == 0)
                    goto em_search;
                else
                {
                    printf("Invalid selection!");
                E_msg32:
                    printf("\nPress (Y/y) to go back or (E/e) to go back to main menu: ");
                    char ch;
                    scanf("%c", &ch);
                    __fpurge(stdin);
                    if (ch == 'y' || ch == 'Y')
                        goto c_contact3;
                    else if (ch == 'e' || ch == 'E')
                        break;
                    else
                    {
                        printf("Enter (Y/y) or (E/e) only !");
                        goto E_msg32;
                    }
                }
            }
        }
    }
    return -1;
}

void editContact(AddressBook *addressBook) // Edit the saved contact in the addressbook
{
    /* Define the logic for Editcontact */
    int index = searchContact(addressBook);
    if (index >= 0)
    {
        int i = index;
        printf("What do you want to edit ?\n1. Name\n2. Phone\n3. Email\n");
        printf("\nEnter your choice: ");
        int choice;
        scanf("%d", &choice);
        __fpurge(stdin);
        if (!(choice >= 1 && choice <= 3))
        {
            printf("Enter a valid choice : ");
            return;
        }
        if (choice == 1)
        {
            char nname[50];
        name:
            printf("\nEnter the new name: ");
            scanf("%49[^\n]", nname);
            __fpurge(stdin);
            if (!validate_name(nname))
            {
                printf("Please enter a valid name\n");
                return;
            }
            printf("\nName is edited");
            strcpy(addressBook->contacts[i].name, nname);
        }
        else if (choice == 2)
        {
            char nphone[20];
        phone:
            printf("\nEnter the new phone number: ");
            scanf("%19[^\n]", nphone);
            __fpurge(stdin);
            if (!validate_phone(nphone))
            {
                printf("Please enter a valid phone number\n");
                return;
            }
            if (is_duplicate_phn(addressBook, nphone))
            {
                printf("Mail already exist");
                goto phone;
            }
            printf("\nPhone number is edited");
            strcpy(addressBook->contacts[i].phone, nphone);
        }
        else if (choice == 3)
        {
            char nemail[20];
        email:
            printf("\nEnter the new email: ");
            scanf("%19[^\n]", nemail);
            __fpurge(stdin);
            if (!validate_email(nemail))
            {
                printf("Please enter a valid email\n");
                return;
            }
            if (is_duplicate_em(addressBook, nemail))
            {
                printf("Mail already exist");
                goto email;
            }
            printf("\nEmail is edited");
            strcpy(addressBook->contacts[i].email, nemail);
        }
    }
    else
        return;
}

void deleteContact(AddressBook *addressBook) // Delete a saved contact in the addressbook
{
    /* Define the logic for deletecontact */
    if (addressBook->contactCount == 0)
    {
        printf("No contacts to delete\n");
        return;
    }
    int index = searchContact(addressBook);
    if (index >= 0)
    {
        for (int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
        addressBook->contactCount--;
        printf("Contact deleted successfully\n");
    }
    else
        return;
}

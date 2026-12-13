#include <stdio.h>
#include <string.h>
#include <stdio_ext.h>
#include <ctype.h>
#include "contact.h"
// Dummy contact data
// static Contact dummyContacts[] = {
//     {"John Doe", "1234567890", "john@example.com"},
//     {"Alice Smith", "0987654321", "alice@example.com"},
//     {"Bob Johnson", "1112223333", "bob@company.com"},
//     {"Carol White", "4445556666", "carol@company.com"},
//     {"David Brown", "7778889999", "david@example.com"},
//     {"Eve Davis", "6665554444", "eve@example.com"},
//     {"Frank Miller", "3334445555", "frank@example.com"},
//     {"Grace Wilson", "2223334444", "grace@example.com"},
//     {"Hannah Clark", "5556667777", "hannah@example.com"},
//     {"Ian Lewis", "8889990000", "ian@example.com"}};

// void populateAddressBook(AddressBook *addressBook)
// {
//     int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
//     for (int i = 0; i < numDummyContacts && addressBook->contactCount < MAX_CONTACTS; ++i)
//     {
//         addressBook->contacts[addressBook->contactCount++] = dummyContacts[i];
//     }
// }

int validate_name(char str[])
{
    int letters = 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if ((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a' && str[i] <= 'z'))
        {
            letters++;
        }
        else if (str[i] != ' ')
        {
            printf("Error Message : Name should contain only alphabets\n");
            return 0;
        }
    }
    if (letters < 3)
    {
        printf("Error Message : Name must contain at least 3 characters\n");
        return 0;
    }
    return 1;
}

int validate_phone(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] < '0' || str[i] > '9')
        {
            printf("Other than Digits any other character not allowed in phone number\n");
            return 0;
        }
    }
    if (strlen(str) != 10)
    {
        printf("Phone number must contain exactly 10 digits\n");
        return 0;
    }
    if (str[0] < '6' || str[0] > '9')
    {
        printf("Phone number must start with 6,7,8,9\n");
        return 0;
    }
    return 1;
}

int validate_email(char str[100])
{
    int found = 0, i = -1, j = -1, k = -1;
    int z = 0;
    int count1 = 0, count2 = 0;

    while (str[z] != '\0')
    {
        // Rule 1: only lowercase letters and digits (besides '@' and '.')
        if (str[z] != '@' && str[z] != '.')
        {
            if (!((str[z] >= 'a' && str[z] <= 'z') ||
                  (str[z] >= '0' && str[z] <= '9')))
            {
                printf("Invalid..!Use only lowercase letters and digits");
                return 0;
            }
        }

        // Rule 2: count '@'
        if (*(str + z) == '@')
        {
            found = 1;
            i = z;
            count1++;
        }

        if (str[z] == '.')
        {
            // Rule 3: dot must appear after '@'
            if (found == 0)
            {
                printf("Invalid..! '.' must come after '@' \n");
                return 0;
            }
            count2++;
            if ((str[z - 1] >= 'a' && str[z - 1] <= 'z') || (str[z - 1] >= '0' && str[z - 1] <= '9'))
                j = z;
        }
        // Rule 4: where the final "com" starts
        if (j != -1 && str[z] == 'c' && str[z + 1] == 'o' && str[z + 2] == 'm' && str[z + 3] == '\0')
        {
            k = z;
        }
        z++;
    }
    if (i <= 0)
    {
        printf("Invalid..! There should be at least one character before '@'\n");
        return 0;
    }
    if (k == -1)
    {
        printf("Invalid..! Email should end with com\n");
        return 0;
    }
    if (count1 != 1 || count2 != 1)
    {
        printf("Only one '@' & '.' is required\n");
        return 0;
    }
    if (i > 0 && i + 1 < j && k == j + 1)
    {
        return 1;
    }
    return 0;
}
int is_duplicate_phn(AddressBook *addressBook, char tphone[]) // Check if dupliacte is already present
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, tphone) == 0)
            return 1;
    }
    return 0;
}
int is_duplicate_em(AddressBook *addressBook, char temail[]) // Check if dupliacte is already present
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, temail) == 0)
            return 1;
    }
    return 0;
}

void sort_contact(AddressBook *addressBook, int choice) // Sorting the list based on the
{                                                       // choice by the user
    // Sort contacts based on the chosen criteria
    if (choice == 1)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0)
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
    }
    else if (choice == 2)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcmp(addressBook->contacts[i].phone, addressBook->contacts[j].phone) > 0)
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
    }
    else if (choice == 3)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcasecmp(addressBook->contacts[i].email, addressBook->contacts[j].email) > 0)
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
    }
}

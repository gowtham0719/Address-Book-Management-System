#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include<ctype.h>

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    //Sort contacts based on selected criteria
    switch(sortCriteria)
    {
        case 1: printf("Sorting based on name : \n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        //Display all contacts
        printf(" %-5s  %-25s  %-12s  %-30s \n", "No", "Name", "Phone", "Email");
        for(int i=0;i<addressBook->contactCount;i++)
        {
           printf(" %-5d  %-25s  %-12s  %-30s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        break;

         case 2: printf("Sorting based on phone : \n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        printf(" %-5s  %-25s  %-12s  %-30s \n", "No", "Name", "Phone", "Email");
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf(" %-5d  %-25s  %-12s  %-30s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        break;
         case 3: printf("Sorting based on Email : \n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
       printf(" %-5s  %-25s  %-12s  %-30s \n", "No", "Name", "Phone", "Email");
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf(" %-5d  %-25s  %-12s  %-30s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        break;
        default: printf("Invalid sort criteria\n");
    }
    
}

void initialize(AddressBook *addressBook) {
   //Initialize address book
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load saved contacts from file
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    //Check if address book is full
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book full!\n");
        return;
    }

    char name[50];
    char phone[20];
    char email[50];
    int name_attempts = 3;
    int phone_attempts = 3;
    int email_attempts = 3;
    int name_valid = 0;
    int phone_valid = 0;
    int email_valid = 0;


    //validate name
    while (name_attempts--) 
    {
        int hasInvalidChar = 0;

        printf("Enter Name: ");
        scanf(" %[^\n]", name);

        int len = strlen(name);

        //Minimum length check 
        if (len < 3)
        {
            printf("Error: Name must contain at least  characters.\n");
            printf("Attempts left: %d\n", name_attempts);
            continue;
        }

        //Only alphabets allowed 
        for (int i = 0; name[i] != '\0'; i++)
        {
            if (!isalpha(name[i]))
            {
                hasInvalidChar = 1;
                break;
            }
        }

        if (hasInvalidChar)
        {
            printf("Error: Name should contain only alphabets (A-Z, a-z).\n");
            printf("Attempts left: %d\n", name_attempts);
            continue;
        }

        //If all conditions satisfied 
        name_valid = 1;
        printf("Name accepted successfully!\n");
        break;
    }

    if (!name_valid)
    {
        printf("Failed to enter valid name.\n");
        return;
    }



   //validate phonenumber
    while (phone_attempts--)
    {
    int isvalid = 1;

    printf("Enter phone_number (10 digits, starts 6-9): ");
    scanf(" %[^\n]", phone);

    // checking length 
    if (strlen(phone) != 10)
    {
        printf("Error: Phone number must contain exactly 10 digits\n");
        isvalid = 0;
    }

    // checking range
    if (phone[0] < '6' || phone[0] > '9') 
    {
        printf("Error: First digit must be between 6 and 9\n");
        isvalid = 0;
    }

    // checking digits (alphabets + symbols)
    for (int i = 0; phone[i] != '\0'; i++)
    {
        if (!isdigit(phone[i]))
        {
            if (isalpha(phone[i]))
                printf("Error: Alphabets are not allowed in phone number\n");
            else
                printf("Error: Symbols are not allowed in phone number\n");

            isvalid = 0;
            break;
        }
    }
    
    // checking uniqueness
    if (isvalid)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                printf("Error: Phone number already exists!\n");
                isvalid = 0;
                break;
            }
        }
    }

    if (isvalid)
    {
        phone_valid = 1;
        printf("phone_number accepted successfully!\n");
        break;
    }
    else
    {
        printf("Invalid phone_number! Attempts left: %d\n\n", phone_attempts);
    }
}

if (!phone_valid)
{
    printf("Failed to enter valid phone_number.\n");
    return;
}


//validate email
while (email_attempts--)
{
    int isvalid = 1, at_count = 0, dot_count = 0;
    int at_pos = -1, dot_pos = -1;

    printf("Enter email (example: name@gmail.com): ");
    scanf(" %[^\n]", email);

    int len = strlen(email);

    // basic length check
    if (len < 5)
    {
        printf("Error: Email is too short\n");
        isvalid = 0;
    }

    // scan email
    for (int i = 0; email[i]; i++)
    {
        char c = email[i];

        // count @
        if (c == '@')
        {
            at_count++;
            at_pos = i;
        }

        // count .
        if (c == '.')
        {
            dot_count++;
            dot_pos = i;
        }

        // invalid symbols (only @ and . allowed)
        if (!isalnum(c) && c != '@' && c != '.')
        {
            printf("Error: Only '@' and '.' are allowed as symbols\n");
            isvalid = 0;
        }

        // uppercase not allowed
        if (isupper(c))
        {
            printf("Error: Uppercase letters are not allowed\n");
            isvalid = 0;
        }

        // space not allowed
        if (c == ' ')
        {
            printf("Error: Spaces are not allowed in email\n");
            isvalid = 0;
        }
    }

    //exactly one @
    if (at_count != 1)
    {
        printf("Error: Email must contain exactly one '@'\n");
        isvalid = 0;
    }

    //at least one dot
    if (dot_count < 1)
    {
        printf("Error: Email must contain at least one '.'\n");
        isvalid = 0;
    }

    //dot must be after @
    if (dot_pos < at_pos)
    {
        printf("Error: '.' must appear after '@'\n");
        isvalid = 0;
    }

    //at least one character between @ and .
    if (dot_pos == at_pos + 1)
    {
        printf("Error: There must be at least one character between '@' and '.'\n");
        isvalid = 0;
    }

    //must end exactly with ".com"
    if (len < 4 || strcmp(&email[len - 4], ".com") != 0)
    {
        printf("Error: Email must end with '.com' and no extra characters allowed\n");
        isvalid = 0;
    }

    //after @ and after . only alphanumeric allowed
    for (int i = at_pos + 1; i < len; i++)
    {
        if (email[i] == '.') continue;

        if (!isalnum(email[i]))
        {
            printf("Error: Only alphabets and digits allowed after '@' and '.'\n");
            isvalid = 0;
            break;
        }
    }

    // uniqueness check
    if (isvalid)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
                printf("Error: Email already exists!\n");
                isvalid = 0;
                break;
            }
        }
    }

    if (isvalid)
    {
        email_valid = 1;
        printf("Email accepted successfully!\n");
        break;
    }

    printf("Invalid email! Attempts left: %d\n\n", email_attempts);
}

if (!email_valid)
    return;


    //Store the validated contact details
    Contact *newContact = &addressBook->contacts[addressBook->contactCount];

    strcpy(newContact->name, name);
    strcpy(newContact->phone, phone);
    strcpy(newContact->email, email);

    addressBook->contactCount++;

    printf("Contact saved successfully!\n");

}


void searchContact(AddressBook *addressBook)
{
    int choice;
    char key[50];
    int found;

   //Display search menu
    do
    {
        printf("\nSearch Menu:\n");
        printf("1. Search by Name / Phone / Email\n");
        printf("2. Exit Search\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter name / phone / email to search: ");
                scanf(" %[^\n]", key);

                found = 0;

               //Search matching contacts
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strstr(addressBook->contacts[i].name, key) != NULL ||
                        strstr(addressBook->contacts[i].phone, key) != NULL ||
                        strstr(addressBook->contacts[i].email, key) != NULL)
                    {
                        printf("\nContact %d:\n", found + 1);
                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        found++;
                    }
                }

                //Display search result
                if (found == 0)
                {
                    printf("No matching contact found!\n");
                }
                else
                {
                    printf("\nTotal matches found: %d\n", found);
                }
                break;

            case 2:
                printf("Exiting search...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 2);
}

void editContact(AddressBook *addressBook)
{
    int choice;

    do
    {
        char key[50];
        int indices[100];
        int count = 0;

        printf("\nEdit Menu:\n");
        printf("1. Edit Contact\n");
        printf("2. Exit Edit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 2)
        {
            printf("Exiting edit...\n");
            return;
        }

        printf("Enter name / phone / email to edit: ");
        scanf(" %[^\n]", key);

//Find matching contacts

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strstr(addressBook->contacts[i].name, key) ||
                strstr(addressBook->contacts[i].phone, key) ||
                strstr(addressBook->contacts[i].email, key))
            {
                printf("\n%d. Name  : %s\n", count + 1, addressBook->contacts[i].name);
                printf("   Phone : %s\n", addressBook->contacts[i].phone);
                printf("   Email : %s\n", addressBook->contacts[i].email);

                indices[count++] = i;
            }
        }

        if (count == 0)
        {
            printf("Contact not found!\n");
            continue;
        }

        int select;
        printf("\nEnter which contact to edit (1-%d): ", count);
        scanf("%d", &select);

        if (select < 1 || select > count)
        {
            printf("Invalid choice!\n");
            continue;
        }

        int index = indices[select - 1];

        char name[50], phone[20], email[50];


        int name_valid = 0, attempts = 3;

       //Validate new name
        while (attempts--)
        {
            int isvalid = 1;

            printf("Enter new name (alphabets only): ");
            scanf(" %[^\n]", name);

            for (int i = 0; name[i]; i++)
            {
                if (!isalpha(name[i]) && name[i] != ' ')
                {
                    printf("Error: Name must contain only alphabets\n");
                    isvalid = 0;
                    break;
                }
            }

            if (isvalid)
            {
                name_valid = 1;
                break;
            }
            else
                printf("Invalid name! Attempts left: %d\n", attempts);
        }

        if (!name_valid)
        {
            printf("Failed to update name.\n");
            continue;
        }
        int phone_valid = 0;
        attempts = 3;

       //validate new phone number
        while (attempts--)
        {
            int isvalid = 1;

            printf("Enter new phone (10 digits, starts 6-9): ");
            scanf(" %[^\n]", phone);

            if (strlen(phone) != 10)
            {
                printf("Error: Phone must be exactly 10 digits\n");
                isvalid = 0;
            }

            if (phone[0] < '6' || phone[0] > '9')
            {
                printf("Error: First digit must be between 6 and 9\n");
                isvalid = 0;
            }

            for (int i = 0; phone[i]; i++)
            {
                if (!isdigit(phone[i]))
                {
                    if (isalpha(phone[i]))
                        printf("Error: Alphabets not allowed\n");
                    else
                        printf("Error: Symbols not allowed\n");

                    isvalid = 0;
                    break;
                }
            }

            //uniqueness 
            if (isvalid)
            {
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (i != index &&
                        strcmp(addressBook->contacts[i].phone, phone) == 0)
                    {
                        printf("Error: Phone already exists!\n");
                        isvalid = 0;
                        break;
                    }
                }
            }

            if (isvalid)
            {
                phone_valid = 1;
                break;
            }
            else
                printf("Invalid phone! Attempts left: %d\n", attempts);
        }

        if (!phone_valid)
        {
            printf("Failed to update phone.\n");
            continue;
        }

        int email_valid = 0;
        attempts = 3;

        //validate new email
        while (attempts--)
        {
            int isvalid = 1, at_count = 0, dot_count = 0;
            int at_pos = -1, dot_pos = -1;
            int len;

            printf("Enter new email: ");
            scanf(" %[^\n]", email);

            len = strlen(email);

            for (int i = 0; email[i]; i++)
            {
                char c = email[i];

                if (c == '@') { at_count++; at_pos = i; }
                if (c == '.') { dot_count++; dot_pos = i; }

                if (!isalnum(c) && c != '@' && c != '.')
                {
                    printf("Error: Only '@' and '.' allowed\n");
                    isvalid = 0;
                }

                if (isupper(c))
                {
                    printf("Error: Uppercase not allowed\n");
                    isvalid = 0;
                }

                if (c == ' ')
                {
                    printf("Error: Spaces not allowed\n");
                    isvalid = 0;
                }
            }

            if (at_count != 1)
            {
                printf("Error: Must contain exactly one '@'\n");
                isvalid = 0;
            }

            if (dot_count < 1)
            {
                printf("Error: Must contain '.'\n");
                isvalid = 0;
            }

            if (dot_pos < at_pos)
            {
                printf("Error: '.' must be after '@'\n");
                isvalid = 0;
            }

            if (dot_pos == at_pos + 1)
            {
                printf("Error: Invalid domain\n");
                isvalid = 0;
            }

            if (len < 4 || strcmp(&email[len - 4], ".com") != 0)
            {
                printf("Error: Must end with .com\n");
                isvalid = 0;
            }

            //uniqueness
            if (isvalid)
            {
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (i != index &&
                        strcmp(addressBook->contacts[i].email, email) == 0)
                    {
                        printf("Error: Email already exists!\n");
                        isvalid = 0;
                        break;
                    }
                }
            }

            if (isvalid)
            {
                email_valid = 1;
                break;
            }
            else
                printf("Invalid email! Attempts left: %d\n", attempts);
        }

        if (!email_valid)
        {
            printf("Failed to update email.\n");
            continue;
        }

        //Update contact details
        strcpy(addressBook->contacts[index].name, name);
        strcpy(addressBook->contacts[index].phone, phone);
        strcpy(addressBook->contacts[index].email, email);

        printf("Contact updated successfully!\n");

    } while (choice != 2);
}


void deleteContact(AddressBook *addressBook)
{
    int choice;

    do
    {
        char key[50];
        int indices[100];
        int count = 0;

        printf("\nDelete Menu:\n");
        printf("1. Delete Contact\n");
        printf("2. Exit Delete\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 2)
        {
            printf("Exiting delete...\n");
            return;
        }

        printf("Enter name / phone / email to delete: ");
        scanf(" %[^\n]", key);

       //Search for matching contacts
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strstr(addressBook->contacts[i].name, key) ||
                strstr(addressBook->contacts[i].phone, key) ||
                strstr(addressBook->contacts[i].email, key))
            {
                printf("\n%d. Name  : %s\n", count + 1, addressBook->contacts[i].name);
                printf("   Phone : %s\n", addressBook->contacts[i].phone);
                printf("   Email : %s\n", addressBook->contacts[i].email);

                indices[count++] = i;
            }
        }

        if (count == 0)
        {
            printf("Contact not found!\n");
            continue;
        }

        int select;
        printf("\nEnter which contact to delete (1-%d): ", count);
        scanf("%d", &select);

        if (select < 1 || select > count)
        {
            printf("Invalid choice!\n");
            continue;
        }

        int index = indices[select - 1];

       //Ask for deletion confirmation
        char confirm;
        printf("Are you sure you want to delete this contact? (y/n): ");
        scanf(" %c", &confirm);

        if (confirm != 'y' && confirm != 'Y')
        {
            printf("Deletion cancelled.\n");
            continue;
        }
        

        //Shift remaining contacts after deletion
        for (int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        //Reduce total number of contacts
        addressBook->contactCount--;

        printf("Contact deleted successfully!\n");

    } while (choice != 2);
}
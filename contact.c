#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"
#include <ctype.h>

void listContacts(AddressBook *addressBook) 
{
    //checking the contact count ,if its zero then stop 
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available...\n");
        return;
    }
    int sortCriteria;
    char input[20];
    printf("Select sorting criteria:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return;
    }
    // converting string to int // because in switch string cannot used
    sortCriteria=input[0]-'0';
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            // 2 pointers to store present and next data 
            char *ptr1;
            char *ptr2;
            // based on the switch it will go into respective case
            switch(sortCriteria)
            {
                case 1:
                    ptr1=addressBook->contacts[j].name;
                    ptr2=addressBook->contacts[j+1].name;
                    break;
                case 2:
                    ptr1=addressBook->contacts[j].phone;
                    ptr2=addressBook->contacts[j+1].phone;
                    break;
                case 3:
                    ptr1=addressBook->contacts[j].email;
                    ptr2=addressBook->contacts[j+1].email;
                    break;
            }
            // it will compare the both string and result greather than 1 then present and next will swap
            if(strcmp(ptr1,ptr2)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
            }
        }
    }
    // printing the data after the sorting
    printf("S.No\t\tName\t\t\tPhone\t\tEmail\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%d\t\t%s\t\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
}
    
void initialize(AddressBook *addressBook) 
{   //load the all contacts info from ROM to RAM
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS) //    //checking the contact count ,if its 100 then stop 
    {
        printf("Storage limit Exceeded.....\n");
        return;
    }
    char temp_name[50];
    char temp_number[20]; // 3 string  to store and validate the those 
    char temp_mail[50];
    int flag=1; // for conditional check
    /* NAME */
    for(int i=0;i<3;i++) // giving the 3 changes to enter the valid name
    {
        printf("Enter the name:\n");
        scanf(" %49[^\n]",temp_name); 
        if(strlen(temp_name)<4) // checking the length name atleast  
        {
            printf("ERROR: Name must contain at least 4 characters..\n");
            continue;
        }
        int char_flag=0; // to check the condition 
        for(int j=0;temp_name[j]!='\0';j++)
        {
            if(!isalnum(temp_name[j]) && temp_name[j]!=' ') // checking the should nit contain the only alphanum , " " 
            {
                char_flag=1; // it contains other than this then it will be one
                break;
            }
        } // if char_flag is =1 then  break contiue for loop & i will ++
        if(char_flag==1)
        {
            printf("ERROR: Name should contain only alphabets..\n");
            continue;
        }
        flag=0; // then char_flag==0 then flag will be 0
        break;
    } // if flag is 1 then 3 valid changes over then will print error  return
    if(flag==1)
    {
        printf("Please Try Again..\n");
        return;
    }
    /* PHONE */
    flag=1;
    for(int i=0;i<3;i++)  // giving 3 valid changes for 
    {
        printf("Enter the number:\n");
        scanf(" %19[^\n]",temp_number);
        if(strlen(temp_number)!=10) // lf length not equal to 10
        {
            printf("ERROR: Number must contain 10 digits..\n");
            continue;
        }
        if(temp_number[0] < '6' || temp_number[0] > '9') // index -0 should between 6-9
        {
            printf("ERROR: Number must start with 6, 7, 8 or 9..\n");
            continue;
        }
        int num_flag=0; 
        for(int j=0;temp_number[j]!='\0';j++)
        {
            if(!isdigit(temp_number[j])) // checking the each digit should number else num_flag=1;break;
            {
                num_flag=1;
                break;
            }
        }
        if(num_flag==1) //if its 1 then go to above for loop
        {
            printf("ERROR: Phone number must contain numbers only..\n");
            continue;
        }
        int duplicate=0; 
        for(int j=0;j<addressBook->contactCount;j++) // checking the that number already should present or not
        {
            if(strcmp(addressBook->contacts[j].phone,temp_number)==0)
            {
                duplicate=1;
                break;
            }
        }
        if(duplicate==1) // if its present  then again goto for loop
        {
            printf("ERROR: Phone number already exists..\n");
            continue;
        }
        flag=0;
        break;
    }
    if(flag==1) // if 3 valid changes over still not entered valid then print below return 
    {
        printf("Please Try Again..\n");
        return;
    }
    /* EMAIL */
    flag=1;
    for(int i=0;i<3;i++) // giving the 3 changes to enter the valid name
    {
        printf("Enter the Email: ");
        scanf(" %49[^\n]",temp_mail);

        if(strlen(temp_mail)<=0||strlen(temp_mail)>=50) // length in b/w 1-49
        {
            printf("ERROR: Email must be between 1-49 characters..\n");
            continue;
        }
        /* Convert uppercase to lowercase */
        for(int j = 0; temp_mail[j] != '\0'; j++)
        {
            if(isupper(temp_mail[j]))
            {
                temp_mail[j]=tolower(temp_mail[j]);
            }
        }
        int at_count=0; // to count no of @
        int dot_count=0; // to count no if .
        int at_pos=-1; // to check place @
        int dot_pos=-1; // to check place .
        int email_flag=0; // to validate intermediate flag
        for(int j=0;temp_mail[j]!='\0';j++)
        {
            char ch=temp_mail[j];
            if(!isalnum(ch) && ch!='@' && ch!='.' && ch!='_') // checking the each bit should alpanum ,@ ,.
            {
                email_flag=1;
                break;
            }
            if(ch=='@') // checking the @ count ,place
            {
                at_count++;
                at_pos=j;
            }
            if(ch=='.') //  checking the . count ,place
            {
                dot_count++;
                dot_pos=j;
            }
        }
        if(email_flag==1) // 1 then invalid
        {
            printf("ERROR: Invalid character in email..\n");
            continue;
        }
        if(at_count!=1 || dot_count!=1) // at count, dot count  should 1
        {
            printf("ERROR: Email should contain only one @ and . \n");
            continue;
        }        
        if(at_pos<4 || at_pos>20) // before the at_pos in b/w 4-20
        {
            printf("ERROR: Before @ there must be 4-20 characters..\n");
            continue;
        }
        if(dot_pos<=at_pos+5) //in b/w dot_pos at_pos gap should 5
        {
            printf("ERROR: '.' must come after '@' with at least 5 characters between..\n");
            continue;
        }
        /* Check 3 alphabets after . */
        int dot_len=0;
        for(int j=dot_pos+1;temp_mail[j]!='\0';j++)
        {
            if(!isalpha(temp_mail[j])) // after the . should 3 letters 
            {
                email_flag=1;
                break;
            }
            dot_len++;
        }
        if(email_flag==1) // email_flag=1 then error
        {
            printf("ERROR: Only alphabets should be present after '.'..\n");
            continue;
        }
        if(dot_len!=3) // dot_len is not 3 then
        {
            printf("ERROR: There should be exactly 3 letters after '.'..\n");
            continue;
        }
        /* Check duplicate email */
        int duplicate=0;
        for(int j=0;j<addressBook->contactCount;j++)
        {
            if(strcmp(addressBook->contacts[j].email,temp_mail)==0)
            {
                duplicate=1;
                break;
            }
        }
        if(duplicate==1) 
        {
            printf("ERROR: Email already exists..\n");
            continue;
        }
        flag=0; // if its present  then again goto for loop
        break;
    }
    if(flag==1)  // if 3 valid changes over still not entered valid then print below return 
    {
        printf("Please Try Again..\n");
        return;
    }
    /* SAVE CONTACT */
    strcpy(addressBook->contacts[addressBook->contactCount].name,temp_name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,temp_number);
    strcpy(addressBook->contacts[addressBook->contactCount].email,temp_mail);
    addressBook->contactCount++;
    printf("Contact Saved Successfully.....\n");
}    

void searchContact(AddressBook *addressBook)
{
    if(addressBook->contactCount == 0) ////checking the contact count ,if its zero then stop 
    {
        printf("No contacts available...\n");
        return;
    }
    int option;
    char input[20];
    printf("Select search criteria:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    if(strlen(input)!=1||input[0]<'1'||input[0]>'4') // checking length and 0 index value
     // reading the input in string, if we need in int form and given any strings then it run infinity loop
    {
        printf("Invalid Selection...\n");
        return;
    }
    option = input[0]-'0'; // converting string to int // because in switch string cannot used
    switch(option) //based on the optin it will go to that function
    {
        case 1:
            search_name(addressBook);
            break;

        case 2:
            search_phone(addressBook);
            break;

        case 3:
            search_email(addressBook);
            break;

        case 4:   
            printf("Exited...\n");
            printf("Returning to search menu...\n"); 
            return;
    }
    return;
}

void editContact(AddressBook *addressBook)
{
    int option;
    int index;
    char input[20];
     //checking the contact count ,if its zero then stop 
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available...\n");
        return;
    }
    printf("\nSelect edit criteria:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf(" %19[^\n]", input);     // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1 || input[0]<'1' || input[0]>'3') // checking length and 0 index value
    {
        printf("Invalid Selection...\n");
        return;
    }
    option=input[0]-'0';    // converting string to int // because in switch string cannot used
    switch(option) // based on the option based on that it will go that function nad we collect that index value
    {
        case 1:
            index=search_name(addressBook);
            break;
        case 2:
            index=search_phone(addressBook);
            break;
        case 3:
            index=search_email(addressBook);
            break;
    }
    if(index==-1) // index is -1 the no  particular details to edit
    {
        return;
    }
    switch(option)
    {
        /* NAME */
        case 1: // option is 1 then it will edit name and validate the name creating same validation
        {        // after the clearing the all validation then it will replace the new name in place old name
            char temp_name[50];
            int flag = 1;
            for(int i=0;i<3;i++)
            {
                printf("Enter new name: ");
                scanf(" %49[^\n]",temp_name);
                if(strlen(temp_name)<4)
                {
                    printf("ERROR: Name must contain at least 4 characters..\n");
                    continue;
                }
                int name_flag=0;
                for(int j=0;temp_name[j]!='\0';j++)
                {
                    if(!isalnum(temp_name[j]) && temp_name[j]!=' ')
                    {
                        name_flag=1;
                        break;
                    }
                }
                if(name_flag==1)
                {
                    printf("ERROR: Name should contain only alphabets..\n");
                    continue;
                }
                flag=0;
                break;
            }
            if(flag==1)
            {
                printf("Please Try Again..\n");
                return;
            }
            strcpy(addressBook->contacts[index].name, temp_name);
            printf("Name updated successfully.....\n");
            break;
        }
        /* PHONE */  // option is 2 then it will edit phone and validate the phone creating same validation
        case 2:  // after the clearing the all validation then it will replace the new phone in place old phone
        {
            char temp_number[20];
            int flag=1;
            for(int i=0;i<3;i++)
            {
                printf("Enter new phone number: ");
                scanf(" %19[^\n]", temp_number);
                if(strlen(temp_number)!=10)
                {
                    printf("ERROR: Number must contain exactly 10 digits..\n");
                    continue;
                }
                if(temp_number[0]<'6'||temp_number[0]>'9')
                {
                    printf("ERROR: Number must start with 6, 7, 8 or 9..\n");
                    continue;
                }
                int num_flag=0;
                for(int j=0;temp_number[j]!='\0';j++)
                {
                    if(!isdigit(temp_number[j]))
                    {
                        num_flag=1;
                        break;
                    }
                }
                if(num_flag==1)
                {
                    printf("ERROR: Phone number must contain numbers only..\n");
                    continue;
                }
                int duplicate=0;
                for(int j=0;j<addressBook->contactCount;j++)
                {
                    if(j!=index&&strcmp(addressBook->contacts[j].phone,temp_number)==0)
                    {
                        duplicate=1;
                        break;
                    }
                }
                if(duplicate==1)
                {
                    printf("ERROR: Phone number already exists..\n");
                    continue;
                }
                flag=0;
                break;
            }
            if(flag==1)
            {
                printf("Please Try Again..\n");
                return;
            }
            strcpy(addressBook->contacts[index].phone, temp_number);
            printf("Phone number updated successfully.....\n");
            break;
        }
        /* EMAIL */ // option is 3 then it will edit mail and validate the name creating mail validation
        case 3: // after the clearing the all validation then it will replace the new mail in olace old mail
        {
            char temp_mail[50];
            int flag=1;
            for(int i=0;i<3;i++)
            {
                printf("Enter new Email: ");
                scanf(" %49[^\n]",temp_mail);

                if(strlen(temp_mail)<=0 || strlen(temp_mail)>=50)
                {
                    printf("ERROR: Email must be between 1-49 characters..\n");
                    continue;
                }
                /* Convert uppercase to lowercase */
                for(int j=0;temp_mail[j]!='\0';j++)
                {
                    if(isupper(temp_mail[j]))
                    {
                        temp_mail[j]=tolower(temp_mail[j]);
                    }
                }
                int at_count=0;
                int dot_count=0;
                int at_pos=-1;
                int dot_pos=-1;
                int email_flag=0;
                for(int j=0;temp_mail[j]!='\0';j++)
                {
                    char ch=temp_mail[j];

                    if(!isalnum(ch) && ch !='@' && ch!='.' && ch!='_')
                    {
                        email_flag=1;
                        break;
                    }
                    if(ch=='@')
                    {
                        at_count++;
                        at_pos=j;
                    }
                    if(ch=='.')
                    {
                        dot_count++;
                        dot_pos=j;
                    }
                }
                if(email_flag==1)
                {
                    printf("ERROR: Invalid character in email..\n");
                    continue;
                }
                if(at_count!=1 || dot_count!=1)
                {
                    printf("ERROR: Email should contain only one @ and one .\n");
                    continue;
                }
                if(at_pos<4 || at_pos>20)
                {
                    printf("ERROR: Before @ there must be 4-20 characters..\n");
                    continue;
                }
                if(dot_pos<=at_pos+5)
                {
                    printf("ERROR: '.' must come after '@' with at least 5 characters between..\n");
                    continue;
                }
                int dot_len=0;
                for(int j=dot_pos+1;temp_mail[j]!='\0';j++)
                {
                    if(!isalpha(temp_mail[j]))
                    {
                        email_flag=1;
                        break;
                    }
                    dot_len++;
                }
                if(email_flag==1)
                {
                    printf("ERROR: Only alphabets should be present after '.'..\n");
                    continue;
                }
                if(dot_len!=3)
                {
                    printf("ERROR: There should be exactly 3 letters after '.'..\n");
                    continue;
                }
                int duplicate=0;
                for(int j=0;j<addressBook->contactCount;j++)
                {
                    if(j!=index && strcmp(addressBook->contacts[j].email,temp_mail)==0)
                    {
                        duplicate=1;
                        break;
                    }
                }
                if(duplicate==1)
                {
                    printf("ERROR: Email already exists..\n");
                    continue;
                }
                flag=0;
                break;
            }
            if(flag==1)
            {
                printf("Please Try Again..\n");
                return;
            }
            strcpy(addressBook->contacts[index].email, temp_mail);
            printf("Email updated successfully.....\n");
            break;
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    
    int option;    
    int index;
    char input[20];
    if(addressBook->contactCount ==0) //checking the contact count ,if its zero then stop 
    {
        printf("No contacts available...\n");
        return;
    }
    printf("Select delete criteria:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    // checking length and 0 index value 
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3')
    {
        printf("Invalid Selection...\n");
        return;
    }
    option=input[0]-'0'; // converting string to int // because in switch string cannot used
    switch(option)  // based on the option based on that it will go that function nad we collect that index value
    {
        case 1:
            index=search_name(addressBook);
            break;

        case 2:
            index=search_phone(addressBook);
            break;

        case 3:
            index=search_email(addressBook);
            break;

    }
    if(index==-1)  // index is -1 the no  particular details to edit
    {
       printf("No Contact Found...\n");
        return;
    }
    printf("\nContact to be deleted:\n");
    printf("%d\t %s\t %s\t %s\n",index + 1,addressBook->contacts[index].name,addressBook->contacts[index].phone,addressBook->contacts[index].email);
    for(int i=index;i<addressBook->contactCount-1;i++) // in the place of that that i index then next move to bact one index
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }
    addressBook->contactCount--; // cont alos decrement
    printf("\nContact Deleted Successfully.....\n");
}

int search_name(AddressBook *addressBook)
{
    char temp[50];
    int index[100];
    int count=0;
    int choice;
    printf("Enter the Name: ");
    scanf(" %49[^\n]",temp);
    printf("\n========================================================================================================================\n");
    printf("S.No\t Name\t\t Phone\t\t Email\n");
    printf("========================================================================================================================\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        int match=0;

        for(int j=0;addressBook->contacts[i].name[j]!='\0';j++)
        {
            if(strncasecmp(&addressBook->contacts[i].name[j],temp,strlen(temp))==0) //cmp that temp nand email
            {
                match=1;
                break;
            }
        }
        if(match==1)
        {
            index[count]=i; // both are same that will print index count also stored
            printf("%d\t %s\t %s\t %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            count++;
        }
    }
    printf("------------------------------------------------------------------------------------------------------------------------\n");
    if(count == 0) // count =0 no contact with that 
    {
        printf("No Contact Found...\n");
        return -1;
    }
    char choice_input[20];
    printf("Enter S.No of contact: ");
    scanf(" %19[^\n]", choice_input);
    if(strlen(choice_input) == 0) // checking the length
    {
        printf("Invalid S.No...\n");
        return -1;
    }
    for(int i=0; choice_input[i]!='\0'; i++)
    {
        if(!isdigit(choice_input[i])) //checkig  while choosing that should be int only 
        {
            printf("Invalid S.No...\n");
            return -1;
        }
    }
    choice = atoi(choice_input);       // str to int
    for(int i=0;i<count;i++)
    {
        if(choice==index[i]+1)  // printing that details
        {
            printf("\nSelected Contact:\n");
            printf("%d\t %s\t %s\t %s\n",index[i]+1,addressBook->contacts[index[i]].name,addressBook->contacts[index[i]].phone,addressBook->contacts[index[i]].email);
            return index[i];
        }
    }
    printf("Invalid S.No...\n");
    return -1;
}

int search_phone(AddressBook *addressBook)
{
    char temp[20];
    int index[100];
    int count = 0;
    int choice;
    printf("Enter the Phone Number: ");
    scanf(" %19[^\n]",temp);
    printf("\n========================================================================================================================\n");
    printf("S.No\t Name\t\t Phone\t\t Email\n");
    printf("========================================================================================================================\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        int match=0;
        for(int j=0;addressBook->contacts[i].phone[j]!='\0';j++)
        {
            if(strncmp(&addressBook->contacts[i].phone[j],temp,strlen(temp))==0) // comparing the temp and phone 
            {
                match=1;
                break;
            }
        }
        if(match==1) // both are same that will print index count also stored
        {
            index[count]=i;

            printf("%d\t %s\t %s\t %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            count++;
        }
    }
    printf("------------------------------------------------------------------------------------------------------------------------\n");
    if(count==0) // count =0 no phone with that 
    {
        printf("No Contact Found...\n");
        return -1;
    }
    char choice_input[20]; 
    printf("Enter S.No of contact: ");
    scanf(" %19[^\n]",choice_input);
    if(strlen(choice_input)==0) // checking the length
    {
        printf("Invalid S.No\n");
        return -1;
    }
    for(int i=0; choice_input[i]!='\0'; i++)
    {
        if(!isdigit(choice_input[i])) //checkig  while choosing that should be int only 
        {
            printf("Invalid S.No of contact\n");
            return -1;
        }
    }
    choice = atoi(choice_input); // str to int
    for(int i=0;i<count;i++)
    {
        if(choice==index[i]+1)  // printing that details
        {
            printf("\nSelected Contact:\n");
            printf("%d\t %s\t %s\t %s\n",index[i]+1,addressBook->contacts[index[i]].name,addressBook->contacts[index[i]].phone,addressBook->contacts[index[i]].email);
            return index[i];
        }
    }
    printf("Invalid S.No...\n");
    return -1;
}

int search_email(AddressBook *addressBook)
{
    char temp[50];
    int index[100];
    int count = 0;
    int choice;
    printf("Enter the Email: ");
    scanf(" %49[^\n]",temp);
    printf("\n========================================================================================================================\n");
    printf("S.No\t Name\t\t Phone\t\t Email\n");
    printf("========================================================================================================================\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        int match=0;
        for(int j=0;addressBook->contacts[i].email[j]!='\0';j++)
        {
            if(strncasecmp(&addressBook->contacts[i].email[j],temp,strlen(temp))==0)
            {
                match=1;
                break;
            }
        }
        if(match==1)
        {
            index[count]=i; // both are same that will print index count also stored

            printf("%d\t %s\t %s\t %s\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            count++;
        }
    }
    printf("------------------------------------------------------------------------------------------------------------------------\n");
    if(count==0) // count =0 no email with that 
    {
        printf("No Contact Found...\n");
        return -1;
    }
    char choice_input[20];
    printf("Enter S.No of contact: ");
    scanf(" %19[^\n]", choice_input);
    if(strlen(choice_input) == 0)
    {
        printf("Invalid S.No\n");
        return -1;
    }
    for(int i=0; choice_input[i]!='\0'; i++)
    {
        if(!isdigit(choice_input[i])) //checkig  while choosing that should be int only 
        {
            printf("Invalid S.No of contact\n");
            return -1;
        }
    }
    choice = atoi(choice_input); // str to int
    for(int i=0;i<count;i++)
    {
        if(choice==index[i]+1) //// printing that details
        {
            printf("\nSelected Contact:\n");
            printf("%d\t %s\t %s\t %s\n",index[i]+1,addressBook->contacts[index[i]].name,addressBook->contacts[index[i]].phone,addressBook->contacts[index[i]].email);
            return index[i];
        }
    }
    printf("Invalid S.No...\n");
    return -1;
}
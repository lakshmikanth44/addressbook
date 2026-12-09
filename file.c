#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp=fopen("Addressbook.csv","w");
     
    if (fp == NULL) // if fp is null 
    {
        printf("Error: Could not open addressbook.csv for writing!\n");
        return;
    }
   fprintf(fp,"%d\n",addressBook->contactCount); //loading the count in the csv file
    for(int i=0;i<addressBook->contactCount;i++) // loading the all contacts info 
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    int count ;
    FILE *fp=fopen("addressbook.csv","r");
    if(fp==NULL) // if fp is null 
    {
        printf("Error: Could not open addressbook.csv for reading!\n");
        return; 
    }
    fscanf(fp,"%d\n",&count); // taking the count into count variable
    if(count ==0) // if count is 0
    {
        printf("Adressbook is Empty\n");
        return;
    }
    else{ //cont > 0 then contactCount=count
        addressBook->contactCount=count;
    }
    for(int i=0;i<addressBook->contactCount;i++) //loading the all from ROM to stack
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
    printf("\n$$$ contacts loaded from csv file successfull $$$\n");
}
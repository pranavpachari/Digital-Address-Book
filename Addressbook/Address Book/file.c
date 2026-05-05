#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {//function definition for saving the file
  
    FILE *fp;
    fp=fopen("contacts.csv","w");//checking the file is opened or not in write mode
    if(fp==NULL)//returning the null if file not opened
    {
        printf("Error:File not opened\n");
        return;
    }
    else
    {
        fprintf(fp,"#%d\n",addressBook->contactCount);//printing contactcount in file
        for(int i=0;i<addressBook->contactCount;i++)//running loop to print the name,phone number and contacts in the file till contactcount times
        {
            fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,
                addressBook->contacts[i].phone,addressBook->contacts[i].email);//printing in the file
        }
        fclose(fp);//closing the file
    }
}

void loadContactsFromFile(AddressBook *addressBook) {//function definition for loading the file
    FILE *fp;
    fp=fopen("contacts.csv","r");//checking the file is opened or not in read mode
    if(fp==NULL)//returning the null if file not opened
    {
        printf("Error:File not opened\n");
        return;
    }
    else
    {
        fscanf(fp,"%d",&addressBook->contactCount);//taking contactcount from the file
        for(int i=0;i<addressBook->contactCount;i++)//running loop to take the name,phone number and contacts in the file till contactcount times
        {
            fscanf(fp,"%[^,],%[^,],%[^\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,
            addressBook->contacts[i].email);//taking name,phone number,email id from the file
        }
        fclose(fp);//closing the file
    }
    
}

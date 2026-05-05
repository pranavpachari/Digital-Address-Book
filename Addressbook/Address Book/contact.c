#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validation.h"

void listContacts(AddressBook *addressBook) 
{
    for(int i=0;i<addressBook->contactCount;i++)//running loop for contactcount times to print the data present in contacts 
    {
        printf("%-10s    %-10s    %-10s\n",addressBook->contacts[i].name,
            addressBook->contacts[i].phone,addressBook->contacts[i].email);//printing the elements in the terminal
    }    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);   
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);   //function calling to loadcontacts from file
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // function calling to Save contacts to file  
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)//function definition for creating contacts
{
    int ret,count;
    char name[100];
    do
    {
	printf("Enter the name: ");
    getchar();
    scanf("%[^\n]",name);
    getchar();
    int flag=0;
    ret=validate_name(name);//validating the string
    if(ret)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name,name);//adding into the list

    }
    }while(ret==0);//if the validation for name is failed then the do while loop run again
       
    int ret1;
    char num[20];
    do
    {       
        printf("Enter number: ");
        scanf("%[^\n]",num);
        getchar();
        int flag;
        count=0;
        ret1=validate_num(num);//validating the string
        if(ret1)
        {
            count=1;
            for(int i=0;i<addressBook->contactCount;i++)//running loop till last element
            {
                count++;
                for(int j=0;num[j]!='\0';j++)//finding the phone number is already exists or not
                {
                    if(num[j]!=addressBook->contacts[i].phone[j])
                    {
                        count--;  
                        break;
                    }
                }
            }
            if(count==1)
            {
                strcpy(addressBook->contacts[addressBook->contactCount].phone,num);//adding into the list
            }
            else
            {
                count=0;
                printf("Phone number already existed.\n");
            }
        }
    }while(count<1);//if the validation for phone number is failed then the do while loop run again

    int ret2;
    char email[200];
    do{       
        printf("Enter Email id: ");
        scanf("%[^\n]",email);
        getchar();
        int flag;
        count=0;
        ret2=validate_email(email);//validating the string
        if(ret2)
        {
            count=1;
            for(int i=0;i<addressBook->contactCount;i++)//running loop till last element
            {
                count++;
                for(int j=0;email[j]!='\0';j++)
                {
                    if(email[j]!=addressBook->contacts[i].email[j])//finding the email id is already exists or not
                    {
                        count--;
                        break;
                    }
                }
                if(count==2)
                {
                    break;
                }
            }
            if(count==1)
            {
                strcpy(addressBook->contacts[addressBook->contactCount].email,email);//adding into the list
            }
            else
            {
                count=0;
                printf("Email ID already existed.\n");              
            }
        }
    }while(count<1);//if the validation for email id is failed then the do while loop run again
    addressBook->contactCount++;
}

void searchContact(AddressBook *addressBook)//function definition for searching a contact
{
    int num;
    char phone[20];
    char email[200];
    do
    {   
        printf("Search by:\n");
        printf("1.Name\n");
        printf("2.Phone\n");
        printf("3.Email ID\n");
        printf("4.Exit\n");
        printf("Enter your choice: ");
        getchar();
        scanf("%d",&num);
        if(num==1)//search through name
        {
            int right;
            do
            {
            printf("Enter the Name: ");
            char name[100];
            getchar();
            scanf("%[^\n]",name);
            right=validate_name(name);//validating the string
            if(right)
            {                
                int i;
                int flag;
                for(i=0;i<addressBook->contactCount;i++)//running loop till last element
                {    
                    flag=0;   
                    if(my_strcmr(name,addressBook->contacts[i].name))//comparing elemet with stored element
                    {
                        flag=1;
                    }
                    if(flag==1)
                    {
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,
                        addressBook->contacts[i].email);//printing the found contact
                    } 
                }              
                if(flag==0)
                {
                    printf("Name not found.\n");
                }
            }
        }while(right==0);//if the search for name is failed then the do while loop run again
        }
        else if(num==2)//search through phone number
        {
            int right1;
            do
            {
            printf("Enter Phone Number: ");
            getchar();
            scanf("%[^\n]",phone); 
            right1=validate_num(phone);//validating the string
            if(right1)
            {
                int i;
                int flag=0;
                for(i=0;i<addressBook->contactCount;i++)//running loop till last element
                {       
                    if(my_strcmr(phone,addressBook->contacts[i].phone))//comparing elemet with stored element
                    {
                        flag=1;
                        break;
                    }
                }
                if(flag==1)
                {
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,
                        addressBook->contacts[i].email);//printing the found contact
                } 
                if(flag==0)
                {
                    printf("Phone Number not found.\n");
                }

            }
        }while(right1==0);//if the search for phone number is failed then the do while loop run again
        }
        else if(num==3)//search through email
        {
            int right3;
            do
            {
            printf("Enter the Email ID: ");
            getchar();
            scanf("%[^\n]",email);
            right3=validate_email(email);//validating the string
            if(right3)
            {
                int i;
                int flag=0;
                for(i=0;i<addressBook->contactCount;i++)//running loop till last element
                {                         
                    if(my_strcmr(email,addressBook->contacts[i].email))//comparing elemet with stored element
                    {
                        flag=1;
                        break;
                    }                   
                }
                if(flag==1)
                {
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,
                        addressBook->contacts[i].email);//printing the found contact
                }                
                if(flag==0)
                {
                    printf("Email ID not found.\n");
                }
            }
            }while(right3==0);//if the search for email id is failed then the do while loop run again
        }
        else if(num>4)//if the choice is more than 4 it is invalid input
        {
            printf("Invalid choice!Please try again.\n");
        }
    }while(num!=4);//if the choice is from 1 to 3 ,then the do while loop run again
}


void editContact(AddressBook *addressBook)//function definition for editing contacts
{
    int num,u;
    int count=0;
	do
    {
        printf("Edit by:\n");
        printf("1.Name\n");
        printf("2.Phone number\n");
        printf("3.Email ID\n");
        printf("4.Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&num);
        if(num==1)//editing through name
        {
            int ret;
            do
            {
                printf("Enter Name: ");
                char name[100];
                getchar();
                scanf("%[^\n]",name);
                ret=validate_name(name);//validating the name
                if(ret==1)
                {
                    for(int i=0;i<addressBook->contactCount;i++) 
                    {
                        count++;
                        
                        for(int j=0;name[j]!='\0';j++)//running loop to find the name is present or not
                        {
                            if(name[j]!=addressBook->contacts[i].name[j])
                            {
                                count--;
                                break;
                            }
                            u=i;
                        }
                    }
                    if(count==1)//editing the element if it present only one time
                    {
                        int check;
                        do{
                            printf("Enter new name:\n");
                            char name1[100];
                            getchar();
                            scanf("%[^\n]",name1);
                            check=validate_name(name1);//validating the name                  
                            if(check)
                            {
                                strcpy(addressBook->contacts[u].name,name1);//copying with new element
                                printf("Successfully updated.\n");
                            }
                        }
                        while(check==0);//if the validation for new name is failed then the do while loop run again
                    }
                    else if(count>1)//finding the element to edit through index
                    {
                        for(int i=0;i<addressBook->contactCount;i++)//finding the similar element
                        {
                            if(my_strcmr(name,addressBook->contacts[i].name))//comparing the element with stored elemets
                            {
                                printf("%d %s %s %s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,
                                    addressBook->contacts[i].email);
                            }
                        }
                        int more;
                        printf("Enter Index: ");
                        int index;                           
                        scanf("%d",&index);
                        do
                        {
                            printf("Enter new name: ");
                            char name2[100];
                            getchar();
                            scanf("%[^\n]",name2);
                            more=validate_name(name2);//validating the name
                            if(more==1)
                            {
                                strcpy(addressBook->contacts[index].name,name2);//updating with new element
                                printf("Successfully updated.\n");
                            }
                        }while(more==0);//if the validation for new name is failed then the do while loop run again                        
                    }
                    else
                    {
                        printf("Name not in the contacts.\n");
                    }
                }                
            }while(ret==0);//if the validation for name is failed then the do while loop run again
        }
        if(num==2)//editing through phone number
        {
            int ret;
            do
            {
                printf("Enter Phone number: ");
                char phone[100];
                getchar();
                scanf("%[^\n]",phone);
                ret=validate_num(phone);//validating the phone number
                if(ret==1)
                {
                    count=0;
                    for(int i=0;i<addressBook->contactCount;i++)
                    {
                        count++;
                        for(int j=0;phone[j]!='\0';j++)//running loop to find the phonenumber or not
                        {
                            if(phone[j]!=addressBook->contacts[i].phone[j])
                            {
                                count--;
                                break;
                            }
                            u=i;
                        }
                    }
                    if(count==1)//editing the element if it present only one time
                    {
                        int check;
                        do
                        {
                            printf("Enter new phone number: ");
                            char phone1[100];
                            getchar();
                            scanf("%[^\n]",phone1); 
                            check=validate_num(phone1);//validating the phone number               
                            if(check)
                            {
                                strcpy(addressBook->contacts[u].phone,phone1);//updating with new element
                                printf("Successfully updated.\n");
                            }
                        }while(check==0);//if the validation for new number is failed then the do while loop run again               
                    }
                    else if(count>1)//finding the element to edit through index
                    {
                        for(int i=0;i<addressBook->contactCount;i++)//finding the similar element
                        {
                            if(my_strcmr(phone,addressBook->contacts[i].phone))//comparing the element with stored elemets
                            {
                                printf("%d %s %s %s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,
                                    addressBook->contacts[i].email);
                            }
                        }
                        int more;
                        printf("Enter Index: ");
                        int index;
                        scanf("%d",&index);
                        do
                        {
                            printf("Enter new phone number: ");
                            char phone2[100];
                            getchar();
                            scanf("%[^\n]",phone2);
                            more=validate_num(phone2);//validating the phone number
                            if(more==1)
                            {
                                strcpy(addressBook->contacts[index].phone,phone2);//updating with new element
                                printf("Successfully updated.\n");
                            }
                        }while(more==0);//if the validation for  is new number is failed then the do while loop run again                         
                    }
                    else
                    {
                        printf("Phone number not in the contacts.\n");
                    }
                }                
            }while(ret==0);//if the validation for phone number is failed then the do while loop run again
        }
        if(num==3)//editing through email
        {
            int ret;
            do
            {
                printf("Enter Email ID: ");
                char email[100];
                getchar();
                scanf("%[^\n]",email);
                ret=validate_email(email);//validating the emailid
                if(ret==1)
                {
                    count=0;
                    for(int i=0;i<addressBook->contactCount;i++)
                    {
                        count++;
                        for(int j=0;email[j]!='\0';j++)//running loop to find the email present or not
                        {
                            if(email[j]!=addressBook->contacts[i].email[j])
                            {
                                count--;
                                break;
                            }
                            u=i;
                        }
                    }
                    if(count==1)//editing the element if it present only one time
                    {
                        int check;
                        do
                        {
                            printf("Enter new email id: ");
                            char email1[100];
                            getchar();
                            scanf("%[^\n]",email1); 
                            check=validate_email(email1);//validating the emailid                   
                            if(check)
                            {
                                strcpy(addressBook->contacts[u].email,email1);//updating with new element
                                printf("Successfully updated.\n");
                            }
                        }while(check==0);//if the validation for new email id is failed then the do while loop run again                       
                    }
                    else if(count>1)//finding the element to edit through index
                    {
                        for(int i=0;i<addressBook->contactCount;i++)//comparing the element with stored elemets
                        {
                            if(my_strcmr(email,addressBook->contacts[i].email))//finding the similar elements
                            {
                                printf("%d %s %s %s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,
                                    addressBook->contacts[i].email);
                            }
                        }
                        int more;
                        printf("Enter Index: ");
                        int index;
                        scanf("%d",&index);
                        do
                        {
                            printf("Enter new email id: ");
                            char email2[200];
                            getchar();
                            scanf("%[^\n]",email2);
                            more=validate_email(email2);//validating the emailid
                            if(more==1)
                            {
                                strcpy(addressBook->contacts[index].email,email2);//updating with new element
                                printf("Successfully updated.\n");
                            }
                        }while(more==0);//if the validation for new email id is failed then the do while loop run again                       
                    }
                    else
                    {
                        printf("Email ID not in the contacts.\n");
                    }
                }               
            }while(ret==0);//if the validation for email id is failed then the do while loop run again
        }
        if(num>4)//if choice is more than 4 it consider as a invalid input
        {
            printf("Invalid input!Please try again.\n");
        }
    }while(num!=4);//if the choice is from 1 to 3 then the do while loop run again    
}

void deleteContact(AddressBook *addressBook)//function definition for deleting contacts
{
    char name[100];
    char phone[20];
    char email[200];
    int u=0;
    int count;
    int num,right1,right2,right3;   
    do
    {
        printf("Delete by:\n");
        printf("1.Name\n");
        printf("2.Phone number\n");
        printf("3.Email ID\n");
        printf("4.Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&num);
        switch(num)
        {
            case 1:
                do
                {
                printf("Enter the name: "); 
                getchar();     
                scanf("%[^\n]",name);
                count=0;
                right1=validate_name(name);//validating the entered name 
                if(right1)
                {                   
                    for(int i=0;i<addressBook->contactCount;i++)//finding the name is present or not
                    {  
                        count++; 
                        for(int j=0;name[j]!='\0';j++)
                        {                           
                            if(name[j]!=addressBook->contacts[i].name[j])
                            {
                                count--;
                                break;
                            }
                            u=i;
                        }                         
                    }
                    if(count==1)//if element is present shift the element
                    {
                        for(int j=u;j<addressBook->contactCount-1;j++)
                        {
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                        }
                        addressBook->contactCount--;
                        printf("Delected successfully\n");
                    }
                    if(count==0)
                    {
                        printf("Name not found.\n");
                    }
                }
                }while(right1==0);//if the validation for name is failed then the do while loop run again
                if(count<2)//if the entered name is not present or present one time then only condition will satisfy
                {
                    break;
                }
                printf("Multiple contacts have similar name.\n");
            case 2:   
                do
                {                       
                printf("Enter phone number: ");
                getchar();
                scanf(" %[^\n]",phone); 
                count=0;
                right2=validate_num(phone);//validating the entered phone number        
                if(right2)
                {                    
                    for(int i=0;i<addressBook->contactCount;i++)//finding the phone number is present or not
                    {   
                        count++;
                        for(int j=0;phone[j]!='\0';j++)
                        {
                            
                            if(phone[j]!=addressBook->contacts[i].phone[j])
                            {
                                count--;
                                break;
                            }
                            u=i;
                        }  
                    }
                    if(count==1)//if element is present shift the element
                    {
                        for(int j=u;j<addressBook->contactCount-1;j++)
                        {
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                        }
                        addressBook->contactCount--;
                        printf("Delected successfully\n");
                    }
                    if(count==0)
                    {
                        printf("Phone number not found.\n");
                    }                   
                }
                }while(right2==0);//if the validation for phone number is failed then the do while loop run again
                if(count<2)//if the entered phone number not present or present one time then only condition will satisfy
                {
                    break;
                }
                printf("Multiple contacts have similar phone numbers.\n");
            case 3:
                do
                {
                    printf("Enter Email ID: ");
                    scanf(" %[^\n]",email);
                    getchar();
                     count=0;
                    right3=validate_email(email);//validating the entered email id
                    if(right3)
                    {                      
                        for(int i=0;i<addressBook->contactCount;i++)//finding the email is present or not
                        {   
                            count++;
                            for(int j=0;email[j]!='\0';j++)
                            {     
                               if(email[j]!=addressBook->contacts[i].email[j])
                                {
                                    count--;
                                    break;
                                }
                                u=i;
                            }  
                        }
                        if(count==1)//if element is present shift the element
                        {
                            for(int j=u;j<addressBook->contactCount-1;j++)
                            {
                                addressBook->contacts[j]=addressBook->contacts[j+1];
                            }
                            addressBook->contactCount--;
                            printf("Delected successfully\n");
                        }
                        if(count==0)
                        {
                            printf("Email ID not in contacts.\n");
                        }                        
                    }
                }while(right3==0);//if the validation for email id is failed then the do while loop run again
                if(count<2)//if the entered email id is not present or present one then only condition will satisfy
                    break;
            default://if the choice is more than 3 then it is an invalid choice
                printf("Invalid input!Please try again.\n");          
            }
    }while(num!=4);//if the choice is form 1 to 3 then the do while loop run again
}


#include "validation.h"
#include"contact.h"
#include<stdio.h>

int  validate_name(char *str)//function definition for name validation
{
    for(int i=0;str[i]!='\0';)
    {
        if(str[i]>='a' && str[i]<='z' || str[i]>='A' && str[i]<='Z' || str[i]==' ')//Checking the character is alphabet or not
        {
            i++;
        }
        else
        {
            printf("Invalid name.\n");
            return 0;           
        }
    }
    return 1;
}

int  validate_num(char *str)//function definition for number validation
{
    int i;
    for(i=0;str[i]!='\0';)
    {
        if(str[i]>='0' && str[i]<='9')//checking character is number or not
        {
            i++;
        }
        else
        {
            printf("Enter numbers only!\n");
            return 0;           
        }
    }
    if(i==10)
    {
        return 1;
    }
    else if(i<10)
    {
        printf("Invalid Number! Phone Number should have 10 numbers.\n");
        return 0;
    }
    else
    {
        printf("Invalid Number!Phone Number contains only 10 numbers.\n");
        return 0;
    }
}


int validate_email(char *str)//function definition for email validation
{
    int i=0,found=1,flag=0,p;
    char str1[]="@gmail.com";
    
    for(int m=0;str[m]!='\0';m++)
    {

        if(str[m]=='@')//finding @ is present in the email or not
        {
            found=0;
        }
    }
    if(found)
    {
        printf("Invalid email id! Email id must contain @ character.\n");
        return 0;
    }
        
    
    if(str[i]>='a' && str[i]<='z')//checking first character is lowercase alphabet or not
    { 
        i++;
    }
    else
    {
        printf("Invalid email.id! First character is always lowercase alphabet.\n");
        return 0;
    }
    for(;str[i]!='\0';)//running loop till end of the string
    {
        if(str[i]>='a' && str[i]<='z' || str[i]>='0' && str[i]<='9' || str[i]=='_')//checking character is lowercase alphabet ,numbers ,underscore or not
        {
            i++;
        }
        else if(str[i]>='A' && str[i]<='Z')//checking uppercase alphabet or not
        {
            printf("Invalid email id! Emali id must contains lowercase letters.\n");
            return 0;
        }
        else if(str[i]=='@')//checking the @gmail.com is present or not
        {
            flag=i;
            int n=0;
            for(int k=0;str1[k]!='\0';k++)//finding @gmail.com is present or not
            {
                if(str[flag]==str1[k])
                {
                    flag++;
                }
                else
                {
                    printf("Invalid email id! characters  missed from the @gmail.com.\n");
                    return 0;
                }

            }

            for(int j=i;str[j]!='\0';j++)//checking only one @gmail.com is present or not
            {
                p=0;
                if(str[j]==str1[n])
                {
                    p=1;
                    n++;

                }
                else
                {
                    printf("Email id should end with @gmail.com \n");
                    return 0;
                }
            }
            if(p==1)
            {
                break;
            }
        }
        else
        {
            printf("Invalid email id! Enter valid email id\n");
            return 0;
        }
            
    }
    return 1;
}

int my_strcmr(char *str1,char *str2)//function definition for string compare
{
    if(*str1 != '\0' && *str2 != '\0')//checking 2 strings are equal or not
    {
        while(*str1==*str2 && *str1!='\0' && *str2!='\0')//checking 2 strings are same and not the null character
        {
            str1++;
            str2++;
        }
        if(*str1 == '\0' && *str2 == '\0')//checking null characters for both strings 
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }

}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include<ctype.h>
#include<stdio_ext.h>
///////////////////////////////////////////       CONTACTS LIST      /////////////////////////////////////////////////////////////
void listContacts(AddressBook *addressBook, char sortCriteria) 
{
    int count=0;
    // Sort contacts based on the chosen criteria
    switch(sortCriteria)
    {
     case '1':
      for(int i=0;i<(addressBook->contactCount)-1;i++)
      {
        for(int j=0;j<(addressBook->contactCount)-1-i;j++)
         {
           if((strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0))
            {
              Contact temp=addressBook->contacts[j];
              addressBook->contacts[j]=addressBook->contacts[j+1];
              addressBook->contacts[j+1]=temp;
            }
         }
       }
       printf("-----------------------------------------------------------------------------------------------\n");
       printf("  %-10s\t%-10s\t\t %-8s\t\t %-2s\n","sl.no","Name","Mobile Number","Mail Id");
       printf("-----------------------------------------------------------------------------------------------\n");
       for(int i=0;i<(addressBook->contactCount);i++)
       {
         count++;
         printf("  %d.\t",count);
         printf("\t%-10s\t\t",addressBook->contacts[i].name );
         printf(" %-10s\t\t",addressBook->contacts[i].phone);
         printf(" %-10s\n",addressBook->contacts[i].email);
         printf("-----------------------------------------------------------------------------------------------\n");
       }
     break;
   case '2': 
    for(int i=0;i<(addressBook->contactCount)-1;i++)
      {
        for(int j=0;j<(addressBook->contactCount)-1-i;j++)
         {
           if((strcasecmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0))
            {
              Contact temp=addressBook->contacts[j];
              addressBook->contacts[j]=addressBook->contacts[j+1];
              addressBook->contacts[j+1]=temp;
            }
         }
       }
       printf("-----------------------------------------------------------------------------------------------\n");
       printf("  %-10s\t%-10s\t\t %-8s\t\t %-2s\n","sl.no","Name","Mobile Number","Mail Id");
       printf("-----------------------------------------------------------------------------------------------\n");
       for(int i=0;i<(addressBook->contactCount);i++)
       {
         count++;
         printf("  %d.\t",count);
         printf("\t%-10s\t\t",addressBook->contacts[i].name );
         printf(" %-10s\t\t",addressBook->contacts[i].phone);
         printf(" %-10s\n",addressBook->contacts[i].email);
         printf("-----------------------------------------------------------------------------------------------\n\n");
       }
     break;
   case '3': 
    for(int i=0;i<(addressBook->contactCount)-1;i++)
      {
        for(int j=0;j<(addressBook->contactCount)-1-i;j++)
         {
           if((strcasecmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0))
            {
              Contact temp=addressBook->contacts[j];
              addressBook->contacts[j]=addressBook->contacts[j+1];
              addressBook->contacts[j+1]=temp;
            }
         }
       }
       printf("-----------------------------------------------------------------------------------------------\n");
       printf("  %-10s\t%-10s\t\t %-8s\t\t %-2s\n","sl.no","Name","Mobile Number","Mail Id");
       printf("-----------------------------------------------------------------------------------------------\n");
       for(int i=0;i<(addressBook->contactCount);i++)
       {
         count++;
         printf("  %d.\t",count);
         printf("\t%-10s\t\t",addressBook->contacts[i].name );
         printf(" %-10s\t\t",addressBook->contacts[i].phone);
         printf(" %-10s\n",addressBook->contacts[i].email);
         printf("-----------------------------------------------------------------------------------------------\n\n");
       }
    break;
  }
}
//////////////////////////    LOAD CONTACTS    /////////////////////////////////////
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}
//////////////////////////     SAVE CONTACTS     ////////////////////////////////////
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//////////////////////////    CREATE CONTACTS    ////////////////////////////////////
int valid_name(char *name)
{
    int i=0;
    if(isalpha(*name))
        i++;
    else
        return 1;    
    while(name[i])
    {
    if(isalpha(name[i])  || name[i] ==' ' ||name[i]=='.')
        i++;
    else    
        return 1;
    }
    return 0;
}
int valid_phone(char *phone,AddressBook *addressBook)
{
    int i=0;
    int len=strlen(phone);
    if(len!=10)
        return 1;
    while(phone[i])
    {
        if(!isdigit(phone[i]) )
            return 1;
        else
            i++;
    }
    for(i=0;i<(addressBook->contactCount);i++)
    {
        if(strcmp(phone,addressBook->contacts[i].phone)==0)
            return 2; 
    }   
    return 0;
}
int valid_mail(char *mail,AddressBook *addressBook)
{
        
    char *sub1,*sub2,*sub;
    if(!(islower(*mail)))
        return 1;
    sub1=strstr(mail,".com");
    sub2=strstr(mail,"@");
    sub=strstr(mail,"..");
    if(sub1==NULL || sub2==NULL ||sub !=NULL )
        return 1;
    if((strcmp(sub1,".com"))!=0)
        return 1;
    if(!islower(*(sub2+1)) && !isdigit(*(sub2+1)))
        return 1;
    for(int i=0;i<(addressBook->contactCount);i++)
    {
        if(strcmp(mail,addressBook->contacts[i].email)==0)
            return 2;
    }
    return 0;
}
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[50];
    int res,i=0;
    //step1: read the name,and validate it
    do{
        __fpurge(stdin);
        printf("\n  Enter the Name : ");
        scanf(" %[^\n]",name);           
        res= valid_name(name);
        if(res==1)
            printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Entered Name is Invalid ⨳⨳⨳⨳⨳⨳\n"RESET);
    }while(res==1);
    //step2:if valid -goto step 3,if not valid print error and goto step1
    char phone[11];
    //step3:read the phone no. and validate it
    do{
        __fpurge(stdin);
        printf("\n  Enter the Mobile Number : ");
        scanf(" %[^\n]",phone);           
        res= valid_phone(phone,addressBook);
        if(res==1)
            printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Entered Number is Invalid ⨳⨳⨳⨳⨳⨳\n"RESET);
        else if(res==2)
            printf(RED"\n\t<········· Number Already Exist ·········>\n"RESET);    
    }while(res!=0);
     //step4:if valid goto step5,if not valid print error and goto step2
    char email[50];
     //step5:read the mail id,and valid it
    do{
        __fpurge(stdin);
        printf("\n  Enter the Mail ID : ");
        scanf(" %[^\n]",email);           
        res= valid_mail(email,addressBook);
        if(res==1)
            printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Enter Mail Id is Invalid ⨳⨳⨳⨳⨳⨳\n"RESET);
        else if(res==2)
            printf(RED"\n\t<········· Mail Id Already Exist ·········>\n"RESET);
    }while(res!=0);
    //step6:if valid goto step7,if not valid print error and goto step4

    //step7:store the contact in addressbook
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    (addressBook->contactCount)++;
    printf(GREEN"\n\t⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝ Contact is Added Successfully ⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n"RESET);
}

/////////////////////////    SEARCH CONTACTS    ////////////////////////////////////////////
int my_searchname(AddressBook *addressBook,char *n)
{
    int intx,count =0;
    for(int i=0;i<(addressBook->contactCount);i++)
    {
        char *sub;
        sub=strcasestr(addressBook->contacts[i].name,n);
        if(sub!=NULL)
        {
            count++;
            printf("\n\t%d.%s\n",count,addressBook->contacts[i].name);
            intx=i;
        }
    }
    if(count==0)
    {
        printf(RED"\n\t⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕ No Match found ⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕\n"RESET);
        return 0;
    }
    else if(count==1)
    {
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t %-9s\t\t %-2s\n","Name","Mobile Number","Mail Id");
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t",addressBook->contacts[intx].name );
        printf(" %-10s\t\t",addressBook->contacts[intx].phone);
        printf(" %-10s\n",addressBook->contacts[intx].email);
        printf("------------------------------------------------------------------------------\n\n");
        return intx;
    }
    else if(count>1)
    {
        int serial;
        int valid;
        do{
        printf("\n  Enter the Serial Number : ");
        scanf("%d",&serial);
        if(serial>count ||serial< 1)
         {
            printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Invalid Serial Number ⨳⨳⨳⨳⨳⨳\n"RESET);
            valid=0;
         }
        else
            valid= 1; 
        }while(valid ==0);
        for(int c=0;c < addressBook->contactCount && serial > 0;c++)
        {
            if(strcasestr(addressBook->contacts[c].name,n))
            {
                intx=c;
                serial--;
            }
        }
        printf("\t------------------------------------------------------------------------------\n");
        printf("%-10s\t\t %-9s\t\t %-2s\n","\tName","Mobile Number","Mail Id");
        printf("\t------------------------------------------------------------------------------\n");
        printf("\t%-10s\t\t",addressBook->contacts[intx].name );
        printf(" %-10s\t\t",addressBook->contacts[intx].phone);
        printf(" %-10s\n",addressBook->contacts[intx].email);
        printf("\t------------------------------------------------------------------------------\n\n");
        return intx;
    }   
}
int my_searchphone(AddressBook *addressBook,char *p)
{
    int intx,count =0;
    for(int i=0;i<(addressBook->contactCount);i++)
    {
        char *sub;
        sub=strcasestr(addressBook->contacts[i].phone,p);
        if(sub!=NULL)
        {
            count++;
            printf("\n\t%d.%s\n",count,addressBook->contacts[i].phone);
            intx=i;
        }
    }
    if(count==0)
    {
        printf(RED"\n\t⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕ No Match found ⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕\n"RESET);
        return 0;
    }
    else if(count==1)
    {
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t %-9s\t\t %-2s\n","Name","Mobile Number","Mail Id");
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t",addressBook->contacts[intx].name );
        printf(" %-10s\t\t",addressBook->contacts[intx].phone);
        printf(" %-10s\n",addressBook->contacts[intx].email);
        printf("------------------------------------------------------------------------------\n\n");
        return intx;
    }
    else if(count>1)
    {
        int serial;
        int valid;
        do{
        printf("\n  Enter the Serial Number : ");
        scanf("%d",&serial);
        if(serial>count ||serial< 1)
         {
            printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Invalid Serial Number ⨳⨳⨳⨳⨳⨳\n"RESET);
            valid=0;
         }
        else
            valid= 1; 
        }while(valid ==0);
        for(int c=0;c < addressBook->contactCount && serial > 0;c++)
        {
            if(strcasestr(addressBook->contacts[c].phone,p))
            {
                intx=c;
                serial--;
            }
        }
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t %-9s\t\t %-2s\n","Name","Mobile Number","Mail Id");
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t",addressBook->contacts[intx].name );
        printf(" %-10s\t\t",addressBook->contacts[intx].phone);
        printf(" %-10s\n",addressBook->contacts[intx].email);
        printf("------------------------------------------------------------------------------\n\n");
        return intx;
    }   

}
int my_searchmail(AddressBook *addressBook,char *m)
{
    int intx,count =0;
    for(int i=0;i<(addressBook->contactCount);i++)
    {
        char *sub;
        sub=strcasestr(addressBook->contacts[i].email,m);
        if(sub!=NULL)
        {
            count++;
            printf("\n\t%d.%s\n",count,addressBook->contacts[i].email);
            intx=i;
        }
    }
    if(count==0)
    {
        printf(RED"\n\t⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕ No Match found ⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕\n"RESET);
        return 0;
    }
    else if(count==1)
    {
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t %-9s\t\t %-2s\n","Name","Mobile Number","Mail Id");
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t",addressBook->contacts[intx].name );
        printf(" %-10s\t\t",addressBook->contacts[intx].phone);
        printf(" %-10s\n",addressBook->contacts[intx].email);
        printf("------------------------------------------------------------------------------\n\n");
        return intx;
    }
    else if(count>1)
    {
        int serial;
        int valid;
        do{
        printf("\n  Enter the Serial Number : ");
        scanf("%d",&serial);
        if(serial>count ||serial< 1)
         {
            printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Invalid Serial Number ⨳⨳⨳⨳⨳⨳\n"RESET);
            valid=0;
         }
        else
            valid= 1; 
        }while(valid ==0);
        for(int c=0;c < addressBook->contactCount && serial > 0;c++)
        {
            if(strcasestr(addressBook->contacts[c].email,m))
            {
                intx=c;
                serial--;
            }
        }
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t %-9s\t\t %-2s\n","Name","Mobile Number","Mail Id");
        printf("------------------------------------------------------------------------------\n");
        printf("%-10s\t\t",addressBook->contacts[intx].name );
        printf(" %-10s\t\t",addressBook->contacts[intx].phone);
        printf(" %-10s\n",addressBook->contacts[intx].email);
        printf("------------------------------------------------------------------------------\n\n");
        return intx;
    }   

}
void searchContact(AddressBook *addressBook,char searchCriteria) 
{
    char name[50];
    char phone[11];
    char email[50];
    /* Define the logic for search */

    switch(searchCriteria)
    {
        case '1':
        printf("\n  Enter the Name : ");
        scanf(" %[^\n]",name);
        my_searchname(addressBook,name);
        break;
        case '2':
        printf("\n  Enter the Mobile Number : ");
        scanf(" %[^\n]",phone);
        my_searchphone(addressBook,phone);
        break;
        case '3':
        printf("\n  Enter the MailId : ");
        scanf(" %[^\n]",email);
        my_searchmail(addressBook,email);
        break;
        default:
        printf(RED"\n\t※※※※※※  Invalid Choice  ...  Please Try Again 🔄️  ※※※※※※\n"RESET);
        break;
    } 
}

/////////////////////////  EDIT CONTACTS    /////////////////////////////////////////////
void editname(AddressBook *addressBook,int intx)
{
    char rename[50];
    int res_nm;

    do{
    printf("\n  Enter New Name : ");
    scanf(" %[^\n]",rename);
    res_nm=valid_name(rename);
    if(res_nm==1)
        printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Entered Name is Invalid ⨳⨳⨳⨳⨳⨳\n"RESET);
    }while(res_nm);    
    strcpy(addressBook->contacts[intx].name,rename);  
}
void editphone(AddressBook *addressBook,int intx)
{
    char renum[11];
    int res_phn;

    do{
    printf("\n  Enter New Mobile Number : ");
    scanf(" %[^\n]",renum);
    res_phn=valid_phone(renum,addressBook);
    if(res_phn==1)
        printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Entered Number is Invalid ⨳⨳⨳⨳⨳⨳\n"RESET); 
    else if(res_phn==2)
        printf("\n\t<········· Number is Already Exist ·········>\n");
    }while(res_phn!=0);    
    strcpy(addressBook->contacts[intx].phone,renum);
}
void editmail(AddressBook *addressBook,int intx)
{
    char remail[50];
    int res_mail;

    do{
    printf("\n  Enter New Mail Id : ");
    scanf(" %[^\n]",remail);
    res_mail=valid_mail(remail,addressBook);
    if(res_mail==1)
        printf(RED"\n\t⨳⨳⨳⨳⨳⨳ Error : Entered Mail Id is Invalid ⨳⨳⨳⨳⨳⨳\n"RESET); 
    else if(res_mail==2)
        printf(RED"\n\t<········· Mail Id is Already Exist ·········>\n"RESET);
    }while(res_mail !=0);
    strcpy(addressBook->contacts[intx].email,remail);
}
void editContact(AddressBook *addressBook,char searchChoice)
{
    char name[50];
    char phone[11];
    char email[50];
	/* Define the logic for Editcontact */
    int res;
    do{
        printf("  Enter your choice : ");
        __fpurge(stdin);
        scanf(" %c", &searchChoice);
        if(searchChoice=='1')
        {
            printf("\n  Enter the Name : ");
            scanf(" %[^\n]",name);
            res=my_searchname(addressBook,name);
            if(res==0)
                return;
        }
        else if(searchChoice=='2')
        {
            printf("\n  Enter the Mobile Number : ");
            scanf(" %[^\n]",phone);
            res=my_searchphone(addressBook,phone);
            if(res==0)
                return;
        }
        else if(searchChoice=='3')
        {
            printf("\n  Enter the MailId : ");
            scanf(" %[^\n]",email);
            res=my_searchmail(addressBook,email);
            if(res==0)
                return;
        }
        else
        {
            printf(RED"\n\t※※※※※※  Invalid Choice  ...  Please Try Again 🔄️  ※※※※※※\n"RESET);
        }
    }while(searchChoice < '1' || searchChoice > '3');
    printf("\n  Select Edit criteria :\n\n");
    printf("  1. Edit by name\n\n");
    printf("  2. Edit by phone\n\n");
    printf("  3. Edit by email\n\n");
    char editChoice;
    do{
    printf("  Enter your choice : ");
    __fpurge(stdin);
    scanf(" %c", &editChoice);
    switch(editChoice)
    {
        case '1':
        editname(addressBook,res);
        printf(GREEN"\n\t⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝ Contact Updated Successfully ⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n"RESET);
        break;
        case '2':
        editphone(addressBook,res);
        printf(GREEN"\n\t⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝ Contact Updated Successfully ⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n"RESET);
        break;
        case '3':
        editmail(addressBook,res);
        printf(GREEN"\n\t⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝ Contact Updated Successfully ⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n"RESET);
        break;
        default:
        printf(RED"\n\t※※※※※※  Invalid Choice  ...  Please Try Again 🔄️  ※※※※※※\n"RESET);
        break;
    } 
    }while(editChoice < '1' || editChoice > '4');
}

///////////////////////////////////    DELETE CONTACTS   /////////////////////////////////////////
int delete(AddressBook *addressBook,int intx)
{
    char name[50];
    int i,yn;
    if(intx<0 || intx>addressBook->contactCount)
    {
        printf("\n\t⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕ Contact is Not Found ⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕⁕\n");
        return 0;
    }
    printf("  Are You Sure To Delete the Contact :\n\n");
    printf("\t1.YES\t");
    printf("\t2.NO\n\n");
    printf("\n  Enter the Choice : ");
    scanf("%d",&yn);
    if(yn==1)
    {
        for(i=intx;i<(addressBook->contactCount)-1;i++)
        {
            addressBook->contacts[i]=addressBook->contacts[i+1];
        }
        addressBook->contactCount--;
        printf(GREEN"\n\t⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝ Contact Deleted Successfully ⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n"RESET);
        
    }
    else if(yn==2)
    {
        printf(BLUE"\n\t««---------  Delete Cancelled  ---------»»\n"RESET);
        return 0;
    }
    else
    {
        printf(RED"\n\t※※※※※※ Invalid Choice ※※※※※※\n"RESET);
    }
}
void deleteContact(AddressBook *addressBook)
{
    char name[50];
    char phone[11];
    char email[50];
	/* Define the logic for deletecontact */
    printf("\n  Select search criteria :\n\n");
    printf("  1. Search by name\n\n");
    printf("  2. Search by phone\n\n");
    printf("  3. Search by email\n\n");
    printf("  Enter your choice : ");
    char deleteChoice,res;
    __fpurge(stdin);
    scanf(" %c", &deleteChoice);
    switch(deleteChoice)
    {
        case '1':
        printf("\n  Enter the Name : ");
        scanf(" %[^\n]",name);
        res=my_searchname(addressBook,name);
        if(res==0)
            return;
        delete(addressBook,res);
        break;
        case '2':
        printf("\n  Enter the Mobile Number : ");
        scanf(" %[^\n]",phone);
        res=my_searchphone(addressBook,phone);
        if(res==0)
            return;
        delete(addressBook,res);
        break;
        case '3':
        printf("\n  Enter the MailId : ");
        scanf(" %[^\n]",email);
        res=my_searchmail(addressBook,email);
        if(res==0)
            return;
        delete(addressBook,res);
        break;
        default:
        printf(RED"\n\t※※※※※※  Invalid Choice  ...  Please Try Again 🔄️  ※※※※※※\n"RESET);
        break;
    }
}

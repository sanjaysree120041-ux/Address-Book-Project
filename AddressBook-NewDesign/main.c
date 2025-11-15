/*
   Author      :Sanjay S
   Date        :30/10/25
   Description :The Address Book Management System project that stores and manages contact details such as Name, Phone Number, and Mail ID. It allows users to add new contacts, view all contacts, search for a specific contact, edit existing information, and delete unwanted entries, making it easy to organize and manage personal contact information.

*/
#include <stdio.h>
#include "contact.h"
#include<stdio_ext.h>
int main() {
    char choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\n\t-------------------------------------------------------------\n");
        printf("\t\t\t     ADDRESS BOOK MENU\n");
        printf("\t-------------------------------------------------------------\n");
        printf("\t1. Create contact\n\n");
        printf("\t2. Search contact\n\n");
        printf("\t3. Edit contact\n\n");
        printf("\t4. Delete contact\n\n");
        printf("\t5. List all contacts\n\n");
        printf("\t6. Exit\n\n");
        printf("  Enter your choice : ");
        __fpurge(stdin);
        scanf(" %c", &choice);
        __fpurge(stdin);
        switch (choice) {
            case '1':
                createContact(&addressBook);
                break;
            case '2':
                printf("\n  Select search criteria :\n\n");
                printf("  1. Search by name\n\n");
                printf("  2. Search by phone\n\n");
                printf("  3. Search by email\n\n");
                printf("  Enter your choice : ");
                char searchChoice;
                __fpurge(stdin);
                scanf(" %c", &searchChoice);
                searchContact(&addressBook,searchChoice);
                break;
            case '3':
                printf("\n  Select search criteria :\n\n");
                printf("  1. Search by name\n\n");
                printf("  2. Search by phone\n\n");
                printf("  3. Search by email\n\n");
                char searchchoice;
                editContact(&addressBook,searchchoice);
                break;
            case '4':
                deleteContact(&addressBook);
                break;
            case '5':
                printf("\n  Select search criteria :\n\n");
                printf("  1. Search by name\n\n");
                printf("  2. Search by phone\n\n");
                printf("  3. Search by email\n\n");
                printf("  Enter your choice : ");
                char sortChoice;
                __fpurge(stdin);
                scanf(" %c", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            case '6':
                printf(GREEN"\n\tSaving and Exiting...\n\n"RESET);
                saveContactsToFile(&addressBook);
                break;
            default:
                printf(RED"\n\t※※※※※※  Invalid Choice  ...  Please Try Again 🔄️  ※※※※※※\n"RESET);
        }
    } while (choice != '6');
    
       return 0;
}

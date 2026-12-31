#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define RESET   "\033[0m"

struct Contact{
    char name[50];
    char phone[15];
    char email[50];
};

struct AddressBook {
    struct Contact contacts[100];
    int contactCount;
    int index_record[100];
    int ir_size;
};


int validate_name(char *name);
int validate_phone(char *phone,struct AddressBook *addressBook);
int validate_phone_search(char *search_phone,struct AddressBook *addressBook); // for searching result of phone
int validate_email(char *email,struct AddressBook *addressBook);
int validate_email_search(char *search_email,struct AddressBook *addressBook); //for searching result of email

void add_contact(struct AddressBook *addressBook);
void search_contact(struct AddressBook *addressBook);
void edit_contact(struct AddressBook *addressBook);
void delete_contact(struct AddressBook *addressBook);
void list_contacts(struct AddressBook *addressBook);
void save_contacts(struct AddressBook *addressBook);

void load_data(struct AddressBook *addressBook); // Load contacts from CSV file at the start of the program

#endif

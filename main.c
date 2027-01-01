#include "addressbook.h"

int main() 
{
    int choice;
    struct AddressBook addressBook;
    addressBook.contactCount = 0;
    addressBook.ir_size = 0;
	
	load_data(&addressBook); // Load contacts from csv file at the start of the program

    do 
    {
	printf("\n====================================\n");
	printf("Address Book Menu:\n");
	printf("====================================\n");
	printf("1. Add/Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Save and Exit\n");
	printf("------------------------------------\n");
	printf("Enter your choice: ");

	scanf("%d", &choice);

	switch (choice) 
	{
	    case 1:
		add_contact(&addressBook);
		printf(GREEN"Contact saved operation successful\n"RESET);
		break;
	    case 2:
		printf("\n---------- SEARCH CONTACT ----------\n");
		search_contact(&addressBook);
		printf(GREEN"Contact searched operation successful\n"RESET);
		break;
	    case 3:
		printf("\n----------- EDIT CONTACT -----------\n");
		edit_contact(&addressBook);
		printf(GREEN"Contact edited operation successful\n"RESET);
		break;
	    case 4:
		printf("\n---------- DELETE CONTACT ----------\n");
		delete_contact(&addressBook);
		printf(GREEN"Contact deleted operation successful\n"RESET);
		break;
	    case 5:
		list_contacts(&addressBook);
		printf(GREEN"Contacts listed operation successful\n"RESET);
		break;
	    case 6:
		save_contacts(&addressBook);
		printf(GREEN"Saving and Exiting...\n"RESET);
		break;
	    default:
		printf(RED"Invalid choice. Please try again.\n"RESET);
	}
    } while (choice != 6);

    return 0;
}

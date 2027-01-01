#include "addressbook.h"
void load_data(struct AddressBook *addressBook)
{
    FILE *file = fopen("database.csv", "r");
    if (file == NULL)
    {
        printf(RED"Error opening file\n"RESET);
        return;
    }

    fscanf(file,"%d\n",&addressBook->contactCount);
    for(int i=0; i< addressBook->contactCount; i++)
    {
        fscanf(file, " %[^,],%[^,],%[^\n]",addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    
    fclose(file);
}

int validate_email(char email[], struct AddressBook *addressBook)
{
    // checking if email contains '@' character or not
    if(strchr(email,'@') == 0)
    {
        printf(RED"@ character is missing in the email \n"RESET);
        return 0;
    }
    
    /*int strlen_email = strlen(email);
    char temp_str[50];
    int k=0;
    for(int i=strlen_email-1 ; i>=0 ; i--)
    {
        if(k < 4)
        {
            temp_str[k] = email[i];
            k++;
        }
        else
        {
            break;
        }
    }*/

    //checking if the first character is an alphabet
    if(!(isalpha(email[0])))
    {
        printf(RED"First character is not an alphabet\n"RESET);
        return 0;
    }

    // checking if email ends with ".com" or not
    char *search_com=strstr(email,".com");
    if(strcmp(search_com,".com") != 0)
    {
        printf(RED"Invalid email format missing .com\n"RESET);
        return 0;
    }

    //checking if before and after @ atleast one character is present or not
    char *search_char = strchr(email,'@');
    if(!(isalnum(*(search_char-1)) && isalpha(*(search_char+1))))
    {
        printf(RED"There is no alphabet beside @\n"RESET);
        return 0;
    }

    // checking if email is in lowercase or not
    int i;
    for(i=0 ; email[i];i++)
    {
        if(isalpha(email[i]))
        {
            if(!islower(email[i]))
            {
                printf(RED"Email should be in lowercase\n"RESET);
                return 0;
            }
        }
    }
    
    
    //checking if email already exists in the address book
    if(addressBook -> contactCount > 0)
    {
        for(i=0 ; email[i];i++)
        {
            if(strcmp(email,addressBook -> contacts[i].email) == 0)
            {
                printf(RED"Email already exists\n"RESET);
                return 0;
            }
        }
    }

    return 1;
}

//for searching result of email
int validate_email_search(char *search_email,struct AddressBook *addressBook)
{
    // checking if all the alphabets characters are of lowercase
    for(int i=0 ; search_email[i];i++)
    {
        if(isalpha(search_email[i]))
        {
            if(!islower(search_email[i]))
            {
                printf(RED"Email should be in lowercase\n"RESET);
                return 0;
            }
        }
    }

    //checking if the first character is an alphabet
    if(!(isalpha(search_email[0])))
    {
        printf(RED"First character is not an alphabet"RESET);
        return 0;
    }
    return 1;
}

int validate_phone(char *phone,struct AddressBook *addressBook)
{
    // checking if phone number is 10 digits long or not
     int phone_length = strlen(phone);
     if(phone_length != 10)
     {
         printf(RED"Phone number should be 10 digits long\n"RESET);
         return 0;
     }

    // checking if phone number contains only digits
     for(int i =0 ; i<phone_length ; i++)
     {
         if(!(phone[i] >= '0' && phone[i] <= '9'))
         {
            printf(RED"Phone number having characters \n"RESET);
            return 0;
         }
     }

    // checking if phone number starts with 6,7,8 or 9
     if(!(phone[0] >= '6' && phone[0] <='9'))
     {
         printf(RED"Starting digit of phone number is invalid\n"RESET);
         return 0;
     }

    // checking if phone number already exists in the address book
     if(addressBook -> contactCount > 0)
     {
        for(int i=0 ; i < addressBook->contactCount;i++)
        {
            if(strcmp(phone,addressBook -> contacts[i].phone) == 0)
            {
                printf(RED"Phone number already exists\n"RESET);
                return 0;
            }
        }
        
     }
     return 1;

}
// for validating search results only
int validate_phone_search(char *search_phone,struct AddressBook *addressBook)
{
    // checking if phone number starts with 6,7,8 or 9
     if(!(search_phone[0] >= '6' && search_phone[0] <='9'))
     {
         printf(RED"Starting digit of phone number is invalid\n"RESET);
         return 0;
     }

     // checking if phone number contains only digits
     
     for(int i =0 ; i<strlen(search_phone) ; i++)
     {
         if(!(search_phone[i] >= '0' && search_phone[i] <= '9'))
         {
            printf(RED"Phone number having characters \n"RESET);
            return 0;
         }
     }
     return 1;
}

int validate_name(char *name)
{
    //checking if the name contains only alphabets and spaces
    for (int i = 0; name[i] != '\0'; i++)
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || name[i] == ' '))
        {
            printf(RED"Invalid name. Please enter a valid name.\n"RESET);
            return 0;
        }
    }
    return 1;
} 


void add_contact(struct AddressBook *addressBook)
{
    // Taking name and validating 
    char name[50];
    int name_result;
    do
    {
        printf("Enter name: ");
        scanf(" %[^\n]",name);
        name_result = validate_name(name);
        
    }while(name_result != 1);
    
    //Taking phone number and validating 
    char phone[15];
    int phone_result;
    do
    {
        printf("Enter phone number: ");
        scanf("%s", phone);
        phone_result = validate_phone(phone,addressBook);
        
    }while(phone_result != 1);
    
    //Taking email and validating
    char email[50];
    int email_result;
    do
    {
        printf("Enter email: ");
        scanf("%s", email);
        email_result = validate_email(email,addressBook); 
        
    }while(email_result != 1);
    
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);
 
    addressBook->contactCount++;
    
}
void search_contact(struct AddressBook *addressBook)
{

    // use strcasestr

    // check if contact count if its "0"
    if(addressBook->contactCount == 0)
    {
        //print error message 
        printf(RED"No contacts available to search.\n"RESET);
        return;
    }
    
    //print menu 1-search by name 2-search by phone 3-search byemail
    int menu_option=0;
    
        printf("Search by:\n1. Name\n2. Phone\n3. Email\n");
        scanf("%d", &menu_option);
        switch(menu_option)
        {
            case 1:
            //searching using name 
                char search_name[50];
                int name_result;
                do
                {
                    printf("Enter name to search: ");
                    scanf("%s", search_name);
                    name_result = validate_name(search_name);// validating name 
                }while(name_result != 1);
                if(name_result == 1)
                {
                    int found = 0;// using to check if no contacts found
                    int sign = 1;//using to print the sno when printing
                    //checking contacts to print the searched contact by name
                    for(int i=0; i<addressBook->contactCount; i++)
                    {                        
                        if(strcasestr(addressBook->contacts[i].name, search_name) != NULL)
                        {
                            if(addressBook->ir_size == 0)
                            {
                                printf(GREEN"Contact found\n"RESET);
                            }                        
                            found = 1;
                            printf("\nIndex: %d\tName: %s\tPhone: %s\tEmail: %s\n",sign, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                            addressBook->index_record[addressBook->ir_size] = i;
                            addressBook->ir_size++;
                            sign++;
                        }
                    }

                    // printing error message if no contacts found
                    if(found == 0)
                    {
                        printf(RED"Contact not found.\n"RESET);
                    }
                }
    
                break;  
            case 2:
            //search by phone number
                char search_phone[10];
                int phone_result;
                //validation of phone number
                do{
                    printf("Enter phone number to search: ");
                    scanf("%s", search_phone);
                    phone_result = validate_phone_search(search_phone,addressBook); //another validation function just for search result
                }while(phone_result != 1);
            
                //checking contacts to print the searched contact by phone
                if(phone_result == 1)
                {
                    int found =0;
                    int sign = 1;

                    for(int i=0; i<addressBook->contactCount; i++)
                    {
                        if(strcasestr(addressBook->contacts[i].phone, search_phone) != NULL)
                        {
                            if(addressBook->ir_size == 0)
                            {
                                printf(GREEN"Contact found\n"RESET);
                            }
                            found = 1;
                            printf("\nIndex: %d\tName: %s\tPhone: %s\tEmail: %s\n",sign, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                            addressBook->index_record[addressBook->ir_size] = i;
                            addressBook->ir_size++;
                            sign++;
                            break;
                        }
                    }
                    //printing error messaage if no contact found
                    if(found == 0)
                    {
                        printf(RED"Contact not found.\n"RESET);
                    }
                }
                break;
            case 3:
            //search by email
                char search_email[50];
                int email_result;
                //validation of email
                do{
                    printf("Enter email to search: ");
                    scanf("%s", search_email);
                    email_result = validate_email_search(search_email,addressBook); //function just for search result of email
                }while(email_result != 1);

                if(email_result == 1)
                {
                    int found =0;
                    int sign = 1;
                    //checking contacts to print the searched contact by email
                    for(int i=0; i<addressBook->contactCount; i++)
                    {
                        if(strcasestr(addressBook->contacts[i].email, search_email) != NULL)
                        {
                            if(addressBook->ir_size == 0)
                            {
                                printf(GREEN"Contact found\n"RESET);
                            }
                            found = 1;
                            printf("Index: %d\tName: %s\tPhone: %s\tEmail: %s\n",sign, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                            addressBook->index_record[addressBook->ir_size] = i;
                            addressBook->ir_size++;
                            sign++;
                            break;
                        }
                    }
                    //error message of no contact is found
                    if(found == 0)
                    {
                        printf(RED"Contact not found.\n"RESET);
                    }
                }
                
                break;
            default:
                printf(RED"Invalid choice. Please try again.\n"RESET);
        }    
}
void edit_contact(struct AddressBook *addressBook)
{
    addressBook->ir_size = 0;

    // check if contact count if its "0"
    if(addressBook->contactCount == 0)
    {
        //print error message
        printf(RED"NO contacts found\n"RESET);
        return;
    }
    
    search_contact(addressBook);
    
        int temp_size=addressBook->index_record[addressBook->ir_size - 1];
        
        if(addressBook->ir_size >1)
        {
            //managing duplicate search results
            int contact_selection;
            printf("Choose a contact you want to edit: ");
            scanf("%d",&contact_selection);
            //ir_size = contact_selection;
            temp_size = addressBook->index_record[contact_selection - 1];
        }

        
        int edit_option=0;
        do
        {
            printf("What you want to edit\n1.Name\n2.Phone\n3.Email\n4.Exit\n");
            scanf("%d",&edit_option);
            switch (edit_option)
            {
            case 1:
            // case to edit name
                char new_name[50];
                printf("Enter new name: ");
                scanf(" %[^\n]",new_name);
                int valid_result = validate_name(new_name);
                //strcpy(addressBook->index_record[addressBook->ir_size-1].name,new_name);
                if(valid_result == 1)
                {
                    strcpy(addressBook->contacts[temp_size].name,new_name);
                    printf(GREEN"Name edited successfully\n"RESET);
                    break;
                }
                else
                {
                    printf(RED"Invalid name entered\n"RESET);
                }
                //strcpy(addressBook->contacts[temp_size-1].name,new_name);
                //printf(GREEN"Name edited successfully\n"RESET);

            case 2:
            //case to edit phone number
                char new_phone[11];
                printf("Enter new number: ");
                scanf("%s",new_phone);
                int valid_phone = validate_phone(new_phone,addressBook);
                if(valid_phone == 1)
                {
                    strcpy(addressBook->contacts[temp_size].phone,new_phone);
                    printf(GREEN"Number edited successfully\n"RESET);
                    break;
                }
                else
                {
                    printf(RED"Invalid phone number entered\n"RESET);
                }

            case 3:
            //case to edit email
                char new_email[50];
                printf("Enter new Email: ");
                scanf("%s",new_email);
                int valid_email = validate_email(new_email,addressBook);
                if(valid_email == 1)
                {
                    strcpy(addressBook->contacts[temp_size].email,new_email);
                    printf(GREEN"Email edited successfully\n"RESET);
                    break;
                }
                else
                {
                    printf(RED"Invalid email entered\n"RESET);
                } 

            case 4:
            //case to exit the loop after completion of editing 
                printf(GREEN"Exiting edit menu\n"RESET);
                break;
            
            default:
            // printing error message if invalid option selected
                printf(RED"Enter a valid option\n"RESET);
                
            }

        } while (edit_option != 4);

}
void delete_contact(struct AddressBook *addressBook)
{
    if(addressBook->contactCount == 0)
    {
        printf(RED"NO contacts found\n"RESET);
        return;
    }

    search_contact(addressBook);
    int temp_size=addressBook->index_record[0];
    if(addressBook->ir_size > 0)
    {
        if(addressBook->ir_size > 1)
        {
            //managing duplicate search results
            int contact_selection;
            printf("Choose a contact you want to delete: ");
            scanf("%d",&contact_selection);
            //ir_size = contact_selection;
            temp_size = addressBook->index_record[contact_selection-1];
        }

        //running loop until the user chooses Y or N for confirmation of deletion of contact
        char confirmation;
        do
        {
            //asking confirmation if you want to delete or not
            printf(GREEN"Enter Y if you want to confirm deletion (or) press N if you want to abort deletion : "RESET);
            scanf(" %c",&confirmation);
            //contact deletion 
            if(confirmation == 'y' || confirmation == 'Y')
            {
                //shifiting each contact after delete a contact
                for(int i=temp_size; i < addressBook->contactCount;i++)
                {
                    addressBook->contacts[i] = addressBook->contacts[i+1];
                }
                printf(GREEN"Contact deletion successful\n"RESET);
                addressBook->contactCount--;
                break;
            }
            //aborting contact deletion 
            else if(confirmation == 'n' || confirmation == 'N')
            {
                printf(GREEN"Contact deletion failed\n"RESET);
                break;
            }
            //asking user to choose only Y or N option
            else 
            {
                printf(RED"Choose in Y | N only"RESET);
            }
        } while (confirmation != 'y' && confirmation != 'Y' && confirmation != 'n' && confirmation != 'N');
        
    }
        
}
void list_contacts(struct AddressBook *addressBook)
{
    // if there are no contacts there
    if(addressBook->contactCount == 0)
    {
        printf(RED"NO contacts found\n"RESET);
        return;
    }

    //Taking option for sort by name , phone ,email
    int list_option =0,i;
    printf("Enter a choice to sort the list of contacts\n");
    printf("1.Sort by name\n");
    printf("2.Sort by phone\n");
    printf("3.Sort by email\n");
    scanf("%d",&list_option);

    switch (list_option)
    {
    case 1:
    //sorting contacts by name
        
        for(i=0 ;i< addressBook->contactCount-1; i++)
        {
            for(int j=0 ;j < addressBook->contactCount-1; j++)
            {
                if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name) > 0)
                {
                    struct Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                } 
            }
        }
        break;
    case 2:
    //sorting contacts by phone
        for(i=0 ;i< addressBook->contactCount-1; i++)
        {
            for(int j=0 ;j < addressBook->contactCount-1; j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone) > 0)
                {
                    struct Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                } 
            }
        }
        break;
    
    case 3:
    //sorting contacts by Email
        for(i=0 ;i< addressBook->contactCount-1; i++)
        {
            for(int j=0 ;j < addressBook->contactCount-1; j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email) > 0)
                {
                    struct Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                } 
            }
        }
        break;
    
    default:
        printf(RED"Enter a valid option\n"RESET);
        return;               
    }
   
    //printing resultant contacts after sorting
    
    printf("\n");
    printf("+------+----------------------+--------------+------------------------------+\n");
    printf("| S.NO | NAME                 | PHONE        | EMAIL                        |\n");
    printf("+------+----------------------+--------------+------------------------------+\n");
    for(i=0; i< addressBook->contactCount; i++)
    {
        printf("\n| %4d | %-20s | %-12s | %-28s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("\n+------+----------------------+--------------+------------------------------+\n");
}

// to save contact from this file to database.csv
void save_contacts(struct AddressBook *addressBook)
{
    //file open data.csv in w mode
    FILE *file = fopen("database.csv", "w");
    if (file == NULL)
    {
        printf(RED"Error opening file\n"RESET);
        return;
    }
    //run the loop till contact count then 
    fprintf(file,"%d\n",addressBook->contactCount);
    for(int i=0; i<addressBook->contactCount; i++)
    {
        //using fprintf write the contact details to the file
        fprintf(file,"%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);        
    }

    //close the file
    fclose(file);

}
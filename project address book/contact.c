#include <stdlib.h>  
#include <string.h>  
#include "contact.h" 
#include "file.h"   
#include "populate.h"  

// Function to validate the entered name
void validate_name(char* name, int* res)
 {
  
    for (int j = 0; j < strlen(name); j++) 
    {
    
        if ((name[j] >= 'A' && name[j] <= 'Z') || (name[j] >= 'a' && name[j] <= 'z') || (name[j] == ' ')) 
        {
            *res = 0; 
        }
        else 
        {
            *res = 1;  
            printf("entered name is invalid\n");  
            return;  
        }
    }
    return;  
}
// Function to validate the entered number
void validation_number(char* number, int *num) 
{
    int mobile_length = strlen(number); 

    if(mobile_length == 10)  
    {
        for(int i = 0; i < mobile_length; i++) 
        {
            if(number[i] >= '0' && number[i] <= '9')  
            {
                *num = 0;  
            }
            else
            {
                *num = 1; 
            }
        }
    }
}
void validation_mail(char* mail, int* res1) 
{
    int length = strlen(mail), flag = 0;  
    const char mail_suffix[] = "@gmail.com";  
    int length1 = strlen(mail_suffix);  
    
    if(length < length1)  
    {
        flag = 1;  
    }

    if(mail[length] != '\0')  
    {
        flag = 1; 
    }

    if(strcmp(mail + length - length1, mail_suffix) != 0)  
    {
        flag = 1; 
    }

    int username_length = length - length1 - 1;  
    
    for(int i = 0; i < username_length; i++)  
    {
        if(mail[i] >= 'A' || mail[i] <= 'Z')  
        {
            flag = 1; 
        }
    }

    if(flag == 1)  
    {
        *res1 = 1;  
        printf("invalid mail\n");  
    }
    else
    {
        *res1 = 0; 
    }
}
// Function to validate the entered mobile number
void validate_number(char *ptr1, AddressBook *addressBook, int *res) 
{
    int num_exist = 0;  
    int mobile_len = strlen(ptr1); 
    
    if (mobile_len == 10)  
    {
        int mobile_flag = 0;  
        
        for (int i = 0; i < mobile_len; i++)  
        {   
            if (ptr1[i] >= '0' && ptr1[i] <= '9') 
                *res = 0;  
            else
            {   
                mobile_flag = 1;  
                *res = 1;  
                printf("You entered invalid mobile number\n");
                return;  
            }       
        }

        if (mobile_flag == 0)  
        {
            
            for (int j = 0; j < addressBook->contactCount; j++) 
            {
                if (strcmp(addressBook->contacts[j].phone, ptr1) == 0)  
                {
                    num_exist = 1;  
                    *res = 1;  
                    printf("Entered number already exists\n");  
                }
            }
        }
    }
    else
    {
        *res = 1;
        printf("You entered insufficient mobile number\n"); 
        return;  
    }
}

// Function to validate the entered email address
void validate_mail(char* mail, AddressBook *addressBook, int* res1) 
{
    int length = strlen(mail), flag = 0;  
    const char mail_suffix[] = "@gmail.com";  
    int length1 = strlen(mail_suffix);  
    
    if (length < length1)  
    {
        flag = 1; 
    }

    if (mail[length] !='\0')  
    {
        flag = 1;  
    }

    if (strcmp(mail + length - length1, mail_suffix) != 0)  
    {
        flag = 1;  
    }

    int username_length = length - length1 - 1; 
    
    for (int i = 0; i < username_length; i++)  
    {
        if (mail[i] >= 'A' && mail[i] <= 'Z')  
        {
            flag = 1;  
        }
    }

    
    for (int i = 0; i < length; i++) 
    {
        if (strcmp(addressBook->contacts[i].email, mail) == 0)  
        {
            *res1 = 1;  
            printf("Entered email already exists\n");  
            return;  
        }
    }

    if (flag == 1)  
    {
        *res1 = 1;  
        printf("Invalid email\n");  
    }
    else
    {
        *res1 = 0; 
    }
}

// Function to list all contacts in the AddressBook
void listContacts(AddressBook *addressBook) 
{   
printf("--------------------------------------------------------------------\n");
     printf("| %-20s | %-14s | %-28s |\n", "Name", "phone", "Email");
     printf("--------------------------------------------------------------------\n");


     for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-20s | %-14s | %-28s |\n",addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);        
    }
    printf("--------------------------------------------------------------------\n");
}
// Function to initialize the AddressBook
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0; 
    loadContactsFromFile(addressBook);  
}

// Function to save contacts to file and exit the program
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook);  
    exit(EXIT_SUCCESS);  
}
// Function to create a new contact in the AddressBook
void createContact(AddressBook *addressBook) 
{
    char name[20];  
    printf("enter the name:");  
    scanf(" %[^\n]",name);

    int res;  
    validate_name(name, &res); 

    // If the name is invalid, prompt again and check the result
    if (res == 1) 
    {
        printf("enter the name:");  
        scanf(" %[^\n]", name);
        validate_name(name,&res);  
        // If name validation fails twice, print a limit message and exit
        if (res == 1)
        {
            printf("limit exceeded\n");
            return;  
        }
        else 
        {
            // If valid, copy the name to the contact's name field and notify success
            strcpy(addressBook->contacts[addressBook->contactCount].name, name);
            printf("name added successfully\n");
        }
    }
    else 
    {
       
        strcpy(addressBook->contacts[addressBook->contactCount].name, name);
        printf("name added successfully\n");
    }

    char number[15];  // Declare an array to store the phone number
    int num;
    printf("enter the number:");  
    scanf(" %[^\n]",number);
    validate_number(number,addressBook,&num); 

    // If the phone number is invalid, prompt again and check the result
    if (num == 1) 
    {
        printf("enter the number:");  
        scanf(" %[^\n]",number); 
        validate_number(number,addressBook,&num); 
        if (num == 1) 
        {
            printf("limit exceeded\n");
            return;  
        }
        else 
        {
            // If valid, copy the phone number to the contact's phone field and notify success
            strcpy(addressBook->contacts[addressBook->contactCount].phone,number);
            printf("number added successfully\n");
        }
    }
    else 
    {
    
        strcpy(addressBook->contacts[addressBook->contactCount].phone, number);
        printf("number added successfully\n");
    }

    char mail[30];  // Declare an array to store the email address
    int res1;  
    printf("enter the email:");  
    scanf(" %[^\n]",mail); 
    validate_mail(mail,addressBook,&res1);  

    if (res1 == 1) 
    {
        printf("enter the email:");  
        scanf(" %[^\n]",mail);  
        validate_mail(mail,addressBook,&res1); 
        if (res1 == 1) 
        {
            printf("limit exceeded\n");
            return;  
        }
        else 
        {
            // If valid, copy the email to the contact's email field and notify success
            strcpy(addressBook->contacts[addressBook->contactCount].email, mail);
            printf("mail added successfully\n");
        }
    }
    else 
    {

        strcpy(addressBook->contacts[addressBook->contactCount].email, mail);
        printf("mail added successfully\n");
    }

    // Increment the contact count after adding a new contact
    addressBook->contactCount++;
    return;  
}
// Function to search for contacts in the AddressBook
void searchContact(AddressBook *addressBook) 
{
    
    int select, search_count = 0;  
    printf("1.search by name\n2.search by phone no\n3.search by email\n4.exit\n"); 
    scanf("%d",&select);  
     int  i, res;  
    switch(select) 
    {  
        case 1:  
             int flag=0;
            char str[20];  
            printf("enter the name:"); 
            scanf(" %[^\n]",str);  
            validate_name(str,&res);  
            if (res == 1) 
            {  
                searchContact(addressBook);
            }
            else 
            {
            
                for (i = 0; i < addressBook->contactCount; i++) 
                {
                    if (strcmp(addressBook->contacts[i].name,str) == 0) 
                    {  
                        flag = 1;  
                        search_count++; 
                        printf(" name:%s\n", addressBook->contacts[i].name);
                        printf(" phone:%s\n", addressBook->contacts[i].phone);
                        printf(" email:%s\n", addressBook->contacts[i].email);
                        printf("\n");
                    }
                }
                if(search_count>1)
                {
                    printf(" %d contacts found with same name\n",search_count);
                    printf("try with phone no or mail\n");
                }
                if(flag==1)
                {
                    searchContact(addressBook);
                }
               
                if (flag == 0) 
                {
                    printf("contact not found\n");
                    searchContact(addressBook);
                }
            }
            break;
            case 2:  
            char num[12]; 
            printf("enter the mobile number:\n");  
            scanf(" %[^\n]",num);  
            validation_number(num,&res);
            if (res == 1) 
            {  
                searchContact(addressBook);
            }
            else 
            {
                
                for (i = 0; i < addressBook->contactCount; i++) 
                {
                    if (strcmp(addressBook->contacts[i].phone,num) == 0) 
                    {  
                        flag = 1;  
                        printf(" name:%s\n", addressBook->contacts[i].name);
                        printf(" phone:%s\n", addressBook->contacts[i].phone);
                        printf(" email:%s\n", addressBook->contacts[i].email);
                    }
                }
              
                if (flag == 1) 
                {
                    searchContact(addressBook);
                }
                else 
                {  
                    printf("contact not found\n");
                    searchContact(addressBook);
                }
            }
            break;
           case 3:  
            char mail[30];  
            printf("enter the mail id\n"); 
            getchar();
            scanf(" %[^\n]",mail);  
            validation_mail(mail, &res);  
            if (res == 1) 
            {  
                searchContact(addressBook);
            }
            else 
            {
               
                for (i = 0; i < addressBook->contactCount; i++) 
                {
                    if (strcmp(addressBook->contacts[i].email,mail) == 0) 
                    {  
                        flag = 1;  
                        printf(" name:%s\n", addressBook->contacts[i].name);
                        printf(" phone:%s\n", addressBook->contacts[i].phone);
                        printf(" email:%s\n", addressBook->contacts[i].email);
                        printf("\n");
                    }
                }
          
                if (flag == 1) 
                {
                    searchContact(addressBook);
                }
                else
                {  
                    printf("contact not found\n");
                    searchContact(addressBook);
                }
            }
            break;
        case 4:  
        return;  

    } 
}

void editContact(AddressBook *addressBook)
{
    // Define the logic for editing a contact
    char name[30];         
    char mail[20];          
    char new_name[30];       
    char new_num[30];        
    char new_mail[30];     
    printf("1.edit by name\n2.edit by phone\n3.edit my mail\n4.exit\n");
    int option;
     printf("enter your option\n");
    scanf("%d",&option);   
    int i, index, found_count = 0,flag=0, res;
    int edit_opt;
   switch(option)
    {
        case 1:
            // Edit by name option
            printf("Enter the name: ");
            scanf(" %[^\n]",name);  
            validate_name(name,&res);
            int edit_arr[100];  
            int n = 0;
            if(res==1)
            {
                editContact(addressBook);
            }
            else
            {
            // Search for the contact by name
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].name, name) == 0)
                {
                    edit_arr[n++] = i;  
                    // Display the contact details
                    printf("%d.Name:%s\n", i, addressBook->contacts[i].name);
                    printf("%d.phone:%s\n", i, addressBook->contacts[i].phone);
                    printf("%d.email:%s\n", i, addressBook->contacts[i].email);
                    printf("\n");
                    found_count++;
                }
            }
            
            // If no contact is found, prompt the user again
            if (found_count == 0)
            {
                printf("Name not found! Please try again.\n");
                editContact(addressBook);
            }

            // If more than one contact is found, ask the user to specify which one to edit
            if (found_count >=1)
            {
                printf("%d contacts found with same name\n",found_count);
                printf("Enter the index of the contact you want to edit: ");
                scanf("%d",&index);
                getchar();
                if (index >= 0 && index <= addressBook->contactCount)
                {
                    for (int h = 0; h < addressBook->contactCount; h++)
                    {
                        if (index == edit_arr[h])  // Check if the index is valid
                        {
                            flag = 1;
                            break;
                        }
                    }
                    if (flag == 0)
                    {
                        printf("You entered an invalid choice! Please try again.\n");
                        editContact(addressBook);
                    }
                }
            }
           // If one contact or a valid contact is selected, allow editing
            if (found_count == 1 || flag == 1)
            {
                printf("Enter the field for which detail you want to edit:\n1.name\n2.number\n3.email\n4.exit\n");
                scanf("%d",&edit_opt);  
             switch(edit_opt)
                {
                    case 1:  // Edit name
                        printf("Enter the new name: ");
                        scanf(" %[^\n]",new_name);
                        validate_name(new_name,&res);
                        if (res == 1) 
                        {
                            printf("Invalid name entered. Please try again.\n");
                            editContact(addressBook);  
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].name,new_name);
                            printf("New name updated successfully.\n");
                            editContact(addressBook);  
                        }
                        break;
                    case 2:  // Edit phone number
                        printf("Enter the new number: ");
                        scanf(" %[^\n]",new_num);
                        validate_number(new_num,addressBook,&res);  
                        if (res == 1)  
                        {
                            printf("Enter the new number: ");
                            scanf(" %[^\n]",new_num);
                         validate_number(new_num,addressBook,&res); 
                        if (res == 1)  
                        {
                            printf("limit exceeded\n");
                            editContact(addressBook);
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].phone, new_num);  
                            printf("New number updated successfully.\n");
                            editContact(addressBook);  
                        }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].phone, new_num); 
                            printf("New number updated successfully.\n");
                            editContact(addressBook); 
                        }
                        break;
                    case 3:  // Edit email
                        printf("Enter the new email: ");
                        scanf(" %[^\n]",new_mail);
                        validate_mail(new_mail,addressBook, &res);  
                        if (res == 1)  
                        {
                            
                            printf("Enter the new email: ");
                            scanf(" %[^\n]",new_mail);
                            validate_mail(new_mail,addressBook, &res); 
                            if (res == 1) 
                            {
                                printf("limit exceeded\n");
                                editContact(addressBook);
                            }
                            else
                            {
                                strcpy(addressBook->contacts[index].email, new_mail);
                                printf("New email updated successfully.\n");
                                editContact(addressBook);  
                            }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].email, new_mail);  
                            printf("New email updated successfully.\n");
                            editContact(addressBook);  
                        }
                        break;
                        case 4:  // Exit the edit process
                        editContact(addressBook);
                }
            }
    }
            break;
            case 2:
            char num[20];  
            printf("Enter the number: ");
            scanf(" %[^\n]",num);  
            validation_number(num,&res);
            if(res==1)
            {
                editContact(addressBook);
            }
            else
            {
        
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].phone, num) == 0)
                {
                    found_count++;  
                    index = i;  
                    printf("%d.Name:%s\n", i, addressBook->contacts[i].name);
                    printf("%d.phone:%s\n", i, addressBook->contacts[i].phone);
                    printf("%d.email:%s\n", i, addressBook->contacts[i].email);

                }
            }
        
            // If no contact with the entered number is found, ask the user to try again
            if (found_count == 0)
            {
                printf("Number not found! Please try again.\n");
                editContact(addressBook);
            }
        
            // If multiple contacts are found, ask the user to select which one to edit
            if (found_count > 1)
            {
                printf("Enter the index of the contact you want to edit: ");
                scanf("%d",&index); 
            }
        
            // If the index is valid, allow the user to choose what detail to edit
            if (index >= 0 && index <= addressBook->contactCount)
            {
                printf("Enter your choice for which detail you want to edit:\n1.name\n2.number\n3.email\n4.exit");
                scanf("%d",&edit_opt);
                switch (edit_opt)
                {
                    case 1:  // Edit the name
                        printf("Enter the new name: ");
                        scanf(" %[^\n]", new_name);
                        getchar();
                        validate_name(new_name, &res); 
        
                        if (res == 1) 
                        {
                            printf("Enter the new name: ");
                            scanf(" %[^\n]", new_name);  
                            getchar();
                            validate_name(new_name,&res);  
                            
                            if (res == 1)  
                            {
                                printf("limit exceeded\n");  // Error message when validation fails
                                editContact(addressBook);  // Recursively call the function to retry
                            }
                            else
                            {
                                strcpy(addressBook->contacts[index].name, new_name);  
                                printf("New name updated successfully.\n");
                                editContact(addressBook);  
                            }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].name, new_name);  
                            printf("New name updated successfully.\n");
                            editContact(addressBook);  
                        }
                        break;
                        case 2:  // Edit the phone number
                        printf("Enter the new number: ");
                        scanf(" %[^\n]", new_num); 
                        getchar();
                        validate_number(new_num,addressBook, &res); 
        
                        if (res == 1)  // If number is invalid
                        {
                            printf("Enter the new number: ");
                            scanf(" %[^\n]", new_num);  
                            getchar();
                            validate_number(new_num,addressBook, &res); 
        
                            if (res == 1)  // If still invalid
                            {
                                printf("limit exceeded\n");  // Error message when validation fails
                                editContact(addressBook);  // Recursively call the function to retry
                            }
                            else
                            {
                                strcpy(addressBook->contacts[index].phone, new_num);  
                                printf("New number updated successfully.\n");
                                editContact(addressBook);  
                            }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].phone, new_num);  
                            printf("New number updated successfully.\n");
                            editContact(addressBook);  
                        }
                        break;
                     case 3:  // Edit the email address
                        printf("Enter the new email: ");
                        scanf(" %[^\n]", new_mail);  
                        getchar();
                        validate_mail(new_mail,addressBook, &res);  // Validate the new email
        
                        if (res == 1)  // If email is invalid
                        { 
                                  printf("Enter the new email: ");
                                 scanf(" %[^\n]", new_mail);  
                                  getchar();
                                  validate_mail(new_mail,addressBook, &res);  
        
                            if (res == 1)  // If email is invalid
                            { 
                                printf("limit exceeded\n");
                                editContact(addressBook);  // Recursively call the function to retry
                            }
                            else
                            {
                                strcpy(addressBook->contacts[index].email, new_mail);  // Update the email
                                printf("New email updated successfully.\n");
                                editContact(addressBook);  // Recursively call to allow further edits
                            }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].email, new_mail);  // Update the email
                            printf("New email updated successfully.\n");
                            editContact(addressBook);  // Recursively call to allow further edits
                        }
                        break;
        
                    case 4:  
                    {
                        editContact(addressBook); 
                    }
                }
            }
        }
            break;
            case 3:
            printf("Enter the email:\n");
            scanf(" %[^\n]",mail);  // Get the email to search for
            validation_mail(mail,&res);
            if(res==1)
            {
             editContact(addressBook);
            }
            else
            {
           
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].email, mail) == 0)
                {
                    found_count++;  
                    index = i; 
                    printf("%d.Name:%s\n", i, addressBook->contacts[i].name);
                    printf("%d.phone:%s\n", i, addressBook->contacts[i].phone);
                    printf("%d.email:%s\n", i, addressBook->contacts[i].email);
                }
            }
        
            // If no contact with the entered email is found, ask the user to try again
            if (found_count == 0)
            {
                printf("Number not found! Please try again.\n");
                  editContact(addressBook);
            }
        
            // If multiple contacts are found, ask the user to select which one to edit
            if (found_count > 1)
            {
                printf("Enter the index of the contact you want to edit: ");
                scanf("%d", &index);  
                getchar();
            }
        
            // If the index is valid, allow the user to choose what detail to edit
            if (index >= 0 && index <= addressBook->contactCount)
            {
                printf("Enter your choice for which detail you want to edit:\n 1.name\n 2.number\n 3.email\n4.exit\n");
                scanf("%d",&edit_opt);
                
                
                switch (edit_opt)
                {
                    case 1:  // Edit the name
                        printf("Enter the new name: ");
                        scanf(" %[^\n]", new_name);  
                        getchar();
                        validate_name(new_name, &res);  // Validate the name
        
                        if (res == 1)  // If name is invalid
                        {
                            printf("Enter the new name: ");
                            scanf(" %[^\n]", new_name);  // Get the new name again
                            getchar();
                            validate_name(new_name, &res);  // Validate the name again
                            
                            if (res == 1)  // If still invalid
                            {
                                printf("limit exceeded\n");  // Error message when validation fails
                                editContact(addressBook);  // Recursively call the function to retry
                            }
                            else
                            {
                                strcpy(addressBook->contacts[index].name, new_name);  
                                printf("New name updated successfully.\n");
                                editContact(addressBook); 
                            }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].name, new_name);  // Update the name
                            printf("New name updated successfully.\n");
                            editContact(addressBook);  // Recursively call to allow further edits
                        }
                        break;
        
                    case 2:  // Edit the phone number
                        printf("Enter the new number: ");
                        scanf(" %[^\n]", new_num); 
                        getchar();
                        validate_number(new_num,addressBook, &res);  
        
                        if (res == 1)  // If number is invalid
                        {
                            printf("Enter the new number: ");
                            scanf(" %[^\n]", new_num); 
                            getchar();
                            validate_number(new_num,addressBook, &res);  
        
                            if (res == 1)  // If still invalid
                            {
                                printf("limit exceeded\n");  // Error message when validation fails
                                editContact(addressBook);  // Recursively call the function to retry
                            }
                            else
                            {
                                strcpy(addressBook->contacts[index].phone, new_num);  // Update the phone number
                                printf("New number updated successfully.\n");
                                editContact(addressBook); 
                            }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].phone, new_num);  // Update the phone number
                            printf("New number updated successfully.\n");
                            editContact(addressBook);  // Recursively call to allow further edits
                        }
                        break;
        
                    case 3:  // Edit the email address
                        printf("Enter the new email: ");
                        scanf(" %[^\n]", new_mail);  
                        getchar();
                        validate_mail(new_mail,addressBook, &res);  
        
                        if (res == 1)  // If email is invalid
                        { 
                            printf("Enter the new email: ");
                            scanf(" %[^\n]", new_mail);  
                            getchar();
                            validate_mail(new_mail,addressBook, &res);  
                            
                            if (res == 1)  // If still invalid
                            { 
                                printf("limit exceeded\n");  // Error message when validation fails
                                editContact(addressBook);  // Recursively call the function to retry
                            }
                            else
                            {
                                strcpy(addressBook->contacts[index].email, new_mail);  // Update the email
                                printf("New email updated successfully.\n");
                                editContact(addressBook);  // Recursively call to allow further edits
                            }
                        }
                        else
                        {
                            strcpy(addressBook->contacts[index].email, new_mail);  
                            printf("New email updated successfully.\n");
                            editContact(addressBook); 
                        }
                        break;
        
                    case 4:  // Exit the edit process
                    {
                        editContact(addressBook);
                    }
                }
            }
        }
            break;
        case 4:
            return;
    }
}
  void deleteContact(AddressBook *addressBook)
        {
            char delete[30]; 
            printf("Select Your choice :\n 1.delete by name\n 2.delete by phone\n 3.delete by Email id\n 4.exit\n");
            int option,res;
            scanf("%d", &option);  
            getchar();  
        
            switch(option)
            {
                case 1:  // Case to delete by name
                    printf("Enter the name : \n");
                    scanf(" %[^\n]",delete); 
                    validate_name(delete,&res);
                    if(res==1)
                    {
                        deleteContact(addressBook);
                    }
                    else
                    {
                    int name_found = 0;  // Flag to track if the name was found
                    int s;  
                    int delete_arr[200]; 
                    int n = 0;  
        
                
                    for(int i = 0; i < addressBook->contactCount; i++)
                    {
                        if(strcmp(addressBook->contacts[i].name, delete) == 0)
                        {
                            name_found++; 
                            delete_arr[n++] = i;  
                            // Display the contact details
                            printf(" %d. name:%s\n", i, addressBook->contacts[i].name);
                            printf(" %d. phone:%s\n", i, addressBook->contacts[i].phone);
                            printf(" %d. email:%s\n", i, addressBook->contacts[i].email); 

                        } 
                    }
        
                    int flag = 0;  // Flag to track if a valid index is selected
                    if(name_found >= 1)  // If multiple contacts with the same name are found
                    {
                        int name_index;
                        printf("%d contacts found with the same name\n",name_found); 
                        printf("Enter the index position from the above contacts you want to delete : \n");
                        scanf("%d", &name_index); 
                        // Check if the entered index is valid
                        for(int h = 0; h < addressBook->contactCount; h++)
                        {
                            if(name_index == delete_arr[h])
                            {
                                flag = 1;  // Set flag to 1 if the index is valid
                                s = name_index; 
                                break;
                            }
                        }
                        if(flag == 0)  // If invalid index is entered
                        {
                            printf("You entered an invalid choice! Please try again\n");
                            deleteContact(addressBook);  
                        }
                    }
        
                    if(flag == 1 || name_found == 1)  // If a valid contact is found
                    {
                        // Shift contacts after the deleted one to fill the gap
                        for(int j = s; j < addressBook->contactCount-1; j++)
                        {
                            addressBook->contacts[j] = addressBook->contacts[j+1];
                        }
                        printf("Contact deleted successfully\n");
                        addressBook->contactCount--;  
                        deleteContact(addressBook); 
                    }
        
                    if(name_found == 0)  // If no contact is found with the entered name
                    {
                        printf("Contact name is not found! Please try again\n");
                        deleteContact(addressBook);
                    }
                }
                    break;
                case 2:  // Case to delete by phone number
                    printf("Enter the number : ");
                    scanf("%s", delete);  
                    validation_number(delete,&res);
                    if(res==1)
                    {
                        deleteContact(addressBook);
                    }
                    else
                    {
                    int number_found = 0;  // Flag to track if the phone number was found
        
                
                    for(int i = 0; i < addressBook->contactCount-1; i++)
                    {
                        if(strcmp(addressBook->contacts[i].phone, delete) == 0)
                        {
                            number_found = 1; 
                            // Shift contacts after the deleted one to fill the gap
                            printf("%d.Name:%s\n", i, addressBook->contacts[i].name);
                            printf("%d.phone:%s\n", i, addressBook->contacts[i].phone);
                            printf("%d.email:%s\n", i, addressBook->contacts[i].email);
                            for(int j = i; j < addressBook->contactCount; j++)
                            {
                                addressBook->contacts[j] = addressBook->contacts[j + 1];
                            }
                            printf("Contact deleted successfully\n");
                            addressBook->contactCount--; 
                            deleteContact(addressBook);  
                        }
                    }
        
                    if(number_found == 0)  // If no contact is found with the entered phone number
                    {
                        printf("Contact number is not found! Please try again\n");
                        deleteContact(addressBook); 
                    }
                }
                    break;
        
                case 3:  // Case to delete by email
                    printf("Enter the mail ID : ");
                    scanf("%s", delete);  
                    validation_mail(delete,&res);
                    if(res==1)
                    {
                        deleteContact(addressBook);
                    }
                    else
                    {
                    int mail_found = 0;  // Flag to track if the email was found
                    int s1; 
        
               
                    for(int k = 0; k < addressBook->contactCount-1; k++)
                    {
                        if(strcmp(addressBook->contacts[k].email, delete) == 0)
                        {
                            mail_found++;  
                            // Display the contact details
                            printf(" name:%s\n", addressBook->contacts[k].name);
                            printf(" phone:%s\n", addressBook->contacts[k].phone);
                            printf(" email:%s\n", addressBook->contacts[k].email);   
                        }
                    }
        
                    if(mail_found == 1)  // If a matching contact is found
                    {
                        
                        for(int j = s1; j < addressBook->contactCount-1; j++)
                        {
                            addressBook->contacts[j] = addressBook->contacts[j+ 1];
                        }
                        printf("Contact deleted successfully\n");
                        addressBook->contactCount--;  
                        deleteContact(addressBook);  
                    }
                    else  // If no contact is found with the entered email
                    {
                        printf("Contact mail is not found! Please try again\n");
                        deleteContact(addressBook);  
                    }
                }
                    break;
        
                case 4: 
                    return;  
            }
        }
        

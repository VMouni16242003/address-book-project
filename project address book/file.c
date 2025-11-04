#include <stdio.h>
#include "file.h"


void saveContactsToFile(AddressBook *addressBook)
{
    
    FILE *fptr = fopen("contacts.csv", "w");
    
    
    if(fptr == NULL)
    {
        return; 
    }
    else
    {
        
        fprintf(fptr, "#%d\n", (addressBook->contactCount));
        

        for(int i = 0; i < addressBook->contactCount; i++)
        {
           
            fprintf(fptr,"%s,", addressBook->contacts[i].name);
            fprintf(fptr,"%s,", addressBook->contacts[i].phone);
            fprintf(fptr,"%s\n", addressBook->contacts[i].email);
        }
    }
}


void loadContactsFromFile(AddressBook *addressBook)
{
  
    FILE *fptr = fopen("contacts.csv", "r");
    
    if(fptr == NULL)
    {
        return;  
    }
    else
    {
        
        fscanf(fptr, "#%d\n", &(addressBook->contactCount));
        
        
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            
            fscanf(fptr, "%[^,],", addressBook->contacts[i].name);  
            fscanf(fptr, "%[^,],", addressBook->contacts[i].phone); 
            fscanf(fptr, "%[^\n]\n", addressBook->contacts[i].email); 
        }
    }
}

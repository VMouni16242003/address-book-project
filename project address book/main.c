#include<stdio.h>
#include "contact.h"

int main()
{
	AddressBook addressBook;   
	initialize(&addressBook); 
int num1=1;  
while(num1)   
{
	int opt;  
	printf("\nAddress Book Menu\n"); 
	printf("1. Create contact\n");
	printf("2. Search contact\n");  
	printf("3. Edit contact\n");     
	printf("4. Delete contact\n");  
	printf("5. List all contacts\n");  
	printf("6. save and exit\n");
	printf("Enter your choice: ");  
	scanf("%d",&opt);    
	switch(opt) 
	{
		case 1:
		createContact(&addressBook); 
		break;
		case 2:
		searchContact(&addressBook);  
		break;
		case 3:
		 editContact(&addressBook);    
		break;
		case 4:  
		deleteContact(&addressBook);  
		break;
		case 5:
		listContacts(&addressBook);  
		break;
		case 6:
		saveContactsToFile(&addressBook);  
		return 0;
	}
	printf("1 for continue\n0 for exit \n");   
	scanf("%d",&num1);
}

return 0;  
}
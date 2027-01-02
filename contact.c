#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>

void listContacts(AddressBook *addressBook, int sortCriteria)
{
	if (addressBook->contactCount == 0)
	{
		printf("No contact has stored yet!\n");
		return;
	}
	printf("-----------------\n");
	for (int i = 0; i < addressBook->contactCount; i++)
	{
		printf("%d. %s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
	}
	printf("-----------------------------------------------\n");
}

void initialize(AddressBook *addressBook)
{
	addressBook->contactCount = 0;
	// populateAddressBook(addressBook);

	// Load contacts from file during initialization (After files)
	// loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
	saveContactsToFile(addressBook); // Save contacts to file
	exit(EXIT_SUCCESS);				 // Exit the program
}
/* ================================================= */

/*
 *
 * CREATE CONTACT
 *
 */

//  VALIDATION FUNCTION
int validate(AddressBook *addressBook, int attempts, char *str, int size, int n, int contact_idx)
{
	do
	{
		if (n == 1)
			printf("Enter Name: ");
		else if (n == 2)
			printf("Enter Contact Number: ");
		else if (n == 3)
			printf("Enter Email-ID: ");
		readLine(str, size);
		int i = 0, valid = 0;
		if (n == 1)
		{
			while (str[i])
			{
				if (!isalpha((unsigned char)str[i]) && (str[i] != '_') && (str[i] != ' '))
				{
					valid = 1;
					break;
				}
				i++;
			}
			if (valid)
			{
				printf("Only characters are allowed!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			else if (i < 3)
			{
				printf("Name contains atleast 3 characters!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			return 1;
		}
		else if (n == 2)
		{
			// Validate number
			while (str[i])
			{
				if (!isdigit((unsigned char)str[i]))
				{
					valid = 1;
					break;
				}
				i++;
			}
			// If not digit reattempt
			if (valid)
			{
				printf("Only digits are allowed!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			// If number not containts 10 digits reattempts
			else if (i != 10)
			{
				printf("Contact Number contains 10 Digits!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			else if (str[0] < '6' || str[0] > '9')
			{
				printf("Not a valid Number!\nValid Number should start with 6 to 9 digit\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}

			// if duplicate number found reattempt
			if (is_unique(str, addressBook, 1, contact_idx))
			{
				printf("\n---------------------\n");
				printf("Duplicate number found!\nNumber should be unique!\n");
				printf("---------------------\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				printf("---------------------\n");
				continue;
			}

			return 1; // If all validation correct break the loop
		}

		if (n == 3)
		{
			// Validate email
			// int i = 0, valid = 0;
			while (str[i])
			{
				if (!isalnum((unsigned char)str[i]) && (str[i] != '.') && (str[i] != '@'))
				{
					valid = 1;
					break;
				}
				i++;
			}
			// if user inputs other characters instead alpha numeric, dot(.) and '@', reattempt
			if (valid)
			{
				printf("'%c' is not allowed!\n", str[i]);
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			// if user inputs less the 3 character, reattempt
			else if (i < 3)
			{
				printf("Email contains atleast 3 characters!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* if user inputs dot(.) and '@' at first of the email, reattempt */
			if (str[0] == '.' || str[0] == '@')
			{
				printf("'%c' can not be appeared at first!\n", str[0]);
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* if user inputs dot(.) and '@' at the last of the email, reattempt */
			else if ((str[i - 1] == '.') || str[i - 1] == '@')
			{
				printf("'%c' can not be appeared at the last!\n", str[i - 1]);
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* count dot(.) and '@'*/
			i = 0;
			int count_dot = 0, last_idx_dot;
			int count_at = 0, last_idx_at;
			while (str[i])
			{
				if (str[i] == '.')
				{
					count_dot++;
					last_idx_dot = i;
				}
				else if (str[i] == '@')
				{
					count_at++;
					last_idx_at = i;
				}
				i++;
			}
			/* only one '@' mandetory */
			if (count_at != 1)
			{
				count_at ? printf("Only one '@' is required!\n") : printf("Atleast one '@' is required!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* atleast one dot(.) mandetory */
			if (count_dot < 1)
			{
				printf("Atleast one dot(.) is required!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* if '@' appears after last dot reattempt */
			if (last_idx_at > last_idx_dot)
			{
				printf("'@' can not be appeard after last dot(.)!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* if '@' just before the dot(.) without any char(like @gmail.com) */
			if (str[last_idx_at + 1] == '.' || str[last_idx_at - 1] == '.' || strstr(str, "..") != NULL)
			{
				printf("Dot(.) can not be appeared just after and before the '@'!\nType like - abc@gmail.com\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}

			// if uppercase do lowercase
			if(isupper(str))
			{
				tolower(str);
			}

			// duplication email check
			if (is_unique(str, addressBook, 2, contact_idx))
			{

				printf("\n---------------------\n");
				printf("Duplicate email found!\nEmail should be unique!\n");
				printf("----------------------\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				printf("----------------------\n");
				continue;
			}

			return 1; // if all validations are correct then break the look and go ahead for the next step
		}
	} while (attempts-- != 0);
	return 0;
}

int validation_call(AddressBook *addressBook, int name, int num, int email, int contact_idx)
{
	char temp_name[50];
	char temp_num[20];
	char temp_email[50];
	int name_attempts = 2;
	int email_attempts = 4;
	int num_attempts = 4;
	/*
	 * NAME VALIDATION
	 */
	if (name && !validate(addressBook, name_attempts, temp_name, sizeof(temp_name), 1, contact_idx))
		return 0;

	/*
	 * NUMBER VALIDATION
	 */
	if (num && !validate(addressBook, num_attempts, temp_num, sizeof(temp_num), 2, contact_idx))
		return 0;

	/*
	 * EMAIL VALIDATION
	 */
	if (email && !validate(addressBook, email_attempts, temp_email, sizeof(temp_email), 3, contact_idx))
		return 0;

	// call storevalid(), to store valid name
	if (name)
		store_valid(addressBook, 1, temp_name, contact_idx);

	// call storevalid(), to store valid phone
	if (num)
		store_valid(addressBook, 2, temp_num, contact_idx);

	// call storevalid(), to store valid email
	if (email)
		store_valid(addressBook, 3, temp_email, contact_idx);

	return 1;
}

void createContact(AddressBook *addressBook, int name, int num, int email, int contact_idx)
{
	// if maximum contact
	if (addressBook->contactCount >= MAX_CONTACTS)
	{
		printf("Address Book is full!\n");
		return;
	}
	if (validation_call(addressBook, name, num, email, contact_idx))
	{
		addressBook->contactCount++;
		printf("Contact stored successfully!\n");
	}
}
// store valid name, number, email
void store_valid(AddressBook *addressBook, int n, char *str, int contact_idx)
{
	int j = 0;
	while (str[j])
	{
		// 1 is for name
		if (n == 1)
			addressBook->contacts[contact_idx].name[j] = str[j];
		// 2 for phone number
		else if (n == 2)
			addressBook->contacts[contact_idx].phone[j] = str[j];
		// 3 for email
		else if (n == 3)
			addressBook->contacts[contact_idx].email[j] = str[j];
		j++;
	}
	if (n == 1)
		addressBook->contacts[contact_idx].name[j] = '\0';
	else if (n == 2)
		addressBook->contacts[contact_idx].phone[j] = '\0';
	else if (n == 3)
		addressBook->contacts[contact_idx].email[j] = '\0';
}

// duplication check
int is_unique(char str[], AddressBook *addressBook, int field, int contact_idx)
{

	for (int i = 0; i < addressBook->contactCount; i++)
	{
		// if check i = 2 and contact_idx 2, then skip check
		if (i == contact_idx)
			continue;
		else if (field == 1 && strcmp(addressBook->contacts[i].phone, str) == 0)
			return 1;
		else if (field == 2 && strcasecmp(addressBook->contacts[i].email, str) == 0)
			return 1;
	}
	return 0;
}

/* ================================================================ */

/*
 *
 * @SEARCH CONTACT
 *
 */
/*
 * printf found contacts
 */
void print_found_contact(int found_contact[], int *found_count, AddressBook *addressBook)
{
	if (*found_count)
	{
		printf("-----------------\n");
		*found_count == 1 ? printf("%d contact found\n", *found_count) : printf("%d contacts found\n", *found_count);
		printf("-----------------\n");
		for (int i = 0; i < addressBook->contactCount; i++)
		{
			// found_contact[] is a MAX_CONTACT size array with 0 initialized, if element is 1 then print
			if (found_contact[i])
			{
				printf("%d. %s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
			}
		}
		printf("-----------------------------------------------\n");
	}
	else
	{
		printf("-----------------\n");
		printf("No Contact found!\n");
		printf("-----------------\n");
	}
}

/*
 * SEARCH OPERATION
 */
int search(AddressBook *addressBook, int n, int *contact_idx)
{
	char str[50];
	if (n == 1)
		printf("Type Name: ");
	else if (n == 2)
		printf("Type Number: ");
	else if (n == 3)
		printf("Type Email: ");

	readLine(str, sizeof(str));

	int found_count = 0, j;
	int found_contact[MAX_CONTACTS] = {0};
	for (j = 0; j < addressBook->contactCount; j++)
	{
		int ret = -1;
		if (n == 1)
			ret = strcasecmp(addressBook->contacts[j].name, str);
		else if (n == 2)
			ret = strcasecmp(addressBook->contacts[j].phone, str);
		else if (n == 3)
			ret = strcasecmp(addressBook->contacts[j].email, str);

		if (ret == 0)
		{
			found_contact[j] = 1;
			found_count++;
			// printf("%d\n", found_count);
		}
	}
	if (found_count == 1 && contact_idx != NULL) //if only one contact found the pass the reference of contact index
	{
		for (int i = 0; i < addressBook->contactCount; i++)
		{
			if (found_contact[i])
			{
				*contact_idx = i; 
				break;
			}
		}
	}
	// print found contacts
	print_found_contact(found_contact, &found_count, addressBook);
	return found_count;
}

int searchContact(AddressBook *addressBook, int *contact_idx)
{
	int choice = 0, ret = 0;
	if (addressBook->contactCount == 0)
	{
		printf("\nNo contact has stored yet!\n");
		return ret;
	}
	do
	{
		printf("-----------------\n");
		printf("1. Search by name\n");
		printf("2. Search by contact\n");
		printf("3. Search by email\n");
		printf("4. Back\n");
		printf("-----------------\n");
		printf("Enter your choice: ");
		if (scanf("%d", &choice) != 1)
		{
			choice = 0;
		}
		while (getchar() != '\n'); // ignore extra characters
		printf("-----------------\n");
		switch (choice)
		{
		case 1:
		case 2:
		case 3:
			if (ret = search(addressBook, choice, contact_idx))
				return ret;
			break;
		case 4:
			printf("Back to the menu\n");
			break;
		default:
			printf("Invalid option! Try again!\n");
			break;
		}
	} while (choice != 4);
	return ret;
}
/* ======================================================== */
/* 
 *
 * EDIT CONTACT
 * 
 */
void single_contact_edit(AddressBook *addressBook, int *choice, int contact_idx)
{
	printf("-----------------\n");
	printf("1. Edit name\n");
	printf("2. Edit contact\n");
	printf("3. Edit email\n");
	printf("4. Back\n");
	printf("-----------------\n");
	printf("Enter your choice: ");
	if (scanf("%d", choice) != 1)
	{
		*choice = 0;
	}
	while (getchar() != '\n')
		;
	printf("-----------------\n");
	switch (*choice)
	{
	case 1:
		validation_call(addressBook, 1, 0, 0, contact_idx);
		break;
	case 2:
		validation_call(addressBook, 0, 1, 0, contact_idx);
		break;
	case 3:
		validation_call(addressBook, 0, 0, 1, contact_idx);
		// search(addressBook, choice);
		break;
	case 4:
		printf("Back to the menu\n");
		break;
	default:
		printf("Invalid option! Try again!\n");
		break;
	}
}
void editContact(AddressBook *addressBook)
{
	if (addressBook->contactCount == 0)
	{
		printf("\nNo contact has stored yet!\nCreate contact first!\n");
		return;
	}
	int choice = 0, contact_idx = 0;
	
	int ret = searchContact(addressBook, &contact_idx);
	if (ret == 0)
	{
		return;
	}
	do
	{
		if (ret == 1)
		// if only one contact is there then pass collected contact_idx
			single_contact_edit(addressBook, &choice, contact_idx);
		else if (ret > 1)
		{
			printf("Enter Index No: ");
			if (scanf("%d", &contact_idx) != 1 || contact_idx < 1)
			{
				printf("Wrong Index!!!\n");
				return;
			}
			single_contact_edit(addressBook, &choice, contact_idx - 1);
			return;
		}

	} while (choice != 4);
}

/*
 *
 * DELETE CONTACT
 *
 */

void single_contact_delete(AddressBook *addressBook, int contact_idx)
{
	for (int i = contact_idx; i < addressBook->contactCount - 1; i++)
	{
		// deleting indexed data by left shift
		strcpy(addressBook->contacts[i].name, addressBook->contacts[i + 1].name);
		strcpy(addressBook->contacts[i].email, addressBook->contacts[i + 1].email);
		strcpy(addressBook->contacts[i].phone, addressBook->contacts[i + 1].phone);
	}
	// deleting one last element after left shift
	addressBook->contactCount--;
}
// delete confirmation
void delete_confirmation(AddressBook *addressBook, int contact_idx)
{
	printf("Press Enter to Delete the Contact...\n");
	getchar();
	if (getchar() == '\n')
	{
		printf("Are You Sure? Type... Y/N\n");
		char ch = getchar();
		tolower(ch);
		if (ch == 'y')
		{
			// Delete contact
			// store index in deleted_index[]
			printf("Contact has Deleted Successfully\n");
			single_contact_delete(addressBook, contact_idx);
			return;
		}
		else
		{
			printf("Contact has not deleted!\n");
			return;
		}
	}
}
void deleteContact(AddressBook *addressBook)
{
	// if any data is not there
	if (addressBook->contactCount == 0)
	{
		printf("\nNo contact has stored yet!\nCreate contact first!\n");
		return;
	}
	int choice = 0, contact_idx = 0;
	int ret = searchContact(addressBook, &contact_idx);
	if (ret == 0)
	{
		printf("No match found!\n");
		return;
	}
	// if only one contact found then execute the below
	if (ret == 1)
	{
		printf("Press Enter to Delete the Contact...\n");
		delete_confirmation(addressBook, contact_idx);
	}

	// if more than one contact found the execute the below
	else if (ret > 1)
	{
		printf("Enter Index No: ");
		if (scanf("%d", &contact_idx) != 1 || contact_idx < 1 || contact_idx > addressBook->contactCount)
		{
			printf("Wrong Index!!!\n");
			return;
		}
		delete_confirmation(addressBook, contact_idx - 1);
	}
}

/* =============================================================== */

/*Read line using getchar()*/
void readLine(char *str, int size)
{
	int i = 0;
	char ch;
	while (((ch = getchar()) != '\n') && (ch != EOF))
	{
		if (ch == ' ' && (i == 0 || str[i - 1] == ' '))
			continue;
		if (i < size - 1)
			str[i++] = ch;
	}
	if (i > 0 && str[i - 1] == ' ')
		i--;
	str[i] = '\0';
}
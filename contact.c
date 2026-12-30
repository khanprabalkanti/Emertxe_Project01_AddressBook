#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>

void listContacts(AddressBook *addressBook, int sortCriteria)
{
	// Sort contacts based on the chosen criteria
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

void createContact(AddressBook *addressBook)
{
	int contact_index = addressBook->contactCount;
	/*
	 * NAME VALIDATION
	 */
	{
		int attempts = 2;
		char temp_str[50];
		do
		{
			printf("Enter Name: ");
			// scanf(" %49[^\n]", temp_str);
			readLine(temp_str, sizeof(temp_str));
			int i = 0, valid = 0;
			while (temp_str[i])
			{
				/*!isalpha(temp_str[i]) == ((temp_str[i] < 'a' || temp_str[i] > 'z') && (temp_str[i] < 'A' || temp_str[i] > 'Z'))*/
				if (!isalpha(temp_str[i]) && (temp_str[i] != '_') && (temp_str[i] != ' '))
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
			else
				break;

		} while (attempts-- != 0);
		// 	if Maximum attempts reached this will terminate the program with return;
		if (attempts < 0)
			return;

		int j = 0, k = 0;
		// 	remove initial spaces and underscore
		while (temp_str[j])
		{
			if (isalpha(temp_str[j]))
				break;
			j++;
		}

		// if maximum contact
		if (addressBook->contactCount >= MAX_CONTACTS)
		{
			printf("Address Book is full!\n");
			return;
		}
		// 	store if first char is alphabet
		while (temp_str[j])
		{
			addressBook->contacts[contact_index].name[k++] = temp_str[j++];
		}
		addressBook->contacts[contact_index].name[k] = '\0';
		printf("%s\n", addressBook->contacts[addressBook->contactCount].name);
	}

	/*
	 * NUMBER VALIDATION
	 */
	{
		int attempts = 4;
		char temp_num[20];
		do
		{
			printf("Enter Contact Number: ");
			// scanf(" %19[^\n]", temp_num);
			readLine(temp_num, sizeof(temp_num));
			int i = 0, valid = 0;

			// Validate number
			while (temp_num[i])
			{
				if (!isdigit(temp_num[i]))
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
			else if (i < 10)
			{
				printf("Contact Number contains atleast 10 Digits!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			else if (temp_num[0] < '6' || temp_num[0] > '9')
			{
				printf("Not a valid Number!\nValid Number should start with 6 to 9 digit\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}

			// duplicate number check
			int duplicate = 0;
			int len = strlen(temp_num);
			for (int i = 0; i < addressBook->contactCount; i++)
			{
				int is_unique = 0;
				for (int j = 0; j < len; j++)
				{
					if (addressBook->contacts[i].phone[j] == temp_num[j])
					{
						is_unique++;
					}
				}
				if (is_unique == strlen(addressBook->contacts[i].phone))
				{
					duplicate = 1;
					break;
				}
			}
			if (duplicate)
			{
				printf("\n---------------------\n");
				printf("Duplicate number found!\nNumber should be unique!\n");
				printf("---------------------\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				printf("---------------------\n");
				continue;
			}

			break; // If all validation correct break the loop

		} while (attempts-- != 0);
		// If maximum attempts reached then return to main menu
		if (attempts < 0)
			return;

		int j = 0;
		while (temp_num[j])
		{
			addressBook->contacts[contact_index].phone[j] = temp_num[j];
			j++;
		}
		addressBook->contacts[contact_index].phone[j] = '\0';
		printf("%s\n", addressBook->contacts[addressBook->contactCount].phone);
	}

	/*
	 * EMAIL VALIDATION
	 */
	{
		int attempts = 4;
		char temp_email[50];

		do
		{
			printf("Enter Email-ID: ");
			readLine(temp_email, sizeof(temp_email));

			// Validate email
			int i = 0, valid = 0;
			while (temp_email[i])
			{
				if (!isalnum(temp_email[i]) && (temp_email[i] != '.') && (temp_email[i] != '@'))
				{
					valid = 1;
					break;
				}
				i++;
			}
			// if user inputs other characters instead alpha numeric, dot(.) and '@', reattempt
			if (valid)
			{
				printf("'%c' is not allowed!\n", temp_email[i]);
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			// if user inputs less the 3 character, reattempt
			else if (i < 3)
			{
				printf("Name contains atleast 3 characters!\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* if user inputs dot(.) and '@' at the last of the email, reattempt */
			if ((temp_email[i - 1] == '.') || temp_email[i - 1] == '@')
			{
				printf("'%c' can not be appeared at the last!\n", temp_email[i]);
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}
			/* count dot(.) and '@'*/
			i = 0;
			int count_dot = 0, last_idx_dot;
			int count_at = 0, last_idx_at;
			while (temp_email[i])
			{
				if (temp_email[i] == '.')
				{
					count_dot++;
					last_idx_dot = i;
				}
				else if (temp_email[i] == '@')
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
			if (last_idx_at + 1 == last_idx_dot)
			{
				printf("Dot(.) can not be appeared just after the '@'!\nType like - @gmail.com\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				continue;
			}

			// duplicate email check
			int duplicate = 0;
			int len = strlen(temp_email);
			for (int i = 0; i < addressBook->contactCount; i++)
			{
				int is_unique = 0;
				for (int j = 0; j < len; j++)
				{
					if (addressBook->contacts[i].email[j] == temp_email[j])
					{
						is_unique++;
					}
				}
				if (is_unique == strlen(addressBook->contacts[i].email))
				{
					duplicate = 1;
					break;
				}
			}
			if (duplicate)
			{
				printf("\n---------------------\n");
				printf("Duplicate email found!\nEmail should be unique!\n");
				printf("----------------------\n");
				attempts ? printf("Attempts remaining %d\n", attempts) : printf("Maximum attempts reached!\n");
				printf("----------------------\n");
				continue;
			}

			break; // if all validations are correct then break the look and go ahead for the next step

		} while (attempts-- != 0);

		// if all attempts reached, terminate the program, go to the main menu
		if (attempts < 0)
			return;

		int i = 0;
		while (temp_email[i])
		{
			addressBook->contacts[contact_index].email[i] = temp_email[i];
			i++;
		}
		addressBook->contacts[contact_index].email[i] = '\0';
		printf("%s\n", addressBook->contacts[contact_index].email);
	}
	contact_index++;
	addressBook->contactCount = contact_index;
}

/*
 *
 * @SEARCH CONTACT
 *
 */
/*
 * printf found contacts
 */
void print_found_contact(int found_contact[], int found_count, AddressBook *addressBook)
{
	if (found_count)
	{
		printf("-----------------\n");
		found_count == 1 ? printf("%d contact found\n", found_count) : printf("%d contacts found\n", found_count);
		printf("-----------------\n");
		for (int i = 0; i < addressBook->contactCount; i++)
		{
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
void search(AddressBook *addressBook, int n)
{
	char str[50];
	printf("Type: ");
	readLine(str, sizeof(str));
	int found_count = 0;
	int found_contact[MAX_CONTACTS] = {0};
	for (int j = 0; j < addressBook->contactCount; j++)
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
	print_found_contact(found_contact, found_count, addressBook);
}

void searchContact(AddressBook *addressBook)
{
	int choice = 0;
	if (addressBook->contactCount == 0)
	{
		printf("\nNo contact has stored yet!\n");
		return;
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
		while (getchar() != '\n')
			;
		printf("-----------------\n");
		switch (choice)
		{
		case 1:
		case 2:
		case 3:
			search(addressBook, choice);
			break;
		case 4:
			printf("Back to the menu\n");
			break;
		default:
			printf("Invalid option! Try again!\n");
			break;
		}
	} while (choice != 4);
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
}

/*Read line using getchar()*/
void readLine(char *str, int size)
{
	int i = 0;
	char ch;
	while (((ch = getchar()) != '\n') && (ch != EOF))
	{
		if ((i < size - 1) && ch == ' ' && str[i - 1] == ' ')
			continue;
		str[i++] = ch;
	}
	str[i] = '\0';
}
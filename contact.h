#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct
{
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct
{
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook, int name, int num, int email, int contact_idx);
int search(AddressBook *addressBook, int n, int *contact_idx);
int searchContact(AddressBook *addressBook, int *contact_idx);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);

// Read line using getchar()
void readLine(char *str, int size);
void print_found_contact(int found_contact[], int *found_count, AddressBook *addressBook);
int search(AddressBook *addressBook, int n, int *contact_idx);
int is_unique(char str[], AddressBook *addressBook, int field, int contact_idx);
int validate(AddressBook *addressBook, int attempts, char *str, int size, int n, int contact_idx);
void store_valid(AddressBook *addressBook, int n, char *str, int contact_idx);
void single_contact_edit(AddressBook *addressBook, int *choice, int contact_idx);
int validation_call(AddressBook *addressBook, int name, int num, int email, int contact_idx);
void single_contact_dedelete(AddressBook *addressBook, int contact_idx);

#endif

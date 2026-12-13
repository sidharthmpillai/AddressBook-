// void populateAddressBook(AddressBook* addressBook);

int validate_name(char name[]);

int validate_phone(char phone[]);

int validate_email(char email[]);

int is_duplicate_phn(AddressBook *addressBook, char tphone[]);

int is_duplicate_em(AddressBook *addressBook, char temail[]);

void sort_contact(AddressBook *addressBook,int choice);

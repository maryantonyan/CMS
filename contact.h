#pragma once

#include <stdbool.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 15
#define MAX_EMAIL_LEN 50
#define MAX_NOTES_LEN 100
#define MAX_LINE_LENGTH 256
#define MAX_FILE_NAME_LEN 100

typedef struct {
	char name[MAX_NAME_LEN];
	char phone[MAX_PHONE_LEN];
	char email[MAX_EMAIL_LEN];
	char notes[MAX_NOTES_LEN];
} Contact;

Contact *addContact(Contact *, int *);
Contact *removeContact(Contact *, int *, const int);
int searchContactByName(const Contact *, const int);
int searchContactByPhone(const Contact *, const int);
void updateContact(Contact *, const int, const int);
void showContact(const Contact *);
void listContacts(const Contact *, const int);
void saveToFile(const Contact *, const int);
bool loadFromFile(Contact **, int *);

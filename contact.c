#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "contact.h"
#include "utils.h"

#define MIN_CAP 5
#define LABEL_LEN 7

static int capacity = MIN_CAP;

static int searchContactByPhoneCore(const Contact *list, const int size, char phone[MAX_PHONE_LEN]);
static Contact* addContactCore(Contact* list, int* size,
    char name[], char phone[], char email[], char notes[]);

/**
* Adds a contact to the list from user input
* @param list: array of contacts
* @param size: number of registered contacts, will be affected along with adding a contact
*/
Contact *addContact(Contact *list, int *size) {
    char name[MAX_NAME_LEN] = { 0 };
    char phone[MAX_PHONE_LEN] = { 0 };
	char email[MAX_EMAIL_LEN] = { 0 };
	char notes[MAX_NOTES_LEN] = { 0 };

    printf("********** Adding a contact **********\n");
    getValidString(name, MAX_NAME_LEN, "Enter contact name: ", 0);
    getValidString(phone, MAX_PHONE_LEN, "Enter contact phone: ", 0);
    getValidString(email, MAX_EMAIL_LEN, "Enter contact email: ", 0);
    getValidString(notes, MAX_NOTES_LEN, "Enter notes: ", 1);

    if (*size != 0 && searchContactByPhoneCore(list, *size, phone) != -1) {
        printf("! Contact already exists !\n\n");
        return list;
    }

    list = addContactCore(list, size, name, phone, email, notes);
    return list;
}

/**
* Remove the current contact from the list
* @param list: array of contacts
* @param size: number of registered contacts, will be affected along with removing a contact
* @param index: index of the contact to remove
*/
Contact *removeContact(Contact *list, int *size, const int index) {
    Contact *temp = NULL;
    if (*size == 0) {
        printf("! Empty list. Nothing to remove\n\n");
        return list;
    }

    if (index < 0 || index >= *size) {
        printf("! Invalid contact identifier\n\n");
        return list;
    }

    printf("********** Removing a contact **********\n");
    showContact(&list[index]);

    // Shift the remaining list to left
    for (int i = index; i < *size - 1; ++i) {
        strcpy(list[i].name, list[i + 1].name);
        strcpy(list[i].phone, list[i + 1].phone);
        strcpy(list[i].email, list[i + 1].email);
        strcpy(list[i].notes, list[i + 1].notes);
    }
    --(*size);

    // reduce the capacity when removing a contact if only half of the capacity is used
    if (size > 0 &&
        *size <= capacity / 2 &&
        capacity > MIN_CAP) {
        temp = (Contact *)realloc(list, (capacity / 2) * sizeof(Contact));;
        if (temp == NULL) {
            printf("Memory allocation failed.\n");
            exit(1);
        }
        list = temp;
        capacity /= 2;
    }
    if (size == 0) {
        free(list);
        list = NULL;
    }
    return list;
}

/**
* Search for a contact by name
* @param list: array of contacts
* @param size: number of registered contacts
* @param name: contact name string
* @return index of the contact matching the name, -1 if not found
*/
int searchContactByName(const Contact *list, const int size) {
    char name[MAX_NAME_LEN] = { 0 };
    if (size == 0) {
        printf("! Empty contact list. Nothing to search on !\n\n");
        return -1;
    }

    getValidString(name, MAX_NAME_LEN, "Enter contact name: ", 0);
    for (int i = 0; i < size; ++i) {
        if (cstricmp(list[i].name, name) == 0) {
            return i;
        }
    }
    printf("\n! Contact not found !\n\n");
    return -1;
}

/**
* Search for a contact by phone number
* @param list: array of contacts
* @param size: number of registered contacts
* @param phone: phone number string
* @return index of the contact matching the phone, , -1 if not found
*/
int searchContactByPhone(const Contact *list, const int size) {
    char phone[MAX_PHONE_LEN] = { 0 };
    int index = 0;
    if (size == 0) {
        printf("! Empty contact list. Nothing to search on !\n\n");
        return -1;
    }
    getValidString(phone, MAX_PHONE_LEN, "Enter contact phone: ", 0);
    index = searchContactByPhoneCore(list, size, phone);
    if (index == -1) {
        printf("\n! Contact not found !\n\n");
    }
    return index;
}

/**
* Update the information of the current contact
* @param list: array of contacts
* @param size: number of registered contacts
* @param index: index of the contact to update
*/
void updateContact(Contact *list, const int size, const int index) {
    char name[MAX_NAME_LEN] = { 0 };
    char phone[MAX_PHONE_LEN] = { 0 };
    char email[MAX_EMAIL_LEN] = { 0 };
    char notes[MAX_NOTES_LEN] = { 0 };

    printf("\n\n>>> Stored information for selected contact:\n");
    showContact(&list[index]);

    printf("\n====================================================\n\n");
    printf("********** Updating the contact info **********\n");

    getValidString(name, MAX_NAME_LEN, "Enter new name (Press Enter to skip): ", 1);
    if (strlen(name) != 0) {
        strcpy(list[index].name, name);
    }

    getValidString(phone, MAX_PHONE_LEN, "Enter new phone (Press Enter to skip): ", 1);
    if (strlen(phone) != 0) {
        strcpy(list[index].phone, phone);
    }

    getValidString(email, MAX_EMAIL_LEN, "Enter new email (Press Enter to skip): ", 1);
    if (strlen(email) != 0) {
        strcpy(list[index].email, email);
    }

    getValidString(notes, MAX_NOTES_LEN, "Enter notes (Press Enter to skip): ", 1);
    if (strlen(notes) != 0) {
        strcpy(list[index].notes, notes);
    }

    printf("\n\n>>> Updated information:\n");
    showContact(&list[index]);
}

/**
* Show the contact information
* @param contact: structure containing the information
*/
void showContact(const Contact *contact) {
    printf("Name:\t%s\n", contact->name);
    printf("Phone:\t%s\n", contact->phone);
    printf("Email:\t%s\n", contact->email);
    printf("Notes:\t%s\n\n", contact->notes);
}

/**
* Show the information of all the contacts in the list
* @param list: array of contacts
* @param size: number of registered contacts
*/
void listContacts(const Contact *list, const int size) {
    if (size == 0) {
        printf("( Empty contact list )\n\n");
        return;
    }

    for (int i = 0; i < size; ++i) {
        printf("======== Contact N %d ========\n", i + 1);
        showContact(&list[i]);
    }
}

/**
* Store the contact list in the file
* @param list: array of contacts
* @param size: number of registered contacts
*/
void saveToFile(const Contact *list, const int size) {
    char fileName[MAX_FILE_NAME_LEN] = { 0 };
    FILE *fp = NULL;

    getValidString(fileName, MAX_FILE_NAME_LEN, "Enter file name to store the contacts: ", 0);
    if (strlen(fileName) == 0) {
        return;
    }

    fp = fopen(fileName, "w");
    if (fp == NULL) {
        perror("Error opening file\n");
        return;
    }

    for (int i = 0; i < size; ++i) {
        fprintf(fp, "Name:  %s\n",  list[i].name);
        fprintf(fp, "Phone: %s\n", list[i].phone);
        fprintf(fp, "Email: %s\n", list[i].email);
        fprintf(fp, "Notes: %s\n", list[i].notes);
        fprintf(fp, "-----------------------\n");
    }
    fclose(fp);
    printf("\n! Contacts saved to file !\n\n");
}

/**
* Load the contacts from a file
* @param list: pointer to the array of contacts
* @param size: number of registered contacts, will be affected during the process
* @return 1 if the upload was successful, 0 otherwise
*/
bool loadFromFile(Contact **list, int *size) {
    char fileName[MAX_FILE_NAME_LEN] = { 0 };
    char line[MAX_LINE_LENGTH] = { 0 };
    char name[MAX_NAME_LEN] = { 0 };
    char phone[MAX_PHONE_LEN] = { 0 };
    char email[MAX_EMAIL_LEN] = { 0 };
    char notes[MAX_NOTES_LEN] = { 0 };
    FILE* fp = NULL;

    getValidString(fileName, MAX_FILE_NAME_LEN, "Enter file name to load the contacts from: ", 0);
    if (strlen(fileName) == 0) {
        return 0;
    }

    fp = fopen(fileName, "r");
    if (fp == NULL) {
        perror("Error opening file\n");
        return 0;
    }

    *size = 0;
    free(*list);
    *list = NULL;

    while (fgets(line, sizeof(line), fp)) {
        // Remove newline
        line[strcspn(line, "\n")] = '\0';
        if (strncmp(line, "Name:  ", LABEL_LEN) == 0) {
            strncpy(name, line + LABEL_LEN, MAX_NAME_LEN);
        }
        else if (strncmp(line, "Phone: ", LABEL_LEN) == 0) {
            strncpy(phone, line + LABEL_LEN, MAX_PHONE_LEN);
        }
        else if (strncmp(line, "Email: ", LABEL_LEN) == 0) {
            strncpy(email, line + LABEL_LEN, MAX_EMAIL_LEN);
        }
        else if (strncmp(line, "Notes: ", LABEL_LEN) == 0) {
            strncpy(notes, line + LABEL_LEN, MAX_NOTES_LEN);
        }
        else if (strncmp(line, "-------", LABEL_LEN) == 0) {
            // End of the record, add the contact to the list
            *list = addContactCore(*list, size, name, phone, email, notes);
        }
    }

    fclose(fp);
    printf("\n! %d contacts loaded from file !\n\n", *size);
    return 1;
}


static int searchContactByPhoneCore(const Contact* list, const int size, char phone[MAX_PHONE_LEN]) {
    for (int i = 0; i < size; ++i) {
        if (strcmp(list[i].phone, phone) == 0) {
            return i;
        }
    }
    return -1;
}

static Contact *addContactCore(Contact *list, int *size,
                               char name[], char phone[], char email[], char notes[]) {
    Contact *temp = NULL;
    int memsize = capacity;
    if (*size == capacity) {
        // double the capacity when adding a contact if max capacity reached
        memsize = 2 * capacity;
    }

    if (list == NULL || *size == capacity) {
        temp = (Contact *)realloc(list, memsize * sizeof(Contact));
        if (temp == NULL) {
            printf("Memory allocation failed.\n");
            exit(1);
        }
        list = temp;
        capacity = memsize;
    }

    memset(&list[*size], 0, (size_t)(capacity - *size) * sizeof(Contact));
    strcpy(list[*size].name, name);
    strcpy(list[*size].phone, phone);
    strcpy(list[*size].email, email);
    strcpy(list[*size].notes, notes);

    printf("\nThe following contact was added to the list:\n");
    showContact(&list[*size]);

    ++(*size);
    return list;
}
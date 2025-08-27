#include <stdio.h>
#include <stdlib.h>

#include "contact.h"
#include "utils.h"

int main() {
    Contact *list = NULL;
    int size = 0;
    int choice = 0;

    do {
        displayMenu();
        choice = getValidChoice();
        switch (choice) {
            case 1:
                /* Add contact */
                list = addContact(list, &size);
                break;
            case 2: {
                /* Remove contact */
                int index = 0;
                listContacts(list, size);
                if (size > 0) {
                    index = getValidIndex(size);
                    list = removeContact(list, &size, index - 1);
                }
                break;
            }
            case 3: {
                /* Search contact by name */
                int index = 0;
                index = searchContactByName(list, size);
                if (index != -1 && list) {
                    printf("\n====== Contact info ======\n");
                    showContact(&(list[index]));
                }
                break;
            }
            case 4: {
                /* Search contact by phone */
                int index = 0;
                index = searchContactByPhone(list, size);
                if (index != -1 && list) {
                    printf("====== Contact info ======\n");
                    showContact(&list[index]);
                }
                break;
            }
            case 5: {
                /* Update contact info */
                int index = 0;
                index = searchContactByPhone(list, size);
                if (index != -1) {
                    updateContact(list, size, index);
                }
                break;
            }
            case 6: {
                /* List contacts */
                listContacts(list, size);
                break;
            }
            case 7: {
                /* Save contact list to a file */
                saveToFile(list, size);
                break;
            }
            case 8: {
                /* Load contacts from a file */
                if (loadFromFile(&list, &size)) {
                    printf("\nThe uploaded contacts:\n");
                    listContacts(list, size);
                }
                else {
                    printf("\n! Upload from file failed !\n");
                }
                break;
            }
            case 9: {
                free(list);
                list = NULL;
                printf("Exiting...\n");
                return 0;
            }
        }
    } while (1);

    free(list);
    list = NULL;
    return 0;
}

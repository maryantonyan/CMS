#include <stdio.h>
#include <ctype.h>
#include "utils.h"
#include <string.h>

/**
 * Get valid string in the provided buffer with a given prompt message
 * @param str: input buffer
 * @param maxSize: buffer max size
 * @param prompt: message to be printed before user input
 * @param allowEmpty: parameter indicating whether empty strings are allowed or not
 */
void getValidString(char str[], const int maxSize, const char prompt[], bool allowEmpty) {
	while (1) {
		printf("%s", prompt);
		if (fgets(str, maxSize, stdin) != NULL) {
			// Remove trailing newline
			str[strcspn(str, "\n")] = '\0';

			if (strlen(str) != 0) {
				return;
			}

			if (allowEmpty) {
				return;
			}
			printf("Input cannot be empty. Try again.\n");
		}
	}
}

/**
 * Displays the options the user can choose to moderate the list of students
 */
void displayMenu() {
	static const char entries[MENU_SIZE][MAX_ITEM_LENGTH] = {
		"Add Contact", "Delete Contact", "Search by Name", "Search by Phone",
		"Update Contact", "List", "Save to File", "Load from File", "Exit"
	};

	printf("Select an action to take on contacts list:\n");
	for (int i = 0; i < MENU_SIZE; ++i) {
		printf("%d. %s\n", i + 1, entries[i]);
	}
}

/**
 * Gets the choice of listed options from user input
 */
int getValidChoice() {
	char line[100] = { 0 };
	int option = 0;

	while (1) {
		printf("Enter your choice: ");
		if (fgets(line, sizeof(line), stdin)) {
			// Remove newline
			line[strcspn(line, "\n")] = '\0';

			// Try to parse integer
			if (sscanf(line, "%d", &option) == 1 &&
				option >= 1 && option <= MENU_SIZE) {
				return option;
			}
		}
		printf("Invalid input! Please enter a valid number.\n");
	}
}

/**
 * Gets a valid index of contact from user input
 * @param size: contact list size
 * #return index from user input
 */
int getValidIndex(const int size) {
	char line[100] = { 0 };
	int index = 0;

	while (1) {
		printf("Enter contact index: ");
		if (fgets(line, sizeof(line), stdin)) {
			// Remove newline
			line[strcspn(line, "\n")] = '\0';

			// Try to parse input as integer
			if (sscanf(line, "%d", &index) == 1 && index >= 1 && index <= size) {
				return index;
			}
		}
		printf("Invalid input! Please enter a valid index.\n");
	}
}

/**
* Custom case-insensitive string comparison function
* @param s1, s2: input string to compare
* @return the difference of ASCII values of the first non-matching characters
* | Return Value | Meaning                                        |
  | ------------ | ---------------------------------------------- |
  | `< 0`        | `s1` is *less than* `s2` (case-insensitive)    |
  | `== 0`       | `s1` is *equal to* `s2` (case-insensitive)     |
  | `> 0`        | `s1` is *greater than* `s2` (case-insensitive) |
*/
int cstricmp(const char *s1, const char *s2) {
	while (*s1 && *s2) {
		char c1 = tolower((unsigned char)*s1);
		char c2 = tolower((unsigned char)*s2);
		if (c1 != c2) return (c1 - c2);
		s1++;
		s2++;
	}
	return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}
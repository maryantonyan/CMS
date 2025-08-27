#pragma once

#define MENU_SIZE 9
#define MAX_ITEM_LENGTH 20

void displayMenu();
void getValidString(char[], const int, const char[], bool);
int getValidChoice();
int getValidIndex(const int);
int cstricmp(const char *, const char *);


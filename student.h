#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>


typedef struct Student {
    int id;
    char name[50];
    float marks;
    struct Student *next;
} Student;

// --- Global Variable Declaration ---
extern Student *head;

// --- Functions ---
void insertRecord();
void displayRecords();
void searchRecord();
void deleteRecord();
void sortRecords();
void updateRecord();
void saveToFile();
void loadFromFile();

#endif

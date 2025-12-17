

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

// --- Global Variable Definition ---

Student *head = NULL;

// Insert Student Record
void insertRecord() {
    Student *newNode = (Student*) malloc(sizeof(Student));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\n--- Add New Student ---\n");
    printf("Enter Student ID: ");
    scanf("%d", &newNode->id);
    printf("Enter Name (one word): ");
    scanf("%s", newNode->name);
    printf("Enter Marks: ");
    scanf("%f", &newNode->marks);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Student *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    printf("Student added successfully!\n");
}

// --- Function 2: Display All Records ---
void displayRecords() {
    if (head == NULL) {
        printf("\nNo records found in the list.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s\n", "ID", "Name", "Marks");
    printf("----------------------------------------\n");

    Student *temp = head;
    while (temp != NULL) {
        printf("%-10d %-20s %-10.2f\n", temp->id, temp->name, temp->marks);
        temp = temp->next;
    }
    printf("----------------------------------------\n");
}

// Search Student Record
    void searchRecord() {
    int searchId;
    Student *temp = head;
    int found = 0;

    printf("\nEnter Student ID to Search: ");
    scanf("%d", &searchId);

    while (temp != NULL) {
        if (temp->id == searchId) {
            printf("\n--- Record Found ---\n");
            printf("ID: %d\nName: %s\nMarks: %.2f\n", temp->id, temp->name, temp->marks);
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (found == 0) {
        printf("\n[!] Student with ID %d not found.\n", searchId);
    }
    }

//Delete Student record

void deleteRecord() {
    int deleteId;
    printf("\nEnter Student ID to Delete: ");
    scanf("%d", &deleteId);

    if (head == NULL) {
        printf("\nList is empty.\n");
        return;
    }

    Student *temp = head;
    Student *prev = NULL;

    // Case 1: Deleting the Head Node
    if (temp != NULL && temp->id == deleteId) {
        head = temp->next;
        free(temp);
        printf("\nRecord deleted successfully!\n");
        return;
    }

    // Case 2: Search for the node
    while (temp != NULL && temp->id != deleteId) {
        prev = temp;
        temp = temp->next;
    }

    // If not found
    if (temp == NULL) {
        printf("\n[!] Student with ID %d not found.\n", deleteId);
        return;
    }

    // Unlink and free
    prev->next = temp->next;
    free(temp);
    printf("\nRecord deleted successfully!\n");
}

// Sort Records
void sortRecords() {
    if (head == NULL || head->next == NULL) {
        printf("\nNot enough records to sort.\n");
        return;
    }

    int swapped;
    Student *ptr1;
    Student *lptr = NULL;

    // Bubble Sort Logic on Linked List
    do {
        swapped = 0;
        ptr1 = head;

        while (ptr1->next != lptr) {
            // Check Descending Order
            if (ptr1->marks < ptr1->next->marks) {
                // Swap Data
                int tempId = ptr1->id;
                char tempName[50];
                strcpy(tempName, ptr1->name);
                float tempMarks = ptr1->marks;

                ptr1->id = ptr1->next->id;
                strcpy(ptr1->name, ptr1->next->name);
                ptr1->marks = ptr1->next->marks;

                ptr1->next->id = tempId;
                strcpy(ptr1->next->name, tempName);
                ptr1->next->marks = tempMarks;

                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("\nRecords sorted by Marks (Highest to Lowest).\n");
    displayRecords();
}

// Update Student Info
void updateRecord() {
    int updateId;
    printf("\nEnter ID to update: ");
    scanf("%d", &updateId);

    Student *temp = head;
    while (temp != NULL) {
        if (temp->id == updateId) {
            printf("Record Found. Enter New Details:\n");
            printf("Enter New Name: ");
            scanf("%s", temp->name);
            printf("Enter New Marks: ");
            scanf("%f", &temp->marks);
            printf("\nRecord updated successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("\n[!] Student with ID %d not found.\n", updateId);
}

void saveToFile() {
    FILE *fp = fopen("students.txt", "w"); // Open for writing (overwrites previous)
    if (fp == NULL) {
        printf("\nError opening file for writing!\n");
        return;
    }

    Student *temp = head;
    while (temp != NULL) {
        // Write ID, Name, Marks to file
        fprintf(fp, "%d %s %.2f\n", temp->id, temp->name, temp->marks);
        temp = temp->next;
    }

    fclose(fp);
    printf("\nData saved to 'students.txt' successfully.\n");
}

//Load Records from File
void loadFromFile() {
    FILE *fp = fopen("students.txt", "r"); // Open for reading
    if (fp == NULL) {
        printf("\nNo previous data found (students.txt missing).\n");
        return;
    }

    int id;
    char name[50];
    float marks;

    // Read file until End Of File (EOF)
    while (fscanf(fp, "%d %s %f", &id, name, &marks) != EOF) {
        // Create new node
        Student *newNode = (Student*) malloc(sizeof(Student));
        newNode->id = id;
        strcpy(newNode->name, name);
        newNode->marks = marks;
        newNode->next = NULL;

        // Insert at end logic (Reusing logic for simplicity)
        if (head == NULL) {
            head = newNode;
        } else {
            Student *temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }

    fclose(fp);
    printf("\nPrevious data loaded successfully.\n");
}



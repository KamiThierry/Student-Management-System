#include <stdio.h>
#include <stdlib.h>
#include "student.h"

int main() {
    int choice;

    // 1. Load data immediately when program starts
    loadFromFile();

    while (1) {
        printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
        printf("1. Add Record\n");
        printf("2. Display Records\n");
        printf("3. Search by ID\n");
        printf("4. Delete by ID\n");
        printf("5. Sort by Marks (Desc)\n");
        printf("6. Update Record\n");
        printf("7. Save Data to File (Manual Save)\n"); // Optional option
        printf("0. Save & Exit\n"); // Changed from just "Exit"
        printf("---------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insertRecord(); break;
            case 2: displayRecords(); break;
            case 3: searchRecord(); break;
            case 4: deleteRecord(); break;
            case 5: sortRecords(); break;
            case 6: updateRecord(); break;
            case 7: saveToFile(); break; // Allow manual saving
            case 0:
                // 2. Save data before exiting
                saveToFile();
                // Free memory loop (good practice)
                Student *temp = head;
                while(head != NULL) {
                    temp = head;
                    head = head->next;
                    free(temp);
                }
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

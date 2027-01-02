// Daily Notes - a simple notes app in C
#include <stdio.h>

int main() {
    int choice;
    int count;
    char note[200];
    char line[200];
    FILE *file;

    while (1) {
        // Show the menu
        printf("\n--- Daily Notes ---\n");
        printf("1. Add note\n");
        printf("2. View notes\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        // If the user types a letter, scanf cannot read a number
        if (scanf("%d", &choice) != 1) {
            printf("Please enter 1, 2 or 3.\n");
            while (getchar() != '\n') {
                // Clear the wrong input
            }
            continue;
        }
        getchar(); // Clear the Enter key left by scanf

        if (choice == 1) {
            // Read one note from the user
            printf("Write your note: ");
            fgets(note, 200, stdin);

            // Do not save an empty note
            if (note[0] == '\n') {
                printf("Note is empty, nothing saved.\n");
                continue;
            }

            // Open notes.txt to add the note at the end
            file = fopen("notes.txt", "a");
            if (file == NULL) {
                printf("Could not open the file.\n");
                continue;
            }
            fprintf(file, "%s", note);
            fclose(file);
            printf("Note saved.\n");
        } else if (choice == 2) {
            // Open notes.txt to read the saved notes
            file = fopen("notes.txt", "r");
            if (file == NULL) {
                printf("No notes yet.\n");
                continue;
            }
            printf("\nYour notes:\n");
            count = 1;
            while (fgets(line, 200, file) != NULL) {
                printf("%d. %s", count, line);
                count++;
            }
            // The file can exist but still have no notes in it
            if (count == 1) {
                printf("No notes yet.\n");
            }
            fclose(file);
        } else if (choice == 3) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Please enter 1, 2 or 3.\n");
        }
    }

    return 0;
}

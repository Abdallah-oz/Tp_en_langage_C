
#include <stdio.h>
#include <stdlib.h>
#include "library_triplet.h"
#include "library_quad.h"
#include "library_indirect.h"

void displayMenu() {
    printf("\n=== Simple Menu ===\n");
    printf("1. Read .txt file\n");
    printf("2. Produce the three types of representation\n");
    printf("3. Display the three types of representation\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    int choice;
    int file_loaded = 0;
    int representations_done = 0;

    FILE *file = NULL;
    char fichier[100];
    char ins[100];

    Pointer_quad Q = NULL;
    PTriplet P = NULL;
    Pointer_indi Z = NULL;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the name of the file you want to read (e.g. exp1.txt): ");
                scanf("%s", fichier);

                file = fopen(fichier, "r");
                if (file == NULL) {
                    printf("Error opening the file.\n");
                } else {
                    printf("File '%s' loaded successfully.\n", fichier);
                    file_loaded = 1;
                    representations_done = 0; // Reset
                }
                break;

            case 2:
                if (!file_loaded) {
                    printf(" You must load a file first (Option 1).\n");
                    break;
                }


                // Quadruple
                rewind(file);
                Create_Quad(&Q, ins, file);

                // Triplet
                rewind(file);
                Collect_Results(file);
                Create_Triplet_With_Pointers(&P, file);

                // Indirect Triplet
                rewind(file);
                Collect_Results_indi(file);
                Create_indi_With_Pointers(&Z, file);

                printf(" Representations created successfully.\n");
                representations_done = 1;
                break;

            case 3:
                if (!representations_done) {
                    printf(" You must create the representations first (Option 2).\n");
                    break;
                }

                // Quadruple
                printf("Quadruple representation:\n");
                Display_list_quad(Q);
                printf("--------------------------------------------------------------------\n");

                // Triplet
                printf("Triplet representation:\n");
                Display_list_triplet(P);
                printf("--------------------------------------------------------------------\n");

                // Indirect Triplet
                printf("Indirect Triplet representation:\n");
                printf("Triplet version:\n");
                Display_list_before(Z);
                printf("*****************************************\n");

                printf("Table of references:\n");
                Display_table_of_refs(IndirectTripletTable, Create_Indirect_Triplet_Table(Z));
                printf("*****************************************\n");

                printf("Final indirect triplet representation:\n");
                Display_list_with_indirect_refs(Z, IndirectTripletTable, 10);
                printf("*****************************************\n");
                break;

            case 4:
                if (file != NULL) fclose(file);
                printf("Exiting program. Goodbye!\n");




                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}





















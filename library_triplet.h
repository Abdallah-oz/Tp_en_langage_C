#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifndef TRIPLETBIB_H
#define TRIPLETBIB_H
#define MAX_RESULTS 100

static char result_table[MAX_RESULTS][20]; // our static table to save the results like : t1 , t2, t0
static int result_count = 0;
// arguments definition (char or pointer)
typedef union {
    char* literal;         // For 4, x
    struct Triplet* ref;   // For t0, t1
} Operand;

// the node structure :

typedef struct Triplet {
    char Op[10];
    Operand Arg1;
    Operand Arg2;
    int  Ptarg1; // flags that determine if an argument is a pointer or a char
    int  Ptarg2; // if arg2 is pointer then Ptarg2 = 1 else Ptarg2 = 0
    struct Triplet* Next;
} Triplet;

typedef Triplet* PTriplet; // pointer to the node of the linked list

//-----------------------------------------------------------------------------------------------------------------*
// abstract machine  : allocate
void Allocate_T(PTriplet* node) {
    *node = (PTriplet)malloc(sizeof(Triplet));
    (*node)->Next = NULL;
    (*node)->Arg1.ref = NULL;
    (*node)->Arg2.ref = NULL;
}


//------------------------------------------------------------------------------------------------------------------*
// collect_result : is function that collects the result from the file and save it into a static table

void Collect_Results(FILE* file) {
    char line[100], result[20];
    result_count = 0;
    rewind(file);
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%s :=", result) == 1 && result_count < MAX_RESULTS) {
            strcpy(result_table[result_count++], result);
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------*


// is_result : is a function that check if a char is a result or not by checking it presence in the static table

int is_result(const char* name) {
    for (int i = 0; i < result_count; i++) {
        if (strcmp(result_table[i], name) == 0)
            return 1;

    }
    return 0;

}
//----------------------------------------------------------------------------------------------------------


// adr_result : is a function that return the the adress of the node  of the correspendente result .

PTriplet adr_Result(PTriplet head, const char* name) {
    int index = 0;
    char expected[20];
    PTriplet iter = head;
    while (iter != NULL) {
        sprintf(expected, "%s", result_table[index]);
        if (strcmp(name, expected) == 0)
            return iter;
        iter = iter->Next;
        index++;
    }
    return NULL;
}
//---------------------------------------------------------------------------------------------------------------*

// Create_Triplet_With_Pointers : is a function that create the whole  linked list

void Create_Triplet_With_Pointers(PTriplet* head, FILE* file) {
    PTriplet temp, iter;
    *head = NULL;
    iter = NULL;
    char line[100];

    // start of the Create_Triplet_With_Pointers  program :
    rewind(file);
    while (fgets(line, sizeof(line), file) != NULL) {
        Allocate_T(&temp);

        if (*head == NULL) {
            *head = temp;
            iter = temp;
        } else {
            iter->Next = temp;
            iter = temp;
        }

        char result[20], arg1[20], op[10], arg2[20];
        // case '1' of a line with 4 fields  like t0 := a+b :

        if (sscanf(line, "%s := %[^+*/- ] %[^a-zA-Z0-9 ] %s", result, arg1, op, arg2) == 4) {
            strcpy(temp->Op, op);
            temp->Ptarg1 = is_result(arg1);
            temp->Ptarg2 = is_result(arg2);

            if (is_result(arg1)) temp->Arg1.ref = adr_Result(*head, arg1);
            else temp->Arg1.literal = strdup(arg1);


            if (is_result(arg2)) temp->Arg2.ref = adr_Result(*head, arg2);
            else temp->Arg2.literal = strdup(arg2);


        }
        // case '2' of a line or experssion with 3 fileds and the operation is function like : t1 := sin(a);

      else   if (sscanf(line, "%s := %[^ (](%[^)])", result, temp->Op, arg1) == 3) {


               temp->Ptarg1 = is_result(arg1);
               temp->Ptarg2=0;

            if (is_result(arg1)) temp->Arg1.ref = adr_Result(*head, arg1);
            else temp->Arg1.literal = strdup(arg1);

                }
                // case '3' of an expression that contains 3 fields without a function like : t1= uminus b
        else if (sscanf(line, "%s := %s %s", result, op, arg1) == 3) {

            strcpy(temp->Op, op);

            temp->Ptarg1 = is_result(arg1);
               temp->Ptarg2=0;


            if (is_result(arg1)) temp->Arg1.ref = adr_Result(*head, arg1);
            else temp->Arg1.literal = strdup(arg1);
            }





// case '4' of an expression that contains 2 parameters without a function like : t1 := b


        else if (sscanf(line, "%s := %s", result, arg1) == 2) {
                strcpy(temp->Op, ":=");

            temp->Ptarg1 = is_result(arg1);
               temp->Ptarg2=0;

            if (is_result(arg1)) temp->Arg1.ref = adr_Result(*head, arg1);
            else temp->Arg1.literal = strdup(arg1);



        }


// case '5' of a line in the file that does not contain any expression  like an empty line
        else {
            printf("Unrecognized line: %s", line);
            free(temp);
            continue;
        }
    }
}
// Display_list : is a function that displays a table or the result of our work

void Display_list_triplet(PTriplet head) {
    PTriplet iter = head;
    int index = 1;

    printf("Index |     Address     |  Op  |        Arg1    |    Arg2\n");
    printf("------|-----------------|------|----------------|------------\n");

    while (iter != NULL) {
        printf("[%2d]  | %14p | %-4s | ", index, (void*)iter, iter->Op);

        if (iter->Ptarg1 && iter->Arg1.ref)
            printf(" %14p", iter->Arg1.ref);
        else
            printf("%-19s", iter->Arg1.literal ? iter->Arg1.literal : "");

        printf("  | ");

        if (iter->Ptarg2 && iter->Arg2.ref)
            printf(" %14p", (void*)iter->Arg2.ref);
        else
            printf("%-19s", iter->Arg2.literal ? iter->Arg2.literal : "");

        printf("\n");
        iter = iter->Next;
        index++;
    }
}
#endif // TRIPLETBIB_H

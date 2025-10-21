#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifndef indiTRIPLETBIB_H
#define indiTRIPLETBIB_H
#define MAX_RESULTS 100

static char result_table[MAX_RESULTS][20]; // our static table to save the results like : t1 , t2, t0
//static int result_count = 0;
// arguments definition (char or pointer)
typedef union {
    char* literal;         // For 4, x
    struct indi_Triplet* ref;   // For t0, t1
} argument;

// the node structure :

typedef struct indi_Triplet {
    char Op[10];
    argument op1;
    argument op2;
    int  Farg1; // flags that determine if an argument is a pointer or a char
    int  Farg2; // if arg2 is pointer then Farg2 = 1 else Farg2 = 0
    struct indi_Triplet* Next;
} indi_Triplet;

typedef indi_Triplet* Pointer_indi; // pointer to the node of the linked list

//-----------------------------------------------------------------------------------------------------------------*
// abstract machine  : allocate
void Allocate_I(Pointer_indi* node) {
    *node = (Pointer_indi)malloc(sizeof(indi_Triplet));
    (*node)->Next = NULL;
    (*node)->op1.ref = NULL;
    (*node)->op2.ref = NULL;
}


//------------------------------------------------------------------------------------------------------------------*
// collect_result : is function that collects the result from the file and save it into a static table

void Collect_Results_indi(FILE* file) {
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

int is_result_indi(const char* name) {
    for (int i = 0; i < result_count; i++) {
        if (strcmp(result_table[i], name) == 0)
            return 1;

    }
    return 0;

}
//----------------------------------------------------------------------------------------------------------


// adr_result : is a function that return the the adress of the node  of the correspendente result .

Pointer_indi adr_Result_indi(Pointer_indi head, const char* name) {
    int index = 0;
    char expected[20];
    Pointer_indi iter = head;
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

void Create_indi_With_Pointers(Pointer_indi* head, FILE* file) {
    Pointer_indi temp, iter;
    *head = NULL;
    iter = NULL;
    char line[100];

    // start of the Create_Triplet_With_Pointers  program :
    rewind(file);
    while (fgets(line, sizeof(line), file) != NULL) {
        Allocate_I(&temp);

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
            temp->Farg1 = is_result_indi(arg1);
            temp->Farg2 = is_result_indi(arg2);

            if (is_result_indi(arg1)) temp->op1.ref = adr_Result_indi(*head, arg1);
            else temp->op1.literal = strdup(arg1);


            if (is_result_indi(arg2)) temp->op2.ref = adr_Result_indi(*head, arg2);
            else temp->op2.literal = strdup(arg2);


        }
        // case '2' of a line or experssion with 3 fileds and the operation is function like : t1 := sin(a);

      else   if (sscanf(line, "%s := %[^ (](%[^)])", result, temp->Op, arg1) == 3) {


               temp->Farg1 = is_result_indi(arg1);
               temp->Farg2=0;

            if (is_result_indi(arg1)) temp->op1.ref = adr_Result_indi(*head, arg1);
            else temp->op1.literal = strdup(arg1);

                }
                // case '3' of an expression that contains 3 fields without a function like : t1= uminus b
        else if (sscanf(line, "%s := %s %s", result, op, arg1) == 3) {

            strcpy(temp->Op, op);

            temp->Farg1 = is_result_indi(arg1);
               temp->Farg2=0;


            if (is_result_indi(arg1)) temp->op1.ref = adr_Result_indi(*head, arg1);
            else temp->op1.literal = strdup(arg1);
            }





// case '4' of an expression that contains 2 parameters without a function like : t1 := b


        else if (sscanf(line, "%s := %s", result, arg1) == 2) {
                strcpy(temp->Op, ":=");

            temp->Farg1 = is_result_indi(arg1);
               temp->Farg2=0;

            if (is_result_indi(arg1)) temp->op1.ref = adr_Result_indi(*head, arg1);
            else temp->op1.literal = strdup(arg1);



        }


// case '5' of a line in the file that does not contain any expression  like an empty line
        else {
            printf("Unrecognized line: %s", line);
            free(temp);
            continue;
        }
    }
}
#define MAX_indiTRIPLETS 100

// Global table of pointer-to-pointer to Triplet nodes
Pointer_indi* IndirectTripletTable[MAX_indiTRIPLETS]; // table de references



/*Create_Indirect_Triplet_Table : this function let us to create the table of references and return
an integer value which the size of this table */
int Create_Indirect_Triplet_Table(Pointer_indi head) {
    int index = 0;
    Pointer_indi iter = head;
    Pointer_indi* ptr_ptr;

    while (iter != NULL && index < MAX_indiTRIPLETS) {
        // Allocate memory for a pointer-to-pointer-to-Triplet
         ptr_ptr = (Pointer_indi*)malloc(sizeof(Pointer_indi));

        // Store the address of the Triplet node
        *ptr_ptr = iter;

        // Save the pointer-to-pointer in the indirect table
        IndirectTripletTable[index++] = ptr_ptr;

        // Move to the next Triplet node
        iter = iter->Next;
    }

    return index;
}

// Display_list : is a function that displays a table or the result of our work in the triplet version

void Display_list_before(Pointer_indi head) {
    Pointer_indi iter = head;
    int index = 1;

    printf("Index |     Address     |  Op  |        Arg1    |    Arg2\n");
    printf("------|-----------------|------|----------------|------------\n");

    while (iter != NULL) {
        printf("[%2d]  | %14p | %-4s | ", index, iter, iter->Op);

        if (iter->Farg1 && iter->op1.ref)
            printf(" %14p", iter->op1.ref);
        else
            printf("%-19s", iter->op1.literal ? iter->op1.literal : "");

        printf("  | ");

        if (iter->Farg2 && iter->op2.ref)
            printf(" %14p", iter->op2.ref);
        else
            printf("%-19s", iter->op2.literal ? iter->op2.literal : "");

        printf("\n");
        iter = iter->Next;
        index++;
    }
}
//Create_Indirect_Triplet_Table : this function displays the table of reference

void Display_table_of_refs(Pointer_indi* IndirectTripletTable[], int size) {
            Pointer_indi*  temp;
            Pointer_indi triplet_node;
    printf("Index |  Pointer to ptr     | Pointer to Node    |\n");
    printf("------|---------------------|--------------------|\n");

    for (int i = 0; i < size; i++) {
         temp = IndirectTripletTable[i]; //since each case contains the adress of the pointer-to pointer
          triplet_node = *temp;

        printf("[%2d]  | %17p | %18p | \n",
               i,
               temp,
               triplet_node);
    }
}

/* Find_Pointer :  this function  have the node as a parameter  and it  traverse the table of reference
and return the pointer of pointer to that node */
   Pointer_indi* Find_Pointer(Pointer_indi* IndirectTripletTable[], int size, Pointer_indi node) {
    for (int i = 0; i < size; i++) {
        if (*IndirectTripletTable[i] == node) {
            return IndirectTripletTable[i];
        }
    }
    return NULL; // not found
}




/*Display_list_with_indirect_refs :this function displays the indirect  table representation with
  adresses  of pointers with level 2 pointing (pointer to pointer )  */

void Display_list_with_indirect_refs(  Pointer_indi head, Pointer_indi* IndirectTripletTable[], int indirect_count) {
    Pointer_indi iter = head;
    int index = 0;

    printf("Index | Ptr-to-Ptr Addr   |  Op   |      Arg1 Ptr      |      Arg2 Ptr\n");
    printf("------|--------------------|-------|---------------------|---------------------\n");

    while (iter != NULL && index < indirect_count) {
        // Adresse of pointer to pointer for the  actual triplet
        Pointer_indi* ptr_to_ptr = Find_Pointer(IndirectTripletTable, indirect_count, iter);
        // ptr_to_ptr have the pointer to (pointer to node) adress

        printf("[%2d]  | %18p | %-5s | ", index, ptr_to_ptr, iter->Op);

        // Arg1
        if (iter->Farg1 && iter->op1.ref) {
            Pointer_indi* arg1_ptr_ptr = Find_Pointer(IndirectTripletTable, indirect_count, iter->op1.ref);
            printf("%19p", arg1_ptr_ptr);
        } else {
            printf("%-21s", iter->op1.literal ? iter->op1.literal : "");
        }

        printf(" | ");

        // Arg2
        if (iter->Farg2 && iter->op2.ref) {
            Pointer_indi* arg2_ptr_ptr = Find_Pointer(IndirectTripletTable, indirect_count, iter->op2.ref);
            printf("%19p", arg2_ptr_ptr);
        } else {
            printf("%-21s", iter->op2.literal ? iter->op2.literal : "");
        }

        printf("\n");
        iter = iter->Next; //move on to the next node
        index++;
    }
}
























#endif // TRIPLETBIB_H

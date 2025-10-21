
#ifndef OPERATIONS_QUAD
#define OPERATIONS_QUAD
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

struct quadruple;
typedef struct quadruple* Pointer_quad;


// the structure of the node :
struct quadruple {
    char Op[7], Op1[5], Op2[5], result[5];
    Pointer_quad Next;
};
// abstract machine : allocate
//---------------------------------------------------------------------------*

void Allocate_Q(Pointer_quad *P) {
    *P = malloc(sizeof(struct quadruple));
    (*P)->Next = NULL;
}
//-------------------------------------------------------------------------------------------------*

//Create_Quad : is a function that create the whole  linked list

void Create_Quad(Pointer_quad *P, char ins[100], FILE *Quad) {
    Pointer_quad temp, iter;
    Allocate_Q(P);
    iter = NULL;
     *P = NULL;
    while (fgets(ins, 100, Quad) != NULL) {
        Allocate_Q(&temp);

        if (*P == NULL) {
            *P = temp;
            iter = temp;
        } else {
            iter->Next = temp;
            iter = temp;
        }
        if (strstr(ins, "(") && strstr(ins, ")")) {
           // case '1' of a line or experssion with 3 fileds and the operation is function like : t1 := sin(a);

            if (sscanf(ins, "%s := %[^ (](%[^)])", temp->result, temp->Op, temp->Op1) == 3) {
                strcpy(temp->Op2, "");
            }
        }

        // case '2' of a line with 4 fields  like t0 := a+b :
        else if (sscanf(ins, "%s := %[^+*/- ] %[^a-zA-Z0-9 ] %s", temp->result, temp->Op1, temp->Op, temp->Op2) == 4) {

        }
         // case '3' of an expression that contains 3 fields without a function like : t1= uminus b
        else if (sscanf(ins, "%s := %s %s", temp->result, temp->Op, temp->Op1) == 3) {
            strcpy(temp->Op2, "");
        }

        // case '4' of an expression that contains 2 parameters without a function like : t1 := b
        else if (sscanf(ins, "%s := %s", temp->result, temp->Op1) == 2) {
            strcpy(temp->Op, "=");
            strcpy(temp->Op2, "");
        }


    }
}
//-------------------------------------------------------------------------------------------------*

// Display_list : is a function that displays a table or the result of our work

void Display_list_quad(Pointer_quad P) {
    Pointer_quad iter = P;

    printf("Address              | Op         | Arg1       | Arg2       | Result\n");
    printf("---------------------|------------|------------|------------|------------\n");

    while (iter != NULL) {
        printf("%-20p | %-10s | %-10s | %-10s | %-10s\n",
               (void*)iter,
               iter->Op,
               iter->Op1,
               iter->Op2,
               iter->result);
        iter = iter->Next;
    }
}



#endif

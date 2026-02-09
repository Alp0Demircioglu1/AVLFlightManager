#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avltree.h"


struct AVLNode* CreateTree(void){
    return NULL;
}

struct AVLNode* MakeEmptyTree(struct AVLNode* t)
{
    if (t==NULL) {
        return NULL;
    }
    else {
        t->left=MakeEmptyTree(t->left);
        t->right=MakeEmptyTree(t->right);
        struct Flight *F;
        F=t->data;
        while (F!=NULL) {
            struct Flight *next;
            next=F->next;
            free(F);
            F=next;
        }
        free(t);
        return NULL;
    }
}

/*
We used AVL Tree instead of BST because AVL is balanced.
AVL tree makes it sure that operations O(log n).
In BST it can be O(n).
*/

struct AVLNode* InsertFlight(struct AVLNode* t, struct Flight* flight){
    if (t == NULL)
    {
        /*Create and return a one-node tree */
        t = malloc(sizeof(struct AVLNode));
        if (t == NULL) {
            printf("Out of memory space!!!\n");
            exit(1);
        }
        else
        {
            t->left=NULL;
            t->right=NULL;
            t->height=0;
            t->data= malloc(sizeof(struct Flight));
            if (t->data==NULL) {
                printf("Out of memory space!!!\n");
                exit(1);
            }
            t->data->next=NULL;
            strcpy(t->data->destination,flight->destination);
            strcpy(t->data->airline,flight->airline);
            t->data->type=flight->type;
            strcpy(t->data->date,flight->date);
            t->data->miles=flight->miles;
        }
    }
    else if (strcmp(flight->destination, t->data->destination)<0)
    {
        t->left = InsertFlight(t->left, flight);

        if (AVLTreeHeight(t->left) - AVLTreeHeight(t->right) == 2)
            if (strcmp(flight->destination,t->left->data->destination)<0)
                t = SingleRotateWithRight(t);
            else
                t = DoubleRotateWithLeft(t);
    }
    else if (strcmp(flight->destination,t->data->destination)>0)
    {
        t->right = InsertFlight(t->right, flight);
        if (AVLTreeHeight(t->right) - AVLTreeHeight(t->left) == 2)
            if (strcmp(flight->destination,t->right->data->destination)>0)
                t = SingleRotateWithLeft(t);
            else
                t = DoubleRotateWithRight(t);
    }
    else if (strcmp(flight->destination,t->data->destination)==0){
        struct Flight *iter=t->data;
        while (iter->next!=NULL) {
                iter=iter->next;
            }
        iter->next=(struct Flight *) malloc(sizeof(struct Flight));
        if (iter->next==NULL) {
            printf("Out of memory space!!!\n");
            exit(1);
        }
        strcpy(iter->next->destination,flight->destination);
        strcpy(iter->next->date,flight->date);
        strcpy(iter->next->airline,flight->airline);
        iter->next->type=flight->type;
        iter->next->miles=flight->miles;
        iter->next->next=NULL;
        return t;

        }



    t->height = Max(AVLTreeHeight(t->left), AVLTreeHeight(t->right)) + 1;

    return t;
}

//right rotation
struct AVLNode*  SingleRotateWithRight(struct AVLNode*  k2)
{
    struct AVLNode* k1;

    k1 = k2->left;
    k2->left = k1->right;
    k1->right = k2;

    k2->height = Max(AVLTreeHeight(k2->left), AVLTreeHeight(k2->right)) + 1;
    k1->height = Max(AVLTreeHeight(k1->left), AVLTreeHeight(k1->right)) + 1;

    return k1;
}

//left rotation
struct AVLNode*  SingleRotateWithLeft(struct AVLNode*  k1)
{
    struct AVLNode* k2;

    k2 = k1->right;
    k1->right = k2->left;
    k2->left = k1;

    k1->height = Max(AVLTreeHeight(k1->left), AVLTreeHeight(k1->right)) + 1;
    k2->height = Max(AVLTreeHeight(k2->left), AVLTreeHeight(k2->right)) + 1;

    return k2;
}

//left and right rotation
struct AVLNode*  DoubleRotateWithLeft(struct AVLNode*  k3)
{
    k3->left = SingleRotateWithLeft(k3->left);
    return SingleRotateWithRight(k3);
}

// right and left rotation
struct AVLNode*  DoubleRotateWithRight(struct AVLNode* k3)
{
    k3->right = SingleRotateWithRight(k3->right);
    return SingleRotateWithLeft(k3);
}

int Max(int x, int y)
{
    if (x>y){
        return x;
    }
    else
        return y;
}

int AVLTreeHeight(struct AVLNode* t)
{
    if (t==NULL) {
        return -1;
    }
    return t->height;
}

void DisplayTree(struct AVLNode* t)
{
    if (t==NULL){
        return;
    }
    DisplayTree(t->left);
    PrintFlightDetails(t->data);
    DisplayTree(t->right);


}

void PrintFlightDetails(struct Flight* flight){
    printf("%s %s %c %s %d \n",flight->destination,flight->airline,flight->type,flight->date,flight->miles);
    while (flight->next!=NULL){
        flight=flight->next;
        PrintFlightDetails(flight);
    }
}

struct Flight* FindDestination(struct AVLNode *t, char *destination){
    int cmp;
    if (t==NULL) {
        return NULL;
    }
    struct AVLNode *iter=t;
    while (1) {
        cmp=strcmp(iter->data->destination,destination);
        if (cmp==0) {
            return iter->data;
        }
        if (cmp>0) {
            iter=iter->left;
            if (iter==NULL) {
                return NULL;
            }
        }
        if (cmp<0) {
            iter=iter->right;
            if (iter==NULL) {
                return NULL;
            }
        }
    }
}
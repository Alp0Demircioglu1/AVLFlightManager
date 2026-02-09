#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avltree.h"

struct AVLNode* loadFlights(char *fileName);
struct AVLNode* insertFlight(struct AVLNode* t, char *destination, char *airline, char type, char *date, int miles);
void infoFlights(struct AVLNode* t, char *destination);
void displayFlights(struct AVLNode* t);
struct Flight* findFurthestDestination(struct AVLNode* t);
void FurthestDestinations(struct AVLNode* t, struct Flight* highestMilesFlight);




/*
Time Complexity:
- Inserting a flight: O(log n)
- Searching a destination: O(log n)
- Displaying all flights: O(n)
- Finding the furthest destination: O(n)
*/

int main (int argc, char **argv){

    struct AVLNode* myTree = NULL;
    int menuOption, flag = 1;

    if(argc == 1){
        printf("Please provide a file name: ");
        return 0;
    }

    myTree = loadFlights(argv[1]);

    printf("Welcome to data analysis @ Istanbul Airport\n");

    while (flag){
        printf("\n-------Menu-------\n"
               "(1)Insert flight\n"
               "(2)Display the full index of flights\n"
               "(3)Display the details of the flight\n"
               "(4)Display the furthest destination\n"
               "(5)Exit\n"
               "Enter your option:");
        scanf("%d", &menuOption);

        switch (menuOption) {

            case 1:{
                char destination[50], airline[50], type, date[11];
                int miles;

                printf("Please enter flight details:\n");
                printf("Destination: ");
                scanf(" %s", destination);
                printf("Airline: ");
                scanf(" %s", airline);
                printf("Type: ");
                scanf(" %c", &type);
                printf("Date: ");
                scanf(" %s", date);
                printf("Miles: ");
                scanf("%d", &miles);

                myTree = insertFlight(myTree, destination, airline, type, date, miles);
                printf("%s %s has been added successfully.\n", airline, destination);
                break;
            }
            case 2:{
                displayFlights(myTree);
                break;
            }
            case 3:{
                char destination[50];
                printf("Destination: ");
                scanf(" %s", destination);
                infoFlights(myTree,destination);
                break;
            }
            case 4:{
                printf("Detailed information of the furthest destination:\n");
                FurthestDestinations(myTree, findFurthestDestination(myTree));
                break;
            }
            case 5: {
                flag = 0;
                break;
            }
            default:{
                printf("Option %d can't be recognized.\n", menuOption);
            }
        }
    }

    myTree = MakeEmptyTree(myTree);
    return 0;
}

struct AVLNode* insertFlight(struct AVLNode* t, char *destination, char *airline, char type, char *date, int miles) {
    struct Flight *flight;
    flight=(struct Flight*)malloc(sizeof(struct Flight));
    if (flight==NULL) {
        printf("Out of memory space!!!\n");
        exit(1);
    }

    strcpy(flight->airline,airline);
    strcpy(flight->destination,destination);
    strcpy(flight->date,date);
    flight->type=type;
    flight->miles=miles;
    flight->next=NULL;
    t=InsertFlight(t,flight);
    free(flight);
    return t;
}

struct AVLNode* loadFlights(char *fileName){
    FILE *Data= fopen(fileName,"r");
    struct AVLNode *root;
    root=NULL;
    if (Data==NULL) {
        return NULL;
    }
    char destination[50];
    char airline[50];
    char type;
    char date[11];
    int miles;
    while (fscanf(Data, " %49[^;];%49[^;]; %c;%10[^;];%d", destination, airline, &type, date, &miles) == 5) {
        root = insertFlight(root,destination,airline,type,date,miles);
    }
    fclose(Data);
    return root;
}

void displayFlights(struct AVLNode* t){
    DisplayTree(t);
}

void infoFlights(struct AVLNode* t, char *destination){
    struct Flight *flight;
    flight= FindDestination(t,destination);
    if (flight==NULL) {
        return;
    }
    PrintFlightDetails(flight);

}

/*
We found furthest destination by traversing all AVL tree recursively.
for each node all flights in the linked list are checked.
the flight with the maximum miles value is returned.
*/

struct Flight* findFurthestDestination(struct AVLNode* t){
    if (t==NULL) {
        return NULL;
    }
    struct Flight *maxLeft;
    struct Flight *maxRight;
    struct Flight *flight;
    struct Flight *Max;
    Max=NULL;
    int max=-1;
    maxLeft=findFurthestDestination(t->left);
    flight=t->data;
    while (flight!=NULL) {
        if (flight->miles>max) {
            max=flight->miles;
            Max=flight;
        }
        flight=flight->next;
    }
    maxRight=findFurthestDestination(t->right);
    int MAXR=0;
    int MAX=0;
    int MAXL=0;
    if (Max!=NULL) {
        MAX=Max->miles;
    }
    if (maxLeft!=NULL) {
        MAXL=maxLeft->miles;
    }
    if (maxRight!=NULL) {
        MAXR=maxRight->miles;
    }

    if (MAX >= MAXL && MAX >= MAXR) {
        return Max;
    }
    else if (MAXL >= MAX && MAXL >=MAXR) {
        return maxLeft;
    }
    else if (MAXR >= MAX && MAXR >= MAXL) {
        return maxRight;
    }

    return NULL;

}


void FurthestDestinations(struct AVLNode* t, struct Flight* highestMilesFlight){
    if (highestMilesFlight == NULL)
        return;
    if (t==NULL) {
        return;
    }
    FurthestDestinations(t->left,highestMilesFlight);
    struct Flight *flight;
    flight=t->data;
    while (flight!=NULL) {
        if (flight->miles==highestMilesFlight->miles) {
            printf("%s %s %c %s %d \n",flight->destination,flight->airline,flight->type,flight->date,flight->miles);
        }
        flight=flight->next;
    }
    FurthestDestinations(t->right,highestMilesFlight);

}

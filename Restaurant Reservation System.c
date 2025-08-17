#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TABLES 5

typedef struct Reservation {
    int reservationID;
    char customerName[50];
    char time[20];
    int priority;
    struct Reservation* next;
} Reservation;

typedef struct Table {
    int tableID;
    int isOccupied;
    struct Table* next;
} Table;

typedef struct Queue {
    Reservation* front;
    Reservation* rear;
} Queue;

typedef struct PriorityQueue {
    Reservation* head;
} PriorityQueue;

Reservation* createReservation(int id, char* name, char* time, int priority) {
    Reservation* newReservation = (Reservation*)malloc(sizeof(Reservation));
    newReservation->reservationID = id;
    strcpy(newReservation->customerName, name);
    strcpy(newReservation->time, time);
    newReservation->priority = priority;
    newReservation->next = NULL;
    return newReservation;
}

void addReservationToMap(Reservation** head, int id, char* name, char* time, int priority) {
    Reservation* newReservation = createReservation(id, name, time, priority);
    newReservation->next = *head;
    *head = newReservation;
}

Reservation* findReservationByID(Reservation* head, int id) {
    Reservation* current = head;
    while (current != NULL) {
        if (current->reservationID == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

PriorityQueue* createPriorityQueue() {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->head = NULL;
    return pq;
}

void enqueuePriority(PriorityQueue* pq, int id, char* name, char* time, int priority) {
    Reservation* newReservation = createReservation(id, name, time, priority);
    if (pq->head == NULL || pq->head->priority < priority) {
        newReservation->next = pq->head;
        pq->head = newReservation;
        return;
    }
    Reservation* current = pq->head;
    while (current->next != NULL && current->next->priority >= priority) {
        current = current->next;
    }
    newReservation->next = current->next;
    current->next = newReservation;
}

Reservation* dequeuePriority(PriorityQueue* pq) {
    if (pq->head == NULL) {
        return NULL;
    }
    Reservation* temp = pq->head;
    pq->head = pq->head->next;
    return temp;
}

Table* createTable(int id) {
    Table* newTable = (Table*)malloc(sizeof(Table));
    newTable->tableID = id;
    newTable->isOccupied = 0;
    newTable->next = NULL;
    return newTable;
}

void addTable(Table** head, int id) {
    Table* newTable = createTable(id);
    newTable->next = *head;
    *head = newTable;
}

Table* findAvailableTable(Table* head) {
    Table* current = head;
    while (current != NULL) {
        if (current->isOccupied == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueueQueue(Queue* q, Reservation* res) {
    if (q->rear == NULL) {
        q->front = q->rear = res;
        return;
    }
    q->rear->next = res;
    q->rear = res;
}

Reservation* dequeueQueue(Queue* q) {
    if (q->front == NULL) {
        return NULL;
    }
    Reservation* temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    return temp;
}

int main() {
    Reservation* reservations = NULL;
    PriorityQueue* pq = createPriorityQueue();
    Table* tables = NULL;
    Queue* waitingList = createQueue();
    int choice, id, priority;
    char name[50], time[20];

    for (int i = 1; i <= MAX_TABLES; i++) {
        addTable(&tables, i);
    }

    while (1) {
        printf("\nRestaurant Reservation System\n");
        printf("1. Add Reservation\n");
        printf("2. Assign Table\n");
        printf("3. View Reservations\n");
        printf("4. Cancel Reservation\n");
        printf("5. View Waiting List\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Reservation ID: ");
                scanf("%d", &id);
                getchar();
                printf("Enter Customer Name: ");
                fgets(name, 50, stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Enter Reservation Time: ");
                fgets(time, 20, stdin);
                time[strcspn(time, "\n")] = '\0';
                printf("Enter Reservation Priority (1 for high, 3 for low): ");
                scanf("%d", &priority);
                addReservationToMap(&reservations, id, name, time, priority);
                enqueuePriority(pq, id, name, time, priority);
                printf("Reservation added successfully!\n");
                break;

            case 2:
                printf("Assigning tables...\n");
                Reservation* res = dequeuePriority(pq);
                if (res != NULL) {
                    Table* availableTable = findAvailableTable(tables);
                    if (availableTable != NULL) {
                        printf("Assigning Table %d to Reservation for %s at %s\n", availableTable->tableID, res->customerName, res->time);
                        availableTable->isOccupied = 1;
                    } else {
                        printf("No available tables! Adding to waiting list.\n");
                        enqueueQueue(waitingList, res);
                    }
                } else {
                    printf("No reservations to assign.\n");
                }
                break;

            case 3:
                printf("Viewing all reservations:\n");
                Reservation* temp = reservations;
                while (temp != NULL) {
                    printf("Reservation ID: %d | Customer: %s | Time: %s | Priority: %d\n", temp->reservationID, temp->customerName, temp->time, temp->priority);
                    temp = temp->next;
                }
                break;

            case 4:
                printf("Enter Reservation ID to cancel: ");
                scanf("%d", &id);
                Reservation* cancelRes = findReservationByID(reservations, id);
                if (cancelRes != NULL) {
                    printf("Canceling reservation for %s\n", cancelRes->customerName);
                    Reservation* prev = NULL;
                    Reservation* current = reservations;
                    while (current != NULL && current->reservationID != id) {
                        prev = current;
                        current = current->next;
                    }
                    if (prev != NULL) {
                        prev->next = current->next;
                    } else {
                        reservations = current->next;
                    }
                    free(current);
                } else {
                    printf("Reservation not found!\n");
                }
                break;

            case 5:
                printf("Viewing waiting list:\n");
                Reservation* wTemp = waitingList->front;
                while (wTemp != NULL) {
                    printf("Customer: %s | Time: %s\n", wTemp->customerName, wTemp->time);
                    wTemp = wTemp->next;
                }
                break;

            case 6:
                printf("Exiting system...\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

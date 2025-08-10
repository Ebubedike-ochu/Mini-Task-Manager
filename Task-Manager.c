#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define a struct
typedef struct Task {
    char name[50];
    struct Task* next;
} Task;

Task* taskQueue = NULL; // FIFO queue
Task* undoStack = NULL; // LIFO stack

// Add task to queue (end of list)
void enqueue(char* taskName) {
    Task* newTask = (Task*)malloc(sizeof(Task));
    strcpy(newTask->name, taskName);
    newTask->next = NULL;

    if (taskQueue == NULL) {
        taskQueue = newTask;
    } else {
        Task* temp = taskQueue;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newTask;
    }
}

// Remove task from queue (front of list)
void dequeue() {
    if (taskQueue == NULL) {
        printf("No tasks to complete.\n");
        return;
    }

    Task* temp = taskQueue;
    taskQueue = taskQueue->next;
    printf("Completed Task: %s\n", temp->name);
    free(temp);
}

// Push task onto undo stack
void pushUndo(char* taskName) {
    Task* newTask = (Task*)malloc(sizeof(Task));
    strcpy(newTask->name, taskName);
    newTask->next = undoStack;
    undoStack = newTask;
}

// Undo last task added (remove from both queue and stack)
void undoLast() {
    if (undoStack == NULL) {
        printf("Nothing to undo.\n");
        return;
    }

    char undoTaskName[50];
    strcpy(undoTaskName, undoStack->name);

    // Remove from stack
    Task* tempUndo = undoStack;
    undoStack = undoStack->next;
    free(tempUndo);

    // Remove last task with matching name from queue
    Task* curr = taskQueue;
    Task* prev = NULL;

    while (curr != NULL && strcmp(curr->name, undoTaskName) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Task not found in queue.\n");
        return;
    }

    if (prev == NULL) {
        // It was the first task
        taskQueue = curr->next;
    } else {
        prev->next = curr->next;
    }

    free(curr);
    printf("Undid Task: %s\n", undoTaskName);
}

// Display all tasks in the queue
void showTasks() {
    if (taskQueue == NULL) {
        printf("No tasks in queue.\n");
        return;
    }

    printf("Current Tasks:\n");
    Task* temp = taskQueue;
    int count = 1;
    while (temp != NULL) {
        printf("%d. %s\n", count++, temp->name);
        temp = temp->next;
    }
}

int main() {
    int choice;
    char task[50];

    do {
        printf("\n1. Add Task\n2. View Tasks\n3. Complete Task\n4. Undo Last Add\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter Task: ");
                fgets(task, sizeof(task), stdin);
                task[strcspn(task, "\n")] = 0;
                enqueue(task);
                pushUndo(task);
                break;
            case 2:
                showTasks();
                break;
            case 3:
                dequeue();
                break;
            case 4:
                undoLast();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
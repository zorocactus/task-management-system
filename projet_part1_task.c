#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TASK
{
    int id;
    char description[200];
    int level;
    char status[20];
    struct TASK *next;
} TASK;

TASK *H = NULL; // head of L1

TASK *allocate(int id, char description[200], int level, const char *status)
{
    if (id < 0 || level < 1 || level > 5)
    {
        fprintf(stderr, "Error: id must not be negative and level must be between 1 and 5 .\n"); // error message
        return NULL;
    }
    if (description == NULL || status == NULL)
    {
        fprintf(stderr, "Error: description and status must not be NULL.\n"); // error message
        return NULL;
    }
    // status
    if (strcmp(status, "Pending") != 0 && strcmp(status, "In Progress") != 0 && strcmp(status, "Completed") != 0) // strcmp compare s2 avec s1 si il sont les mm elle return 0
    {
        fprintf(stderr, "Error: status must be 'Pending', 'In Progress','Completed'.\n");
        return NULL;
    }
    // allocate memory for nextask
    TASK *newtask = (TASK *)malloc(sizeof(TASK));
    if (newtask == NULL)
    {
        fprintf(stderr, "Error:Memory allocation failed.\n");
        return NULL;
    }

    newtask->id = id;
    // Check if description and status are long

    if (strlen(description) >= sizeof(newtask->description)) // strlen compte nbr de char du string sans le \0
    {
        fprintf(stderr, "Error: description is long.\n");
        free(newtask);
        return NULL;
    }
    strncpy(newtask->description, description, sizeof(newtask->description) - 1);
    newtask->description[sizeof(newtask->description) - 1] = '\0';
    newtask->level=level;
    if (strlen(status) >= sizeof(newtask->status))
    {
        fprintf(stderr, "Error: status is long.\n");
        free(newtask);
        return NULL;
    }
    strncpy(newtask->status, status, sizeof(newtask->status) - 1);
    newtask->status[sizeof(newtask->status) - 1] = '\0';
    newtask->next = NULL;
    return newtask;
}

// free memory allocated for TASK

void deallocate(TASK *task)
{
    if (task != NULL)
    {
        free(task);
    }
}

// TASK insertion

void taskinsert(int id, const char *description, int level, const char *status)
{
    TASK *temp = H;
    while (temp != NULL)
    {
        if (temp->id == id)
        {
            fprintf(stderr, "Error:Task with the id %d already exists.\n", id);
            return;
        }
        temp = temp->next;
    }
    TASK *newtask = allocate(id, description, level, status);
    if (newtask == NULL)
    {
        return 0;
    }
    if (H == NULL || H->level < level)
    {
        newtask->next = H;
        H = newtask;
    }
    else
    {
        TASK *P = H;
        while (P->next != NULL && P->next->level >= level)
        {
            P = P->next;
        }
        newtask->next = P->next;
        P->next = newtask;
    }
}

// delete task

void deletetask(int id)
{
    if (H == NULL)
    {
        printf("Task is empty.\n");
        return;
    }
    if (H->id == id)
    {
        TASK *P = H;
        H = H->next;
        free(P);
        return;
    }
    TASK *P = H;
    while (P->next != NULL && P->next->id != id)
    {
        P = P->next;
    }
    if (P->next == NULL)
    {
        printf("There is no task with the id: %d .\n", id);
    }
    else
    {
        TASK *N = P->next;
        P->next = N->next;
        free(N);
    }
}

// update task

void updatestatus(int taskid, const char *newstatus)
{
    if (strcmp(newstatus, "Pending") != 0 && strcmp(newstatus, "In Progress") != 0 && strcmp(newstatus, "Completed") != 0)
    {
        fprintf(stderr, "Error: status must be 'Pending', 'In Progress', 'Completed'.\n");
        return;
    }
    TASK *temp = H;
    int found = 0;

    while (temp != NULL)
    {
        if (temp->id == taskid)
        {
            found = 1;
            strcpy(temp->status, newstatus);
            printf("Task %d updated.\n", taskid);
            return;
        }
        temp = temp->next;
    }

    if (!found)
    {
        printf("Task %d not found.\n", taskid);
    }
}

// display task

void displaytasks()
{
    if (H == NULL)
    {
        printf("No tasks to display.\n");
        return;
    }

    TASK *temp = H;

    printf("\n-- Pending Tasks --\n");
    while (temp != NULL)
    {
        if (strcmp(temp->status, "Pending") == 0)
        {
            printf("Id: %d | Description: %s |Level: %d\n", temp->id, temp->description, temp->level);
        }
        temp = temp->next;
    }
    temp = H;
    printf("\n-- In Progress Tasks --\n");
    while (temp != NULL)
    {
        if (strcmp(temp->status, "In Progress") == 0)
        {
            printf("ID: %d | Description: %s | Level: %d\n", temp->id, temp->description, temp->level);
        }
        temp = temp->next;
    }

    temp = H;
    printf("\n-- Completed Tasks --\n");
    while (temp != NULL)
    {
        if (strcmp(temp->status, "Completed") == 0)
        {
            printf("ID: %d | Description: %s | Level: %d\n", temp->id, temp->description, temp->level);
        }
        temp = temp->next;
    }
}

// searching by priority

void searchbypriority(int level)
{
    if (H == NULL)
    {
        printf("The task list is empty.\n");
        return;
    }

    TASK *temp = H;
    int found = 0;

    printf("-- Tasks with Priority %d --\n", level);
    while (temp != NULL)
    {
        if (temp->level == level)
        {
            printf("ID: %d | Description: %s | Status: %s\n", temp->id, temp->description, temp->status);
            found = 1;
        }
        temp = temp->next;
    }

    if (!found)
    {
        printf("No tasks with priority level %d is found .\n", level);
    }
}

int interface()
{
    int choice;
    printf("\no(^o^)o |Task Management System| o(^o^)o\n");
    printf("1-> |Insert Task|\n");
    printf("2-> |Delete Task|\n");
    printf("3-> |Update Task Status|\n");
    printf("4-> |Display All Tasks|\n");
    printf("5-> |Search Tasks by Priority|\n");
    printf("6-> |Exit|\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

int main()
{
    while (1)
    {
        int choice = interface();
        switch (choice)
        {
        case 1:
            // Insert Task
            {
                int id, level;
                char description[200], status[20];
                printf("\nEnter task ID: ");
                scanf("%d", &id);
                getchar();
                printf("Enter task description: ");
                fgets(description, sizeof(description), stdin);
                description[strcspn(description, "\n")] = '\0';
                printf("Enter task priority (1-5): ");
                scanf("%d", &level);
                getchar();
                printf("Enter task status: ");
                fgets(status, sizeof(status), stdin);
                status[strcspn(status, "\n")] = '\0';
                taskinsert(id, description, level, status);
            }
            break;
        case 2:
            // Delete Task
            {
                int id;
                printf("\nEnter task ID to delete: ");
                scanf("%d", &id);
                deletetask(id);
            }
            break;
        case 3:
            // Update Task Status
            {
                int id;
                char new_status[20];
                printf("\nEnter task ID to update: ");
                scanf("%d", &id);
                getchar();
                printf("Enter new status (Pending, In Progress, Completed): ");
                fgets(new_status, sizeof(new_status), stdin);
                new_status[strcspn(new_status, "\n")] = '\0';
                updatestatus(id, new_status);
            }
            break;
        case 4:
            // Display All Tasks
            displaytasks();
            break;
        case 5:
            // Search by Priority
            {
                int level;
                printf("\nEnter priority level (1-5): ");
                scanf("%d", &level);
                searchbypriority(level);
            }
            break;
        case 6:
            printf("\n**************************************************\n");
            printf("* (/^w^)/   Take care and see you soon!   (/^w^)/*\n");
            printf("**************************************************\n");
            exit(0);
            break;
        default:
            printf(" (ToT) Oops, that's not a valid choice. Try again! \n");
            break;
        }
    }
    return 0;
}
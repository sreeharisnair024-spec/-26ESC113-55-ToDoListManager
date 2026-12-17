#include <stdio.h>
#include <string.h>

#define MAX_TASKS 50

int main() {
    // Arrays to store up to 50 task titles and their status (0 = Pending, 1 = Done)
    char titles[MAX_TASKS][100];
    char dueDates[MAX_TASKS][20];   // Phase 2: due date of each task
    int priority[MAX_TASKS];        // Phase 2: 1 = High, 2 = Medium, 3 = Low
    int status[MAX_TASKS];
    int count = 0;
    int choice = 0;
    int sno;
    int i;
    int viewChoice;                 // Phase 2: 1 = all tasks, 2 = pending only
    int order[MAX_TASKS];           // Phase 2: task indexes used for sorted view
    int n, a, b, key;
    char buf[100];
    int p;
    const char *priorityNames[] = {"", "High", "Medium", "Low"};

    // Repeat menu until user chooses Exit (4)
    while (choice != 4) {
        printf("\n==============================\n");
        printf("     TO-DO LIST MANAGER\n");
        printf("==============================\n");
        printf("1. Add Task\n");
        printf("2. View All Tasks\n");
        printf("3. Mark Task as Done\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Clear leftover newline from input buffer
        getchar();

        switch (choice) {
            case 1:
                // Functionality 1: Add task (status starts as Pending)
                if (count >= MAX_TASKS) {
                    printf("Task list is full! Cannot add more than %d tasks.\n", MAX_TASKS);
                } else {
                    printf("Enter task title: ");
                    fgets(titles[count], sizeof(titles[count]), stdin);
                    // Remove trailing newline character added by fgets
                    titles[count][strcspn(titles[count], "\n")] = '\0';

                    // Phase 2: read due date
                    printf("Enter due date (DD-MM-YYYY): ");
                    fgets(dueDates[count], sizeof(dueDates[count]), stdin);
                    dueDates[count][strcspn(dueDates[count], "\n")] = '\0';

                    // Phase 2: read priority (repeat until 1, 2 or 3)
                    p = 0;
                    while (p < 1 || p > 3) {
                        printf("Enter priority (1 = High, 2 = Medium, 3 = Low): ");
                        fgets(buf, sizeof(buf), stdin);
                        if (sscanf(buf, "%d", &p) != 1) {
                            p = 0;
                        }
                        if (p < 1 || p > 3) {
                            printf("Invalid priority! Enter 1, 2 or 3.\n");
                        }
                    }
                    priority[count] = p;

                    status[count] = 0;
                    count++;
                    printf("Task added successfully! Assigned S.No.: %d\n", count);
                }
                break;

            case 2:
                // Functionality 2: View tasks with status
                if (count == 0) {
                    printf("No tasks found. Your to-do list is empty.\n");
                } else {
                    // Phase 2: choose between all tasks and pending only (sorted by priority)
                    printf("1. View all tasks\n");
                    printf("2. View pending tasks only (sorted by priority)\n");
                    printf("Enter your choice: ");
                    scanf("%d", &viewChoice);
                    getchar();

                    // Build list of task indexes to display
                    n = 0;
                    for (i = 0; i < count; i++) {
                        if (viewChoice != 2 || status[i] == 0) {
                            order[n++] = i;
                        }
                    }

                    if (n == 0) {
                        printf("No pending tasks. All tasks are done!\n");
                    } else {
                        // Phase 2: for pending-only view, sort by priority (High first)
                        if (viewChoice == 2) {
                            for (a = 1; a < n; a++) {
                                key = order[a];
                                b = a - 1;
                                while (b >= 0 && priority[order[b]] > priority[key]) {
                                    order[b + 1] = order[b];
                                    b--;
                                }
                                order[b + 1] = key;
                            }
                        }

                        printf("\n%-6s %-35s %-12s %-10s %-10s\n", "S.No.", "Task Title", "Due Date", "Priority", "Status");
                        printf("-----------------------------------------------------------------------------\n");
                        for (a = 0; a < n; a++) {
                            i = order[a];
                            if (status[i] == 1) {
                                printf("%-6d %-35s %-12s %-10s %-10s\n", i + 1, titles[i], dueDates[i], priorityNames[priority[i]], "Done");
                            } else {
                                printf("%-6d %-35s %-12s %-10s %-10s\n", i + 1, titles[i], dueDates[i], priorityNames[priority[i]], "Pending");
                            }
                        }
                    }
                }
                break;

            case 3:
                // Functionality 3: Mark a task as done by S.No.
                if (count == 0) {
                    printf("No tasks available to mark as done.\n");
                } else {
                    printf("Enter S.No. of the task to mark as done: ");
                    scanf("%d", &sno);

                    if (sno < 1 || sno > count) {
                        printf("Invalid S.No.! No task exists with S.No. %d.\n", sno);
                    } else if (status[sno - 1] == 1) {
                        printf("Task %d is already marked as Done.\n", sno);
                    } else {
                        status[sno - 1] = 1;
                        printf("Task %d ('%s') marked as Done!\n", sno, titles[sno - 1]);
                    }
                }
                break;

            case 4:
                printf("Exiting To-Do List Manager. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please select an option between 1 and 4.\n");
                break;
        }
    }

    return 0;
}
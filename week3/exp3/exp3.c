#include <stdio.h>

#define MAX 1000

struct Process {
    int pid, at, bt, pr;
    int ct, wt, tat, rt;
};

void display(struct Process p[], int n) {
    float avgwt = 0, avgtat = 0;

    printf("\nPID\tAT\tBT\tPR\tCT\tWT\tTAT\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].pr,
               p[i].ct, p[i].wt, p[i].tat);

        avgwt += p[i].wt;
        avgtat += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f", avgwt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgtat / n);
}

void nonPreemptive(struct Process p[], int n, int mode) {
    int done[MAX] = {0};
    int time = 0;

    for (int count = 0; count < n; count++) {
        int best = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= time) {
                if (best == -1) {
                    best = i;
                } else if (mode == 0 && p[i].at < p[best].at) {
                    best = i;
                } else if (mode == 1 && p[i].bt < p[best].bt) {
                    best = i;
                } else if (mode == 2 && p[i].pr < p[best].pr) {
                    best = i;
                }
            }
        }

        if (best == -1) {
            int next = -1;
            for (int i = 0; i < n; i++) {
                if (!done[i] &&
                    (next == -1 || p[i].at < p[next].at))
                    next = i;
            }
            time = p[next].at;
            count--;
            continue;
        }

        time += p[best].bt;
        p[best].ct = time;
        p[best].tat = p[best].ct - p[best].at;
        p[best].wt = p[best].tat - p[best].bt;
        done[best] = 1;
    }

    display(p, n);
}

void roundRobin(struct Process p[], int n, int quantum) {
    int q[MAX + 5], front = 0, rear = 0, count = 0;
    int added[MAX] = {0};
    int time = 0, completed = 0;

    for (int i = 0; i < n; i++)
        p[i].rt = p[i].bt;

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].at <= time) {
                q[rear] = i;
                rear = (rear + 1) % (MAX + 5);
                count++;
                added[i] = 1;
            }
        }

        if (count == 0) {
            time++;
            continue;
        }

        int i = q[front];
        front = (front + 1) % (MAX + 5);
        count--;

        int run = (p[i].rt < quantum) ? p[i].rt : quantum;
        time += run;
        p[i].rt -= run;

        for (int j = 0; j < n; j++) {
            if (!added[j] && p[j].at <= time) {
                q[rear] = j;
                rear = (rear + 1) % (MAX + 5);
                count++;
                added[j] = 1;
            }
        }

        if (p[i].rt == 0) {
            p[i].ct = time;
            p[i].tat = p[i].ct - p[i].at;
            p[i].wt = p[i].tat - p[i].bt;
            completed++;
        } else {
            q[rear] = i;
            rear = (rear + 1) % (MAX + 5);
            count++;
        }
    }

    display(p, n);
}

int main() {
    struct Process p[MAX];
    int n, choice, quantum;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of processes.\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("\nEnter Arrival Time, Burst Time and Priority for P%d: ",
               i + 1);
        scanf("%d %d %d", &p[i].at, &p[i].bt, &p[i].pr);

        if (p[i].at < 0 || p[i].bt <= 0 || p[i].pr < 0) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    do {
        printf("\n----- CPU SCHEDULING -----\n");
        printf("1. FCFS\n");
        printf("2. SJF\n");
        printf("3. Priority Scheduling\n");
        printf("4. Round Robin\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nFCFS Scheduling\n");
                nonPreemptive(p, n, 0);
                break;

            case 2:
                printf("\nSJF Scheduling\n");
                nonPreemptive(p, n, 1);
                break;

            case 3:
                printf("\nPriority Scheduling\n");
                printf("(Smaller number means higher priority)\n");
                nonPreemptive(p, n, 2);
                break;

            case 4:
                printf("Enter Time Quantum: ");
                scanf("%d", &quantum);

                if (quantum <= 0) {
                    printf("Invalid time quantum.\n");
                    break;
                }

                printf("\nRound Robin Scheduling\n");
                roundRobin(p, n, quantum);
                break;

            case 5:
                printf("Exiting Program.\n");
                break;

            default:
                printf("Invalid Choice.\n");
        }

    } while (choice != 5);

    return 0;
}
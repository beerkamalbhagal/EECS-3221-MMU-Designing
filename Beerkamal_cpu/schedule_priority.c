/*
 *      Name: Beerkamal Bhagal
 *      Student ID: 221327291
 *      File: schedule_priority.c
 *      Purpose: This file contains the implementation of the Priority scheduling algorithm.
 *      Used the SJF algorithm as a base and converted the chooseNextTask function to chooseHighestPriorityTask function, 
        which is based on the highest priority instead of the shortest burst time.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

#define MAX_TASKS 1000
static Task *tasks[MAX_TASKS];              //tasks[i] is the task with tid i
static int originalBurstTimes[MAX_TASKS];   // original burst of each task
static int taskCount = 0;                   // number of tasks that have been added
static int done[MAX_TASKS]; // array to keep track of completed tasks

/*
    This function is called by driver.c
    It builds a task and stores it in the tasks array by its incremental position
*/
void add(char *name, int priority, int burst) {
    if (taskCount >= MAX_TASKS) {
        fprintf(stderr, "Error: Maximum number of tasks reached.\n");
        return;
    }
    Task *newTask = malloc(sizeof(Task));
    newTask->name = strdup(name);           // copy of the name string
    newTask->priority = priority;           // priority stored
    newTask->burst = burst;                 // burst time
    newTask->tid = taskCount;               // assign a unique task ID
    tasks[taskCount] = newTask;             // add the new task to the tasks array
    originalBurstTimes[taskCount] = burst;  // stores the original burst time
    taskCount++;
}

/*
    This function chooses the next task to run based on the priority scheduling algorithm.
    It iterates through the tasks and selects the one with the highest priority that has yet to be completed.
*/
static int chooseHighestPriorityTask() {
    int chosenTask = -1;    // indicates no task has been chosen yet

    for (int i = 0; i < taskCount; i++) {
        if (!done[i]) { // if task is not done
            if (chosenTask == -1 || tasks[i]->priority > tasks[chosenTask]->priority) {
                chosenTask = i; // choose the task with the highest priority
            }
        }
    }
    return chosenTask;
}

void schedule() {
    int currTime = 0;           // current time in the scheduling process
    int startTime[MAX_TASKS];   // start time of each task
    int finishTime[MAX_TASKS];  // finish time of each task

    for (int round = 0; round < taskCount; round++) {
        int i = chooseHighestPriorityTask();        // choose the next task with the highest priority
        startTime[i] = currTime;                    // record the start time of the task
        run(tasks[i], tasks[i]->burst);             // run the task for its burst time
        currTime += tasks[i]->burst;                // increment current time by the burst time of the task
        finishTime[i] = currTime;                   // record the finish time of the task
        done[i] = 1;                                // mark the task as done
    }

    // arrival time = 0
    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    double totalResponseTime = 0;

    for (int i = 0; i < taskCount; i++) {
        // Formula: (finish-burst-arrival)
        int waitingTime = finishTime[i] - originalBurstTimes[i];    // time before the task starts
        // Formula: (finish-arrival)
        int turnaroundTime = finishTime[i];                         // the total time from arrival to finish
        // Formula: (first-arrival)
        int responseTime = startTime[i];                            // same as waiting time for FCFS

        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;
        totalResponseTime += responseTime;
    }

    printf("\nAverage waiting time = %.2f\n", totalWaitingTime / taskCount);
    printf("Average turnaround time = %.2f\n", totalTurnaroundTime / taskCount);
    printf("Average response time = %.2f\n", totalResponseTime / taskCount);
}

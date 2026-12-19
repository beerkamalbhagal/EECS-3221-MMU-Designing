/*
 *      Name: Beerkamal Bhagal
 *      Student ID: 221327291
 *      File: schedule_rr.c
 *      Purpose: This file contains the implementation of the Round Robin scheduling algorithm.
 *      AI Disclosure: Used AI to ask whether the Round Robin algorithm could be implemented using a queue data structure instead of an array. 
        The AI confirmed that a queue is a suitable data structure for this algorithm, since it allows for efficient management of tasks in a FIFO manner.           
        Initially, I had not declared a variable to keep track of the updated burst time. Then, AI helped me introduce the variable slice to store the updated burst time.
        I then used this variable to determine how long each task should run in each iteration of the scheduling process.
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
static struct node *queueHead = NULL;       // front of the ready queue
static struct node *queueTail = NULL;       // back of the ready queue

/* Adds a node to the end of the queue */
static void enqueue(struct node *n) {
    n->next = NULL;             // the new last node will point to NULL
    if (queueTail == NULL) {    // if the queue is empty
        queueHead = n;
        queueTail = n;
    } else {                    // if the queue is not empty
        queueTail->next = n;    // link the current last node to the new node
        queueTail = n;          // update the tail to be the new node   
    }
}

/* Removes a node from the front of the queue */
static struct node *dequeue() {
    struct node *n = queueHead;
    if (n == NULL) {
        return NULL;
    }
    queueHead = n->next;        // second node becomes the new head of the queue
    if (queueHead == NULL) {
        queueTail = NULL;
    }
    n->next = NULL;             // the dequeued node should not point to any other node 
    return n;
}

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
    newTask->name = strdup(name);   // copy of the name string
    newTask->priority = priority;   // priority not used but still stored
    newTask->burst = burst;         // burst time
    newTask->tid = taskCount;       // assign a unique task ID
    tasks[taskCount] = newTask;     // add the new task to the tasks array
    originalBurstTimes[taskCount] = burst;  // stores the original burst time
    taskCount++;

    struct node *newNode = malloc(sizeof(struct node));
    newNode->task = newTask;        // store the task in the node
    enqueue(newNode);               // add the new node to the end of the queue
}

void schedule() {
    int currTime = 0;           // current time in the scheduling process
    int startTime[MAX_TASKS];   // start time of each task
    int finishTime[MAX_TASKS];  // finish time of each task

    for (int i = 0; i < taskCount; i++) {
        startTime[i] = -1;      // initialize start times to -1 (not started)
        finishTime[i] = -1;     // initialize finish times to -1 (not finished)
    }

    while (queueHead != NULL) {
        struct node *n = dequeue(); // get the next task from the queue
        Task *t = n->task;          // get the task from the node

        int slice = t->burst;

        if (slice > QUANTUM) {
            slice = QUANTUM;        // limit the time slice to the quantum
        }
        
        if (startTime[t->tid] == -1) {
            startTime[t->tid] = currTime; // record the start time of the task
        }

        run(t, slice);               // run the task for the determined time slice
       
        t->burst -= slice;           // decrement the remaining burst time of the task
        currTime += slice;           // increment current time by the time slice

        if (t->burst == 0) {
            finishTime[t->tid] = currTime;  // record the finish time of the task
            tasks[t->tid] = NULL;           // mark the task as finished
        } else {
            enqueue(n);                     // if the task is not finished, put it back in the queue
        }
        
    }

    // arrival time = 0
    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    double totalResponseTime = 0;

    for (int i = 0; i < taskCount; i++) {
        // Formula: (finish-burst-arrival)
        int waitingTime = finishTime[i] - originalBurstTimes[i]; // time before the task starts
        // Formula: (finish-arrival)
        int turnaroundTime = finishTime[i];                      // the total time from arrival to finish
        // Formula: (first-arrival)
        int responseTime = startTime[i];                         // same as waiting time for FCFS

        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;
        totalResponseTime += responseTime;
    }

    printf("\nAverage waiting time = %.2f\n", totalWaitingTime / taskCount);
    printf("Average turnaround time = %.2f\n", totalTurnaroundTime / taskCount);
    printf("Average response time = %.2f\n", totalResponseTime / taskCount);
}

/*
 *      Name: Beerkamal Bhagal
 *      Student ID: 221327291
 *      File: mmu.c
 *      Purpose: This file contains the implementation of the Memory Management Unit (MMU) for the operating system. 
        It handles virtual memory management such as page table management.
 *      AI Disclosure: Used AI to help figure out the need for TLB functions. In addition, I sought help from AI to determine the 
 *      pros and cons of writing the LRU algorithm through a stack or through a counter. Consulted AI to determine if C provides 
 *      a built-in data structure equivalent to a hashmap. Since it doesn't, I implement the TLB using two parallel arrays instead.      
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 256       // 2^8
#define NUM_PAGES 256       // 2^8
#define TLB_SIZE 16         // TLB entries      
#define OFFSET_BITS 8       // Right shift by 8 bits to get the page number
#define OFFSET_MASK 0xFF    // Keeps the lower 8 bits 
#define ADDR_MASK 0xFFFF    // Keeps the lower 16 bits

/* Page Table: A plain array to represent the page table */
static int pageTable[NUM_PAGES];        // maps virtual pages to physical frames

/* TLB: Recent page to frame translations stored as two parallel arrays */
static int tlbPage[TLB_SIZE];           // TLB to cache recent page table entries
static int tlbFrame[TLB_SIZE];          // TLB to cache recent frame table entries
static int tlbNext = 0;                 // Next index to replace in the TLB

/* Physical Memory: A plain array of numFrames*256 bytes to represent the physical memory */
static signed char *physicalMemory;     // Stores a signed byte for each location
static int numFrames;                  

/* Reverse map: Maps physical frames to virtual pages */
static int *frameMap;                    // Helps determine which page to mark as invalid when a frame is replaced

/* LRU bookkeeping */
static unsigned long *lastAccessed; 
static unsigned long accessCounter = 0;  // Global counter to track accesses for LRU
static int frameCount = 0;               // Number of frames currently in use

/* TLB Helper Functions */

static void tlbAdd(int page, int frame) {
    tlbPage[tlbNext] = page;
    tlbFrame[tlbNext] = frame;
    tlbNext = (tlbNext + 1) % TLB_SIZE;  
}

static int tlbLookup(int page) {
    for (int i = 0; i < TLB_SIZE; i++) {
        if (tlbPage[i] == page) {
            return tlbFrame[i];  // Return the corresponding frame number
        }
    }
    return -1;  // Not found in TLB
}

static void tlbRemove(int page) {
    for (int i = 0; i < TLB_SIZE; i++) {
        if (tlbPage[i] == page) {
            tlbPage[i] = -1;    // Invalidate the entry
            tlbFrame[i] = -1;   // Invalidate the frame
            break;
        }
    }
}

static void initialize() {
    // initialize page table 
    for (int i = 0; i < NUM_PAGES; i++) {
        pageTable[i] = -1;      // Initialize to -1 to indicate empty
    }

    // initialize TLB
    for (int i = 0; i < TLB_SIZE; i++) {
        tlbPage[i] = -1;        // Initialize to -1 to indicate empty
        tlbFrame[i] = -1;       // Initialize to -1 to indicate empty 
    }
    
    // initialize frame map and last accessed time
    for (int i = 0; i < numFrames; i++) {
        frameMap[i] = -1;       // Initialize to -1 to indicate empty
        lastAccessed[i] = 0;    // Initialize last accessed time to 0
    }

    tlbNext = 0;        // Reset TLB next index
    frameCount = 0;     // Reset frame count
    accessCounter = 0;  // Reset access counter
    
}

static int selectFrame() {
    if (frameCount < numFrames) {
        return frameCount++;    // free frame available, return it and increment frameCount 
    }

    // If all frames are used, find the least recently used frame
    unsigned long minAccess = lastAccessed[0];
    int victimFrame = 0;

    // Scan all frames to find the one with the smallest lastAccessed value
    for (int i = 1; i < numFrames; i++) {
        if (lastAccessed[i] < minAccess) {
            minAccess = lastAccessed[i];    // Update the minimum access time
            victimFrame = i;                // Update the victim frame index
        }
    }

    // Invalidate the page that was using this frame in the page table
    int oldPage = frameMap[victimFrame];
    if (oldPage != -1) {
        pageTable[oldPage] = -1;  // Mark the old page as invalid
        tlbRemove(oldPage);       // Remove from TLB if present
    }

    return victimFrame;
}

static int handlePageFault(FILE *backingStore, int page){
    int frame = selectFrame();
    
    if (fseek(backingStore, (long)page * PAGE_SIZE, SEEK_SET) != 0 ||
        fread(physicalMemory + (size_t)frame * PAGE_SIZE, 1, PAGE_SIZE, backingStore) != PAGE_SIZE) {
        fprintf(stderr, "Error: Failed to read page %d from backing store\n", page);
        exit(1);
    }

    pageTable[page] = frame;    // Update the page table
    frameMap[frame] = page;     // Update the reverse map
    return frame;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <num_frames> <backing_store> <addresses>\n", argv[0]);
        return 1;
    }

    numFrames = atoi(argv[1]);  // Convert the first string argument to an integer

    if (numFrames <= 0 || numFrames > NUM_PAGES) {
        fprintf(stderr, "Error: Number of frames must be a positive integer between 1 and %d\n", NUM_PAGES);
        return 1;
    }

    // Open the backing store and address file
    FILE *backingStore = fopen(argv[2], "rb");  // read binary mode for backing store
    FILE *addressFile = fopen(argv[3], "r");    // read mode for addresses
   
    if (!backingStore || !addressFile) {
        perror("Error opening file");
        return 1;
    }

    char outName[64];       // Holds the output file name
    snprintf(outName, sizeof(outName), "output%d.csv", numFrames);
    FILE *outputFile = fopen(outName, "w");
    
    if (!outputFile) {
        perror("Error opening output file");
        return 1;
    }

    // Allocate physical memory by multiplying the number of frames by the page size
    physicalMemory = calloc((size_t)numFrames * PAGE_SIZE, 1);

    // Allocate frameMap and lastAccessed arrays
    frameMap = malloc(numFrames * sizeof(int));
    lastAccessed = malloc(numFrames * sizeof(unsigned long));

    if (!physicalMemory || !frameMap || !lastAccessed) {
        fprintf(stderr, "Error: Unable to allocate physical memory\n");
        return 1;
    }

    initialize();  // Initialize page table and TLB

    // Tracking statistics
    int total = 0;      // Total number of addresses processed
    int pageFaults = 0; 
    int tlbHits = 0;    
    long logical;       // Hold the logical address read from the file

    while (fscanf(addressFile, "%ld", &logical) == 1) {
        total++;
        accessCounter++;    // Increment the global access counter for LRU

        int addr = (int)logical & ADDR_MASK;  // Mask to get the lower 16 bits
        int page = addr >> OFFSET_BITS;
        int offset = addr & OFFSET_MASK;
        int frame = tlbLookup(page);

        if (frame != -1) {  // TLB hit
            tlbHits++;
        } else {            // TLB miss, check the page table for the frame
            frame = pageTable[page];
            if (frame == -1) {  // Page fault
                pageFaults++;
                frame = handlePageFault(backingStore, page); // Load the page into physical memory
            }
            tlbAdd(page, frame);    // Add the page frame mapping to the TLB
        }

        lastAccessed[frame] = accessCounter;  // Update the last accessed time for LRU
        int physicalAddress = (frame * PAGE_SIZE) + offset;
        signed char value = physicalMemory[physicalAddress];
        fprintf(outputFile, "%ld,%d,%d\n", logical, physicalAddress, value);
    }

    fprintf(outputFile, "Page Faults Rate,%.2f%%,\n", 100.0 * pageFaults / total);
    fprintf(outputFile, "TLB Hits Rate,%.2f%%,", 100.0 * tlbHits / total);

    fclose(backingStore);
    fclose(addressFile);
    fclose(outputFile);
    free(physicalMemory);
    free(frameMap);
    free(lastAccessed);

    return 0;
}


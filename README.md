# EECS 3221 - Memory Management Unit Simulator

This project simulates virtual-to-physical address translation using a Translation Lookaside Buffer (TLB), page table, and demand paging. It also implements page replacement to simulate memory management with limited physical memory.

## Features

- **Address Translation:** Translates 16-bit logical addresses into physical addresses using an 8-bit page number and an 8-bit page offset.
- **TLB:** Implements a 16-entry Translation Lookaside Buffer using FIFO replacement.
- **Page Table:** Maintains mappings between virtual pages and physical frames.
- **Demand Paging:** Loads pages from the backing store when a page fault occurs.
- **LRU Page Replacement:** Uses Least Recently Used (LRU) replacement when physical memory is full.
- **Performance Statistics:** Calculates page-fault rate and TLB hit rate.

## Project Phases

### Phase 1 – Without Page Replacement

- Uses 256 physical memory frames.
- Implements address translation using the TLB and page table.
- Handles page faults by loading pages from `BACKING_STORE.bin`.
- Uses FIFO replacement for TLB entries.
- Does not require page replacement because all virtual pages fit in physical memory.

### Phase 2 – With Page Replacement

- Uses 128 physical memory frames.
- Implements all Phase 1 functionality.
- Uses LRU page replacement when physical memory is full.
- Tracks page usage to determine which frame should be replaced.
- Maintains FIFO replacement for TLB entries.

## Requirements

- GCC compiler
- GNU Make

## Building the Project

### 1. Clone the Repository

```bash
git clone https://github.com/beerkamalbhagal/EECS-3221-MMU-Designing.git
cd EECS-3221-MMU-Designing
```

### 2. Compile the Program

Use the provided Makefile:

```bash
make
```

The Makefile builds the MMU executable named `mmu`.

## Running the Program

The program accepts three command-line arguments:

```bash
./mmu [PHYSICAL_MEMORY_SIZE] [BACKING_STORE_FILE] [ADDRESS_FILE]
```

### Phase 1 – 256 Frames

```bash
./mmu 256 BACKING_STORE.bin addresses.txt
```

Generates:

```text
output256.csv
```

### Phase 2 – 128 Frames

```bash
./mmu 128 BACKING_STORE.bin addresses.txt
```

Generates:

```text
output128.csv
```

Replace the input filenames with other valid files to test different memory configurations and address sequences.

## Input Format

The simulator uses two input files:

| File                | Description                                                          |
| ------------------- | -------------------------------------------------------------------- |
| `BACKING_STORE.bin` | Binary backing store containing 65,536 bytes of virtual memory data. |
| `addresses.txt`     | Input file containing logical addresses ranging from 0 to 65,535.    |

The program reads each logical address as a 32-bit integer but only considers its rightmost 16 bits.

These 16 bits are divided into:

- **Page Number:** 8 bits.
- **Page Offset:** 8 bits.

## Address Translation

The physical address is calculated using:

```text
Physical Address = (Frame Number × 256) + Page Offset
```

The translation process involves:

1. Extracting the page number and offset from the logical address.
2. Searching the TLB for the requested page.
3. Retrieving the frame number if a TLB hit occurs.
4. Consulting the page table if a TLB miss occurs.
5. Handling a page fault by loading the required page from the backing store when necessary.
6. Updating the page table and TLB.
7. Calculating the physical address and retrieving the signed byte stored at that location.

## Output Format

The program generates CSV output containing three columns:

| Column           | Description                                        |
| ---------------- | -------------------------------------------------- |
| Logical Address  | Original logical address read from the input file. |
| Physical Address | Translated physical address.                       |
| Value            | Signed byte stored at the physical address.        |

At the end of each output file, the program reports:

- **Page-Fault Rate:** Percentage of address references that resulted in page faults.
- **TLB Hit Rate:** Percentage of address references successfully resolved through the TLB.

Statistics are reported with two decimal places.

## Performance and Memory Configuration

| Component                  | Configuration |
| -------------------------- | ------------- |
| Virtual Address Space      | 65,536 bytes  |
| Logical Address Size       | 16 bits       |
| Page Number                | 8 bits        |
| Page Offset                | 8 bits        |
| Page Size                  | 256 bytes     |
| Frame Size                 | 256 bytes     |
| TLB Entries                | 16            |
| TLB Replacement            | FIFO          |
| Phase 1 Physical Frames    | 256           |
| Phase 2 Physical Frames    | 128           |
| Page Replacement (Phase 2) | LRU           |
| Backing Store Size         | 65,536 bytes  |
| Logical Addresses          | 1,000         |

## Testing

The repository includes reference CSV files and a testing script to verify the correctness of both memory configurations.

### Running the Test Script

Execute the following commands from the project directory:

```bash
chmod +x test.sh
./test.sh
```

The script tests both project phases:

| Phase   | Physical Frames | Generated Output |
| ------- | --------------: | ---------------- |
| Phase 1 |             256 | `output256.csv`  |
| Phase 2 |             128 | `output128.csv`  |

The generated output is compared against the provided reference files:

- `correct256.csv` – Expected output for Phase 1.
- `correct128.csv` – Expected output for Phase 2.

### Cleaning the Build

To remove compiled object files and executables before rebuilding:

```bash
make clean
```
## Repository Contents

The repository includes:

- C source files implementing the Memory Management Unit (MMU) simulator.
- Makefile for compiling the MMU program.
- BACKING_STORE.bin containing the binary backing store used for virtual memory.
- addresses.txt containing the logical addresses to be translated.
- `test.sh` for automated testing of both project phases.
- correct128.csv and correct256.csv containing reference outputs for comparing the results of the 128-frame and 256-frame configurations.

# Assignment 3: Virtual Memory Manager

Dylan Mitic

## Design Overview

At a high level here is what the core program files do: 

- `vmmgr.cpp` parses the command-line options and starts the simulator.
- core.cpp opens the trace and backing store and runs the simulation. 
- address_translation.cpp looks up each page in the TLB and page table, then calls the pager when a page fault occurs.

File structure:

```text
assignment_3/
├── makefile                  # Build and test commands
├── BACKING_STORE.bin         # Page data loaded on demand
├── README.md                   # You are here 
├── .gitignore              
├── src/
│   ├── vmmgr.cpp             # Command-line entry point
│   ├── core.{cpp,h}           # File setup and simulation loop
│   ├── address_translation.{cpp,h}
│   ├── page_table.h           # Page-to-frame mappings
│   ├── tlb.{cpp,h}            # Cache of recent translations
│   ├── paging.{cpp,h}        # Page loading and frame reuse
│   ├── replacement.{cpp,h}   # Victim selection for paging and the TLB
│   ├── reporting.{cpp,h}      # Console output and CSV logging
│   └── simulator_config.h    # Memory layout and default options
├── utils/
│   └── input_parsing.{cpp,h}  # Command-line options and address trace parsing
└── tests/
    ├── fixtures/addresses.txt
    └── unit/                  # Input, mapping, paging, and reporting tests
```

## Build & Run Instructions

The build requires `make` and a C++17-capable compiler available as `g++`.

From the `programming_assignments` directory, build and run the simulator like this.

```sh
cd assignment_3
make
./vmmgr
```

With no arguments, `./vmmgr` runs `tests/fixtures/addresses.txt` with LRU TLB replacement, FIFO page replacement, and 256 frames. To select a different trace or override the defaults, pass a trace file followed by any options.

```sh
./vmmgr <trace-file> [-tlb lru|random] [-page fifo|lru|random] [-frames 128|256]

# Run the bundled trace with 128 frames
./vmmgr tests/fixtures/addresses.txt -frames 128
```

To compile without `make`, run this command from `assignment_3`.

```sh
g++ -Isrc -Iutils -std=c++17 -Wall -Wextra -pedantic \
    src/vmmgr.cpp src/core.cpp src/address_translation.cpp src/paging.cpp \
    src/tlb.cpp src/replacement.cpp src/reporting.cpp utils/input_parsing.cpp -o vmmgr
```

A few other notes: 

- The random replacement policy uses a fixed seed so I could compare and repeat runs
- Each run overwrites `results.csv`, so rename the file before running another configuration if you want to keep both.

## A few notes on make commands for this project

- `make` — Build `./vmmgr`.
- `make run` — Build if needed and run the sample trace with default settings.
- `make test` — Build and run the unit tests.
- `make clean` — Remove `vmmgr`, the test executables, and `results.csv`.

## Performance Analysis

### Workloads and measurements

To do my workload analysis, I ran four traces with 128 and 256 frames and all three page replacement policies. The sequential trace has 65,536 addresses, and the other three have 1,000 each. I kept the TLB policy at LRU for all 24 runs so the page policys could be compared.

For each run I started with empty physical memory and an empty 16-entry TLB. I divided page faults and TLB hits by the total number of accesses to get their rates and counted a replacement each time a page was evicted from physical memory.

All four workloads forced evictions at 128 frames. However, at 256 frames all pages fit, so I used those runs as the baseline for measuring the effect of reducing memory.

I used the random trace supplied with the assignment and created three more: 

- The sequential trace reads addresses 0 through 65,535 in order.
- The looping trace reads pages 0 through 7, then reads two new pages. 
- The stride trace advances 256 bytes at a time.

#### 128 frames

| Workload | Page policy | Page-fault rate | TLB hit rate | Page replacements |
| --- | --- | ---: | ---: | ---: |
| Supplied random | FIFO | 53.8% | 5.5% | 410 |
| Supplied random | LRU | 53.9% | 5.5% | 411 |
| Supplied random | Random | 53.6% | 5.7% | 408 |
| Sequential | FIFO | 0.4% | 99.6% | 128 |
| Sequential | LRU | 0.4% | 99.6% | 128 |
| Sequential | Random | 0.4% | 99.6% | 128 |
| Looping | FIFO | 21.6% | 78.4% | 88 |
| Looping | LRU | 20.8% | 79.2% | 80 |
| Looping | Random | 21.5% | 78.5% | 87 |
| Stride | FIFO | 100.0% | 0.0% | 872 |
| Stride | LRU | 100.0% | 0.0% | 872 |
| Stride | Random | 84.2% | 0.0% | 714 |

#### 256-frame baseline

FIFO, LRU, and Random each gave these results.

| Workload | Page-fault rate | TLB hit rate | Page replacements |
| --- | ---: | ---: | ---: |
| Supplied random | 24.4% | 5.5% | 0 |
| Sequential | 0.4% | 99.6% | 0 |
| Looping | 20.8% | 79.2% | 0 |
| Stride | 25.6% | 0.0% | 0 |

### Which page replacement policy performs best under high locality?

I tested high locality by repeating the same eight pages before reading two new ones. I tested with 128 frames so we would have less space available in RAM. My experiments showed that, as you might expect, the LRU page replacement kept the eight frequently used pages in RAM after their first loads. As a result, it had the lowest page-fault rate at **20.8%** and the highest TLB hit rate at **79.2%**. Each of the 208 distinct pages faulted on its first access, but i'd consider this expected since they hadn't been cached yet. 

### When does LRU page replacement outperform FIFO?

LRU is helpful when a page was loaded many requests ago and is still requested frequently. We saw this in our examples in class, and it appears to be the same case in the experiments I ran. To compare the two when RAM fills up, FIFO considers when a page was loaded, so even a page accessed on the last request can reach the front of the eviction order and be evicted. In this scenario, LRU would outperform FIFO. The data supported this with LRU having **208 faults and 80 replacements** and FIFO having **216 faults and 88 replacements** because it evicted the eight frequently used pages and had to load them again.

### When does Random page replacement perform similarly to FIFO and LRU?

On the supplied random trace (that was given with the assignment) with 128 frames, Random had **536 faults**, FIFO had **538**, and LRU had **539**. Their replacement counts were also close, ranging from **408 to 411**. My guess is that a recent access was a weak clue about which page would be needed again soon and therefore, random, outperformed the other algoritmns in this case. I infered this from the fact that requests were spread across 244 pages, and even the eight most frequently used pages accounted for only 76 of the 1,000 requests.

### How does reducing memory size affect performance?

With FIFO page replacement on the supplied trace, cutting memory from 256 to 128 frames raised the fault rate from **24.4% to 53.8%** and increased replacements from **0 to 410**. The TLB hit rate stayed at **5.5%** in both runs. The difference, however, showed up after a TLB miss. With 256 frames, the requested page was more likely to still be in RAM, so the simulator went to the backing store less often, as you might expect and as we went over in the class slides.
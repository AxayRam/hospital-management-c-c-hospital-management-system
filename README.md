# Hospital Management System in C

![Language](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Architecture](https://img.shields.io/badge/Architecture-Multi--File%20Modular-0D9488?style=flat-square)
![Data Structures](https://img.shields.io/badge/Data%20Structures-Dynamic%20Arrays%20%7C%20Linked%20List%20%7C%20Queue%20%7C%20Stack-EA580C?style=flat-square)
![Storage](https://img.shields.io/badge/Persistence-4%20Binary%20Files-16A34A?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Linux%20GCC-334155?style=flat-square&logo=linux&logoColor=white)

A modular, multi-file **Hospital Management System** engineered in **C** that cleanly separates hospital administration (**Owner Portal**) from daily clinical operations (**User / Patient Portal**). The application combines nested dynamic arrays, a singly linked list, a FIFO waiting queue, and a LIFO consultation history stack with persistent binary storage across four dedicated `.data` files.

> **Author:** [AxayRam (RAM AXAY)](https://github.com/AxayRam)

---

## Table of Contents

| # | Section | Overview |
| :---: | :--- | :--- |
| `01` | [Executive Overview & Engineering Highlights](#executive-overview--engineering-highlights) | Design goals, modular boundaries, heap memory model, and reliability highlights |
| `02` | [System Architecture](#system-architecture) | Visual architecture diagram and responsibility split across `.c` and `.h` files |
| `03` | [Execution & Authentication Flow](#execution--authentication-flow) | High-level & detailed flowcharts for startup hydration, PIN checks, and lockouts |
| `04` | [Patient Lifecycle & Clinical Workflow](#patient-lifecycle--clinical-workflow) | Step-by-step clinical workflow from registration to queue triage and consultation |
| `05` | [Data Structures & Binary Persistence Mapping](#data-structures--binary-persistence-mapping) | Visual mapping of arrays, linked list, FIFO queue, LIFO stack, and `.data` files |
| `06` | [Core Features](#core-features) | Detailed capabilities of the Owner Administration Portal and User / Patient Portal |
| `07` | [Binary File Schema & Memory Layout](#binary-file-schema--memory-layout) | Core C `struct` definitions and sequential byte-level binary file formats |
| `08` | [Module & Function Reference](#module--function-reference) | Complete function-by-function API table across `hospital.c`, `owner.c`, and `patient.c` |
| `09` | [Project File Structure](#project-file-structure) | Repository directory tree covering source files, headers, and diagram assets |
| `10` | [Build, Run & Usage Guide](#build-run--usage-guide) | Linux/GCC prerequisites, compilation commands, and first-run setup walkthrough |
| `11` | [Menu & Credential Reference](#menu--credential-reference) | Default PINs, lockout policy, and full Owner & Patient command reference tables |
| `12` | [Engineering Notes, Limitations & Future Roadmap](#engineering-notes-limitations--future-roadmap) | Code-review observations, platform constraints, edge cases, and planned improvements |

---

## Executive Overview & Engineering Highlights

This system models a real-world clinical intake and department administration workflow without external databases or third-party frameworks. Every subsystem is built on explicit heap memory management and deterministic binary file I/O:

- **Clear Separation of Concerns:** Entry control and authentication live in `hospital.c`, hospital/department/doctor administration lives in `owner.c`, patient/queue/history operations live in `patient.c`, and shared data contracts + `extern` state declarations live in `hospital.h`.
- **Hybrid Dynamic Memory Model:** Combines contiguous dynamically resized arrays (`department *depa` and `doctor_data *doc` via `malloc`/`realloc`/`memmove`) with pointer-linked structures (`pd *node`, `front`/`rear` queue, `top` stack).
- **Decoupled Binary Persistence:** State is persisted across four binary files (`hospital_owner.data`, `patient_list.data`, `patient_queue.data`, `patient_consulted.data`) and hydrated automatically at startup.
- **Pointer Sanitization on Deserialization:** Linked-list nodes serialized with `fwrite` have their stale on-disk `next` pointers explicitly cleared (`newnode->next = NULL`) upon reload in `read_pd_nodes()` before reconstructing valid heap links.
- **Cascading Data Integrity:** Removing a patient by ID (`delete_petient`) atomically purges the record across the registered list, waiting queue (recomputing `rear`), and consulted stack, then immediately synchronizes all three patient files.
- **Role-Based Access & Operational Guards:** Enforces separate Owner (`1234`) and User (`1111`) PINs with a 3-attempt lockout (`exit(0)`), protects the `EMERGENCY` department at index `0` from deletion, and blocks User Portal entry until at least one department exists (`depa_cnt > 0`).

---

## System Architecture

The diagram below illustrates how the entry controller (`hospital.c`) coordinates the two domain modules (`owner.c` and `patient.c`) through shared structs in `hospital.h`, and how each module maps to its binary persistence files.

![System Architecture — How Files Work](assets/system-architecture.jpg)

### Architectural Boundaries

| File | Responsibility | Shared State Owned / Consumed |
| :--- | :--- | :--- |
| `hospital.h` | Central header with standard includes, struct definitions (`doctor_data`, `department`, `pd`), and `extern` globals | Declares `depa_cnt`, `front`, `rear`, `top`, `id` |
| `hospital.c` | Program entry point (`main`), startup hydration, first-run hospital naming, PIN verification, lockout enforcement, and menu dispatch | Owns local `depa`, `node`, `hos_name[100]`, `depart[5]` |
| `owner.h` / `owner.c` | Department and doctor CRUD, dynamic array compaction (`memmove` + `realloc`), and `hospital_owner.data` I/O | Defines `int depa_cnt = 0;` |
| `patient.h` / `patient.c` | Patient registration, directory traversal, ID lookup, FIFO queue, LIFO history stack, cascading deletion, and 3-file I/O | Defines `pd *front`, `*rear`, `*top`, and `int id = 1;` |

---

## Execution & Authentication Flow

### High-Level Program Flow

![Program Flow — Simple Flow](assets/program-flow.jpg)

### Detailed Runtime & Auth Flowchart

The flowchart below details the complete control path from process startup through file hydration, first-run configuration, 3-strike PIN checks, operational guards, and portal menus:

![Detailed Runtime and Auth Flowchart](assets/detailed-execution-flowchart.svg)

### Startup & Control Sequence

1. **Hydration (`main`):** Calls `read_data(depart, hos_name)` and `read_patient_data()`. If `hospital_owner.data` exists (`depa != NULL`), `flag` and `flag1` are set to `1`, bypassing initial setup prompts.
2. **First-Run Bootstrap:** When `flag1 == 0`, the application prompts once for `hos_name` (`fgets`, up to 99 chars) and strips the trailing newline.
3. **Main Menu Loop (`s1`):** Presents `1: owner login`, `2: user login`, `3: exit`.
4. **Owner Path (`k == 1`):** Validates PIN `1234` (up to 3 attempts, warning on the 2nd failure). On first setup (`flag == 0`), invokes `owner_input_depa()` and `doctor_input_data()` before entering the Owner Menu (`E, D, C, R, P, S, Q`).
5. **User Path (`k == 2`):** Checks `depa_cnt == 0` first; if no departments exist, prints `NO INFORMATION AVAILABLE` and returns to `s1`. Otherwise validates PIN `1111` (up to 3 attempts), renders `wellcome_hospital()`, and enters the Patient Menu (`1..9`).

---

## Patient Lifecycle & Clinical Workflow

![Patient Working Flow — Step by Step](assets/patient-flow.jpg)

1. **Step 1 — Register (`Option 1`):** `add_petient()` allocates a `pd` node, assigns `id++`, captures `name`, `age`, and `disease`, appends it to the tail of the singly linked list (`node`), and auto-saves all patient files.
2. **Step 2 — Enqueue (`Option 4`):** `enqueue_petient()` verifies the patient ID exists in `node`, rejects duplicate entries already present in `front`, allocates a heap copy, and appends it to `rear` of the FIFO waiting queue.
3. **Step 3 — Call Next & Record History (`Option 5` & `Option 6`):** `dequeue_petient()` removes the patient at `front` (updating `rear = NULL` if the queue empties) and pushes that exact node directly onto `top` of the LIFO consulted stack (`O(1)` zero-allocation transfer). `peek_petient()` (`Option 6`) inspects `top` without popping.
4. **Cascading Delete (`Option 7`):** `delete_petient()` calls `remove_id()` across `node`, `front`, and `top`, recalculates `rear`, and immediately persists the updated state.

---

## Data Structures & Binary Persistence Mapping

![In-Memory Data Structures and Binary Persistence Mapping](assets/data-structures-persistence.svg)

### Complexity & Capacity Summary

| Component | In-Memory Structure | Capacity / Constraints | Lookup / Mutation Complexity | Persistence File |
| :--- | :--- | :--- | :--- | :--- |
| **Departments** | Dynamic Array (`department *depa`) + `depart[5]` | Max **5** departments; index `0` locked to `EMERGENCY` | Access `O(1)` / Delete shift `O(D)` (`D <= 5`) | `hospital_owner.data` |
| **Doctors** | Nested Dynamic Array (`doctor_data *doc`) | Max **5** doctors per department | Append `O(1)` amortized / Remove shift `O(K)` (`K <= 5`) | `hospital_owner.data` |
| **Registered Patients** | Singly Linked List (`pd *node`) + `int id` | Unbounded (heap-limited); auto-increment `id` from `1` | Append `O(N)` / Search `O(N)` / Delete `O(N)` | `patient_list.data` |
| **Waiting Queue** | FIFO Linked Queue (`pd *front`, `pd *rear`) | Unbounded; duplicate patient IDs rejected | Enqueue `O(1)` (after `O(Q)` dup check) / Dequeue `O(1)` | `patient_queue.data` |
| **Consulted History** | LIFO Linked Stack (`pd *top`) | Unbounded; latest consulted patient at `top` | Push `O(1)` / Peek `O(1)` / Delete `O(H)` | `patient_consulted.data` |

---

## Core Features

### Owner Portal (Administration)
- **Hospital Initialization:** Captures the hospital name on first run (`hos_name[100]`) and initializes `1` to `5` departments, automatically locking slot `0` as `EMERGENCY`.
- **Department CRUD:**
  - `add_department()` appends a new department (blocking duplicates of `"EMERGENCY"` / `"emergency"` and enforcing the 5-department cap).
  - `delete_department()` deletes indices `1..depa_cnt - 1`, frees its `doc` array, compacts `depa` and `depart` via `memmove()`, and shrinks memory with `realloc()`. Index `0` (`EMERGENCY`) is strictly protected.
- **Doctor CRUD:**
  - `doctor_input_data()`, `doctor_input()`, and `add_doctor_data_into_department()` capture doctor name (`doct_name[20]`), degree (`deg[10]`), consultation fee (`fee`), and years of experience (`exper`) up to 5 doctors per department.
  - `remove_doctor_data_into_department()` shifts remaining doctors via `memmove()` and shrinks the allocation via `realloc()`.
- **Explicit Persistence:** `save_data()` writes the complete hospital, department, and doctor hierarchy to `hospital_owner.data`.

### User / Patient Portal (Operations)
- **Hospital Directory Banner:** `wellcome_hospital()` greets the user with the hospital name and lists every active department and its assigned doctors.
- **Patient Registration & Search:** `add_petient()`, `print_petient()`, and `search_petient()` manage patient demographics (`id`, `name`, `age`, `disease`) with space-aware input (`scanf(" %19[^\n]", ...)`).
- **Triage Waiting Queue:** `enqueue_petient()` ensures only registered patients can enter the queue and prevents the same patient ID from queuing twice concurrently.
- **Consultation Dispatch & History:** `dequeue_petient()` transfers the next patient from the FIFO queue to the LIFO history stack; `peek_petient()` retrieves the most recently consulted patient in `O(1)` time.
- **Multi-File Auto-Persistence:** Options `1` (Register), `4` (Enqueue), `5` (Call Next), and `7` (Delete) automatically trigger `save_patient_data()`, while Option `8` provides an explicit manual save.

---

## Binary File Schema & Memory Layout

### Core C Structures (`hospital.h`)

```c
typedef struct {
    char doct_name[20]; // Doctor name (up to 19 chars + '\0')
    char deg[10];       // Qualification/degree (up to 9 chars + '\0')
    int fee;            // Consultation fee (RS)
    int exper;          // Years of experience
} doctor_data;

typedef struct {
    char depa_name[20]; // Department name (up to 19 chars + '\0')
    doctor_data *doc;   // Heap array of doctors in this department
} department;

typedef struct pd {
    int id;             // Auto-incremented unique patient ID
    char name[20];      // Patient name (up to 19 chars + '\0')
    int age;            // Patient age in years
    char disease[20];   // Condition/disease (up to 19 chars + '\0')
    struct pd *next;    // Pointer to next node in list / queue / stack
} pd;
```

### Binary File Formats

| File Name | Write Function | Sequential Binary Layout | Reload Behavior |
| :--- | :--- | :--- | :--- |
| `hospital_owner.data` | `save_data()` | `hos_name[100]` -> `depa_cnt (int)` -> for each dept `0..depa_cnt-1`: `depa_name[20]` -> `depart[i] (int)` -> `depart[i] * sizeof(doctor_data)` | `read_data()` allocates `depa` and each `depa[i].doc` on the heap; returns `NULL` if file is absent |
| `patient_list.data` | `save_patient_data()` | `id (int)` -> `N * sizeof(pd)` structs (`write_pd_nodes`) | `read_patient_data()` restores `id` counter and rebuilds `node` list with sanitized `next` pointers |
| `patient_queue.data` | `save_pd_file()` | `M * sizeof(pd)` structs in FIFO front-to-rear order | `read_pd_file("patient_queue.data", &rear)` restores both `front` and `rear` |
| `patient_consulted.data` | `save_pd_file()` | `K * sizeof(pd)` structs in LIFO top-to-bottom order | `read_pd_file("patient_consulted.data", NULL)` restores `top` |

---

## Module & Function Reference

### `hospital.c` (Controller & Auth)

| Symbol | Role |
| :--- | :--- |
| `int main(void)` | Hydrates owner & patient binary files, prompts hospital name on first run, enforces 3-attempt PIN authentication for Owner (`1234`) and User (`1111`), and dispatches Owner/Patient menus. |

### `owner.c` / `owner.h` (Hospital Administration)

| Function | Description |
| :--- | :--- |
| `void save_data(department *depa, int *depart, char *hos_name)` | Serializes hospital name, department count, department names, doctor counts, and doctor arrays to `hospital_owner.data`. |
| `department *read_data(int *depart, char *hos_name)` | Deserializes `hospital_owner.data` into heap-allocated arrays; returns `NULL` on first run. |
| `void *owner_input_depa(department *depa)` | Initial setup for `1..5` departments; locks slot `0` as `"EMERGENCY"` and rejects duplicate `"EMERGENCY"` names. |
| `void doctor_input_data(department *depa, int *depart)` | Collects `1..5` initial doctors for every configured department. |
| `void *add_department(department *depa)` | Reallocates `depa` for one additional department and reads its validated name. |
| `void doctor_input(department *depa, int *depart)` | Collects `1..5` doctors for a newly added department and increments `depa_cnt`. |
| `void *delete_department(department *depa, int *depart)` | Deletes a department (`1..depa_cnt-1`), frees its doctors, shifts arrays with `memmove`, and shrinks `depa`. |
| `void *add_doctor_data_into_department(department *depa, int *depart)` | Appends additional doctors into a chosen department up to the 5-doctor limit. |
| `void *remove_doctor_data_into_department(department *depa, int *depart)` | Removes a doctor by index from a chosen department using `memmove` and `realloc`. |
| `void print(department *depa, int *depart, char *hos_name)` | Prints the hospital header, all departments, and doctor profiles. |
| `void print_menu(void)` | Displays the Owner Portal command menu (`E, D, C, R, P, S, Q`). |

### `patient.c` / `patient.h` (Clinical Operations)

| Function | Description |
| :--- | :--- |
| `void printmenu1(department *depa)` | Prints each department prefixed by its initial letter. |
| `void print_department(department *depa, int i, int *depart)` | Prints one department and its assigned doctors. |
| `void wellcome_hospital(department *depa, int *depart, char *hos_name)` | Displays the welcome banner and full department/doctor directory on User login. |
| `void print_menu1(void)` | Displays the Patient Portal menu (`1..9`). |
| `void show_one(pd *p)` | Prints a single patient's `id`, `name`, `age`, and `disease` on one line. |
| `int get_num(void)` | Helper to read an integer from `stdin`. |
| `pd *add_petient(pd *node)` | Allocates a new `pd` node with auto-incremented `id` and appends it to the registered list. |
| `void print_petient(pd *node)` | Traverses and prints all registered patients. |
| `void search_petient(pd *node)` | Searches the registered list by patient ID and prints the matching record. |
| `pd *find_petient(pd *list, int pid)` | Generic linked-list lookup returning the matching `pd *` node or `NULL`. |
| `int remove_id(pd **list, int pid)` | Generic linked-list deletion removing and freeing the node matching `pid`; returns `1` if removed, `0` otherwise. |
| `void delete_petient(pd **node)` | Cascading delete across `node`, `front`, and `top`, followed by `rear` recomputation. |
| `void enqueue_petient(pd *node)` | Enqueues a registered patient (if not already queued) at `rear` of the FIFO queue. |
| `void dequeue_petient(void)` | Dequeues `front` for consultation and pushes the node onto `top` of the LIFO history stack. |
| `void peek_petient(void)` | Displays the most recently consulted patient (`top`) without modifying the stack. |
| `void save_patient_data(pd *node)` | Saves `id` + registered list (`patient_list.data`), queue (`patient_queue.data`), and history (`patient_consulted.data`). |
| `pd *read_patient_data(void)` | Restores `id`, registered list, queue (`front`/`rear`), and consulted stack (`top`) from the three binary files. |

---

## Project File Structure

```text
HOSPITAL_MANAGMENT/
├── assets/
│   ├── system-architecture.jpg           # High-level modular architecture diagram
│   ├── program-flow.jpg                  # Simple end-to-end execution flow diagram
│   ├── detailed-execution-flowchart.svg  # Detailed runtime, auth, lockout & menu flowchart
│   ├── patient-flow.jpg                  # Step-by-step clinical queue & consultation flow
│   └── data-structures-persistence.svg   # Heap structures & 4-file binary persistence map
├── hospital.h                            # Shared structs (doctor_data, department, pd) & extern globals
├── hospital.c                            # Entry point, startup hydration, auth & menu controllers
├── owner.h                               # Owner module function prototypes
├── owner.c                               # Department/doctor CRUD & hospital_owner.data I/O
├── patient.h                             # Patient list, FIFO queue, LIFO stack & 3-file persistence prototypes
├── patient.c                             # Patient operations & multi-file binary serialization
└── README.md                             # Project documentation
```

---

## Build, Run & Usage Guide

### Prerequisites

- **OS:** Linux (or **WSL / Ubuntu** on Windows)
- **Compiler:** `gcc` or `cc` with **glibc**
  > **Platform Note:** `hospital.c` and `owner.c` include `<stdio_ext.h>` for `__fpurge(stdin)`, which is a glibc/Linux extension and is not available natively in Windows MinGW or MSVC.

### Compile & Execute

1. **Clone the repository:**
   ```bash
   git clone https://github.com/AxayRam/<your-repo-name>.git
   cd <your-repo-name>
   ```

2. **Compile all translation units:**
   ```bash
   gcc -Wall -Wextra hospital.c owner.c patient.c -o hospital
   ```
   *(Or using `cc`: `cc hospital.c owner.c patient.c -o hospital`)*

3. **Run the binary:**
   ```bash
   ./hospital
   ```

### First-Run Quick Walkthrough

1. Enter the hospital name when prompted (e.g., `City Care Hospital`).
2. Select `1` (**Owner Login**) and enter PIN `1234`.
3. Configure `1` to `5` initial departments (slot `0` is automatically assigned `EMERGENCY`) and `1` to `5` doctors per department.
4. Press `S` in the Owner Menu to persist `hospital_owner.data`, then press `Q` to return to the Main Menu.
5. Select `2` (**User Login**) and enter PIN `1111` to view the hospital directory and begin registering, queuing, and consulting patients.

---

## Menu & Credential Reference

### Default Credentials

| Portal | Default PIN | Lockout Policy | Precondition |
| :--- | :---: | :--- | :--- |
| **Owner Login** | `1234` | Warns on 2nd failure; exits (`exit(0)`) on 3rd failure | None |
| **User / Patient Login** | `1111` | Warns on 2nd failure; exits (`exit(0)`) on 3rd failure | Requires `depa_cnt > 0` |

### Owner Menu (`owner.c`)

| Key | Action | Notes |
| :---: | :--- | :--- |
| `E` / `e` | Add a new department and its doctors | Enforces max **5** departments; rejects duplicate `EMERGENCY` |
| `D` / `d` | Delete a department | Valid for indices `1..depa_cnt-1`; `EMERGENCY` at `0` is protected |
| `C` / `c` | Add doctor(s) to an existing department | Enforces max **5** doctors per department |
| `R` / `r` | Remove a doctor from a department | Shifts remaining doctors left (`memmove`) and shrinks buffer |
| `P` / `p` | Print hospital name, departments, and all doctors | Read-only summary view |
| `S` / `s` | Save owner configuration to `hospital_owner.data` | Required to persist owner-side edits across restarts |
| `Q` / `q` | Return to Main Menu | Jumps back to `s1` |

### User / Patient Menu (`patient.c`)

| Option | Action | Auto-Saves? |
| :---: | :--- | :---: |
| `1` | Register a new patient (appends to linked list with auto-ID) | Yes |
| `2` | View all registered patients | No |
| `3` | Search for a patient by ID | No |
| `4` | Add a registered patient to the waiting queue (FIFO, no duplicates) | Yes |
| `5` | Call next patient from queue & push onto consulted history stack | Yes |
| `6` | View last consulted patient (`peek` top of stack) | No |
| `7` | Delete a patient by ID from list, queue, and consulted history | Yes |
| `8` | Manually save all 3 patient binary files | Yes |
| `9` | Return to Main Menu | No |

---

## Engineering Notes, Limitations & Future Roadmap

From a code review perspective, the current implementation exhibits clear structural design choices along with known edge cases suitable for future hardening:

### Known Limitations & Technical Notes
1. **Linux / glibc Dependency (`<stdio_ext.h>`):** `__fpurge(stdin)` is non-standard and restricts native compilation on Windows/macOS. Replacing it with a portable input-drain loop (`int ch; while ((ch = getchar()) != '\n' && ch != EOF);`) would make the codebase ANSI/ISO C portable.
2. **Manual Owner Save vs. Patient Auto-Save:** Patient mutations (`1, 4, 5, 7`) auto-save immediately, whereas Owner mutations (`E, D, C, R`) stay in RAM until `S` is explicitly chosen.
3. **Zero-Count `realloc` Edge Case:** In `remove_doctor_data_into_department()`, removing the last doctor sets `depart[k] = 0` and calls `realloc(depa[k].doc, 0)`, whose return value is implementation-defined (`NULL` or minimum pointer). Guarding `depart[k] == 0` with `free(depa[k].doc); depa[k].doc = NULL;` is safer.
4. **ABI-Coupled Binary Serialization:** `fwrite(cur, sizeof(pd), 1, fp)` writes raw struct padding and pointer bytes to disk. While `read_pd_nodes()` safely resets `newnode->next = NULL` on load, binary `.data` files are tied to the compiling host's struct alignment and word size.
5. **Input Validation & Bounds:** Numeric prompts use `scanf("%d", ...)` without checking the return count for non-integer input, and string buffers are capped at `19` chars (`doct_name`, `depa_name`, `name`, `disease`) and `9` chars (`deg`).
6. **Hardcoded Credentials:** PINs `1234` and `1111` are stored in plaintext in `hospital.c`.

### Planned Enhancements
- Replace `__fpurge(stdin)` with a cross-platform stdin flushing utility and add a `Makefile`.
- Add `scanf` return-value validation to prevent infinite loops on malformed non-numeric input.
- Hash and persist configurable Owner/User PINs inside `hospital_owner.data`.
- Serialize `pd` fields individually (removing struct-padding/ABI coupling) or add CSV/JSON export.
- Free all heap allocations cleanly before `exit(0)` for zero-leak Valgrind verification.

---

## Author

Developed by **[AxayRam (RAM AXAY)](https://github.com/AxayRam)**.

# Hospital Management System in C

![Language](https://img.shields.io/badge/Language-C-blue?style=flat-square&logo=c)
![Architecture](https://img.shields.io/badge/Architecture-Multi--File%20Modular-teal?style=flat-square)
![Data Structures](https://img.shields.io/badge/Data%20Structures-Linked%20List%20%7C%20Queue%20%7C%20Stack-orange?style=flat-square)
![Storage](https://img.shields.io/badge/Storage-Binary%20File%20Persistence-green?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Linux%20(GCC)-lightgrey?style=flat-square&logo=linux)

A modular, multi-file **Hospital Management System** written in **C** that separates administration (**Owner Portal**) and daily clinical operations (**User / Patient Portal**) using dynamic memory allocation, linked lists, FIFO queues, LIFO stacks, and persistent binary file storage across separate data files.

> **Author:** [AxayRam (RAM AXAY)](https://github.com/AxayRam)

---

## Table of Contents

- [Features](#features)
- [System Architecture](#system-architecture)
- [Program Flow & Working](#program-flow--working)
- [Data Structures & File Persistence](#data-structures--file-persistence)
- [Project File Structure](#project-file-structure)
- [How to Compile & Run](#how-to-compile--run)
- [Default Credentials](#default-credentials)
- [Menu Reference](#menu-reference)

---

## Features

### Owner Portal (Administration)
- **Hospital Initialization:** Captures the hospital name on first launch and automatically sets `EMERGENCY` as the default protected department.
- **Department Management:** Supports up to **5 departments** (`owner_input_depa`, `add_department`, `delete_department`), protecting the `EMERGENCY` department from deletion.
- **Doctor Management:** Supports up to **5 doctors per department** with name, degree, consultation fee, and years of experience (`doctor_input_data`, `add_doctor_data_into_department`, `remove_doctor_data_into_department`).
- **Owner Persistence:** Saves and reloads the hospital name, departments, and doctor arrays to `hospital_owner.data`.

### User / Patient Portal (Operations)
- **Patient Registration (Singly Linked List):** Registers patients with auto-incrementing IDs, name, age, and disease, with full list viewing and ID search.
- **Waiting Queue (FIFO Queue):** Enqueues registered patients (`front` / `rear`) without allowing duplicate queue entries.
- **Consultation History (LIFO Stack):** Dequeues the next waiting patient for consultation and pushes the record onto the history stack (`top`) for instant lookup via *Last Consulted*.
- **Cascading Deletion:** Deleting a patient by ID removes their record from the registered list, waiting queue, and consultation history simultaneously.
- **Multi-File Patient Persistence:** Automatically saves and loads registered patients, waiting queue, and consulted history in **three separate binary files**.

---

## System Architecture

![System Architecture](assets/system-architecture.jpg)

```mermaid
flowchart TD
    Main["hospital.c (Main Controller & Auth)"]
    Hdr["hospital.h (Shared Structs & Externs)"]
    Owner["owner.c / owner.h (Departments & Doctors)"]
    Patient["patient.c / patient.h (Patients, Queue & History)"]

    OwnerDB[("hospital_owner.data")]
    ListDB[("patient_list.data")]
    QueueDB[("patient_queue.data")]
    ConsultDB[("patient_consulted.data")]

    Hdr -. included by .-> Main
    Hdr -. included by .-> Owner
    Hdr -. included by .-> Patient

    Main --> Owner
    Main --> Patient

    Owner -- "save_data / read_data" --> OwnerDB
    Patient -- "Registered List + next ID" --> ListDB
    Patient -- "FIFO Waiting Queue" --> QueueDB
    Patient -- "LIFO Consulted Stack" --> ConsultDB
```

---

## Program Flow & Working

![Program Flow](assets/program-flow.jpg)

```mermaid
flowchart TD
    Start(["START"]) --> Load["Load Saved Data (read_data, read_patient_data)"]
    Load --> CheckName{"First Run? (depa == NULL)"}
    CheckName -- Yes --> AskName["Enter Hospital Name"]
    CheckName -- No --> MainMenu
    AskName --> MainMenu["Main Menu (1: Owner, 2: User, 3: Exit)"]

    MainMenu -- "1" --> OwnerAuth{"Owner PIN == 1234? (Max 3 Tries)"}
    OwnerAuth -- "Fail x3" --> Exit(["EXIT"])
    OwnerAuth -- "Pass (First Run)" --> Setup["Setup Departments (1-5) & Doctors (1-5/Dept)"]
    Setup --> OwnerMenu
    OwnerAuth -- "Pass (Existing)" --> OwnerMenu["Owner Menu (E, D, C, R, P, S, Q)"]
    OwnerMenu -- "S" --> SaveOwner["Save hospital_owner.data"]
    SaveOwner --> OwnerMenu
    OwnerMenu -- "Q" --> MainMenu

    MainMenu -- "2" --> CheckDepa{"depa_cnt > 0?"}
    CheckDepa -- No --> MainMenu
    CheckDepa -- Yes --> UserAuth{"User PIN == 1111? (Max 3 Tries)"}
    UserAuth -- "Fail x3" --> Exit
    UserAuth -- Pass --> Welcome["Show Departments & Doctors"]
    Welcome --> PatientMenu["Patient Menu (1-9)"]
    PatientMenu -- "1: Register" --> SaveAll["Auto-save 3 Patient Files"]
    PatientMenu -- "4: Enqueue" --> SaveAll
    PatientMenu -- "5: Call Next" --> SaveAll
    PatientMenu -- "7: Delete" --> SaveAll
    PatientMenu -- "8: Save Data" --> SaveAll
    SaveAll --> PatientMenu
    PatientMenu -- "9: Main Menu" --> MainMenu

    MainMenu -- "3" --> Exit
```

### Patient Consultation Lifecycle (Queue -> History)

```mermaid
sequenceDiagram
    participant List as Registered List (node)
    participant Queue as Waiting Queue (front/rear)
    participant Stack as Consulted Stack (top)
    participant Files as Binary Files (.data)

    Note over List,Files: 1. Register Patient (Option 1)
    List->>Files: Append node, increment id -> patient_list.data

    Note over List,Files: 2. Add to Queue (Option 4)
    List->>Queue: Copy patient record if not already queued
    Queue->>Files: Save FIFO queue -> patient_queue.data

    Note over List,Files: 3. Call Next Patient (Option 5)
    Queue->>Stack: Dequeue front & push onto top of stack
    Stack->>Files: Update patient_queue.data & patient_consulted.data
```

---

## Data Structures & File Persistence

| Component | Structure Used | Max Capacity / Behavior | Persistence File |
| :--- | :--- | :--- | :--- |
| **Departments** | Dynamic Array (`department *depa`) + `depart[5]` | Up to 5 departments (`EMERGENCY` at index `0`) | `hospital_owner.data` |
| **Doctors** | Dynamic Array (`doctor_data *doc`) per department | Up to 5 doctors per department | `hospital_owner.data` |
| **Registered Patients** | Singly Linked List (`pd *node`) | Dynamic; stores `id` counter + all nodes | `patient_list.data` |
| **Waiting Queue** | FIFO Linked Queue (`pd *front`, `pd *rear`) | Dynamic; unique IDs only | `patient_queue.data` |
| **Consulted History** | LIFO Linked Stack (`pd *top`) | Dynamic; latest consulted patient on top | `patient_consulted.data` |

---

## Project File Structure

```text
HOSPITAL_MANAGMENT/
├── assets/
│   ├── system-architecture.jpg   # System architecture diagram
│   └── program-flow.jpg          # End-to-end program flowchart
├── hospital.h                    # Shared structs (doctor_data, department, pd) & extern globals
├── hospital.c                    # Entry point, authentication, and main/sub-menu controllers
├── owner.h                       # Owner module function prototypes
├── owner.c                       # Department/doctor CRUD & hospital_owner.data file I/O
├── patient.h                     # Patient module function prototypes
├── patient.c                     # Patient list, FIFO queue, LIFO stack & 3-file persistence
└── README.md                     # Project documentation
```

---

## How to Compile & Run

> **Platform Note:** This project uses `<stdio_ext.h>` (`__fpurge(stdin)`), which is available on **Linux (glibc / GCC)**.

1. **Clone the repository:**
   ```bash
   git clone https://github.com/AxayRam/<your-repo-name>.git
   cd <your-repo-name>
   ```

2. **Compile all source files together:**
   ```bash
   cc hospital.c owner.c patient.c -o hospital
   ```
   *(Or using `gcc`:)*
   ```bash
   gcc -Wall -Wextra hospital.c owner.c patient.c -o hospital
   ```

3. **Run the application:**
   ```bash
   ./hospital
   ```

---

## Default Credentials

| Role | Default PIN | Lockout Policy |
| :--- | :---: | :--- |
| **Owner Login** | `1234` | Exits after 3 consecutive invalid attempts |
| **User Login** | `1111` | Exits after 3 consecutive invalid attempts |

---

## Menu Reference

### Owner Menu
| Key | Action |
| :---: | :--- |
| `E` / `e` | Add a new department and its doctors (max 5 departments) |
| `D` / `d` | Delete a department (`EMERGENCY` cannot be deleted) |
| `C` / `c` | Add doctor(s) to an existing department (max 5 doctors/department) |
| `R` / `r` | Remove a doctor from a department |
| `P` / `p` | Print hospital name, departments, and all doctors |
| `S` / `s` | Save owner data to `hospital_owner.data` |
| `Q` / `q` | Return to Main Menu |

### Patient / User Menu
| Option | Action |
| :---: | :--- |
| `1` | Register a new patient (auto-saves `patient_list.data`) |
| `2` | View all registered patients |
| `3` | Search for a patient by ID |
| `4` | Add a registered patient to the waiting queue (auto-saves `patient_queue.data`) |
| `5` | Call next patient from queue & record consultation (auto-saves queue & history) |
| `6` | View last consulted patient (`peek`) |
| `7` | Delete a patient by ID from list, queue, and history (auto-saves all 3 files) |
| `8` | Manually save all 3 patient data files |
| `9` | Return to Main Menu |

---

## Author

Developed by **[AxayRam (RAM AXAY)](https://github.com/AxayRam)**.

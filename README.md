# Hospital Management System in C

A modular, menu-driven **Hospital Management System** written in C using structures, dynamic memory allocation, linked lists, queues, stacks, and binary file persistence.

---

## Table of Contents

- [Features](#features)
- [Data Structures Used](#data-structures-used)
- [Project Structure](#project-structure)
- [Prerequisites & Compilation](#prerequisites--compilation)
- [Usage Guide](#usage-guide)
- [File Persistence](#file-persistence)
- [Default Credentials](#default-credentials)
- [Author](#author)

---

## Features

### 1. Owner Portal
- **First-Time Setup:** Configure hospital name, create 1–5 departments (index `0` is reserved for `EMERGENCY`), and add 1–5 doctors per department with name, degree, consultation fee, and years of experience.
- **Department Management:** Add new departments (`E`) up to a maximum of 5, or delete non-`EMERGENCY` departments (`D`).
- **Doctor Management:** Add doctors into any existing department (`C`, max 5 per department) or remove a doctor (`R`).
- **View & Save:** Print full hospital, department, and doctor details (`P`) and persist owner data to disk (`S`).

### 2. Patient / User Portal
- **Welcome Dashboard:** Displays the hospital banner along with all departments and doctors.
- **Patient Registration (`1`):** Register patients with auto-incremented IDs, name, age, and disease.
- **View & Search (`2`, `3`):** List all registered patients or search for a specific patient by ID.
- **Consultation Queue (`4`, `5`):** Add registered patients to a FIFO waiting queue (with duplicate protection) and call the next patient for consultation.
- **Consultation History (`6`):** View the most recently consulted patient using a LIFO stack.
- **Delete Patient (`7`):** Remove a patient by ID across the registered list, waiting queue, and consulted history.
- **Persistent Storage (`8`):** Automatically saves after registration, queueing, consultation, and deletion, with a manual save option as well.

### 3. Security & Validation
- Password-protected Owner and User portals with a **3-attempt lockout**.
- Blocks User login until at least one department is configured by the Owner.

---

## Data Structures Used

| Component | Data Structure | Purpose |
| --- | --- | --- |
| Departments (`depa`) | Dynamic Array (`malloc` / `realloc`) | Stores up to 5 departments and their `doctor_data` arrays |
| Doctors (`doc`) | Dynamic Array (`malloc` / `realloc`) | Stores up to 5 doctors per department |
| Registered Patients (`node`) | Singly Linked List | Stores all registered patient records |
| Waiting Queue (`front`, `rear`) | FIFO Linked Queue | Manages patients waiting for consultation |
| Consulted History (`top`) | LIFO Linked Stack | Tracks consulted patients (last consulted on top) |

---

## Project Structure

```text
HOSPITAL_MANAGMENT/
├── hospital.h              # Shared structs (doctor_data, department, pd) and extern globals
├── hospital.c              # Entry point (main), authentication, and menu routing
├── owner.h                 # Owner module function prototypes
├── owner.c                 # Department/doctor management and owner file I/O
├── patient.h               # Patient module function prototypes
├── patient.c               # Patient list, queue, history stack, and 3-file persistence
└── README.md               # Project documentation
```

---

## Prerequisites & Compilation

- **OS:** Linux (uses `<stdio_ext.h>` / `__fpurge(stdin)` from glibc)
- **Compiler:** `gcc` or `cc` (C99 or later)

Compile all source files together and run:

```bash
cc hospital.c owner.c patient.c -o hospital
./hospital
```

*(Or using `gcc`:)*

```bash
gcc -Wall -Wextra hospital.c owner.c patient.c -o hospital
./hospital
```

---

## Usage Guide

1. Launch `./hospital`.
2. On the first run, enter the **Hospital Name**.
3. Choose an option from the main menu:
   - `1` — **Owner Login** (set up departments/doctors and save with `S`)
   - `2` — **User Login** (register patients, manage queue, consult, and view history)
   - `3` — **Exit**

### Owner Menu Options

| Key | Action |
| --- | --- |
| `E` / `e` | Add a new department (max 5) |
| `D` / `d` | Delete a department (except `EMERGENCY`) |
| `C` / `c` | Add doctor(s) to a department |
| `R` / `r` | Remove a doctor from a department |
| `P` / `p` | Print hospital, department, and doctor details |
| `S` / `s` | Save owner data to `hospital_owner.data` |
| `Q` / `q` | Return to main menu |

### User / Patient Menu Options

| Choice | Action |
| --- | --- |
| `1` | Register patient |
| `2` | View all patients |
| `3` | Search patient by ID |
| `4` | Add patient to waiting queue |
| `5` | Call next patient (dequeue & push to consulted history) |
| `6` | View last consulted patient |
| `7` | Delete patient |
| `8` | Save patient data |
| `9` | Return to main menu |

---

## File Persistence

All data is stored in separate binary files in the working directory and automatically reloaded when the program starts:

| File | Contents |
| --- | --- |
| `hospital_owner.data` | Hospital name, department count, department names, and doctor records |
| `patient_list.data` | Next auto-increment patient `id` and all registered patients |
| `patient_queue.data` | Patients currently waiting in the consultation queue |
| `patient_consulted.data` | Consulted patient history stack |

---

## Default Credentials

| Role | Default Password |
| --- | --- |
| Owner Login | `1234` |
| User Login | `1111` |

---

## Author

**AxayRam**  
GitHub: [https://github.com/AxayRam](https://github.com/AxayRam)

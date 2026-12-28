# 🏥 Hospital Management System in C

![Language](https://img.shields.io/badge/Language-C-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux%20(glibc)-lightgrey.svg)
![Compiler](https://img.shields.io/badge/Compiler-GCC%20%2F%20CC-green.svg)
![Data Structures](https://img.shields.io/badge/Data%20Structures-Linked%20List%20%7C%20Queue%20%7C%20Stack-orange.svg)

A modular, menu-driven **Hospital Management System** developed in C. This project demonstrates the practical application of **Structures, Dynamic Memory Allocation, Singly Linked Lists, FIFO Queues, LIFO Stacks, Binary File Handling, and Multi-File Modular Programming**.

The application provides dedicated **Owner** and **Patient / User** portals to manage hospital departments, doctor rosters, patient registrations, consultation queues, and consultation history with persistent binary file storage across runs.

---

## 📑 Table of Contents

- [Features](#-features)
- [Technologies & Concepts Used](#-technologies--concepts-used)
- [Data Structures Architecture](#-data-structures-architecture)
- [Project Structure](#-project-structure)
- [Prerequisites](#-prerequisites)
- [Compilation & Execution](#-compilation--execution)
- [Application Usage](#-application-usage)
- [File Persistence & Data Storage](#-file-persistence--data-storage)
- [Default Login Credentials](#-default-login-credentials)
- [Learning Outcomes](#-learning-outcomes)
- [Author](#-author)

---

## 📌 Features

### 1. Owner Management Portal

- **Hospital Initialization:** Configure the hospital name during first-time setup.
- **Department Management:**
  - Create **1–5 departments** dynamically.
  - Reserve department index `0` for **`EMERGENCY`** (protected from deletion and duplicate naming).
  - Add new departments and delete non-emergency departments dynamically.
- **Doctor Management:**
  - Maintain **1–5 doctors per department**.
  - Store each doctor's **name**, **degree/qualification**, **consultation fee**, and **years of experience**.
  - Add doctors to existing departments or remove doctors dynamically.
- **Hospital Overview:** Print complete hospital, department, and doctor records in a formatted view.
- **Persistent Configuration:** Save hospital configuration, departments, and doctor records to `hospital_owner.data`.

### 2. Patient Management Portal

- **Patient Registration:** Register patients with auto-incremented unique IDs, name, age, and disease description.
- **View All Patients:** Traverse and display all registered patient records.
- **Search Patient:** Look up a patient record directly by unique ID.
- **Waiting Queue (FIFO):** Add registered patients to a consultation queue with duplicate-entry prevention.
- **Patient Consultation:** Call the next patient in queue order and move the record to consultation history.
- **Consultation History (LIFO):** Inspect the most recently consulted patient from the history stack.
- **Patient Deletion:** Remove a patient record by ID across the registered list, waiting queue, and consultation history.
- **Automatic & Manual Saving:** Automatically persists patient data after registration, queueing, consultation, and deletion, with an explicit manual save option as well.

### 3. Authentication & Validation

- Password-protected **Owner** and **User** portals with a **3-attempt lockout**.
- Blocks User Portal access until the Owner configures at least one department.
- Validates department limits (`1–5`), doctor limits (`1–5`), and menu selections.

---

## 🛠️ Technologies & Concepts Used

| Technology / Concept | Implementation |
| --- | --- |
| **Programming Language** | C (C99 or later) |
| **Structures** | `doctor_data`, `department`, `pd` (patient node) |
| **Dynamic Memory Allocation** | `malloc()`, `realloc()`, `free()`, `memmove()` |
| **Singly Linked List** | Registered patient record storage & search |
| **Queue (FIFO)** | Patient waiting queue (`front`, `rear`) |
| **Stack (LIFO)** | Recently consulted patient history (`top`) |
| **File Handling** | Binary persistence (`fopen`, `fread`, `fwrite`, `fclose`) |
| **Modular Programming** | Separate `.h` interfaces and `.c` modules |
| **Authentication** | Role-based PIN login with attempt counter |
| **Compiler** | GCC / CC (Linux / glibc) |

---

## 🧠 Data Structures Architecture

| Component | Data Structure | Purpose |
| --- | --- | --- |
| **Departments (`depa`)** | Dynamic Array (`malloc` / `realloc`) | Stores up to 5 hospital departments |
| **Doctors (`doc`)** | Dynamic Array (`malloc` / `realloc`) | Stores up to 5 doctors per department |
| **Registered Patients (`node`)** | Singly Linked List | Supports insertion, traversal, search, and deletion |
| **Waiting Queue (`front`, `rear`)** | Linked Queue (FIFO) | Calls patients in First-In, First-Out order |
| **Consulted History (`top`)** | Linked Stack (LIFO) | Tracks most recently consulted patient on top |

```text
[ Registered List (node) ] ──enqueue──> [ Waiting Queue (front -> rear) ] ──dequeue──> [ Consulted Stack (top) ]
    patient_list.data                       patient_queue.data                          patient_consulted.data
```

---

## 📂 Project Structure

```text
Hospital-Management-System/
│
├── hospital.h              # Shared structs (doctor_data, department, pd) and extern globals
├── hospital.c              # Entry point (main), authentication, and menu routing
│
├── owner.h                 # Owner module function prototypes
├── owner.c                 # Department/doctor management and hospital_owner.data I/O
│
├── patient.h               # Patient module function prototypes
├── patient.c               # Patient list, queue, history stack, and 3-file persistence
│
└── README.md               # Project documentation
```

---

## ⚙️ Prerequisites

Before compiling and running the project, ensure the following are available:

- **Operating System:** Linux (or WSL with glibc)
- **Compiler:** `gcc` or `cc` (C99 or later)
- **Standard Library:** GNU C Library (`glibc`)

> **Note:** This project uses `<stdio_ext.h>` and `__fpurge(stdin)`, which are GNU/Linux extensions and are not available in standard Windows MSVC/MinGW or macOS toolchains.

---

## 🚀 Compilation & Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/AxayRam/Hospital-Management-System.git
```

### Step 2: Navigate to the Project Directory

```bash
cd Hospital-Management-System
```

### Step 3: Compile the Source Files

```bash
gcc -Wall -Wextra hospital.c owner.c patient.c -o hospital
```

### Step 4: Run the Application

```bash
./hospital
```

---

## 🖥️ Application Usage

On launch, the main menu provides three options:

| Option | Description |
| --- | --- |
| `1` | Owner Login |
| `2` | User Login |
| `3` | Exit Application |

On the very first run (when `hospital_owner.data` does not exist), enter the **Hospital Name** and log into the **Owner Portal** to configure departments and doctors.

### Owner Portal Menu

| Key | Operation | Description |
| --- | --- | --- |
| `E` / `e` | Add Department | Create a new department and add its doctors (max 5) |
| `D` / `d` | Delete Department | Remove a non-`EMERGENCY` department |
| `C` / `c` | Add Doctor | Add doctor(s) to an existing department (max 5) |
| `R` / `r` | Remove Doctor | Remove a doctor from a department |
| `P` / `p` | Print Details | Display hospital, department, and doctor records |
| `S` / `s` | Save Data | Save owner data to `hospital_owner.data` |
| `Q` / `q` | Quit | Return to the main menu |

### Patient Portal Menu

| Option | Operation | Description |
| --- | --- | --- |
| `1` | Register Patient | Create a new patient record with auto-generated ID |
| `2` | View All Patients | Display all registered patients |
| `3` | Search Patient | Find and display a patient by ID |
| `4` | Add to Queue | Add a registered patient to the waiting queue |
| `5` | Call Next Patient | Dequeue the next patient and record as consulted |
| `6` | Last Consulted | Display the most recently consulted patient |
| `7` | Delete Patient | Remove a patient from list, queue, and history |
| `8` | Save Patient Data | Manually save all three patient data files |
| `9` | Main Menu | Return to the main menu |

---

## 💾 File Persistence & Data Storage

The application stores state in four separate binary files inside the working directory and reloads them automatically on startup:

| File Name | Stored Information |
| --- | --- |
| `hospital_owner.data` | Hospital name, department count, department names, and doctor records |
| `patient_list.data` | Next auto-increment patient ID and registered patient list |
| `patient_queue.data` | Patients currently waiting in the FIFO consultation queue |
| `patient_consulted.data` | Consulted patient history stack (LIFO) |

### Persistence Workflow

1. **Startup:** Reads `hospital_owner.data`, `patient_list.data`, `patient_queue.data`, and `patient_consulted.data` if present.
2. **Operations:** Updates in-memory arrays, linked list, queue, and stack during runtime.
3. **Saving:** Owner changes save via `S` / `s`; patient changes save automatically after register/enqueue/consult/delete and manually via option `8`.
4. **Restart:** Restores previous hospital setup, patient IDs, waiting queue, and consultation history seamlessly.

---

## 🔐 Default Login Credentials

| User Role | Default Password |
| --- | --- |
| **Owner** | `1234` |
| **User** | `1111` |

> **Security Note:** These hardcoded PINs are intended for academic/demonstration purposes. Production systems should use salted password hashing and external credential storage.

---

## 🎯 Learning Outcomes

- Designing multi-file C projects with clean `.h` / `.c` separation
- Managing nested dynamic arrays with `malloc()`, `realloc()`, `memmove()`, and `free()`
- Implementing singly linked lists, FIFO queues, and LIFO stacks from scratch
- Serializing and deserializing dynamic linked structures using binary file I/O

---

## 👨‍💻 Author

**AxayRam**  
Electronics & Communication Engineering | Embedded Systems & C Programming  
GitHub: [https://github.com/AxayRam](https://github.com/AxayRam)

---

⭐ If you find this project helpful, feel free to star the repository!

# 🏥 Hospital Management System in C

A modular, menu-driven **Hospital Management System** developed using the C programming language. This project demonstrates the practical implementation of **Structures, Dynamic Memory Allocation, Linked Lists, Queues, Stacks, File Handling, and Modular Programming**.

The application provides separate Owner and Patient portals to manage hospital departments, doctors, patient registrations, consultation queues, and consultation history with persistent binary file storage.

---

## 📌 Features

### 1. Owner Management Portal

- **Hospital Setup:** Configure the hospital name during initial setup.
- **Department Management:**
  - Create 1–5 departments.
  - Reserve department index `0` for `EMERGENCY`.
  - Add and delete departments dynamically.
- **Doctor Management:**
  - Add up to 5 doctors per department.
  - Remove doctors from existing departments.
  - Maintain doctor name, degree, consultation fee, and years of experience.
- **Hospital Information:** Display complete hospital, department, and doctor details.
- **Data Persistence:** Save hospital configuration and doctor information into binary files.

### 2. Patient Management Portal

- **Patient Registration:** Register patients with automatically generated unique IDs.
- **Patient Information:** Store patient name, age, and disease details.
- **View Patients:** Display all registered patients.
- **Search Patient:** Find patient records using their unique ID.
- **Waiting Queue:** Add registered patients to a FIFO consultation queue with duplicate-entry protection.
- **Patient Consultation:** Call the next available patient from the waiting queue.
- **Consultation History:** Maintain recently consulted patient records using a LIFO stack.
- **Patient Deletion:** Remove patient records from the registered list, waiting queue, and consultation history.
- **Automatic Data Saving:** Save patient information after major operations.

### 3. Authentication & Validation

- Password-protected Owner and User portals.
- Maximum of 3 login attempts.
- Restricts User Portal access until the Owner completes initial hospital configuration.
- Validates department and doctor limits.

---

## 🛠️ Technologies & Concepts Used

| Technology / Concept | Implementation |
|---|---|
| Programming Language | C |
| Structures | Hospital, Department, Doctor, Patient |
| Dynamic Memory Allocation | `malloc()`, `realloc()`, `free()` |
| Singly Linked List | Registered patient management |
| Queue | FIFO patient consultation |
| Stack | LIFO consultation history |
| File Handling | Binary file operations |
| Modular Programming | Header and source files |
| Authentication | Password-based login |
| Compiler | GCC / CC |
| Standard | C99 or later |

---

## 🧠 Data Structures Implementation

| Component | Data Structure | Purpose |
|---|---|---|
| Departments | Dynamic Array | Manages hospital departments |
| Doctors | Dynamic Array | Stores doctors in each department |
| Registered Patients | Singly Linked List | Maintains patient records |
| Waiting Patients | Linked Queue | Manages patients in FIFO order |
| Consultation History | Linked Stack | Maintains consultation history in LIFO order |

### Data Structure Operations

- **Dynamic Array:** Dynamically allocates and resizes department and doctor storage.
- **Linked List:** Supports patient insertion, searching, traversal, and deletion.
- **Queue:** Implements First In, First Out (FIFO) consultation management.
- **Stack:** Implements Last In, First Out (LIFO) consultation history.

---

## 📂 Project Structure

```text
HOSPITAL_MANAGEMENT/
│
├── hospital.h              # Shared structures and global declarations
├── hospital.c              # Main function, authentication and menu routing
│
├── owner.h                 # Owner module function declarations
├── owner.c                 # Department and doctor management
│                           # Owner data file handling
│
├── patient.h               # Patient module function declarations
├── patient.c               # Patient linked list implementation
│                           # Waiting queue implementation
│                           # Consultation stack implementation
│                           # Patient data persistence
│
└── README.md               # Project documentation
```

---

## ⚙️ Prerequisites

Before compiling the project, ensure the following are available:

- Linux operating system.
- GCC or compatible C compiler.
- C99 or later compiler support.
- GNU C Library (glibc).

**Note:** This project uses `<stdio_ext.h>` and `__fpurge(stdin)`, which are GNU-specific extensions and are not portable ISO C functions.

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
gcc -Wall -Wextra -std=c99 hospital.c owner.c patient.c -o hospital
```

### Step 4: Execute the Application

```bash
./hospital
```

---

## 🖥️ Application Usage

After launching the application, the main menu provides three options:

| Option | Description |
|---|---|
| 1 | Owner Login |
| 2 | User Login |
| 3 | Exit Application |

During the first execution, configure the hospital name and complete the initial Owner setup.

### Owner Portal Menu

| Key | Operation | Description |
|---|---|---|
| E / e | Add Department | Create a new department |
| D / d | Delete Department | Remove an existing non-emergency department |
| C / c | Add Doctor | Add doctors to a department |
| R / r | Remove Doctor | Remove a doctor from a department |
| P / p | Print Details | Display hospital and doctor information |
| S / s | Save Data | Save hospital configuration |
| Q / q | Quit | Return to the main menu |

### Patient Portal Menu

| Option | Operation | Description |
|---|---|---|
| 1 | Register Patient | Create a new patient record |
| 2 | View Patients | Display all registered patients |
| 3 | Search Patient | Search using patient ID |
| 4 | Add to Queue | Add a patient to the waiting queue |
| 5 | Call Patient | Call the next patient for consultation |
| 6 | Consultation History | Display the most recently consulted patient |
| 7 | Delete Patient | Remove a patient record |
| 8 | Save Data | Manually save patient information |
| 9 | Exit | Return to the main menu |

---

## 💾 File Persistence & Data Storage

The application uses binary file handling to maintain data between executions.

The following files are automatically created in the application's working directory:

| File Name | Stored Information |
|---|---|
| `hospital_owner.data` | Hospital name, department details, and doctor records |
| `patient_list.data` | Next patient ID and registered patient records |
| `patient_queue.data` | Patients currently waiting for consultation |
| `patient_consulted.data` | Consultation history records |

### Persistence Workflow

1. Load previously saved records when the application starts.
2. Perform registration and management operations.
3. Automatically update persistent storage after supported operations.
4. Restore saved information during subsequent executions.

---

## 🔐 Default Login Credentials

| User Role | Default Password |
|---|---|
| Owner | `1234` |
| User | `1111` |

**Security Note:** These are demonstration credentials. A production application should use securely hashed passwords and stronger authentication mechanisms.

---

## 🎯 Project Objectives & Learning Outcomes

This project demonstrates practical knowledge of:

- Modular C programming.
- User-defined structures.
- Dynamic memory allocation.
- Singly linked list implementation.
- Queue and stack implementation.
- Binary file handling.
- Menu-driven application development.
- Basic authentication and input validation.
- Memory management and resource handling.
- Multi-file project organization using header and source files.

---

## 👨‍💻 Author

**AxayRam**

Electronics & Communication Engineering | Embedded Systems & C Programming

**GitHub:**  
https://github.com/AxayRam

---

⭐ If you find this project useful, consider giving the repository a star!

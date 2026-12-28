# Hospital Management System in C

![Language](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Architecture](https://img.shields.io/badge/Architecture-Multi--File%20Modular-0D9488?style=flat-square)
![Data Structures](https://img.shields.io/badge/Data%20Structures-Linked%20List%20%7C%20Queue%20%7C%20Stack-EA580C?style=flat-square)
![Storage](https://img.shields.io/badge/Storage-4%20Binary%20Files-16A34A?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Linux%20GCC-334155?style=flat-square&logo=linux&logoColor=white)

A clean, modular **Hospital Management System** written in **C**. It separates hospital administration (**Owner Portal**) from daily patient operations (**User / Patient Portal**), uses dynamic memory and classic data structures (arrays, linked list, queue, stack), and saves all records into binary `.data` files so nothing is lost when the program closes.

> **Author:** [AxayRam (RAM AXAY)](https://github.com/AxayRam)

---

## Table of Contents

| # | Section | What It Covers |
| :---: | :--- | :--- |
| `01` | [Overview & Key Highlights](#overview--key-highlights) | What this project does and why it is structured this way |
| `02` | [System Architecture](#system-architecture) | Easy diagram showing how all C files and `.data` files connect |
| `03` | [How the Program Runs](#how-the-program-runs) | Simple and detailed flowcharts from startup to login and menus |
| `04` | [Patient Working Flow](#patient-working-flow) | Step-by-step flow from registering a patient to consultation history |
| `05` | [Core Features](#core-features) | Everything you can do in the Owner Portal and Patient Portal |
| `06` | [Data Structures & Saved Files](#data-structures--saved-files) | How data is stored in memory and saved across 4 binary files |
| `07` | [Project File Structure](#project-file-structure) | List of all files and folders in this repository |
| `08` | [How to Compile & Run](#how-to-compile--run) | Simple commands to build and start the program |
| `09` | [Default Login PINs & Menus](#default-login-pins--menus) | Login passwords and complete Owner & Patient menu options |
| `10` | [Important Notes & Future Ideas](#important-notes--future-ideas) | Current limits to know and ideas for future updates |

---

## Overview & Key Highlights

- **Two Separate Portals:**
  - **Owner Portal** for setting up the hospital, departments, and doctors.
  - **User / Patient Portal** for registering patients, managing the waiting line, and tracking consulted patients.
- **Modular Multi-File Code:** Organized cleanly into separate `.h` and `.c` files instead of one giant file.
- **Automatic Data Loading:** When the program starts, it automatically loads saved hospital and patient files if they exist.
- **Safe & Clean Design:**
  - Protects the `EMERGENCY` department so it cannot be deleted.
  - Blocks duplicate patients from joining the waiting queue twice.
  - Locks the program after 3 wrong password attempts.
  - Deleting a patient removes them cleanly from the patient list, waiting queue, and consultation history at the same time.

---

## System Architecture

The diagram below shows how the main program (`hospital.c`) connects the **Owner** module (`owner.c`) and the **Patient** module (`patient.c`), and which files save the data.

![System Architecture — How Files Work](assets/system-architecture.jpg)

| File | What It Does |
| :--- | :--- |
| `hospital.h` | Shared file containing data structures (`doctor_data`, `department`, `pd`) and shared variables |
| `hospital.c` | Starts the program, loads saved files, checks login PINs, and opens the Owner or Patient menu |
| `owner.h` / `owner.c` | Adds, deletes, views, and saves departments and doctors (`hospital_owner.data`) |
| `patient.h` / `patient.c` | Manages patients, waiting queue, consultation history, and saves the 3 patient `.data` files |

---

## How the Program Runs

### Simple Program Flow

![Program Flow — Simple Flow](assets/program-flow.jpg)

### Detailed Step-by-Step Flowchart

![Detailed Runtime and Auth Flowchart](assets/detailed-execution-flowchart.svg)

**How it works in simple steps:**
1. **Start:** The program opens and tries to load `hospital_owner.data` and the 3 patient files.
2. **First Time Only:** If no hospital data exists yet, it asks for the **Hospital Name**.
3. **Main Menu:** You choose `1` (Owner Login), `2` (User Login), or `3` (Exit).
4. **Owner Login (PIN `1234`):** Lets you set up departments and doctors (first time) or open the Owner Menu to manage them.
5. **User Login (PIN `1111`):** Checks that at least 1 department exists, shows the hospital welcome banner with all doctors, and opens the Patient Menu.

---

## Patient Working Flow

![Patient Working Flow — Step by Step](assets/patient-flow.jpg)

1. **Step 1 — Register:** Add a new patient (the program gives them an automatic ID like `1`, `2`, `3`...) and save them to the **Registered List**.
2. **Step 2 — Waiting Queue:** Add a registered patient to the **Waiting Line (FIFO)** so patients are called in the order they arrived. A patient cannot be added twice at the same time.
3. **Step 3 — Consulted History:** Call the next patient from the front of the line. Their record moves to the **Consulted Stack (LIFO)** so you can check the **Last Consulted** patient anytime.

---

## Core Features

### Owner Portal (Hospital Setup)
- **Hospital & Department Setup:** Create up to **5 departments**. The first department (`0`) is always set to `EMERGENCY` automatically.
- **Protected Emergency Department:** `EMERGENCY` cannot be deleted, and duplicate `EMERGENCY` departments are blocked.
- **Doctor Management:** Add up to **5 doctors per department** (name, degree, consultation fee, and years of experience), or remove doctors anytime.
- **View & Save:** Print all hospital details on screen and save everything to `hospital_owner.data`.

### User / Patient Portal (Daily Operations)
- **Welcome Directory:** Shows the hospital name, every department, and all available doctors right after login.
- **Register, View & Search:** Register new patients (`id`, `name`, `age`, `disease`), view the full patient list, or search by patient ID.
- **Waiting Line & Consultation:** Add patients to the waiting queue, call the next patient for consultation, and view the most recently consulted patient.
- **Delete Patient Everywhere:** Deleting a patient by ID removes them from the registered list, waiting queue, and consulted history all at once.
- **Auto-Save:** Registering (`1`), queuing (`4`), calling next (`5`), and deleting (`7`) automatically save all 3 patient files right away.

---

## Data Structures & Saved Files

![In-Memory Data Structures and Binary Persistence Mapping](assets/data-structures-persistence.svg)

| What Is Stored | How It Works in Memory | Limit / Rule | Saved File |
| :--- | :--- | :--- | :--- |
| **Departments** | Dynamic Array (`department *depa`) | Max **5** departments (`0` is `EMERGENCY`) | `hospital_owner.data` |
| **Doctors** | Dynamic Array (`doctor_data *doc`) | Max **5** doctors per department | `hospital_owner.data` |
| **Registered Patients** | Singly Linked List (`pd *node`) | Unlimited; auto ID (`1, 2, 3...`) | `patient_list.data` |
| **Waiting Queue** | FIFO Queue (`front` -> `rear`) | First in, first out; no duplicate IDs | `patient_queue.data` |
| **Consulted History** | LIFO Stack (`top`) | Most recently consulted patient on top | `patient_consulted.data` |

---

## Project File Structure

```text
HOSPITAL_MANAGMENT/
├── assets/
│   ├── system-architecture.jpg           # Simple diagram of files and storage
│   ├── program-flow.jpg                  # Simple overview of program flow
│   ├── detailed-execution-flowchart.svg  # Detailed login, guard & menu flowchart
│   ├── patient-flow.jpg                  # Step-by-step patient workflow
│   └── data-structures-persistence.svg   # Memory structures & saved files diagram
├── hospital.h                            # Shared structures and global variables
├── hospital.c                            # Main entry point, login & menu control
├── owner.h                               # Owner function declarations
├── owner.c                               # Department & doctor management + file save/load
├── patient.h                             # Patient function declarations
├── patient.c                             # Patient list, queue, stack & 3-file save/load
└── README.md                             # Project documentation
```

---

## How to Compile & Run

> **Platform Note:** This code uses `<stdio_ext.h>` (`__fpurge(stdin)`), which works on **Linux** (or **WSL / Ubuntu** on Windows) with GCC.

1. **Clone the repository:**
   ```bash
   git clone https://github.com/AxayRam/<your-repo-name>.git
   cd <your-repo-name>
   ```

2. **Compile all C files together:**
   ```bash
   gcc -Wall -Wextra hospital.c owner.c patient.c -o hospital
   ```
   *(Or with `cc`: `cc hospital.c owner.c patient.c -o hospital`)*

3. **Run the program:**
   ```bash
   ./hospital
   ```

### Quick First-Time Usage
1. Type your **Hospital Name** when asked.
2. Press `1` (**Owner Login**) and enter PIN `1234`.
3. Enter `1` to `5` departments (slot `0` is auto-set to `EMERGENCY`) and add doctors for each one.
4. Press `S` to save, then `Q` to go back to the Main Menu.
5. Press `2` (**User Login**) and enter PIN `1111` to start registering and managing patients.

---

## Default Login PINs & Menus

### Default Login PINs

| Portal | Default PIN | Wrong Password Rule |
| :--- | :---: | :--- |
| **Owner Login** | `1234` | Warns on 2nd wrong try; closes program on 3rd wrong try |
| **User / Patient Login** | `1111` | Warns on 2nd wrong try; closes program on 3rd wrong try |

### Owner Menu

| Key | Action |
| :---: | :--- |
| `E` / `e` | Add a new department and its doctors (max 5 departments) |
| `D` / `d` | Delete a department (`EMERGENCY` cannot be deleted) |
| `C` / `c` | Add doctor(s) to an existing department (max 5 per department) |
| `R` / `r` | Remove a doctor from a department |
| `P` / `p` | Show hospital name, departments, and all doctors |
| `S` / `s` | Save owner data to `hospital_owner.data` |
| `Q` / `q` | Go back to Main Menu |

### Patient / User Menu

| Option | Action | Auto-Saves? |
| :---: | :--- | :---: |
| `1` | Register a new patient | Yes |
| `2` | View all registered patients | No |
| `3` | Search for a patient by ID | No |
| `4` | Add a registered patient to the waiting queue | Yes |
| `5` | Call next patient from queue & save to consultation history | Yes |
| `6` | View the last consulted patient | No |
| `7` | Delete a patient by ID (from list, queue & history) | Yes |
| `8` | Manually save all 3 patient files | Yes |
| `9` | Go back to Main Menu | No |

---

## Important Notes & Future Ideas

### Things to Know
- **Save Reminder for Owner Menu:** Patient actions (`1, 4, 5, 7`) auto-save immediately, while Owner changes (`E, D, C, R`) are saved only when you press **`S`**.
- **Text Length Limits:** Names and diseases support up to **19 characters**, and doctor degrees support up to **9 characters**.
- **Linux Requirement:** Uses `__fpurge(stdin)` from `<stdio_ext.h>`, so compile on Linux or WSL.

### Future Improvements
- Replace `__fpurge(stdin)` with a standard C input-clearing loop so it compiles on Windows and macOS too.
- Validate number inputs cleanly if a user accidentally types letters instead of numbers.
- Store encrypted/custom PINs instead of fixed PINs (`1234` and `1111`).
- Add a `Makefile` for one-command building (`make`).

---

## Author

Developed by **[AxayRam (RAM AXAY)](https://github.com/AxayRam)**.

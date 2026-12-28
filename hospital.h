#include <stdio.h>              // standard input/output (printf, scanf, fgets, FILE)
#include <string.h>             // string and memory utilities (strlen, strcmp, strcpy, memmove)
#include <stdio_ext.h>          // Linux/glibc extension for __fpurge(stdin)
#include <stdlib.h>             // memory allocation and process exit (malloc, realloc, free, exit)

/* Doctor record structure */
typedef struct {
    char doct_name[20];         // doctor name (up to 19 chars + '\0')
    char deg[10];               // doctor degree/qualification (up to 9 chars + '\0')
    int fee;                    // consultation fee in rupees
    int exper;                  // years of medical experience
} doctor_data;

/* Department record structure */
typedef struct {
    char depa_name[20];         // department name (up to 19 chars + '\0')
    doctor_data *doc;           // dynamic array of doctors in this department
} department;

/* Patient linked-list node structure (used for list, queue, and stack) */
typedef struct pd {
    int id;                     // unique patient ID
    char name[20];              // patient name (up to 19 chars + '\0')
    int age;                    // patient age in years
    char disease[20];           // patient disease/condition (up to 19 chars + '\0')
    struct pd *next;            // pointer to next node in list/queue/stack
} pd;

/* Global state shared across .c files */
extern int depa_cnt;            // total number of active departments (defined in owner.c)
extern pd *front, *rear, *top;  // queue front/rear and consulted stack top (defined in patient.c)
extern int id;                  // next auto-increment patient ID (defined in patient.c)

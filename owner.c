#include "hospital.h"                                   // shared structs, standard headers, and extern globals
#include "owner.h"                                      // owner-side function declarations

int depa_cnt = 0;                                       // global counter of active departments

/* Save hospital name, department list, and all doctors to hospital_owner.data */
void save_data(department *depa, int *depart, char *hos_name) {
    FILE *fp = fopen("hospital_owner.data", "wb");      // open owner data file in write-binary mode
    if (fp == NULL) {                                   // check if file open failed
        printf("File not saved\n");                     // print error message
        return;                                         // exit function early
    }
    fwrite(hos_name, 100, 1, fp);                       // write 100-byte hospital name buffer
    fwrite(&depa_cnt, sizeof(int), 1, fp);              // write total number of departments
    for (int i = 0; i < depa_cnt; i++) {                // loop through each department
        fwrite(depa[i].depa_name, 20, 1, fp);           // write 20-byte department name
        fwrite(&depart[i], sizeof(int), 1, fp);         // write number of doctors in this department
        fwrite(depa[i].doc, sizeof(doctor_data), depart[i], fp); // write doctor structs array
    }
    fclose(fp);                                         // close owner data file
}

/* Load hospital name, department list, and doctors from hospital_owner.data */
department *read_data(int *depart, char *hos_name) {
    FILE *fp = fopen("hospital_owner.data", "rb");      // open owner data file in read-binary mode
    if (fp == NULL)                                     // check if file does not exist (first run)
        return NULL;                                    // return NULL so setup runs
    fread(hos_name, 100, 1, fp);                        // read 100-byte hospital name
    fread(&depa_cnt, sizeof(int), 1, fp);               // read total number of departments
    department *depa = malloc(depa_cnt * sizeof(department)); // allocate array for departments
    for (int i = 0; i < depa_cnt; i++) {                // loop through each saved department
        fread(depa[i].depa_name, 20, 1, fp);            // read department name
        fread(&depart[i], sizeof(int), 1, fp);          // read doctor count for this department
        depa[i].doc = malloc(depart[i] * sizeof(doctor_data)); // allocate doctor array for this department
        fread(depa[i].doc, sizeof(doctor_data), depart[i], fp); // read doctor records into array
    }
    fclose(fp);                                         // close owner data file
    return depa;                                        // return loaded department array
}

/* Remove one selected doctor from a selected department */
void *remove_doctor_data_into_department(department *depa, int *depart) {
    int k, l;                                           // k=department index, l=doctor index
    printf("Enter a department to you want to delete a doctor \n "); // print header prompt
r:
    printf("department  total 0 to   %d\n", depa_cnt - 1); // show valid department range
    printf("entetr department = ");                     // prompt for department index
    scanf("%d", &k);                                    // read department index
    if (k < 0 || k > depa_cnt - 1) {                    // validate department index
        printf("Enter a valid input \n");               // print invalid index message
        goto r;                                         // re-prompt department index
    }
    if (depart[k] == 0) {                               // check if selected department has 0 doctors
        printf("No doctor available in this department\n"); // notify nothing to delete
        return depa;                                    // return department array unchanged
    }
r1:
    printf("doctor available are 0 to %d\n", depart[k] - 1); // show valid doctor index range
    printf("enter a number or doctor you want to delete = "); // prompt for doctor index
    scanf("%d", &l);                                    // read doctor index
    if (l < 0 || l > depart[k] - 1) {                   // validate doctor index
        printf("Enter a valid input \n");               // print invalid index message
        goto r1;                                        // re-prompt doctor index
    }
    memmove(depa[k].doc + l, depa[k].doc + l + 1, (depart[k] - l - 1) * sizeof(doctor_data)); // shift doctors left
    depart[k]--;                                        // decrement doctor count for department k
    depa[k].doc = realloc(depa[k].doc, depart[k] * sizeof(doctor_data)); // shrink doctor array memory
    return depa;                                        // return department array pointer
}

/* Add one or more doctors into an existing department (up to 5 total) */
void *add_doctor_data_into_department(department *depa, int *depart) {
    int k, m, f, h;                                     // k=department index, m=doctors to add (f,h unused)
r:
    printf("enter a department to you wnat add doctor detail 0 to %d\n", depa_cnt - 1); // show department range
    printf("Enter a department = ");                    // prompt for department index
    scanf("%d", &k);                                    // read department index
    if (k < 0 || k > depa_cnt - 1) {                    // validate department index
        printf("Enter a valid department number.\n");   // print invalid department error
        goto r;                                         // re-prompt department index
    }
    if (depart[k] == 5) {                               // check if department already has max 5 doctors
        printf("already 5 doctor available \n");        // notify department is full
        return depa;                                    // return department array unchanged
    }
    printf("%d doctor already available how many more you add\n", depart[k]); // show current count
j:
    printf("Enter more you add = ");                    // prompt for how many doctors to add
    scanf("%d", &m);                                    // read number of doctors to add
    if (m < 1 || (depart[k] + m) > 5) {                 // ensure total stays within 1..5
        printf("more than 5 doctor not possible enter valid doctor cnt \n"); // print limit error
        goto j;                                         // re-prompt count
    }

    for (int n = 0; n < m; n++) {                       // loop m times to enter each new doctor
        int i = depart[k];                              // next free slot index in department k
        depa[k].doc = realloc(depa[k].doc, (depart[k] + 1) * sizeof(doctor_data)); // grow doctor array by 1

        printf("\nEnter doctor [%d] detail:  \n", i);   // print doctor header
        printf("Entre depar.[%s]-> doctor[%d] name == ", depa[k].depa_name, i); // prompt for name
        __fpurge(stdin);                                // clear input buffer before fgets
        fgets(depa[k].doc[i].doct_name, 20, stdin);     // read doctor name string
        if (depa[k].doc[i].doct_name[strlen(depa[k].doc[i].doct_name) - 1] == '\n') { // check trailing newline
            depa[k].doc[i].doct_name[strlen(depa[k].doc[i].doct_name) - 1] = '\0'; // strip trailing newline
        }
        printf("Entre degree of  depar.[%s]-> dr.%s == ", depa[k].depa_name, depa[k].doc[i].doct_name); // prompt degree
        __fpurge(stdin);                                // clear input buffer before fgets
        fgets(depa[k].doc[i].deg, 10, stdin);           // read doctor degree string
        if (depa[k].doc[i].deg[strlen(depa[k].doc[i].deg) - 1] == '\n') { // check trailing newline
            depa[k].doc[i].deg[strlen(depa[k].doc[i].deg) - 1] = '\0'; // strip trailing newline
        }

        printf("Enter a fees of dr.%s = ", depa[k].doc[i].doct_name); // prompt for consultation fee
        __fpurge(stdin);                                // clear input buffer
        scanf("%d", &depa[k].doc[i].fee);               // read consultation fee
        __fpurge(stdin);                                // clear input buffer
        printf("Enter a experience of dr.%s = ", depa[k].doc[i].doct_name); // prompt for experience
        scanf("%d", &depa[k].doc[i].exper);             // read years of experience

        depart[k]++;                                    // increment doctor count for department k
    }
    return depa;                                        // return department array pointer
}

/* Delete a department (index >= 1; index 0 EMERGENCY cannot be deleted) */
void *delete_department(department *depa, int *depart) {
    int i;                                              // index of department to delete
    if (depa_cnt <= 1) {                                // check if only EMERGENCY remains
        printf("Only EMERGENCY department available, cannot delete\n"); // print error message
        return depa;                                    // return unchanged department pointer
    }
r:
    printf("choice which department you want to delete 1 to %d \n", depa_cnt - 1); // show deletable range
    scanf("%d", &i);                                    // read target department index
    if (i < 1 || i > depa_cnt - 1) {                    // validate index is within 1..depa_cnt-1
        printf("Enter a valid department number.\n");   // print invalid index error
        goto r;                                         // re-prompt department index
    }

    free(depa[i].doc);                                  // free doctor array of department being deleted
    memmove(depa + i, depa + i + 1, (depa_cnt - i - 1) * sizeof(department)); // shift remaining departments left
    memmove(depart + i, depart + i + 1, (depa_cnt - i - 1) * sizeof(int)); // shift doctor counts left
    depa_cnt--;                                         // decrement global department count
    depa = realloc(depa, depa_cnt * sizeof(department)); // shrink department array memory
    return depa;                                        // return updated department array pointer
}

/* Input doctors for every department during first-time owner setup */
void doctor_input_data(department *depa, int *depart) {
    int f, h;                                           // unused local variables
    for (int j = 0; j < depa_cnt; j++) {                // iterate over each department
        int doct;                                       // number of doctors to add to department j
        __fpurge(stdin);                                // clear input buffer
s:
        printf("\nenter a how many doctr availale in this depar.[%d][%s]  = ", j, depa[j].depa_name); // prompt count
        scanf("%d", &doct);                             // read doctor count
        if (doct < 1 || doct > 5) {                     // validate doctor count is 1..5
            printf("\nerror : enter a valid doctor number value\n"); // print error message
            goto s;                                     // re-prompt doctor count
        }
        depart[j] = 0;                                  // initialize doctor count for department j
        depa[j].doc = NULL;                             // initialize doctor array pointer to NULL
        for (int i = 0; i < doct; i++) {                // loop to enter each doctor's details
            depa[j].doc = realloc(depa[j].doc, (i + 1) * sizeof(doctor_data)); // expand doctor array by 1
            printf("\nEnter doctor [%d] detail:  \n", i); // print doctor entry header
            printf("Entre depar.[%s]-> doctor[%d] name == ", depa[j].depa_name, i); // prompt name
            __fpurge(stdin);                            // clear input buffer before fgets
            fgets(depa[j].doc[i].doct_name, 20, stdin); // read doctor name
            if (depa[j].doc[i].doct_name[strlen(depa[j].doc[i].doct_name) - 1] == '\n') { // check trailing newline
                depa[j].doc[i].doct_name[strlen(depa[j].doc[i].doct_name) - 1] = '\0'; // strip trailing newline
            }
            printf("Entre degree of  depar.[%s]-> dr.%s == ", depa[j].depa_name, depa[j].doc[i].doct_name); // prompt degree
            __fpurge(stdin);                            // clear input buffer before fgets
            fgets(depa[j].doc[i].deg, 10, stdin);       // read doctor degree
            if (depa[j].doc[i].deg[strlen(depa[j].doc[i].deg) - 1] == '\n') { // check trailing newline
                depa[j].doc[i].deg[strlen(depa[j].doc[i].deg) - 1] = '\0'; // strip trailing newline
            }
            printf("Enter a fees of dr.%s = ", depa[j].doc[i].doct_name); // prompt fee
            __fpurge(stdin);                            // clear input buffer
            scanf("%d", &depa[j].doc[i].fee);           // read fee
            printf("Enter a experience of dr.%s = ", depa[j].doc[i].doct_name); // prompt experience
            __fpurge(stdin);                            // clear input buffer
            scanf("%d", &depa[j].doc[i].exper);         // read experience

            depart[j]++;                                // increment doctor count for department j
        }
    }
}

/* Allocate one new department slot and read its name */
void *add_department(department *depa) {
    printf("ALREADY THIS DEPARTMENT AVAILABLE =  %d\n", depa_cnt); // display current department count
    depa = realloc(depa, (depa_cnt + 1) * sizeof(department)); // grow department array by 1 slot
    depa[depa_cnt].doc = NULL;                          // initialize new department's doctor pointer to NULL

s3:
    printf("Enter a depar[%d] name = ", depa_cnt);      // prompt for new department name
    __fpurge(stdin);                                    // clear input buffer before fgets
    fgets(depa[depa_cnt].depa_name, 20, stdin);         // read new department name
    if (depa[depa_cnt].depa_name[strlen(depa[depa_cnt].depa_name) - 1] == '\n') { // check trailing newline
        depa[depa_cnt].depa_name[strlen(depa[depa_cnt].depa_name) - 1] = '\0'; // strip trailing newline
    }
    if ((strcmp(depa[depa_cnt].depa_name, "EMERGENCY") == 0) ||
        (strcmp(depa[depa_cnt].depa_name, "emergency") == 0)) { // prevent duplicate EMERGENCY department
        printf("department already present enter a valid department\n"); // print duplicate error
        goto s3;                                        // re-prompt department name
    }

    return depa;                                        // return resized department array pointer
}

/* Input doctors for the newly added department and increment depa_cnt */
void doctor_input(department *depa, int *depart) {
    int doct, f, h;                                     // doct=doctor count (f,h unused)
s:
    printf("\nenter a how many doctr availale in this depar.[%d][%s]  = ", depa_cnt, depa[depa_cnt].depa_name); // prompt count
    scanf("%d", &doct);                                 // read doctor count
    if (doct < 1 || doct > 5) {                         // validate doctor count is 1..5
        printf("\nerror : enter a valid doctor number value\n"); // print invalid count error
        goto s;                                         // re-prompt doctor count
    }

    int l = depa_cnt;                                   // index of newly added department
    depart[l] = 0;                                      // initialize doctor count to 0
    for (int i = 0; i < doct; i++) {                    // loop to read each doctor's details
        depa[l].doc = realloc(depa[l].doc, (i + 1) * sizeof(doctor_data)); // grow doctor array by 1 slot
        printf("\nEnter doctor [%d] detail:  \n", i);   // print doctor header
        printf("Entre depar.[%s]-> doctor[%d] name == ", depa[l].depa_name, i); // prompt doctor name
        __fpurge(stdin);                                // clear input buffer before fgets
        fgets(depa[l].doc[i].doct_name, 20, stdin);     // read doctor name
        if (depa[l].doc[i].doct_name[strlen(depa[l].doc[i].doct_name) - 1] == '\n') { // check trailing newline
            depa[l].doc[i].doct_name[strlen(depa[l].doc[i].doct_name) - 1] = '\0'; // strip trailing newline
        }
        printf("Entre degree of  depar.[%s]-> dr.%s == ", depa[l].depa_name, depa[l].doc[i].doct_name); // prompt degree
        __fpurge(stdin);                                // clear input buffer before fgets
        fgets(depa[l].doc[i].deg, 10, stdin);           // read degree
        if (depa[l].doc[i].deg[strlen(depa[l].doc[i].deg) - 1] == '\n') { // check trailing newline
            depa[l].doc[i].deg[strlen(depa[l].doc[i].deg) - 1] = '\0'; // strip trailing newline
        }
        __fpurge(stdin);                                // clear input buffer
        printf("Enter a fees of dr.%s = ", depa[l].doc[i].doct_name); // prompt fee
        scanf("%d", &depa[l].doc[i].fee);               // read fee
        __fpurge(stdin);                                // clear input buffer
        printf("Enter a experience of dr.%s = ", depa[l].doc[i].doct_name); // prompt experience
        scanf("%d", &depa[l].doc[i].exper);             // read experience

        depart[l]++;                                    // increment doctor count for department l
    }
    depa_cnt++;                                         // increment global department count
}

/* Input initial departments (1 to 5), setting department[0] to EMERGENCY */
void *owner_input_depa(department *depa) {
    int depar, j;                                       // depar=number of departments (j unused)
s:
    printf("\nenter a department available in hospital 'enter a valid department 1 to 5' = "); // prompt count
    scanf("%d", &depar);                                // read department count
    if (depar < 1 || depar > 5) {                       // validate count is 1..5
        printf("\nerror : enter a valid department value\n"); // print invalid value error
        goto s;                                         // re-prompt department count
    }
    for (int i = 0; i < depar; i++) {                   // loop to create each department
        depa = realloc(depa, (i + 1) * sizeof(department)); // grow department array by 1 slot
        depa[i].doc = NULL;                             // initialize doctor array pointer to NULL
        if (i == 0) {                                   // first department is reserved as EMERGENCY
            strcpy(depa[i].depa_name, "EMERGENCY");     // copy "EMERGENCY" into slot 0
        } else {                                        // remaining departments are named by owner
s3:
            printf("Enter a depar[%d] name = ", i);     // prompt for department name
            __fpurge(stdin);                            // clear input buffer before fgets
            fgets(depa[i].depa_name, 20, stdin);        // read department name
            if (depa[i].depa_name[strlen(depa[i].depa_name) - 1] == '\n') { // check trailing newline
                depa[i].depa_name[strlen(depa[i].depa_name) - 1] = '\0'; // strip trailing newline
            }
            if ((strcmp(depa[i].depa_name, "EMERGENCY") == 0) ||
                (strcmp(depa[i].depa_name, "emergency") == 0)) { // prevent duplicate EMERGENCY name
                printf("department already present enter a valid department\n"); // print duplicate error
                goto s3;                                // re-prompt department name
            }
        }
        depa_cnt++;                                     // increment global department count
    }
    return depa;                                        // return allocated department array
}

/* Display hospital name, all departments, and all doctor details */
void print(department *depa, int *depart, char *hos_name) {
    printf("\n\n\n\n");                                 // print top spacing
    printf("========================================================\n"); // print top border
    printf("HOSPITAL NAME = %s\n", hos_name);           // print hospital name
    printf("========================================================\n"); // print bottom border
    int j = 0, i = 0, l = 0;                            // loop counters (l unused)
    for (i = 0; i < depa_cnt; i++) {                    // loop through each department
        printf("department =%s\n", depa[i].depa_name);  // print department name
        printf("------------------------------------\n"); // print divider line
        for (j = 0; j < depart[i]; j++) {               // loop through doctors in department i
            printf("Doctor Name= %s\n", depa[i].doc[j].doct_name); // print doctor name
            printf("Degree= %s\n", depa[i].doc[j].deg); // print doctor degree
            printf("Fees = %d RS\n", depa[i].doc[j].fee); // print doctor fee
            printf("Exper = %d year\n", depa[i].doc[j].exper); // print doctor experience
            printf("\n\n");                             // print spacing between doctors
        }
    }
    printf("\n");                                       // print trailing newline
}

/* Print owner management menu options */
void print_menu(void) {
    printf("\n\nE : add department\nD : delete department\nC : add doctor data into department\n"
           "R : remove doctor data into department\nP : print details\nS : save data\n"
           "Q : main menu\nENTER YOUR CHOICE =");       // display all owner menu commands
}

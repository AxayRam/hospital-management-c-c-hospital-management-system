#include "hospital.h"                                   // shared structs, standard headers, and extern globals
#include "owner.h"                                      // owner-side function declarations
#include "patient.h"                                    // patient-side function declarations

/* Program entry point: loads saved files and runs main login/menu loop */
int main(void) {
    int k, flag = 0, flag1 = 0, c;                      // k=main choice, flag=owner loaded, flag1=name set, c=user choice
    char m;                                             // m=owner menu choice character
    department *depa = NULL;                            // pointer to dynamic array of departments
    pd *node = NULL;                                    // head pointer of registered patients linked list
    char hos_name[100];                                 // buffer holding the hospital name
    int depart[5] = {0};                                // doctor count for each department (max 5)

    depa = read_data(depart, hos_name);                 // load owner/department/doctor data from file if available
    node = read_patient_data();                         // load patient list, queue, and consulted history from 3 files
    if (depa != NULL) {                                 // check if saved owner data was loaded
        flag = 1;                                       // mark owner setup as already completed
        flag1 = 1;                                      // skip asking for hospital name again
    }

    if (flag1 == 0) {                                   // ask hospital name only on first run
        printf("Entr a hospital name = ");              // prompt user for hospital name
        __fpurge(stdin);                                // clear input buffer before reading string
        fgets(hos_name, 100, stdin);                    // read hospital name line safely

        if (hos_name[strlen(hos_name) - 1] == '\n') {   // check if fgets captured a trailing newline
            hos_name[strlen(hos_name) - 1] = '\0';      // replace trailing newline with null terminator
        }
        flag1 = 1;                                      // mark hospital name as initialized
    }

    while (1) {                                         // outer application loop
s1:
        printf("ENTER A INPUT \n1: owner login\n2: user login\n3: exit\nENTER A VALUE="); // display main menu
        scanf("%d", &k);                                // read user's main menu choice
        if (k < 1 || k > 3) {                           // validate choice is 1, 2, or 3
            printf("ERROR : Enter valid input\n");      // show invalid input error
            goto s1;                                    // re-prompt main menu
        }

        if (k == 1) {                                   // owner login selected
            int password = 1234, temp, cnt = 0;         // owner PIN, user input, and failed-attempt counter
s2:
            printf("ENTER THE PASSWORD\n");             // prompt for owner password
            scanf("%d", &temp);                         // read password input

            if (password == temp) {                     // check if owner password matches
                if (flag == 0) {                        // first-time setup when no data exists yet
                    depa = owner_input_depa(depa);      // collect initial departments from owner
                    doctor_input_data(depa, depart);    // collect doctors for each department
                    print(depa, depart, hos_name);      // print entered hospital, department, and doctor data
                    flag = 1;                           // mark owner data as initialized
                    goto r;                             // jump to owner action menu
                } else {                                // owner data already exists
                    printf("DATA ALREADY ACAILABLE \n"); // inform owner data is loaded
                    while (1) {                         // owner menu loop
                        print(depa, depart, hos_name);  // print current hospital and doctor details
r:
                        print_menu();                   // display owner menu options
                        __fpurge(stdin);                // clear input buffer before reading choice char
                        scanf("%c", &m);                // read owner menu character
                        switch (m) {                    // dispatch based on menu character
                            case 'E':                   // uppercase E: add new department
                            case 'e':                   // lowercase e: add new department
                                if (depa_cnt >= 5) {    // check maximum department limit (5)
                                    printf("depa already 5 \n"); // notify limit reached
                                    goto s1;            // return to main login menu
                                }
                                depa = add_department(depa); // add new department
                                doctor_input(depa, depart);  // input doctors for new department
                                break;                  // repeat owner menu loop

                            case 'C':                   // uppercase C: add doctor to existing department
                            case 'c':                   // lowercase c: add doctor to existing department
                                depa = add_doctor_data_into_department(depa, depart); // add doctor(s)
                                break;                  // repeat owner menu loop

                            case 'p':                   // lowercase p: print all details
                            case 'P':                   // uppercase P: print all details
                                print(depa, depart, hos_name); // print hospital details
                                break;                  // repeat owner menu loop

                            case 'r':                   // lowercase r: remove a doctor
                            case 'R':                   // uppercase R: remove a doctor
                                depa = remove_doctor_data_into_department(depa, depart); // remove doctor
                                break;                  // repeat owner menu loop

                            case 'D':                   // uppercase D: delete a department
                            case 'd':                   // lowercase d: delete a department
                                depa = delete_department(depa, depart); // delete department
                                break;                  // repeat owner menu loop

                            case 'q':                   // lowercase q: return to main menu
                            case 'Q':                   // uppercase Q: return to main menu
                                goto s1;                // exit owner menu to main menu

                            case 'S':                   // uppercase S: save owner data to file
                            case 's':                   // lowercase s: save owner data to file
                                save_data(depa, depart, hos_name); // write hospital_owner.data
                                break;                  // repeat owner menu loop

                            default:                    // any invalid character
                                printf("Enter a VALID INPUT\n"); // print error message
                                goto r;                 // re-prompt owner choice
                        }
                    }
                }
            } else {                                    // wrong owner password entered
                cnt++;                                  // increment failed attempt count
                if (cnt >= 3) {                         // lock out after 3 failed attempts
                    printf("\nMANY NUMBER OF TIME YOU ENTER INVALID PASSWORD\n"); // lockout message
                    exit(0);                            // terminate program
                }
                printf("\nERROR : INVALID PASSWORD %d times\n", cnt); // display attempt count
                if (cnt == 2) {                         // warn on second failed attempt
                    printf("LAST TRY ENTER VALID PASSWORD\n"); // last-try warning
                }
                goto s2;                                // re-prompt owner password
            }
        } else if (k == 2) {                            // user/patient login selected
            int password = 1111, temp, cnt1 = 0;        // user PIN, user input, and failed-attempt counter

            if (depa_cnt == 0) {                        // ensure owner created departments first
                printf("NO INFORMATION AVAILABLE\n");   // show missing hospital data message
                goto s1;                                // return to main menu
            }
s3:
            printf("ENTER THE PASSWORD USER FORM PASSWORD\n"); // prompt for user password
            scanf("%d", &temp);                         // read user password

            if (password == temp) {                     // check if user password matches
                wellcome_hospital(depa, depart, hos_name); // show hospital banner and departments
                while (1) {                             // patient management loop
                    print_menu1();                      // print patient menu options
                    __fpurge(stdin);                    // clear input buffer before reading choice
                    scanf("%d", &c);                    // read patient menu option

                    switch (c) {                        // dispatch based on patient menu option
                        case 1:                         // register a new patient
                            node = add_petient(node);   // append patient to registered list
                            save_patient_data(node);    // save all 3 patient files
                            break;                      // return to patient menu

                        case 2:                         // view all registered patients
                            print_petient(node);        // print registered patient list
                            break;                      // return to patient menu

                        case 3:                         // search patient by ID
                            search_petient(node);       // find and print matching patient
                            break;                      // return to patient menu

                        case 4:                         // add registered patient to waiting queue
                            enqueue_petient(node);      // insert patient into FIFO queue
                            save_patient_data(node);    // save all 3 patient files
                            break;                      // return to patient menu

                        case 5:                         // call next patient from queue
                            dequeue_petient();          // dequeue front patient and push to consulted stack
                            save_patient_data(node);    // save all 3 patient files
                            break;                      // return to patient menu

                        case 6:                         // show last consulted patient
                            peek_petient();             // print top node of consulted stack
                            break;                      // return to patient menu

                        case 7:                         // delete a patient by ID
                            delete_petient(&node);      // remove from list, queue, and consulted stack
                            save_patient_data(node);    // save all 3 patient files
                            break;                      // return to patient menu

                        case 8:                         // manually save patient data
                            save_patient_data(node);    // write patient_list, queue, and consulted files
                            printf("Patient data saved\n"); // confirm save to user
                            break;                      // return to patient menu

                        case 9:                         // return to main login menu
                            goto s1;                    // jump back to main menu

                        default:                        // any invalid menu number
                            printf("Enter a valid input\n"); // print error message
                    }
                }
            } else {                                    // wrong user password entered
                cnt1++;                                 // increment failed attempt count
                if (cnt1 >= 3) {                        // lock out after 3 failed attempts
                    printf("\nMANY NUMBER OF TIME YOU ENTER INVALID PASSWORD\n"); // lockout message
                    exit(0);                            // terminate program
                }
                printf("\nERROR : INVALID PASSWORD %d times\n", cnt1); // display attempt count
                if (cnt1 == 2) {                        // warn on second failed attempt
                    printf("LAST TRY ENTER VALID PASSWORD\n"); // last-try warning
                }
                goto s3;                                // re-prompt user password
            }
        } else if (k == 3) {                            // exit option selected
            exit(0);                                    // terminate program cleanly
        }
    }
}

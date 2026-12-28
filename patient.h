/* Patient-side display functions */
void printmenu1(department *depa);                                                  // print departments with their first letter
void print_department(department *depa, int i, int *depart);                        // print one department and its doctors
void wellcome_hospital(department *depa, int *depart, char *hos_name);              // print welcome banner and all departments
void print_menu1(void);                                                             // print patient-side menu options
void show_one(pd *p);                                                               // print a single patient's record

/* Input helper */
int get_num(void);                                                                  // read an integer from standard input

/* Registered patient linked list */
pd *add_petient(pd *node);                                                          // register a new patient at end of list
void print_petient(pd *node);                                                       // display all registered patients
void search_petient(pd *node);                                                      // search and print a patient by ID
pd *find_petient(pd *list, int pid);                                                // find patient node matching pid
int remove_id(pd **list, int pid);                                                  // delete node matching pid from a linked list
void delete_petient(pd **node);                                                     // delete patient from list, queue, and history

/* Queue (FIFO) and consultation history stack (LIFO) */
void enqueue_petient(pd *node);                                                     // add a registered patient to waiting queue
void dequeue_petient(void);                                                         // call next queued patient and push to history
void peek_petient(void);                                                            // display last consulted patient from history

/* Patient file handling (3 separate files) */
void save_patient_data(pd *node);                                                   // save list, queue, and consulted history to files
pd *read_patient_data(void);                                                        // load list, queue, and consulted history from files

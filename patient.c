#include "hospital.h"                                   // shared structs, standard headers, and extern globals
#include "patient.h"                                    // patient-side function declarations

pd *front = NULL, *rear = NULL;                         // waiting queue front and rear pointers
pd *top = NULL;                                         // consulted patient history stack top pointer
int id = 1;                                             // auto-increment patient ID counter

/* Print department list with first letter as shortcut label */
void printmenu1(department *depa) {
    char k = 0;                                         // unused local character variable

    for (int i = 0; i < depa_cnt; i++) {                // loop through all departments
        printf("%c : %s\n", depa[i].depa_name[0], depa[i].depa_name); // print first letter and department name
    }
}

/* Read and return one integer from stdin */
int get_num(void) {
    int n = 0;                                          // variable to store entered integer
    scanf("%d", &n);                                    // read integer from standard input
    return n;                                           // return entered integer
}

/* Find and return pointer to patient node matching pid, or NULL if not found */
pd *find_petient(pd *list, int pid) {
    for (; list != NULL; list = list->next) {           // traverse linked list from head to NULL
        if (list->id == pid)                            // check if current node's ID matches pid
            return list;                                // return pointer to matching node
    }
    return NULL;                                        // return NULL if pid is not in the list
}

/* Print one patient's summary details on a single line */
void show_one(pd *p) {
    printf("id=%d name=%s age=%d disease=%s\n",         // format patient ID, name, age, and disease
           p->id, p->name, p->age, p->disease);         // pass fields from patient node p
}

/* Print a single department and all doctors belonging to it */
void print_department(department *depa, int i, int *depart) {
    printf("department =%s\n", depa[i].depa_name);      // print department name
    printf("------------------------------------\n");   // print divider line
    for (int j = 0; j < depart[i]; j++) {               // loop over each doctor in department i
        printf("Doctor Name= %s\n", depa[i].doc[j].doct_name); // print doctor name
        printf("Degree= %s\n", depa[i].doc[j].deg);     // print doctor degree
        printf("Fees = %d RS\n", depa[i].doc[j].fee);   // print doctor consultation fee
        printf("Exper = %d year\n", depa[i].doc[j].exper); // print doctor experience in years
        printf("\n\n");                                 // print blank lines between doctors
    }
}

/* Display hospital welcome banner and all available departments/doctors */
void wellcome_hospital(department *depa, int *depart, char *hos_name) {
    printf("\n||===========================================||\n"); // print top banner border
    printf("                   WELLCOME TO %s         ", hos_name); // print hospital welcome title
    printf("\n||===========================================||\n"); // print bottom banner border

    for (int i = 0; i < depa_cnt; i++) {                // iterate over all departments
        print_department(depa, i, depart);              // display department i and its doctors
    }

    printf("\n\n");                                     // print trailing spacing
}

/* Print the patient-side menu options */
void print_menu1(void) {
    printf("\n1 : Register patient\n"                   // option 1: register new patient
           "2 : View all patients\n"                    // option 2: display all registered patients
           "3 : Search patient\n"                       // option 3: search patient by ID
           "4 : Add to queue\n"                         // option 4: add patient to waiting queue
           "5 : Call next patient\n"                    // option 5: dequeue patient and move to consulted history
           "6 : Last consulted\n"                       // option 6: show most recently consulted patient
           "7 : Delete patient\n"                       // option 7: remove patient from all lists
           "8 : Save patient data\n"                    // option 8: manually save all 3 patient files
           "9 : Main menu\n"                            // option 9: return to main login menu
           "Enter choice : ");                          // prompt user for menu choice
}

/* Register a new patient and append to the end of the linked list */
pd *add_petient(pd *node) {
    pd *newnode = malloc(sizeof(pd));                   // allocate heap memory for new patient node
    if (newnode == NULL) {                              // check if memory allocation failed
        printf("Memory not allocated\n");               // print allocation error message
        return node;                                    // return existing list head unchanged
    }
    newnode->next = NULL;                               // initialize next pointer to NULL

    newnode->id = id++;                                 // assign unique ID and increment global counter
    printf("Enter a patient name = ");                  // prompt for patient name
    scanf(" %19[^\n]", newnode->name);                  // read patient name (max 19 chars, spaces allowed)
    printf("Enter a patient age = ");                   // prompt for patient age
    scanf("%d", &newnode->age);                         // read patient age
    printf("Enter a patient disease = ");               // prompt for patient disease
    scanf(" %19[^\n]", newnode->disease);               // read disease description (max 19 chars)

    if (node == NULL) {                                 // check if patient list is currently empty
        return newnode;                                 // new node becomes the list head
    }
    pd *temp = node;                                    // temporary pointer to traverse list
    while (temp->next != NULL) {                        // walk until reaching the last node
        temp = temp->next;                              // move to next node
    }
    temp->next = newnode;                               // link new node at the end of list
    return node;                                        // return original head pointer
}

/* Display all patients in the registered linked list */
void print_petient(pd *node) {
    if (node == NULL) {                                 // check if no patients are registered
        printf("NO petient available\n");               // print empty list message
        return;                                         // exit function early
    } else {                                            // list has one or more patients
        int i = 1;                                      // sequential display counter starting at 1
        printf("PETIENT DETAILS : : \n\n");             // print list header
        for (; node; node = node->next) {               // traverse every node until NULL
            printf("petient %d:\n", i);                 // print patient display number
            printf("id=%d\n", node->id);                // print patient ID
            printf("name=%s\n", node->name);            // print patient name
            printf("age=%d\n", node->age);              // print patient age
            printf("disease=%s\n", node->disease);      // print patient disease
            i++;                                        // increment display counter
            printf("\n\n");                             // print spacing between records
        }
    }
}

/* Search registered patients by ID and print details if found */
void search_petient(pd *node) {
    int id = 0;                                         // local variable for target patient ID

    printf("Enter patient ID : ");                      // prompt user for patient ID
    scanf("%d", &id);                                   // read patient ID to search

    for (; node != NULL; node = node->next) {           // traverse registered patient list
        if (node->id == id) {                           // check if current node matches ID
            printf("id=%d\nname=%s\nage=%d\ndisease=%s\n", // format matching patient fields
                   node->id, node->name, node->age, node->disease); // print patient details
            return;                                     // stop searching once found
        }
    }
    printf("Patient not found\n");                      // notify user if ID was not found
}

/* Add a registered patient to the waiting queue (FIFO) */
void enqueue_petient(pd *node) {
    printf("Enter patient ID : ");                      // prompt for patient ID to queue
    int pid = get_num();                                // read patient ID
    pd *p = find_petient(node, pid);                    // verify patient exists in registered list
    if (p == NULL) {                                    // if patient ID is not registered
        printf("Patient not found\n");                  // print not-found error
        return;                                         // exit function early
    }
    if (find_petient(front, pid) != NULL) {             // check if patient is already in queue
        printf("Patient is already in queue\n");        // prevent duplicate entry in queue
        return;                                         // exit function early
    }
    pd *q = malloc(sizeof(pd));                         // allocate a copy node for the queue
    if (q == NULL) {                                    // check if malloc failed
        printf("Memory not allocated\n");               // print allocation error
        return;                                         // exit function early
    }
    *q = *p;                                            // copy patient fields from registered record
    q->next = NULL;                                     // new queue tail always points to NULL

    if (rear == NULL)                                   // check if waiting queue is empty
        front = rear = q;                               // new node is both front and rear
    else {                                              // queue already has at least one patient
        rear->next = q;                                 // attach new node after current rear
        rear = q;                                       // update rear pointer to new node
    }
    printf("%s added to queue\n", q->name);             // confirm patient added to queue
}

/* Dequeue front patient for consultation and push onto consulted history stack */
void dequeue_petient(void) {
    if (front == NULL) {                                // check if waiting queue is empty
        printf("Queue is empty\n");                     // print empty queue message
        return;                                         // exit function early
    }
    pd *temp = front;                                   // save current front patient node
    front = front->next;                                // move front to next patient in queue
    if (front == NULL)                                  // check if queue just became empty
        rear = NULL;                                    // reset rear pointer to NULL as well

    printf("Now consulting : ");                        // print consultation label
    show_one(temp);                                     // display patient being consulted

    temp->next = top;                                   // link node onto top of consulted stack (LIFO)
    top = temp;                                         // update consulted stack top pointer
}

/* Display the most recently consulted patient without removing from stack */
void peek_petient(void) {
    if (top == NULL)                                    // check if consulted history stack is empty
        printf("No history\n");                         // print empty history message
    else                                                // stack has at least one consulted patient
        show_one(top);                                  // display top patient of consulted stack
}

/* Remove node matching pid from any singly linked list; return 1 if removed, 0 if absent */
int remove_id(pd **list, int pid) {
    pd *temp = *list, *prev = NULL;                     // temp=current node, prev=previous node
    while (temp != NULL && temp->id != pid) {           // search list until NULL or matching ID
        prev = temp;                                    // track previous node
        temp = temp->next;                              // advance to next node
    }
    if (temp == NULL)                                   // check if ID was not found
        return 0;                                       // return 0 (nothing removed)
    if (prev == NULL)                                   // check if matching node is list head
        *list = temp->next;                             // update head pointer to next node
    else                                                // matching node is after head
        prev->next = temp->next;                        // unlink matching node from list
    free(temp);                                         // free removed node's heap memory
    return 1;                                           // return 1 (successfully removed)
}

/* Delete a patient by ID from registered list, waiting queue, and consulted history */
void delete_petient(pd **node) {
    printf("Enter patient ID : ");                      // prompt for patient ID to delete
    int pid = get_num();                                // read patient ID
    if (!remove_id(node, pid)) {                        // attempt removal from registered list
        printf("Patient not found\n");                  // print error if patient ID does not exist
        return;                                         // exit function early
    }
    remove_id(&front, pid);                             // remove patient from waiting queue if present
    remove_id(&top, pid);                               // remove patient from consulted stack if present
    rear = front;                                       // start from front to recompute rear pointer
    while (rear != NULL && rear->next != NULL)          // walk to last node in queue
        rear = rear->next;                              // advance rear pointer
    printf("Patient deleted\n");                        // confirm deletion to user
}

/* Write every node in a linked list to an already-open binary file */
static void write_pd_nodes(FILE *fp, pd *head) {
    for (pd *cur = head; cur != NULL; cur = cur->next) { // traverse list from head to NULL
        fwrite(cur, sizeof(pd), 1, fp);                 // write patient struct to binary file
    }
}

/* Read patient structs from an open binary file and rebuild a linked list in order */
static pd *read_pd_nodes(FILE *fp, pd **tail_out) {
    pd *head = NULL, *tail = NULL, temp;                // head/tail pointers and temporary struct buffer
    while (fread(&temp, sizeof(pd), 1, fp) == 1) {      // read one patient struct per iteration
        pd *newnode = malloc(sizeof(pd));               // allocate new heap node for patient
        if (newnode == NULL) {                          // check if malloc failed
            printf("Memory not allocated\n");           // print allocation failure message
            break;                                      // stop reading further nodes
        }
        *newnode = temp;                                // copy loaded fields into new node
        newnode->next = NULL;                           // clear stale file pointer before linking
        if (head == NULL) {                             // check if rebuilt list is empty
            head = tail = newnode;                      // first node becomes both head and tail
        } else {                                        // list already has nodes
            tail->next = newnode;                       // append new node at tail
            tail = newnode;                             // advance tail pointer
        }
    }
    if (tail_out != NULL)                               // check if caller wants the tail pointer (e.g. rear)
        *tail_out = tail;                               // store tail pointer for caller
    return head;                                        // return head of rebuilt list
}

/* Open a binary file and write all nodes of a patient list to it */
static void save_pd_file(const char *filename, pd *head) {
    FILE *fp = fopen(filename, "wb");                   // open target file in write-binary mode
    if (fp == NULL) {                                   // check if file open failed
        printf("File not saved: %s\n", filename);       // print error with file name
        return;                                         // exit function early
    }
    write_pd_nodes(fp, head);                           // write all list nodes to file
    fclose(fp);                                         // close the file
}

/* Open a binary file and rebuild a patient list from it */
static pd *read_pd_file(const char *filename, pd **tail_out) {
    FILE *fp = fopen(filename, "rb");                   // open target file in read-binary mode
    if (fp == NULL) {                                   // check if file does not exist yet
        if (tail_out != NULL)                           // check if caller passed tail_out
            *tail_out = NULL;                           // set tail pointer to NULL
        return NULL;                                    // return empty list
    }
    pd *head = read_pd_nodes(fp, tail_out);             // read nodes and capture tail if requested
    fclose(fp);                                         // close the file
    return head;                                        // return rebuilt list head
}

/* Save registered list, waiting queue, and consulted history into 3 separate files */
void save_patient_data(pd *node) {
    FILE *fp = fopen("patient_list.data", "wb");        // open registered patients file for writing
    if (fp == NULL) {                                   // check if file open failed
        printf("File not saved: patient_list.data\n");    // print error message
    } else {                                            // file opened successfully
        fwrite(&id, sizeof(int), 1, fp);                // write next patient ID counter first
        write_pd_nodes(fp, node);                       // write all registered patient nodes
        fclose(fp);                                     // close registered patients file
    }

    save_pd_file("patient_queue.data", front);          // save waiting queue to patient_queue.data
    save_pd_file("patient_consulted.data", top);        // save consulted stack to patient_consulted.data
}

/* Load registered list, waiting queue, and consulted history from 3 separate files */
pd *read_patient_data(void) {
    pd *node = NULL;                                    // head pointer for registered patient list
    FILE *fp = fopen("patient_list.data", "rb");        // open registered patients file for reading
    if (fp != NULL) {                                   // check if registered patients file exists
        if (fread(&id, sizeof(int), 1, fp) == 1) {      // read saved next patient ID counter
            node = read_pd_nodes(fp, NULL);             // read all registered patient nodes
        }
        fclose(fp);                                     // close registered patients file
    }

    front = read_pd_file("patient_queue.data", &rear);  // load queue and restore front/rear pointers
    top = read_pd_file("patient_consulted.data", NULL); // load consulted history and restore top pointer
    return node;                                        // return loaded registered patient list
}

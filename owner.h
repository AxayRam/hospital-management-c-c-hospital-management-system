/* Owner file handling */
void save_data(department *depa, int *depart,
               char *hos_name); // save hospital name, departments, and doctors
department *
read_data(int *depart,
          char *hos_name); // load saved owner data from hospital_owner.data

/* Initial owner setup */
void *owner_input_depa(department *depa); // input initial departments (1 to 5)
void doctor_input_data(
    department *depa, int *depart); // input doctors for all initial departments

/* Department management */
void *add_department(department *depa); // allocate and name one new department
void doctor_input(department *depa,
                  int *depart); // input doctors for the newly added department
void *delete_department(
    department *depa,
    int *depart); // delete an existing department (except EMERGENCY)

/* Doctor management */
void *add_doctor_data_into_department(
    department *depa, int *depart); // add doctor(s) to an existing department
void *remove_doctor_data_into_department(
    department *depa,
    int *depart); // remove one doctor from an existing department

/* Owner display */
void print(department *depa, int *depart,
           char *hos_name); // print hospital name, departments, and doctors
void print_menu(void);      // print owner management menu options

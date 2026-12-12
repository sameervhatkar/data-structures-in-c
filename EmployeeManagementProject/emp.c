#include<stdio.h>
#include<stdlib.h>
#include<mysql.h>


struct Employee {
    int id;
    char name[50];
    int dept_id;
    char address[100];
    char post[30];
    int age;
    int salary;
    char phone[11];
};

MYSQL *conn;

void connectDB() {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("mysql_init failed\n");
        exit(1);
    }
    if (mysql_real_connect(conn, "127.0.0.1", "empuser", "emp123", "company", 3306, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        exit(1);
    }
}

// copies every row of the employee table into the array and returns how many it copied
int loadEmployees(struct Employee emp[]) {
    int count = 0;
    if (mysql_query(conn, "SELECT id, name, dept_id, address, post, age, salary, phone FROM employee")) {
        printf("Load failed: %s\n", mysql_error(conn));
        return 0;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL && count < 100) {
        emp[count].id = atoi(row[0]);
        snprintf(emp[count].name, sizeof(emp[count].name), "%s", row[1]);
        emp[count].dept_id = atoi(row[2]);
        snprintf(emp[count].address, sizeof(emp[count].address), "%s", row[3]);
        snprintf(emp[count].post, sizeof(emp[count].post), "%s", row[4]);
        emp[count].age = atoi(row[5]);
        emp[count].salary = atoi(row[6]);
        snprintf(emp[count].phone, sizeof(emp[count].phone), "%s", row[7]);
        count++;
    }
    mysql_free_result(res);
    return count;
}

// saves one employee in the MySQL table; returns 1 if it worked, 0 if not
int insertEmployee(struct Employee *e) {
    char query[500];
    snprintf(query, sizeof(query),
             "INSERT INTO employee VALUES (%d, '%s', %d, '%s', '%s', %d, %d, '%s')",
             e->id, e->name, e->dept_id, e->address, e->post, e->age, e->salary, e->phone);

    if (mysql_query(conn, query)) {
        printf("Could not save to MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

// saves all the fields of one employee in MySQL; returns 1 if it worked, 0 if not
int updateEmployeeInDB(struct Employee *e) {
    char query[500];
    snprintf(query, sizeof(query),
             "UPDATE employee SET name = '%s', dept_id = %d, address = '%s', post = '%s', "
             "age = %d, salary = %d, phone = '%s' WHERE id = %d",
             e->name, e->dept_id, e->address, e->post, e->age, e->salary, e->phone, e->id);

    if (mysql_query(conn, query)) {
        printf("Could not update in MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

// removes one employee from the MySQL table; returns 1 if it worked, 0 if not
int deleteEmployeeFromDB(int id) {
    char query[100];
    snprintf(query, sizeof(query), "DELETE FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query)) {
        printf("Could not delete from MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

void clearInput() {
    int c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size) {
    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return;
    }
    int i = 0;
    while(str[i] != '\0' && str[i] != '\n')
        i++;
    if(str[i] == '\n') 
        str[i] = '\0';
    else
        clearInput();
}

void addEmployee(struct Employee *e) {
   

    printf("Name: ");
    readLine(e->name, sizeof(e->name));

    printf("Department ID: ");
    scanf("%d", &e->dept_id);
    clearInput();


    printf("Address: ");
    readLine(e->address, sizeof(e->address));

    printf("Post: ");
    readLine(e->post, sizeof(e->post));

    printf("Age: ");
    scanf("%d", &e->age);
    clearInput();


    printf("Salary: ");
    scanf("%d", &e->salary);
    clearInput();


    printf("Phone: ");
    readLine(e->phone, sizeof(e->phone));

}

void printAllEmployees(struct Employee emp[], int count) {
    if(count == 0) {
        printf("No employees added yet\n");
        return;
    }
    printf("%-5s %-20s %-5s %-15s %-4s %-10s %-11s %s\n",
        "ID", "NAME", "Dept", "Post", "Age", "Salary", "Phone", "Address");
    for(int i = 0; i < count; i++) {
        printf("%-5d %-20s %-5d %-15s %-4d %-10d %-11s %s\n",
            emp[i].id, emp[i].name, emp[i].dept_id, emp[i].post, emp[i].age,
            emp[i].salary, emp[i].phone, emp[i].address);
    }
}

int findIndex(struct Employee emp[], int count, int id) {
    for(int i = 0; i < count; i++) {
        if(emp[i].id == id)
            return i;
    }
    return -1;
}

void printEmployee(struct Employee *e) {
    printf("ID          : %d\n", e->id);
    printf("Name        : %s\n", e->name);
    printf("Department  : %d\n", e->dept_id);
    printf("Address     : %s\n", e->address);
    printf("Post        : %s\n", e->post);
    printf("Age         : %d\n", e->age);
    printf("Salary      : %d\n", e->salary);
    printf("Phone       : %s\n", e->phone);
}

void updateEmployee(struct Employee *e) {
    int updateChoice;
    do {
        printf("\nPlease enter what you want to update: \n");
        printf("1. Name\n2. Department\n3. Address\n4. Post\n5. Age\n6. Salary\n7. Phone\n0. Done\n");
        updateChoice = -1;                 // stays -1 if a letter is typed
        scanf("%d", &updateChoice);
        clearInput();
        switch(updateChoice) {
            case 1:
                printf("Please enter corrected Name: ");
                readLine(e->name, sizeof(e->name));
                break;
            case 2:
                printf("Please enter the department id: ");
                scanf("%d", &e->dept_id);
                clearInput();
                break;
            case 3:
                printf("Please enter the address: ");
                readLine(e->address, sizeof(e->address));
                break;
            case 4:
                printf("Please enter the new or corrected post: ");
                readLine(e->post, sizeof(e->post));
                break;
            case 5:
                printf("Please enter the age: ");
                scanf("%d", &e->age);
                clearInput();
                break;
            case 6:
                printf("Please enter the salary: ");
                scanf("%d", &e->salary);
                clearInput();
                break;
            case 7:
                printf("Please enter the corrected phone number: ");
                readLine(e->phone, sizeof(e->phone));
                break;
            case 0:
                if(updateEmployeeInDB(e) == 1)
                    printf("Employee updated successfully\n");
                break;
            default:
                printf("You entered wrong choice\n");
        }
    } while(updateChoice != 0);
}

// removes the employee at index pos: every employee after it moves one place left
void deleteEmployee(struct Employee emp[], int count, int pos) {
    for(int i = pos; i < count - 1; i++)
        emp[i] = emp[i + 1];
}

int main() {
    struct Employee emp[100];
    int count = 0, choice, id, pos;

    connectDB();
    count = loadEmployees(emp);
    printf("%d employees loaded from MySQL\n", count);

    do {
        printf("\n====== Employee Management =====\n");
        printf(" 1. Add\n 2. View all\n 3. Search by ID\n 4. Update\n 5. Delete\n 0.Exit\n");
        printf("Enter your choice: ");
        choice = -1;                       // stays -1 if a letter is typed
        if(scanf("%d", &choice) == EOF)    // the input has ended
            break;
        clearInput();
        switch(choice) {
            case 1:
                if(count == 100)
                    printf("List is full\n");
                else {
                    printf("ID: ");
                    scanf("%d", &id);
                    clearInput();
                    if(findIndex(emp, count, id) != -1)
                        printf("Employee with ID %d already exists\n", id);
                    else {
                        emp[count].id = id;
                        addEmployee(&emp[count]);
                        if(insertEmployee(&emp[count]) == 1) {
                            count++;
                            printf("Employee added successfully\n");
                        }
                    }
                }
                break;
            case 2:
                printAllEmployees(emp, count);
                break;

            case 3:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                pos = findIndex(emp, count, id);
                if(pos == -1)
                    printf("Employee with ID %d not found\n", id);
                else
                    printEmployee(&emp[pos]);
                break;

            case 4:
                printf("Enter ID to update: ");
                scanf("%d", &id);
                clearInput();
                pos = findIndex(emp, count, id);
                if(pos == -1)
                    printf("Employee with ID %d not found.\n", id);
                else {
                    printf("Current details:\n");
                    printEmployee(&emp[pos]);
                    updateEmployee(&emp[pos]);
                }
                break;

            case 5:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                pos = findIndex(emp, count, id);
                if(pos == -1)
                    printf("Employee with ID %d not found\n", id);
                else if(deleteEmployeeFromDB(id) == 1) {
                    deleteEmployee(emp, count, pos);
                    count--;
                    printf("Employee deleted successfully\n");
                }
                break;

                case 0:
                    mysql_close(conn);
                    exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while(choice != 0);
}
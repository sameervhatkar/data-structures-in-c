#include<stdio.h>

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

void clearInput() {
    int c = getchar();
    while (c != '\n')
        c = getchar();
}

void readLine(char str[], int size) {
    fgets(str, size, stdin);
    int i = 0;
    while(str[i] != '\0' && str[i] != '\n')
        i++;
    if(str[i] == '\n') 
        str[i] = '\0';
    else
        clearInput();

}

void addEmployee(struct Employee *e) {
    printf("ID: ");
    scanf("%d", &e->id);
    clearInput();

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
    printf("Name        : %d\n", e->name);
    printf("Department  : %d\n", e->dept_id);
    printf("Address     : %d\n", e->address);
    printf("Post        : %d\n", e->post);
    printf("Age         : %d\n", e->age);
    printf("Salary      : %d\n", e->salary);
    printf("Phone       : %d\n", e->phone);
}

int main() {
    struct Employee emp[100];
    int count = 0, choice, id, pos;

    do {
        printf("\n====== Employee Management =====\n");
        printf(" 1. Add\n 2. View all\n 3. Search by ID\n 4. Update\n 5. Delete\n 0.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                if(count == 100) 
                    printf("List is full\n");
                else {
                    addEmployee(&emp[count]);
                    count++;
                    printf("Employee added successfully\n");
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
                    printf("\nPlease enter what you want to update: \n");
                    printf("1. Name \n2. Department \n3. Address \n4. Post \n 5. Age\n 6. Salary\n 7. Phone\n");
                    int updateChoice;
                    scanf("%d", &updateChoice);
                    clearInput();
                    switch(updateChoice) {
                        case 1: 
                            printf("Please enter corrected Name: ");
                            readLine(emp[pos].name, sizeof(emp[pos].name));
                            break;
                        case 2:
                            printf("Please enter the department id: ");
                            scanf("%d", emp[pos].dept_id);
                            break;
                        case 3:
                            printf("Please enter the address: ");
                            readLine(emp[pos].address, sizeof(emp[pos].address));
                            break;
                        case 4:
                            printf("Please enter the new or corrected post: ");
                            readLine(emp[pos].post, sizeof(emp[pos].post));
                            break;
                        case 5:
                            printf("Please enter the age: ");
                            scanf("%d", emp[pos].age);
                            break;
                        case 6:
                            printf("Please enter the salary: ");
                            scanf("%d", emp[pos].salary);
                            break;
                        case 7:
                            printf("Please enter the corrected phone number: ");
                            readLine(emp[pos].phone, sizeof(emp[pos].phone));
                            break;
                        default:
                            printf("You entered wrong choice: ");
                    }
                    printf("Employee updated successfully\n");
                }
                break;
        }
    } while(choice != 0);
}
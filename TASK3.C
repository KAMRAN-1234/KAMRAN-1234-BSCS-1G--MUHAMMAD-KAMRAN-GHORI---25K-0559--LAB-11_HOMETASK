#include <stdio.h>
#include <string.h>

typedef struct {
    int employeeID;
    char name[50];
    float salary;
    char joiningDate[11];      
    char phone[15];
    char email[50];
    char deptCategory[20];      
    char designationLevel[20];  
    int yearsOfExperience;
} Employee;

void initEmployee(Employee *e) {
    printf("Enter Employee ID: ");
    scanf("%d", &e->employeeID);

    printf("Enter Name: ");
    scanf("%s", e->name);

    printf("Enter Salary: ");
    scanf("%f", &e->salary);

    printf("Enter Phone Number: ");
    scanf("%s", e->phone);

    printf("Enter Email: ");
    scanf("%s", e->email);

    // Department selection
    int deptChoice;
    printf("Select Department Category:\n");
    printf("1. IT\n2. HR\n3. Finance\n4. Marketing\n5. Operations\n");
    do {
        printf("Enter choice (1-5): ");
        scanf("%d", &deptChoice);
        if(deptChoice < 1 || deptChoice > 5) printf("Invalid choice! Try again.\n");
    } while(deptChoice < 1 || deptChoice > 5);

    switch(deptChoice) {
        case 1: strcpy(e->deptCategory, "IT"); break;
        case 2: strcpy(e->deptCategory, "HR"); break;
        case 3: strcpy(e->deptCategory, "Finance"); break;
        case 4: strcpy(e->deptCategory, "Marketing"); break;
        case 5: strcpy(e->deptCategory, "Operations"); break;
    }

    // Designation selection
    int desgChoice;
    printf("Select Designation Level:\n");
    printf("1. Intern\n2. Junior\n3. Senior\n4. Manager\n5. Director\n");
    do {
        printf("Enter choice (1-5): ");
        scanf("%d", &desgChoice);
        if(desgChoice < 1 || desgChoice > 5) printf("Invalid choice! Try again.\n");
    } while(desgChoice < 1 || desgChoice > 5);

    switch(desgChoice) {
        case 1: strcpy(e->designationLevel, "Intern"); break;
        case 2: strcpy(e->designationLevel, "Junior"); break;
        case 3: strcpy(e->designationLevel, "Senior"); break;
        case 4: strcpy(e->designationLevel, "Manager"); break;
        case 5: strcpy(e->designationLevel, "Director"); break;
    }

    printf("Enter Joining Date (DD-MM-YYYY): ");
    scanf("%s", e->joiningDate);

    int currentYear;
    printf("Enter Current Year: ");
    scanf("%d", &currentYear);

    int joiningYear = (e->joiningDate[6] - '0') * 1000 + (e->joiningDate[7] - '0') * 100 +(e->joiningDate[8] - '0') * 10 + (e->joiningDate[9] - '0');

    e->yearsOfExperience = currentYear - joiningYear;
}


// SHOW DEPARTMENT-WISE SALARY
void showDepartmentWiseSalary(Employee arr[], int size) {
    char dept[20];
    printf("Enter Department (IT / HR / Finance / Marketing / Operations): ");
    scanf("%s", dept);

    if (strcmp(dept, "IT") != 0 && strcmp(dept, "HR") != 0 && strcmp(dept, "Finance") != 0 &&
        strcmp(dept, "Marketing") != 0 && strcmp(dept, "Operations") != 0) {
        printf("Invalid department!\n");
        return;
    }

    printf("\nEmployees in %s Department:\n", dept);
    printf("-------------------------------------\n");

    int found = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i].deptCategory, dept) == 0) {
            printf("Name: %s | Salary: %.2f\n", arr[i].name, arr[i].salary);
            found = 1;
        }
    }

    if (!found)
        printf("No employees found in this department.\n");
}

// SEARCH BY DEPARTMENT
void searchByDepartment(Employee arr[], int size) {
    char dept[20];
    printf("Enter Department to search (IT / HR / Finance / Marketing / Operations): ");
    scanf("%s", dept);

    if (strcmp(dept, "IT") != 0 && strcmp(dept, "HR") != 0 && strcmp(dept, "Finance") != 0 &&
        strcmp(dept, "Marketing") != 0 && strcmp(dept, "Operations") != 0) {
        printf("Invalid department!\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i].deptCategory, dept) == 0) {
            printf("ID: %d | Name: %s | Salary: %.2f | Experience: %d yrs\n",
                   arr[i].employeeID, arr[i].name, arr[i].salary, arr[i].yearsOfExperience);
            found = 1;
        }
    }

    if (!found)
        printf("No employee found for this department.\n");
}

// SEARCH BY DESIGNATION
void searchByDesignation(Employee arr[], int size) {
    char desg[20];
    printf("Enter Designation to search (Intern / Junior / Senior / Manager / Director): ");
    scanf("%s", desg);

    if (strcmp(desg, "Intern") != 0 && strcmp(desg, "Junior") != 0 &&
        strcmp(desg, "Senior") != 0 && strcmp(desg, "Manager") != 0 &&
        strcmp(desg, "Director") != 0) {
        printf("Invalid designation!\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i].designationLevel, desg) == 0) {
            printf("ID: %d | Name: %s | Salary: %.2f | Experience: %d yrs\n",
                   arr[i].employeeID, arr[i].name, arr[i].salary, arr[i].yearsOfExperience);
            found = 1;
        }
    }

    if (!found)
        printf("No employee found for this designation.\n");
}

// SEARCH BY EXPERIENCE
void searchByExperience(Employee arr[], int size) {
    int exp;
    printf("Enter minimum years of experience to search: ");
    scanf("%d", &exp);

    int found = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i].yearsOfExperience >= exp) {
            printf("ID: %d | Name: %s | Dept: %s | Designation: %s | Salary: %.2f | Experience: %d yrs\n",
                   arr[i].employeeID, arr[i].name, arr[i].deptCategory,
                   arr[i].designationLevel, arr[i].salary, arr[i].yearsOfExperience);
            found = 1;
        }
    }

    if (!found)
        printf("No employee found with %d or more years of experience.\n", exp);
}

// SHOW PROMOTION ELIGIBLE
void showPromotionEligible(Employee arr[], int size) {
    printf("\nEmployees Eligible for Promotion (Experience > 3 years):\n");
    printf("------------------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i].yearsOfExperience > 3) {
            printf("ID: %d | Name: %s | Dept: %s | Designation: %s | Experience: %d yrs\n",
                   arr[i].employeeID, arr[i].name, arr[i].deptCategory,
                   arr[i].designationLevel, arr[i].yearsOfExperience);
            found = 1;
        }
    }

    if (!found)
        printf("No employees eligible for promotion.\n");
}

// UPDATE SALARY BY PERFORMANCE
void updateSalaryByPerformance(Employee arr[], int size) {
    int performance;
    float increment;

    printf("\nEnter Performance Rating for each Employee (1 - Low, 2 - Medium, 3 - High)\n");
    printf("----------------------------------------------------------------------------\n");

    for (int i = 0; i < size; i++) {
        printf("Employee: %s | Current Salary: %.2f\n", arr[i].name, arr[i].salary);

        do {
            printf("Enter Performance Rating (1/2/3): ");
            scanf("%d", &performance);
            if (performance < 1 || performance > 3) {
                printf("Invalid input! Please enter 1, 2, or 3.\n");
            }
        } while (performance < 1 || performance > 3);

        if (performance == 1) increment = 0.05 * arr[i].salary;
        else if (performance == 2) increment = 0.10 * arr[i].salary;
        else increment = 0.15 * arr[i].salary;

        printf("Performance: %d | Increment: %.2f | Updated Salary: %.2f\n\n",
               performance, increment, arr[i].salary + increment);
    }
}

// MAIN FUNCTION
int main() {
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    Employee employees[n];

    for (int i = 0; i < n; i++) {
        printf("\n--- Enter details for Employee %d ---\n", i + 1);
        initEmployee(&employees[i]);
    }

    int choice;
    while (1) {
        printf("\n===== Employee Management System =====\n");
        printf("1. Show Department-wise Salary\n");
        printf("2. Search by Department\n");
        printf("3. Search by Designation\n");
        printf("4. Search by Years of Experience\n");
        printf("5. Show Employees Eligible for Promotion\n");
        printf("6. Update Salary by Performance\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: showDepartmentWiseSalary(employees, n); break;
            case 2: searchByDepartment(employees, n); break;
            case 3: searchByDesignation(employees, n); break;
            case 4: searchByExperience(employees, n); break;
            case 5: showPromotionEligible(employees, n); break;
            case 6: updateSalaryByPerformance(employees, n); break;
            case 7: printf("Exiting program. Goodbye!\n"); return 0;
            default: printf("Invalid choice! Please select 1-7.\n");
        }
    }

    return 0;
}

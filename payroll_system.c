#include <stdio.h>

struct Employee
{
    int id;
    char name[40];
    float basic;
    float hra;
    float da;
    float grossPay;
    float deductions;
    float net;
}emp[100];

int count = 0;

void calculatePayroll(int i)
{
    emp[i].hra = emp[i].basic * 0.20;
    emp[i].da = emp[i].basic * 0.10;
    emp[i].grossPay = emp[i].basic + emp[i].hra + emp[i].da;
    emp[i].deductions = emp[i].grossPay * 0.17;
    emp[i].net = emp[i].grossPay - emp[i].deductions;
}

void load()
{
    FILE *f = fopen("payroll.csv", "r");

    if (f == NULL)
    {
        printf("No payroll data found.\n");
        return;
    }

    fscanf(f, "ID,Name,Basic,HRA,DA,Gross,Deductions,Net\n");

    while (fscanf(f, "%d,%39[^,],%f,%f,%f,%f,%f,%f\n",
                  &emp[count].id,
                  emp[count].name,
                  &emp[count].basic,
                  &emp[count].hra,
                  &emp[count].da,
                  &emp[count].grossPay,
                  &emp[count].deductions,
                  &emp[count].net) == 8)
    {
        count++;
    }

    fclose(f);
}

void save()
{
    FILE *f = fopen("payroll.csv", "w");

    if (f == NULL)
    {
        printf("Cannot save payroll.csv\n");
        return;
    }

    fprintf(f, "ID,Name,Basic,HRA,DA,Gross,Deductions,Net\n");

    for (int i = 0; i < count; i++)
    {
        fprintf(f, "%d,%s,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                emp[i].id, emp[i].name, emp[i].basic,
                emp[i].hra, emp[i].da, emp[i].grossPay,
                emp[i].deductions, emp[i].net);
    }

    fclose(f);
}

int find(int id)
{
    for (int i = 0; i < count; i++)
    {
        if (emp[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

void addEmployee()
{
    if (count >= 100)
    {
        printf("Employee list is full.\n");
        return;
    }

    printf("\nID: ");
    scanf("%d", &emp[count].id);

    if (find(emp[count].id) >= 0)
    {
        printf("Duplicate ID.\n");
        return;
    }

    printf("Name: ");
    scanf(" %39[^\n]", emp[count].name);

    printf("Basic pay: ");
    scanf("%f", &emp[count].basic);

    if (emp[count].basic < 0)
    {
        printf("Invalid basic pay.\n");
        return;
    }

    calculatePayroll(count);
    count++;
    save();

    printf("Employee added.\n");
}

void updateEmployee()
{
    int id, i;

    printf("\nEmployee ID: ");
    scanf("%d", &id);

    i = find(id);

    if (i == -1)
    {
        printf("Employee not found.\n");
        return;
    }

    printf("New name: ");
    scanf(" %39[^\n]", emp[i].name);

    printf("New basic pay: ");
    scanf("%f", &emp[i].basic);

    if (emp[i].basic < 0)
    {
        printf("Invalid basic pay.\n");
        return;
    }

    calculatePayroll(i);
    save();

    printf("Employee updated.\n");
}

void searchEmployee()
{
    int id, i;

    printf("\nEmployee ID: ");
    scanf("%d", &id);

    i = find(id);

    if (i == -1)
    {
        printf("Employee not found.\n");
    }
    else
    {
        printf("\nID: %d\nName: %s\nBasic Pay: %.2f\n",
               emp[i].id, emp[i].name, emp[i].basic);
    }
}

void payrollRecord()
{
    int id, i;

    printf("\nEmployee ID: ");
    scanf("%d", &id);

    i = find(id);

    if (i == -1)
    {
        printf("Employee not found.\n");
        return;
    }

    printf("\n============ SALARY SLIP ============\n");
    printf("Employee ID : %d\nName : %s\n",
           emp[i].id, emp[i].name);
    printf("Basic Pay    : %.2f\nHRA (20%%)    : %.2f\nDA (10%%)     : %.2f\n",
           emp[i].basic, emp[i].hra, emp[i].da);
    printf("Gross Salary : %.2f\n", emp[i].grossPay);
    printf("Deductions   : %.2f\n", emp[i].deductions);
    printf("Net Salary   : %.2f\n", emp[i].net);
    printf("=====================================\n");
}

void listPayroll()
{
    float companyTotal = 0;

    printf("\nPayroll records:\n");

    for (int i = 0; i < count; i++)
    {
        printf("ID: %d | Name: %s | Basic Pay: %.2f | Gross Pay: %.2f | Net Pay: %.2f\n",
               emp[i].id, emp[i].name, emp[i].basic, emp[i].grossPay, emp[i].net);
        
       companyTotal += emp[i].grossPay;
    }

    printf("\nTotal pay by company: %.2f\n", companyTotal);
}

int main()
{
    int choice;

    load();

    do
    {
        printf("\n1 Add employee\n");
        printf("2 Update employee\n");
        printf("3 Search employee\n");
        printf("4 Generate salary slip\n");
        printf("5 List payroll records\n");
        printf("6 Exit\n");

        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                updateEmployee();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                payrollRecord();
                break;

            case 5:
                listPayroll();
                break;

            case 6:
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}
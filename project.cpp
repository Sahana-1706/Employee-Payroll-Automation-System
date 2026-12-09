#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Employee
{
private:
    int id;
    string name;
    string designation;
    double basicSalary;
    int totalDays;
    int presentDays;
    double allowance;
    double bonus;
    double deduction;
    double netSalary;
    bool attendanceRecorded;
    bool salaryCalculated;

public:

    Employee(int i, string n, string d, double salary)
    {
        id = i;
        name = n;
        designation = d;
        basicSalary = salary;

        totalDays = 0;
        presentDays = 0;
        allowance = 0;
        bonus = 0;
        deduction = 0;
        netSalary = 0;

        attendanceRecorded = false;
        salaryCalculated = false;
    }

    int getID()
    {
        return id;
    }

    void displayDetails()
    {
        cout << "\nEmployee ID: " << id;
        cout << "\nName: " << name;
        cout << "\nDesignation: " << designation;
        cout << "\nBasic Salary: Rs. " << basicSalary << endl;
    }

    void recordAttendance(int total, int present)
    {
        totalDays = total;
        presentDays = present;
        attendanceRecorded = true;
        salaryCalculated = false;
    }

    void calculateSalary(double a, double b, double d)
    {
        allowance = a;
        bonus = b;
        deduction = d;

        double adjustedSalary = basicSalary;

        if (attendanceRecorded)
        {
            adjustedSalary = (basicSalary / totalDays) * presentDays;
        }

        netSalary = adjustedSalary + allowance + bonus - deduction;

        salaryCalculated = true;
    }

    void generatePayslip()
    {
        cout << fixed << setprecision(2);

        cout << "\n========== EMPLOYEE PAYSLIP ==========\n";
        cout << "Employee ID: " << id << endl;
        cout << "Employee Name: " << name << endl;
        cout << "Designation: " << designation << endl;
        cout << "Basic Salary: Rs. " << basicSalary << endl;

        if (attendanceRecorded)
        {
            cout << "Total Working Days: " << totalDays << endl;
            cout << "Days Present: " << presentDays << endl;
        }

        if (salaryCalculated)
        {
            double adjustedSalary = basicSalary;

            if (attendanceRecorded)
            {
                adjustedSalary = (basicSalary / totalDays) * presentDays;
            }

            cout << "Adjusted Salary: Rs. " << adjustedSalary << endl;
            cout << "Allowance: Rs. " << allowance << endl;
            cout << "Bonus: Rs. " << bonus << endl;
            cout << "Deduction: Rs. " << deduction << endl;

            cout << "--------------------------------------\n";
            cout << "NET SALARY: Rs. " << netSalary << endl;
        }
        else
        {
            cout << "Salary not calculated yet!\n";
        }

        cout << "======================================\n";
    }
};

int searchEmployee(vector<Employee>& employees, int id)
{
    for (int i = 0; i < employees.size(); i++)
    {
        if (employees[i].getID() == id)
        {
            return i;
        }
    }

    return -1;
}

int main()
{
    vector<Employee> employees;
    int choice;

    do
    {
        cout << "\n======================================\n";
        cout << " EMPLOYEE PAYROLL AUTOMATION SYSTEM\n";
        cout << "======================================\n";

        cout << "1. Add Employee\n";
        cout << "2. View All Employees\n";
        cout << "3. Search Employee\n";
        cout << "4. Record Attendance\n";
        cout << "5. Calculate Salary\n";
        cout << "6. Generate Payslip\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                int id;
                string name, designation;
                double salary;

                cout << "\nEnter Employee ID: ";
                cin >> id;

                if (id <= 0 || searchEmployee(employees, id) != -1)
                {
                    cout << "Invalid or duplicate Employee ID!\n";
                    break;
                }

                cout << "Enter Employee Name: ";
                getline(cin >> ws, name);

                cout << "Enter Designation: ";
                getline(cin, designation);

                cout << "Enter Basic Salary: ";
                cin >> salary;

                if (salary <= 0)
                {
                    cout << "Invalid Salary!\n";
                    break;
                }

                employees.push_back(Employee(id, name, designation, salary));

                cout << "\nEmployee added successfully!\n";
                break;
            }

            case 2:
            {
                if (employees.empty())
                {
                    cout << "\nNo employees available!\n";
                }
                else
                {
                    for (int i = 0; i < employees.size(); i++)
                    {
                        employees[i].displayDetails();
                    }
                }
                break;
            }

            case 3:
            {
                int id;

                cout << "\nEnter Employee ID: ";
                cin >> id;

                int index = searchEmployee(employees, id);

                if (index != -1)
                {
                    cout << "\nEmployee Found!\n";
                    employees[index].displayDetails();
                }
                else
                {
                    cout << "\nEmployee Not Found!\n";
                }
                break;
            }

            case 4:
            {
                int id, total, present;

                cout << "\nEnter Employee ID: ";
                cin >> id;

                int index = searchEmployee(employees, id);

                if (index == -1)
                {
                    cout << "Employee Not Found!\n";
                    break;
                }

                cout << "Enter Total Working Days: ";
                cin >> total;

                cout << "Enter Days Present: ";
                cin >> present;

                if (total <= 0 || present < 0 || present > total)
                {
                    cout << "Invalid Attendance!\n";
                    break;
                }

                employees[index].recordAttendance(total, present);

                cout << "\nAttendance Recorded Successfully!\n";
                break;
            }

            case 5:
            {
                int id;
                double allowance, bonus, deduction;

                cout << "\nEnter Employee ID: ";
                cin >> id;

                int index = searchEmployee(employees, id);

                if (index == -1)
                {
                    cout << "Employee Not Found!\n";
                    break;
                }

                cout << "Enter Allowance: ";
                cin >> allowance;

                cout << "Enter Bonus: ";
                cin >> bonus;

                cout << "Enter Deduction: ";
                cin >> deduction;

                if (allowance < 0 || bonus < 0 || deduction < 0)
                {
                    cout << "Invalid Salary Details!\n";
                    break;
                }

                employees[index].calculateSalary(allowance, bonus, deduction);

                cout << "\nSalary Calculated Successfully!\n";
                break;
            }

            case 6:
            {
                int id;

                cout << "\nEnter Employee ID: ";
                cin >> id;

                int index = searchEmployee(employees, id);

                if (index != -1)
                {
                    employees[index].generatePayslip();
                }
                else
                {
                    cout << "Employee Not Found!\n";
                }
                break;
            }

            case 7:
            {
                cout << "\nThank You For Using Employee Payroll System!\n";
                break;
            }

            default:
            {
                cout << "\nInvalid Choice! Try Again.\n";
            }
        }

    } while (choice != 7);

    return 0;
}

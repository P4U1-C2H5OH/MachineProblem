#include "include/header.h"
#include <iostream>

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 9)
    {
        cout << "Usage: mymain2 <Employee1_Name> <Employee1_Age> <Employee1_YoS> <Employee1_Salary> <Employee2_Name> <Employee2_Age> <Employee2_YoS> <Employee2_Salary>\n";
        return 1;
    }
    Employee e1, e2;

    e1 = Employee::EmployeeBuilder()
             .setName(argv[1])
             .setAge(stoi(argv[2]))
             .setYearsOfService(stoi(argv[3]))
             .setSalary(stoi(argv[4]))
             .build();

    e2 = Employee::EmployeeBuilder()
             .setName(argv[5])
             .setAge(stoi(argv[6]))
             .setYearsOfService(stoi(argv[7]))
             .setSalary(stoi(argv[8]))
             .build();

    cout << "At AcmeSexist company, " << e1.GetName() << " and " << e2.GetName() << " have the same job.\n";
    cout << e1.GetName() << " is " << e1.GetAge() << " years old and has been with\n";
    cout << "the firm for " << e1.GetYearsOfService() << " years.\n";
    cout << e1.GetName() << " earns $" << e1.GetSalary() << " dollars per year.\n\n";
    cout << e2.GetName() << ", on the other hand, is " << e2.GetAge() << " years old and has";
    cout << " been with\n the company " << e2.GetYearsOfService();
    cout << " years. Yet " << e2.GetName() << " only makes $" << e2.GetSalary() << endl;
    cout << " dollars per year! Something here is unfair.\n";
}
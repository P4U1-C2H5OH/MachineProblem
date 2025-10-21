#ifndef HEADER_H
#define HEADER_H

#include <string>

class Bits
{
public:
    enum
    {
        BITS_PER_INT = 16
    };
    Bits(int cnt);
    virtual ~Bits();

    void clear();
    void set(int position);
    void reset(int position);
    int is_set(int position);

private:
    unsigned int *bits;
    int count;
    int Ints_Needed;
};

class AlphaBits : private Bits
{
public:
    AlphaBits() : Bits(26) {}
    ~AlphaBits() {}

    void clear() { Bits::clear(); }
    void set(char);
    void reset(char);
    int is_set(char);
};

class Employee
{
public:
    // Getters and setters
    std::string GetName() const;
    void SetName(const std::string &name);
    int GetAge() const;
    void SetAge(int age);
    int GetYearsOfService() const;
    void SetYearsOfService(int years);
    int GetSalary() const;
    void SetSalary(int salary);

    // Builder API
    class Builder; // forward declaration
    static Builder EmployeeBuilder();

private:
    std::string Name;
    int Age;
    int YearsOfService;
    int Salary;
};

class Employee::Builder
{
private:
    std::string name;
    int age{0};
    int years{0};
    int salary{0};

public:
    Builder() = default;
    Builder &setAge(int a)
    {
        age = a;
        return *this;
    }
    Builder &setYearsOfService(int y)
    {
        years = y;
        return *this;
    }
    Builder &setSalary(int s)
    {
        salary = s;
        return *this;
    }
    Builder &setName(const std::string &n)
    {
        name = n;
        return *this;
    }

    // Build returns a fully constructed Employee
    Employee build() const
    {
        Employee e;
        e.Name = name;
        e.Age = age;
        e.YearsOfService = years;
        e.Salary = salary;
        return e;
    }
};

#endif // HEADER_H
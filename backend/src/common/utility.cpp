#include "header.h"
#include <iostream>
#include <cctype>
#include <string>

using namespace std;

Bits ::Bits(int cnt) : count(cnt)
{
    Ints_Needed = count / BITS_PER_INT;

    // if there is a remainder, you need one more member in array
    if (0 != count % BITS_PER_INT)
        Ints_Needed++;

    // create an array of ints to hold all the bits
    bits = new unsigned int[Ints_Needed];

    clear();
}

Bits ::~Bits()
{
    delete[] bits;
}

void Bits ::clear()
{
    // clear the bits
    for (int i = 0; i < Ints_Needed; i++)
        bits[i] = 0;
}

void Bits ::set(int position)
{
    // find the bit to set
    int Int_Number = position / BITS_PER_INT;
    int Bit_Number = position % BITS_PER_INT;

    // create mask with that one bit set
    unsigned int mask = 1 << Bit_Number;

    // set the bit
    bits[Int_Number] |= mask;
}

// clear the bit
void Bits ::reset(int position)
{
    int Int_Number = position / BITS_PER_INT;
    int Bit_Number = position % BITS_PER_INT;

    unsigned int mask = ~(1 << Bit_Number);

    bits[Int_Number] &= mask;
}

int Bits ::is_set(int position)
{
    int Int_Number = position / BITS_PER_INT;
    int Bit_Number = position % BITS_PER_INT;

    unsigned int mask = 1 << Bit_Number;

    return (0 != (bits[Int_Number] & mask));
}

void AlphaBits ::set(char s)
{

    // make sure the requested character is an alphabetic character
    // if so, force it to lower case, then subtract the ascii value
    // of `a' to get its ordinal (where a = 0, b =1) and set that bit
    if (isalpha(s))
        Bits ::set(tolower(s) - 'a');
}

void AlphaBits ::reset(char s)
{
    if (isalpha(s))
        Bits ::reset(tolower(s) - 'a');
}

int AlphaBits ::is_set(char s)
{
    if (isalpha(s))
        return Bits ::is_set(tolower(s) - 'a');
    else
        return 0;
}

// Static factory for builder
Employee::Builder Employee::EmployeeBuilder() { return Employee::Builder(); }

// Method definitions
int Employee::GetAge() const { return Age; }
void Employee::SetAge(int age) { Age = age; }
int Employee::GetYearsOfService() const { return YearsOfService; }
void Employee::SetYearsOfService(int years) { YearsOfService = years; }
int Employee::GetSalary() const { return Salary; }
void Employee::SetSalary(int salary) { Salary = salary; }
string Employee::GetName() const { return Name; }
void Employee::SetName(const string &name) { Name = name; }
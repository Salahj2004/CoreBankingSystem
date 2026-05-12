#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h";
using namespace std;

class clsEmployee : public clsPerson {
private:
    int _salary;
    string _title;
    string _department;
public:
    void f9() {
        cout << "im employee\n";
    }
    void setSalary(int salary) {
        _salary = salary;
        cout << _salary;
    }void setTitle(string Title) {
        _title = Title;
    }void setDep(string dep) {
        _department = dep;
    }
    /*clsEmployee(int ID, string FirstName, string LastName, string Email, string Phone, int salary, string title, string dep)
        :clsPerson(ID, FirstName, LastName, Email, Phone) {
        setSalary(salary);
        setTitle(title);
        setDep(dep);
    }*/
    void Print() {
        /*cout << "\nInfo:";
        cout << "\n-------------------------------";
        cout << "\nID                   : " << ID();
        cout << "\nFirst Name           : " << FirstName();
        cout << "\nLast Namem           : " << LastName();
        cout << "\nFull Name            : " << FullName();
        cout << "\nEmail                : " << Email();
        cout << "\nPhone                : " << Phone();
        cout << "\nSalary               : " << _salary;
        cout << "\nTitle                : " << _title;
        cout << "\nDep                  : " << _department;*/
    }
};
class clsProgrammer : public clsEmployee {
private:
    string _MainProgrammingLanguage;
public:
    void setLanguage(string Language) {
        _MainProgrammingLanguage = Language;
    }
    string getLanguage() {
        return _MainProgrammingLanguage;
    }
    /*clsProgrammer(int ID, string FirstName, string LastName, string Email, string Phone, int salary, string title, string dep, string Language)
        :clsEmployee(ID, FirstName,LastName, Email, Phone, salary, title, dep) {
        setLanguage(Language);
    }*/
    void Print() {
        clsEmployee::Print();
        cout << "\nProgramming Language : " << _MainProgrammingLanguage;
        cout << "\n\n---------------------------------";
    }
};
#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

using namespace std;

class FileLogger
{
private:
    string logFile = "log.txt";

    string getCurrentTime()
    {
        time_t now = time(0);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return string(buf);
    }

public:
    void log(string action)
    {
        ofstream file(logFile, ios::app);
        if (file.is_open())
        {
            file << "[" << getCurrentTime() << "] " << action << endl;
            file.close();
        }
    }

    void showLogs()
    {
        ifstream file(logFile);
        if (!file.is_open())
        {
            cout << "NO LOGS FOUND.\n";
            return;
        }
        string line;
        cout << "\n========== SYSTEM LOGS ==========\n";
        while (getline(file, line))
        {
            cout << line << endl;
        }
        cout << "=================================\n";
        file.close();
    }
};

class Attendance
{
private:
    int totalClasses;
    int attendedClasses;

public:
    Attendance()
    {
        totalClasses = 0;
        attendedClasses = 0;
    }

    Attendance(int total, int attended)
    {
        totalClasses   = total;
        attendedClasses = attended;
    }

    float getPercentage() const
    {
        if (totalClasses == 0)
        {
            return 0.0;
        }
        return ((float)attendedClasses / totalClasses) * 100;
    }

    string getStatus() const
    {
        return (getPercentage() >= 75) ? "REGULAR" : "SHORT";
    }

    int getTotalClasses() const
    {
        return totalClasses;
    }

    int getAttendedClasses() const
    {
        return attendedClasses;
    }

    string saveToFile() const
    {
        return to_string(totalClasses) + "," + to_string(attendedClasses);
    }
};

class Fee
{
private:
    float totalFee;
    float paidAmount;

public:
    Fee()
    {
        totalFee = 0;
        paidAmount = 0;
    }

    Fee(float total, float paid)
    {
        totalFee = total;
        paidAmount = paid;
    }

    float getPendingAmount() const
    {
        float pending = totalFee - paidAmount;
        return (pending < 0) ? 0 : pending;
    }

    string getStatus() const
    {
        return (getPendingAmount() == 0) ? "CLEARED" : "PENDING";
    }

    float getTotalFee() const
    {
        return totalFee;
    }

    float getPaidAmount() const
    {
        return paidAmount;
    }

    string saveToFile() const
    {
        return to_string(totalFee) + "," + to_string(paidAmount);
    }
};

class Person
{
protected:
    int id;
    string name;

public:
    Person()
    {
        id = 0;
        name = "";
    }
    Person(int i, string n)
    {
        id = i;
        name = n;
    }

    int getId() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    virtual void display()
    {
        cout << id << " " << name;
    }
};

class Grade
{
private:
    float marks;
public:
    Grade(float m)
    {
        marks = m;
    }

    string getLetterGrade()
    {
        if (marks >= 80)
        {
            return "A";
        }
        else if (marks >= 60)
        {
            return "B";
        }
        else if (marks >= 40)
        {
            return "C";
        }
        else
        {
            return "F";
        }
    }

    float getGPA()
    {
        if (marks >= 80)
        {
            return 4.0;
        }
        else if (marks >= 60)
        {
            return 3.0;
        }
        else if (marks >= 40)
        {
            return 2.0;
        }
        else
        {
            return 0.0;
        }
    }

    string getStatus()
    {
        return (marks >= 40) ? "PASS" : "FAIL";
    }
};

class Validator
{
public:
    static bool isValidMarks(float marks)
    {
        return (marks >= 0 && marks <= 100);
    }

    static bool isValidId(int id)
    {
        return (id > 0);
    }

    static bool isValidName(string name)
    {
        return (name.length() >= 2);
    }

    static bool isValidFee(float fee)
    {
        return (fee >= 0);
    }

    static bool isValidAttendance(int attended, int total)
    {
        return (total > 0 && attended >= 0 && attended <= total);
    }
};

class Student : public Person
{
private:
    float marks;
    Attendance attendance;
    Fee fee;

public:
    Student() : Person()
    {
        marks = 0;
    }

    Student(int i, string n, float m, Attendance a = Attendance(), Fee f = Fee()) : Person(i, n)
    {
        marks      = m;
        attendance = a;
        fee        = f;
    }

    float getMarks() const
    {
        return marks;
    }

    Attendance getAttendance() const
    {
        return attendance;
    }

    Fee getFee() const
    {
        return fee;
    }

    void setMarks(float m)
    {
        marks = m;
    }

    void setName(string n)
    {
        name  = n;
    }

    void setAttendance(Attendance a)
    {
        attendance = a;
    }

    void setFee(Fee f)
    {
        fee = f;
    }

    void display() override
    {
        Grade g(marks);
        cout << id << "\t" << name << "\t" << marks << "\t" << g.getLetterGrade() << "\t" << g.getStatus() << "\t" << attendance.getPercentage() << "%\t" << attendance.getStatus() << "\t" << fee.getStatus() << endl;
    }

    string formatMarks() const
    {
        int intPart = (int)marks;
        int decPart = (int)((marks - intPart) * 100);
        if (decPart == 0)
        {
            return to_string(intPart);
        }
        else
        {
            return to_string(intPart) + "." + to_string(decPart);
        }
    }

    string saveToFile() const
    {
        return to_string(id) + "|" + name + "|" + formatMarks() + "|" + attendance.saveToFile() + "|" + fee.saveToFile();
    }
};

#endif
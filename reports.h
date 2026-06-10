#ifndef REPORTS_H
#define REPORTS_H

#include "student.h"

class DataManager 
{
private:
    string dataFile = "students.txt";
    FileLogger logger;

    bool studentExists(int studentId) 
    {
        Student roster[100];
        int studentCount = loadStudents(roster);
        for (int i = 0; i < studentCount; i++)
        {
            if (roster[i].getId() == studentId) 
            {
                return true;
            }
        }
        return false;
    }

public:
    void addStudent(Student student) 
    {
        if (studentExists(student.getId())) 
        {
            cout << "OOPS! A STUDENT WITH THIS ID ALREADY EXISTS.\n";
            return;
        }
        ofstream file(dataFile, ios::app);
        file << student.saveToFile() << endl;
        file.close();
        logger.log("ADDED STUDENT ID: " + to_string(student.getId()) + " NAME: " + student.getName());
        cout << "STUDENT ADDED SUCCESSFULLY!\n";
    }

    int loadStudents(Student roster[]) 
    {
        ifstream file(dataFile);
        string line;
        int studentCount = 0;
        while (getline(file, line) && studentCount < 100) 
        {
            int p1 = line.find('|');
            int p2 = line.find('|', p1 + 1);
            int p3 = line.find('|', p2 + 1);
            int p4 = line.find('|', p3 + 1);
            
            int    sid    = stoi(line.substr(0, p1));
            string sname  = line.substr(p1 + 1, p2 - p1 - 1);
            float  smarks = stof(line.substr(p2 + 1, p3 - p2 - 1));
            
            string attStr  = line.substr(p3 + 1, p4 - p3 - 1);
            int    comma1  = attStr.find(',');
            int    total   = stoi(attStr.substr(0, comma1));
            int    attended= stoi(attStr.substr(comma1 + 1));
            
            string feeStr  = line.substr(p4 + 1);
            int    comma2  = feeStr.find(',');
            float  totalFee= stof(feeStr.substr(0, comma2));
            float  paid    = stof(feeStr.substr(comma2 + 1));
            
            roster[studentCount++] = Student(sid, sname, smarks, Attendance(total, attended), Fee(totalFee, paid));
        }
        file.close();
        return studentCount;
    }

    void showAll() 
    {
        Student roster[100];
        int studentCount = loadStudents(roster);

        if (studentCount == 0) 
        {
            cout << "NO STUDENTS FOUND IN THE RECORD.\n";
            return;
        }

        cout << "\nID\tNAME\tMARKS\tGRADE\tSTATUS\tATTENDANCE\tATT.STATUS\tFEE STATUS\n";
        cout << "-------------------------------------------------------------------------\n";
        for (int i = 0; i < studentCount; i++)
        {
            roster[i].display();
        }
    }

    void searchStudent(int studentId) 
    {
        Student roster[100];
        int studentCount = loadStudents(roster);
        for (int i = 0; i < studentCount; i++) 
        {
            if (roster[i].getId() == studentId) 
            {
                cout << "GREAT! STUDENT FOUND:\n";
                roster[i].display();

                Attendance a = roster[i].getAttendance();
                Fee        f = roster[i].getFee();
                cout << "  ATTENDANCE : " << a.getAttendedClasses() << "/" << a.getTotalClasses() << " (" << a.getPercentage() << "%)\n";
                cout << "  FEE PAID   : " << f.getPaidAmount() << " / " << f.getTotalFee() << " | PENDING: " << f.getPendingAmount() << "\n";
                return;
            }
        }
        cout << "HMM, NO STUDENT FOUND WITH ID " << studentId << ".\n";
    }

    void deleteStudent(int studentId) 
    {
        Student roster[100];
        int studentCount = loadStudents(roster);

        ofstream file(dataFile);
        bool removed = false;
        for (int i = 0; i < studentCount; i++) 
        {
            if (roster[i].getId() != studentId)
            {
                file << roster[i].saveToFile() << endl;
            }
            else 
            {
                removed = true;
            }
        }
        file.close();

        if (removed)
        {
            logger.log("DELETED STUDENT ID: " + to_string(studentId));
        }

        cout << (removed ? "STUDENT REMOVED SUCCESSFULLY!\n" : "NO STUDENT FOUND WITH THAT ID.\n");
    }

    void updateStudent(int studentId) 
    {
        Student roster[100];
        int studentCount = loadStudents(roster);
        bool found = false;

        for (int i = 0; i < studentCount; i++) 
        {
            if (roster[i].getId() == studentId) 
            {
                found = true;
                string newName;
                float  newMarks, newTotalFee, newPaidAmount;
                int    newTotal, newAttended;

                cout << "ENTER NEW NAME: ";
                cin.ignore();
                getline(cin, newName);
                cout << "ENTER NEW MARKS: ";
                cin >> newMarks;

                if (!Validator::isValidMarks(newMarks)) 
                {
                    cout << "INVALID MARKS!\n"; 
                    return;
                }
                if (!Validator::isValidName(newName)) 
                {
                    cout << "INVALID NAME!\n"; 
                    return;
                }

                cout << "ENTER TOTAL CLASSES HELD: ";
                cin >> newTotal;
                cout << "ENTER CLASSES ATTENDED: ";
                cin >> newAttended;

                if (!Validator::isValidAttendance(newAttended, newTotal)) 
                {
                    cout << "INVALID ATTENDANCE DATA!\n"; 
                    return;
                }

                cout << "ENTER TOTAL FEE: ";
                cin >> newTotalFee;
                cout << "ENTER PAID AMOUNT: ";
                cin >> newPaidAmount;

                if (!Validator::isValidFee(newTotalFee) || !Validator::isValidFee(newPaidAmount)) 
                {
                    cout << "INVALID FEE DATA!\n"; 
                    return;
                }

                roster[i].setName(newName);
                roster[i].setMarks(newMarks);
                roster[i].setAttendance(Attendance(newTotal, newAttended));
                roster[i].setFee(Fee(newTotalFee, newPaidAmount));
            }
        }

        if (!found) 
        {
            cout << "NO STUDENT FOUND WITH ID " << studentId << ".\n";
            return;
        }

        ofstream file(dataFile);
        for (int i = 0; i < studentCount; i++)
        {
            file << roster[i].saveToFile() << endl;
        }
        file.close();

        logger.log("UPDATED STUDENT ID: " + to_string(studentId));
        cout << "RECORD UPDATED SUCCESSFULLY!\n";
    }

    void updateStudentDirect(Student updated) 
    {
        Student roster[100];
        int studentCount = loadStudents(roster);
        bool found = false;
        for (int i = 0; i < studentCount; i++) 
        {
            if (roster[i].getId() == updated.getId()) 
            {
                roster[i] = updated;
                found = true;
            }
        }
        if (!found) return;

        ofstream file(dataFile);
        for (int i = 0; i < studentCount; i++)
        {
            file << roster[i].saveToFile() << endl;
        }
        file.close();
        logger.log("UPDATED STUDENT ID: " + to_string(updated.getId()));
    }

    int getStudents(Student roster[]) 
    {
        return loadStudents(roster);
    }

    void showLogs() 
    {
        logger.showLogs();
    }
};

class Report 
{
private:
    DataManager& manager;

public:
    Report(DataManager& m) : manager(m) {}

    void analyze() 
    {
        Student roster[100];
        int studentCount = manager.getStudents(roster);

        if (studentCount == 0) 
        {
            cout << "NO DATA AVAILABLE TO ANALYZE.\n";
            return;
        }

        float   totalMarks = 0, totalGPA = 0;
        Student topStudent  = roster[0];
        Student weakStudent = roster[0];
        int passCount = 0, failCount = 0;
        int shortAttendance = 0;
        int feePending = 0;

        for (int i = 0; i < studentCount; i++) 
        {
            float m = roster[i].getMarks();
            totalMarks += m;

            Grade g(m);
            totalGPA += g.getGPA();

            if (m > topStudent.getMarks())  
            {
                topStudent  = roster[i];
            }
            if (m < weakStudent.getMarks()) 
            {
                weakStudent = roster[i];
            }
            if (m >= 40) 
            {
                passCount++; 
            }
            else 
            {
                failCount++;
            }

            if (roster[i].getAttendance().getStatus() == "SHORT")
            {
                shortAttendance++;
            }
            if (roster[i].getFee().getStatus() == "PENDING")
            {
                feePending++;
            }
        }

        cout << "\n========== CLASS REPORT ==========\n";
        cout << "TOTAL STUDENTS    : " << studentCount << endl;
        cout << "AVERAGE MARKS     : " << totalMarks / studentCount << endl;
        cout << "AVERAGE GPA       : " << totalGPA   / studentCount << endl;
        cout << "TOP PERFORMER     : " << topStudent.getName() << " (" << topStudent.getMarks() << ")\n";
        cout << "NEEDS IMPROVEMENT : " << weakStudent.getName() << " (" << weakStudent.getMarks() << ")\n";
        cout << "PASSED            : " << passCount  << " STUDENTS\n";
        cout << "FAILED            : " << failCount  << " STUDENTS\n";
        cout << "SHORT ATTENDANCE  : " << shortAttendance << " STUDENTS\n";
        cout << "FEE PENDING       : " << feePending << " STUDENTS\n";
        cout << "==================================\n";
    }

    void gradeDistribution() 
    {
        Student roster[100];
        int studentCount = manager.getStudents(roster);
        int aCount=0, bCount=0, cCount=0, fCount=0;

        for (int i = 0; i < studentCount; i++) 
        {
            Grade g(roster[i].getMarks());
            string letter = g.getLetterGrade();
            if (letter == "A") 
            {
                aCount++;
            }
            else if (letter == "B") 
            {
                bCount++;
            }
            else if (letter == "C") 
            {
                cCount++;
            }
            else 
            {
                fCount++;
            }
        }

        cout << "\n===== GRADE DISTRIBUTION =====\n";
        cout << "A (80-100) : " << aCount << " STUDENTS\n";
        cout << "B (60-79)  : " << bCount << " STUDENTS\n";
        cout << "C (40-59)  : " << cCount << " STUDENTS\n";
        cout << "F (0-39)   : " << fCount << " STUDENTS\n";
        cout << "==============================\n";
    }

    void sortedByMarks() 
    {
        Student roster[100];
        int studentCount = manager.getStudents(roster);

        if (studentCount == 0) 
        {
            cout << "NO STUDENTS TO RANK YET.\n";
            return;
        }

        for (int i = 0; i < studentCount - 1; i++)
        {
            for (int j = 0; j < studentCount - i - 1; j++)
            {
                if (roster[j].getMarks() < roster[j+1].getMarks())
                {
                    swap(roster[j], roster[j+1]);
                }
            }
        }

        cout << "\nRANK\tID\tNAME\tMARKS\tGRADE\tSTATUS\tATTENDANCE\tATT.STATUS\tFEE\n";
        cout << "--------------------------------------------------------------------------\n";
        for (int i = 0; i < studentCount; i++) 
        {
            cout << i + 1 << "\t";
            roster[i].display();
        }
    }

    void attendanceReport() 
    {
        Student roster[100];
        int studentCount = manager.getStudents(roster);

        if (studentCount == 0) 
        {
            cout << "NO DATA AVAILABLE.\n";
            return;
        }

        cout << "\n===== ATTENDANCE REPORT =====\n";
        cout << "ID\tNAME\t\tATTENDANCE\tSTATUS\n";
        cout << "--------------------------------------------\n";
        for (int i = 0; i < studentCount; i++) 
        {
            Attendance a = roster[i].getAttendance();
            cout << roster[i].getId() << "\t" << roster[i].getName() << "\t\t" << a.getPercentage() << "%\t\t" << a.getStatus() << endl;
        }
        cout << "=============================\n";
    }

    void feeReport() 
    {
        Student roster[100];
        int studentCount = manager.getStudents(roster);

        if (studentCount == 0) 
        {
            cout << "NO DATA AVAILABLE.\n";
            return;
        }

        cout << "\n===== FEE REPORT =====\n";
        cout << "ID\tNAME\t\tTOTAL\tPAID\tPENDING\tSTATUS\n";
        cout << "--------------------------------------------\n";
        for (int i = 0; i < studentCount; i++) 
        {
            Fee f = roster[i].getFee();
            cout << roster[i].getId() << "\t" << roster[i].getName() << "\t\t" << f.getTotalFee() << "\t" << f.getPaidAmount() << "\t" << f.getPendingAmount() << "\t" << f.getStatus() << endl;
        }
        cout << "======================\n";
    }
};

#endif
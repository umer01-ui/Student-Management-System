#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QStackedWidget>
#include <QListWidget>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QVector>
#include "student.h"
#include "reports.h"
#include "chartwidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:

    DataManager  manager;
    Report      *report;
    QVector<Student> students;
    

    QListWidget     *navList;
    QStackedWidget  *stack;
    

    QWidget *buildStudentsPage();
    QWidget *buildReportPage();
    QWidget *buildAttendancePage();
    QWidget *buildFeePage();
    QWidget *buildRankingsPage();
    QWidget *buildLogsPage();

    QTableWidget *studentsTable;
    QLineEdit    *searchBox;
    

    QLabel *rTotal, *rAvgMarks, *rAvgGPA, *rPassRate, *rShortAtt, *rFeePending;
    BarChartWidget *gradeBarChart;
    PieChartWidget *passPie, *attPie, *feePie;

    QTableWidget *attTable;
    

    QTableWidget *feeTable;

    QTableWidget *rankTable;
    
  
    QTextEdit *logView;
    
    
    void    loadStudents();
    void    refreshAll();
    void    refreshStudentsTable(const QString &filter = "");
    void    refreshReportPage();
    void    refreshAttendancePage();
    void    refreshFeePage();
    void    refreshRankingsPage();
    void    refreshLogsPage();
    QLabel *makeMetricCard(const QString &label, QWidget *parent);
    void    styleTable(QTableWidget *t);

private slots:
    void onNavChanged(int row);
    void onSearch(const QString &text);
    void onAddStudent();
    void onEditStudent();
    void onDeleteStudent();
    void onEditStudentById(int sid);
    void onDeleteStudentById(int sid);
};

#endif
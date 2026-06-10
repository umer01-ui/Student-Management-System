#ifndef STUDENTDIALOG_H
#define STUDENTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>
#include "student.h"

class StudentDialog : public QDialog
{
    Q_OBJECT
public:
    explicit StudentDialog(QWidget *parent = nullptr, Student *existing = nullptr);
    Student getStudent() const;

private:
    QSpinBox        *idSpin;
    QLineEdit       *nameEdit;
    QDoubleSpinBox  *marksSpin;
    QSpinBox        *totalSpin;
    QSpinBox        *attendedSpin;
    QDoubleSpinBox  *totalFeeSpin;
    QDoubleSpinBox  *paidSpin;
    QLabel          *errorLabel;
    QPushButton     *saveBtn;
    bool             editMode;
    void setupUI();

private slots:
    void onSave();
};

#endif
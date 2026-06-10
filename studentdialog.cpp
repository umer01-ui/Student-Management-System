#include "studentdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>

StudentDialog::StudentDialog(QWidget *parent, Student *existing)
    : QDialog(parent), editMode(existing != nullptr)
{
    setWindowTitle(editMode ? "Edit Student" : "Add Student");
    setMinimumWidth(420);
    setupUI();
    if (editMode) {
        idSpin->setValue(existing->getId());
        idSpin->setEnabled(false);
        nameEdit->setText(QString::fromStdString(existing->getName()));
        marksSpin->setValue(existing->getMarks());
        totalSpin->setValue(existing->getAttendance().getTotalClasses());
        attendedSpin->setValue(existing->getAttendance().getAttendedClasses());
        totalFeeSpin->setValue(existing->getFee().getTotalFee());
        paidSpin->setValue(existing->getFee().getPaidAmount());
    }
}

void StudentDialog::setupUI()
{
    auto *root = new QVBoxLayout(this);
    root->setSpacing(14);
    root->setContentsMargins(20, 20, 20, 20);

    auto *infoBox = new QGroupBox("Basic Information");
    auto *infoGrid = new QGridLayout(infoBox);
    infoGrid->setSpacing(8);
    infoGrid->addWidget(new QLabel("Student ID:"), 0, 0);
    idSpin = new QSpinBox;
    idSpin->setRange(1, 99999);
    idSpin->setFixedHeight(32);
    infoGrid->addWidget(idSpin, 0, 1);

    infoGrid->addWidget(new QLabel("Full Name:"), 1, 0);
    nameEdit = new QLineEdit;
    nameEdit->setFixedHeight(32);
    nameEdit->setPlaceholderText("e.g. Ali Hassan");
    infoGrid->addWidget(nameEdit, 1, 1);

    infoGrid->addWidget(new QLabel("Marks (0–100):"), 2, 0);
    marksSpin = new QDoubleSpinBox;
    marksSpin->setRange(0, 100);
    marksSpin->setDecimals(2);
    marksSpin->setFixedHeight(32);
    infoGrid->addWidget(marksSpin, 2, 1);
    root->addWidget(infoBox);

    auto *attBox = new QGroupBox("Attendance");
    auto *attGrid = new QGridLayout(attBox);
    attGrid->setSpacing(8);
    attGrid->addWidget(new QLabel("Total Classes:"), 0, 0);
    totalSpin = new QSpinBox;
    totalSpin->setRange(1, 9999);
    totalSpin->setFixedHeight(32);
    attGrid->addWidget(totalSpin, 0, 1);

    attGrid->addWidget(new QLabel("Classes Attended:"), 1, 0);
    attendedSpin = new QSpinBox;
    attendedSpin->setRange(0, 9999);
    attendedSpin->setFixedHeight(32);
    attGrid->addWidget(attendedSpin, 1, 1);
    root->addWidget(attBox);

    auto *feeBox = new QGroupBox("Fee");
    auto *feeGrid = new QGridLayout(feeBox);
    feeGrid->setSpacing(8);
    feeGrid->addWidget(new QLabel("Total Fee (PKR):"), 0, 0);
    totalFeeSpin = new QDoubleSpinBox;
    totalFeeSpin->setRange(0, 9999999);
    totalFeeSpin->setDecimals(0);
    totalFeeSpin->setFixedHeight(32);
    feeGrid->addWidget(totalFeeSpin, 0, 1);

    feeGrid->addWidget(new QLabel("Paid Amount (PKR):"), 1, 0);
    paidSpin = new QDoubleSpinBox;
    paidSpin->setRange(0, 9999999);
    paidSpin->setDecimals(0);
    paidSpin->setFixedHeight(32);
    feeGrid->addWidget(paidSpin, 1, 1);
    root->addWidget(feeBox);

    errorLabel = new QLabel;
    errorLabel->setStyleSheet("color: #A32D2D; font-size: 12px;");
    root->addWidget(errorLabel);

    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    saveBtn = new QPushButton(editMode ? "Save Changes" : "Add Student");
    saveBtn->setFixedHeight(36);
    saveBtn->setStyleSheet(
        "QPushButton { background:#534AB7; color:white; border:none; "
        "border-radius:6px; padding:0 20px; font-weight:bold; }"
        "QPushButton:hover { background:#3C3489; }"
        "QPushButton:pressed { background:#26215C; }"
        );
    auto *cancelBtn = new QPushButton("Cancel");
    cancelBtn->setFixedHeight(36);
    connect(saveBtn,   &QPushButton::clicked, this, &StudentDialog::onSave);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnRow->addWidget(cancelBtn);
    btnRow->addWidget(saveBtn);
    root->addLayout(btnRow);

    QString darkStyle = "QLineEdit, QSpinBox, QDoubleSpinBox { "
                        "color: #FFFFFF !important; "
                        "background-color: #121212 !important; "
                        "border: 2px solid #534AB7; "
                        "border-radius: 6px; "
                        "padding: 4px; "
                        "font-size: 14px; "
                        "selection-background-color: #534AB7; "
                        "}";
    this->setStyleSheet(darkStyle);
}

void StudentDialog::onSave()
{
    errorLabel->clear();
    int    id       = idSpin->value();
    QString name    = nameEdit->text().trimmed();
    float  marks    = (float)marksSpin->value();
    int    total    = totalSpin->value();
    int    attended = attendedSpin->value();
    float  tFee     = (float)totalFeeSpin->value();
    float  paid     = (float)paidSpin->value();

    if (!Validator::isValidName(name.toStdString()))
    { errorLabel->setText("Name must be at least 2 characters."); return; }
    if (!Validator::isValidMarks(marks))
    { errorLabel->setText("Marks must be between 0 and 100."); return; }
    if (!Validator::isValidAttendance(attended, total))
    { errorLabel->setText("Attended cannot exceed total classes."); return; }
    if (!Validator::isValidFee(tFee) || !Validator::isValidFee(paid))
    { errorLabel->setText("Invalid fee values."); return; }
    if (paid > tFee)
    { errorLabel->setText("Paid amount cannot exceed total fee."); return; }

    accept();
}

Student StudentDialog::getStudent() const
{
    return Student(
        idSpin->value(),
        nameEdit->text().trimmed().toStdString(),
        (float)marksSpin->value(),
        Attendance(totalSpin->value(), attendedSpin->value()),
        Fee((float)totalFeeSpin->value(), (float)paidSpin->value())
        );
}
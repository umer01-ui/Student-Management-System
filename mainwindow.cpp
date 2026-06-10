#include "mainwindow.h"
#include "studentdialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QSplitter>
#include <QFrame>
#include <QScrollArea>
#include <QFont>
#include <algorithm>

static QWidget *makeCard(QWidget *parent = nullptr)
{
    auto *w = new QFrame(parent);
    w->setObjectName("card");
    w->setStyleSheet(
        "#card { background:white; border:1px solid #E0E0EE; border-radius:10px; }"
        );
    return w;
}

static QWidget *makeBadge(const QString &text, const QString &bg, const QString &fg)
{
    auto *container = new QWidget();
    auto *layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->setAlignment(Qt::AlignCenter);

    auto *l = new QLabel(text);
    l->setAlignment(Qt::AlignCenter);
    l->setFixedHeight(22);
    l->setStyleSheet(
        QString("background:%1; color:%2; border-radius:11px; "
                "padding:0 10px; font-size:11px; font-weight:bold;")
            .arg(bg, fg)
        );

    layout->addWidget(l);
    container->setLayout(layout);
    return container;
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    report = new Report(manager);

    setStyleSheet(
        "QMainWindow { background:#F5F5FA; }"
        "QListWidget { background:#FFFFFF; border-right:1px solid #E0E0EE; "
        "              border-radius:0; outline:none; font-size:13px; }"
        "QListWidget::item { padding:11px 18px; color:#555; border-radius:0; }"
        "QListWidget::item:selected { background:#EEEDfe; color:#534AB7; "
        "                              font-weight:bold; "
        "                              border-left:3px solid #534AB7; }"
        "QListWidget::item:hover { background:#F5F5FA; }"
        "QGroupBox { font-weight:bold; font-size:12px; color:#666; "
        "            border:1px solid #E0E0EE; border-radius:8px; margin-top:8px; "
        "            padding:12px 8px 8px; }"
        "QGroupBox::title { subcontrol-origin:margin; left:12px; top:2px; "
        "                    padding:0 4px; background:#F5F5FA; }"
        "QTableWidget { background-color: #FFFFFF; border:none; gridline-color:#EEEEF5; "
        "                font-size:13px; outline:none; color: #333333; }"
        "QTableWidget::item { color: #333333; }"
        "QTableWidget::item:selected { background-color: #534AB7; color: #FFFFFF; }"
        "QHeaderView::section { background:#F8F8FC; color:#888; font-size:11px; "
        "                       font-weight:bold; padding:7px 10px; "
        "                       border:none; border-bottom:1px solid #E0E0EE; }"
        "QScrollBar:vertical { width:8px; background:transparent; }"
        "QScrollBar::handle:vertical { background:#DDDDE8; border-radius:4px; }"
        "QLineEdit { border:1px solid #DDDDE8; border-radius:6px; padding:6px 10px; "
        "            font-size:13px; background:white; }"
        "QLineEdit:focus { border-color:#534AB7; }"
        "QPushButton { border:1px solid #DDDDE8; border-radius:6px; "
        "              padding:6px 16px; font-size:13px; background:white; }"
        "QPushButton:hover { background:#F0F0FA; }"
        );

    auto *central = new QWidget;
    setCentralWidget(central);
    auto *mainRow = new QHBoxLayout(central);
    mainRow->setContentsMargins(0, 0, 0, 0);
    mainRow->setSpacing(0);

    auto *sidebar = new QWidget;
    sidebar->setFixedWidth(210);
    sidebar->setStyleSheet("background:white; border-right:1px solid #E0E0EE;");
    auto *sideV = new QVBoxLayout(sidebar);
    sideV->setContentsMargins(0, 0, 0, 0);
    sideV->setSpacing(0);

    auto *logoLabel = new QLabel(" AIR UNIVERSITY");
    logoLabel->setFixedHeight(52);
    logoLabel->setStyleSheet("font-size:17px; font-weight:bold; color:#534AB7; "
                             "border-bottom:1px solid #E0E0EE; padding-left:16px;");
    sideV->addWidget(logoLabel);

    navList = new QListWidget;
    navList->setFrameShape(QFrame::NoFrame);
    navList->addItem("  All Students");
    navList->addItem("  Class Report");
    navList->addItem("  Attendance");
    navList->addItem("  Fees");
    navList->addItem("  Rankings");
    navList->addItem("  System Logs");
    navList->setCurrentRow(0);
    sideV->addWidget(navList);
    mainRow->addWidget(sidebar);

    stack = new QStackedWidget;
    stack->setContentsMargins(0, 0, 0, 0);
    stack->addWidget(buildStudentsPage());
    stack->addWidget(buildReportPage());
    stack->addWidget(buildAttendancePage());
    stack->addWidget(buildFeePage());
    stack->addWidget(buildRankingsPage());
    stack->addWidget(buildLogsPage());
    mainRow->addWidget(stack);

    connect(navList, &QListWidget::currentRowChanged, this, &MainWindow::onNavChanged);
    loadStudents();
    refreshAll();
}

QWidget *MainWindow::buildStudentsPage()
{
    auto *page = new QWidget;
    auto *v    = new QVBoxLayout(page);
    v->setContentsMargins(24, 20, 24, 20);
    v->setSpacing(14);

    auto *titleRow = new QHBoxLayout;
    auto *title = new QLabel("All Students");
    title->setStyleSheet("font-size:20px; font-weight:bold; color:#1E1E28;");
    titleRow->addWidget(title);
    titleRow->addStretch();

    searchBox = new QLineEdit;
    searchBox->setPlaceholderText("Search name or ID...");
    searchBox->setFixedWidth(220);
    connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::onSearch);
    titleRow->addWidget(searchBox);

    auto *addBtn = new QPushButton("+ Add Student");
    addBtn->setStyleSheet(
        "QPushButton { background:#534AB7; color:white; border:none; "
        "border-radius:6px; padding:7px 16px; font-weight:bold; }"
        "QPushButton:hover { background:#3C3489; }"
        );
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddStudent);
    titleRow->addWidget(addBtn);
    v->addLayout(titleRow);

    studentsTable = new QTableWidget;
    styleTable(studentsTable);
    studentsTable->setColumnCount(9);
    studentsTable->setHorizontalHeaderLabels(
        {"ID","Name","Marks","Grade","Status","Attendance","Att. Status","Fee Status","Actions"});
    studentsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    studentsTable->setColumnWidth(0, 60);
    studentsTable->setColumnWidth(2, 65);
    studentsTable->setColumnWidth(3, 65);
    studentsTable->setColumnWidth(4, 70);
    studentsTable->setColumnWidth(5, 90);
    studentsTable->setColumnWidth(6, 95);
    studentsTable->setColumnWidth(7, 95);
    studentsTable->setColumnWidth(8, 120);
    v->addWidget(studentsTable);

    return page;
}

QWidget *MainWindow::buildReportPage()
{
    auto *page = new QWidget;
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    auto *inner = new QWidget;
    auto *v     = new QVBoxLayout(inner);
    v->setContentsMargins(24, 20, 24, 20);
    v->setSpacing(16);

    auto *title = new QLabel("Class Report");
    title->setStyleSheet("font-size:20px; font-weight:bold; color:#1E1E28;");
    v->addWidget(title);

    auto *metricsRow = new QHBoxLayout;
    metricsRow->setSpacing(10);
    auto addMetric = [&](QLabel *&lbl, const QString &label, const QString &color) {
        auto *card = makeCard();
        auto *cv   = new QVBoxLayout(card);
        cv->setContentsMargins(14, 12, 14, 12);
        auto *lbL = new QLabel(label);
        lbL->setStyleSheet("font-size:11px; color:#888;");
        cv->addWidget(lbL);
        lbl = new QLabel("0");
        lbl->setStyleSheet(QString("font-size:24px; font-weight:bold; color:%1;").arg(color));
        cv->addWidget(lbl);
        metricsRow->addWidget(card);
    };

    addMetric(rTotal,      "Total Students",  "#534AB7");
    addMetric(rAvgMarks,   "Avg Marks",       "#0F6E56");
    addMetric(rAvgGPA,     "Avg GPA",         "#534AB7");
    addMetric(rPassRate,   "Pass Rate",       "#0F6E56");
    addMetric(rShortAtt,   "Short Att.",      "#854F0B");
    addMetric(rFeePending, "Fee Pending",     "#A32D2D");
    v->addLayout(metricsRow);

    auto *chartsRow1 = new QHBoxLayout;
    chartsRow1->setSpacing(12);
    auto *gradeCard = makeCard();
    auto *gcv = new QVBoxLayout(gradeCard);
    gradeBarChart = new BarChartWidget;
    gradeBarChart->setMinimumHeight(220);
    gcv->addWidget(gradeBarChart);
    chartsRow1->addWidget(gradeCard, 2);

    auto *ppCard = makeCard();
    auto *ppv = new QVBoxLayout(ppCard);
    passPie = new PieChartWidget;
    passPie->setMinimumHeight(220);
    ppv->addWidget(passPie);
    chartsRow1->addWidget(ppCard, 1);
    v->addLayout(chartsRow1);

    auto *chartsRow2 = new QHBoxLayout;
    chartsRow2->setSpacing(12);
    auto *apCard = makeCard();
    auto *apv = new QVBoxLayout(apCard);
    attPie = new PieChartWidget;
    attPie->setMinimumHeight(200);
    apv->addWidget(attPie);
    chartsRow2->addWidget(apCard);

    auto *fpCard = makeCard();
    auto *fpv = new QVBoxLayout(fpCard);
    feePie = new PieChartWidget;
    feePie->setMinimumHeight(200);
    fpv->addWidget(feePie);
    chartsRow2->addWidget(fpCard);
    v->addLayout(chartsRow2);

    v->addStretch();
    scroll->setWidget(inner);
    auto *pageLayout = new QVBoxLayout(page);
    pageLayout->setContentsMargins(0,0,0,0);
    pageLayout->addWidget(scroll);

    return page;
}

QWidget *MainWindow::buildAttendancePage()
{
    auto *page = new QWidget;
    auto *v    = new QVBoxLayout(page);
    v->setContentsMargins(24, 20, 24, 20);
    v->setSpacing(14);

    auto *title = new QLabel("Attendance Report");
    title->setStyleSheet("font-size:20px; font-weight:bold; color:#1E1E28;");
    v->addWidget(title);

    attTable = new QTableWidget;
    styleTable(attTable);
    attTable->setColumnCount(5);
    attTable->setHorizontalHeaderLabels({"ID","Name","Attended / Total","Percentage","Status"});
    attTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    attTable->setColumnWidth(2, 110);
    attTable->setColumnWidth(3, 90);
    attTable->setColumnWidth(4, 90);
    v->addWidget(attTable);

    return page;
}

QWidget *MainWindow::buildFeePage()
{
    auto *page = new QWidget;
    auto *v    = new QVBoxLayout(page);
    v->setContentsMargins(24, 20, 24, 20);
    v->setSpacing(14);

    auto *title = new QLabel("Fee Report");
    title->setStyleSheet("font-size:20px; font-weight:bold; color:#1E1E28;");
    v->addWidget(title);

    feeTable = new QTableWidget;
    styleTable(feeTable);
    feeTable->setColumnCount(6);
    feeTable->setHorizontalHeaderLabels({"ID","Name","Total Fee","Paid","Pending","Status"});
    feeTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    v->addWidget(feeTable);

    return page;
}

QWidget *MainWindow::buildRankingsPage()
{
    auto *page = new QWidget;
    auto *v    = new QVBoxLayout(page);
    v->setContentsMargins(24, 20, 24, 20);
    v->setSpacing(14);

    auto *title = new QLabel("Student Rankings");
    title->setStyleSheet("font-size:20px; font-weight:bold; color:#1E1E28;");
    v->addWidget(title);

    rankTable = new QTableWidget;
    styleTable(rankTable);
    rankTable->setColumnCount(6);
    rankTable->setHorizontalHeaderLabels({"Rank","ID","Name","Marks","Grade","GPA"});
    rankTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    v->addWidget(rankTable);

    return page;
}

QWidget *MainWindow::buildLogsPage()
{
    auto *page = new QWidget;
    auto *v    = new QVBoxLayout(page);
    v->setContentsMargins(24, 20, 24, 20);
    v->setSpacing(14);

    auto *title = new QLabel("System Logs");
    title->setStyleSheet("font-size:20px; font-weight:bold; color:#1E1E28;");
    v->addWidget(title);

    logView = new QTextEdit;
    logView->setReadOnly(true);
    logView->setStyleSheet(
        "QTextEdit { background:#1E1E2E; color:#A0E0B0; font-family:Consolas,monospace; "
        "font-size:12px; border-radius:8px; padding:12px; border:none; }"
        );
    v->addWidget(logView);

    return page;
}

void MainWindow::loadStudents()
{
    Student arr[100];
    int n = manager.loadStudents(arr);
    students.clear();
    for (int i = 0; i < n; i++) students.append(arr[i]);
}

void MainWindow::refreshAll()
{
    refreshStudentsTable(searchBox ? searchBox->text() : "");
    refreshReportPage();
    refreshAttendancePage();
    refreshFeePage();
    refreshRankingsPage();
    refreshLogsPage();
}

void MainWindow::styleTable(QTableWidget *t)
{
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setAlternatingRowColors(true);
    t->verticalHeader()->setVisible(false);
    t->horizontalHeader()->setHighlightSections(false);
    t->setShowGrid(false);
    t->setFocusPolicy(Qt::NoFocus);
    t->verticalHeader()->setDefaultSectionSize(42);
}

void MainWindow::refreshStudentsTable(const QString &filter)
{
    studentsTable->setRowCount(0);
    for (auto &s : students) {
        QString name = QString::fromStdString(s.getName());
        QString id   = QString::number(s.getId());

        if (!filter.isEmpty() &&
            !name.contains(filter, Qt::CaseInsensitive) &&
            !id.contains(filter))
            continue;

        int row = studentsTable->rowCount();
        studentsTable->insertRow(row);

        Grade g(s.getMarks());
        QString grade  = QString::fromStdString(g.getLetterGrade());
        QString status = QString::fromStdString(g.getStatus());

        float   attPct = s.getAttendance().getPercentage();
        QString attSt  = QString::fromStdString(s.getAttendance().getStatus());
        QString feeSt  = QString::fromStdString(s.getFee().getStatus());

        auto cell = [&](int col, const QString &text, Qt::Alignment align = Qt::AlignCenter) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(align | Qt::AlignVCenter);
            studentsTable->setItem(row, col, item);
        };

        cell(0, id);
        cell(1, name, Qt::AlignLeft);
        cell(2, QString::number(s.getMarks(), 'f', 1));

        QString gbg = grade=="A"?"#EEEDFE":grade=="B"?"#E6F1FB":grade=="C"?"#FAEEDA":"#FCEBEB";
        QString gfg = grade=="A"?"#3C3489":grade=="B"?"#185FA5":grade=="C"?"#854F0B":"#A32D2D";
        studentsTable->setCellWidget(row, 3, makeBadge(grade, gbg, gfg));

        studentsTable->setCellWidget(row, 4, makeBadge(status,
                                                       status=="PASS"?"#EAF3DE":"#FCEBEB",
                                                       status=="PASS"?"#3B6D11":"#A32D2D"));

        cell(5, QString::number(attPct,'f',1) + "%");
        studentsTable->setCellWidget(row, 6, makeBadge(attSt,
                                                       attSt=="REGULAR"?"#E1F5EE":"#FAEEDA",
                                                       attSt=="REGULAR"?"#0F6E56":"#854F0B"));

        studentsTable->setCellWidget(row, 7, makeBadge(feeSt,
                                                       feeSt=="CLEARED"?"#EAF3DE":"#FCEBEB",
                                                       feeSt=="CLEARED"?"#3B6D11":"#A32D2D"));

        auto *actWidget = new QWidget;
        auto *actRow    = new QHBoxLayout(actWidget);
        actRow->setContentsMargins(4, 2, 4, 2);
        actRow->setSpacing(6);
        actRow->setAlignment(Qt::AlignCenter);
        int sid = s.getId();

        auto *editBtn = new QPushButton("Edit");
        editBtn->setFixedHeight(26);
        editBtn->setStyleSheet("font-size:11px; padding:0 10px; color:#333333; background:white;");
        connect(editBtn, &QPushButton::clicked, [this, sid]() {
            onEditStudentById(sid);
        });

        auto *delBtn = new QPushButton("Delete");
        delBtn->setFixedHeight(26);
        delBtn->setStyleSheet(
            "QPushButton{font-size:11px;padding:0 10px;color:#A32D2D;"
            "border-color:#F7C1C1; background:white;}"
            "QPushButton:hover{background:#FCEBEB;}"
            );
        connect(delBtn, &QPushButton::clicked, [this, sid]() {
            onDeleteStudentById(sid);
        });

        actRow->addWidget(editBtn);
        actRow->addWidget(delBtn);
        studentsTable->setCellWidget(row, 8, actWidget);
    }
}

void MainWindow::refreshReportPage()
{
    if (students.isEmpty()) {
        rTotal->setText("0"); rAvgMarks->setText("0"); rAvgGPA->setText("0");
        rPassRate->setText("0%"); rShortAtt->setText("0"); rFeePending->setText("0");
        return;
    }

    int n = students.size();
    float totalM = 0, totalGPA = 0;
    int pass=0, shortAtt=0, feePend=0;
    int aCount=0,bCount=0,cCount=0,fCount=0;

    for (auto &s : students) {
        float m = s.getMarks();
        totalM  += m;
        Grade g(m);
        totalGPA += g.getGPA();
        if (m >= 40) pass++; else fCount++;
        if (m >= 80) aCount++; else if (m>=60) bCount++; else if (m>=40) cCount++;
        if (s.getAttendance().getStatus()=="SHORT") shortAtt++;
        if (s.getFee().getStatus()=="PENDING") feePend++;
    }

    rTotal->setText(QString::number(n));
    rAvgMarks->setText(QString::number(totalM/n, 'f', 1));
    rAvgGPA->setText(QString::number(totalGPA/n, 'f', 2));
    rPassRate->setText(QString::number((int)(pass*100.0/n)) + "%");
    rShortAtt->setText(QString::number(shortAtt));
    rFeePending->setText(QString::number(feePend));

    gradeBarChart->setData({
                            {"A", (double)aCount, QColor(0xAF,0xA9,0xEC)},
                            {"B", (double)bCount, QColor(0x85,0xB7,0xEB)},
                            {"C", (double)cCount, QColor(0xFA,0xC7,0x75)},
                            {"F", (double)fCount, QColor(0xF0,0x95,0x95)},
                            }, "Grade Distribution");

    passPie->setData({
                      {"Pass", (double)pass,   QColor(0x97,0xC4,0x59)},
                      {"Fail", (double)(n-pass), QColor(0xF0,0x95,0x95)},
                      }, "Pass / Fail");

    attPie->setData({
                     {"Regular", (double)(n-shortAtt), QColor(0x5D,0xCA,0xA5)},
                     {"Short",   (double)shortAtt,     QColor(0xEF,0x9F,0x27)},
                     }, "Attendance Status");

    feePie->setData({
                     {"Cleared", (double)(n-feePend), QColor(0x97,0xC4,0x59)},
                     {"Pending", (double)feePend,     QColor(0xE2,0x4B,0x4A)},
                     }, "Fee Status");
}

void MainWindow::refreshAttendancePage()
{
    attTable->setRowCount(0);
    for (auto &s : students) {
        int row = attTable->rowCount();
        attTable->insertRow(row);
        Attendance a = s.getAttendance();
        float pct    = a.getPercentage();
        QString st   = QString::fromStdString(a.getStatus());

        auto cell = [&](int col, const QString &text) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);
            attTable->setItem(row, col, item);
        };

        cell(0, QString::number(s.getId()));
        auto *ni = new QTableWidgetItem(QString::fromStdString(s.getName()));
        ni->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        attTable->setItem(row, 1, ni);

        cell(2, QString("%1 / %2").arg(a.getAttendedClasses()).arg(a.getTotalClasses()));
        cell(3, QString::number(pct, 'f', 1) + "%");
        attTable->setCellWidget(row, 4, makeBadge(st,
                                                  st=="REGULAR"?"#E1F5EE":"#FAEEDA",
                                                  st=="REGULAR"?"#0F6E56":"#854F0B"));
    }
}

void MainWindow::refreshFeePage()
{
    feeTable->setRowCount(0);
    for (auto &s : students) {
        int row = feeTable->rowCount();
        feeTable->insertRow(row);
        Fee f = s.getFee();
        QString st = QString::fromStdString(f.getStatus());

        auto cell = [&](int col, const QString &text) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);
            feeTable->setItem(row, col, item);
        };

        cell(0, QString::number(s.getId()));
        auto *ni = new QTableWidgetItem(QString::fromStdString(s.getName()));
        ni->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        feeTable->setItem(row, 1, ni);

        cell(2, "PKR " + QString::number((int)f.getTotalFee()));
        cell(3, "PKR " + QString::number((int)f.getPaidAmount()));
        cell(4, "PKR " + QString::number((int)f.getPendingAmount()));

        feeTable->setCellWidget(row, 5, makeBadge(st,
                                                  st=="CLEARED"?"#EAF3DE":"#FCEBEB",
                                                  st=="CLEARED"?"#3B6D11":"#A32D2D"));
    }
}

void MainWindow::refreshRankingsPage()
{
    QVector<Student> sorted = students;
    std::sort(sorted.begin(), sorted.end(),
              [](const Student &a, const Student &b){ return a.getMarks() > b.getMarks(); });

    rankTable->setRowCount(0);
    int rank = 1;
    for (auto &s : sorted) {
        int row = rankTable->rowCount();
        rankTable->insertRow(row);
        Grade g(s.getMarks());

        QString medal = rank==1?"🥇 1":rank==2?"🥈 2":rank==3?"🥉 3":QString::number(rank);
        auto cell = [&](int col, const QString &text) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);
            rankTable->setItem(row, col, item);
        };

        cell(0, medal);
        cell(1, QString::number(s.getId()));
        auto *ni = new QTableWidgetItem(QString::fromStdString(s.getName()));
        ni->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        rankTable->setItem(row, 2, ni);

        cell(3, QString::number(s.getMarks(), 'f', 1));
        QString grade = QString::fromStdString(g.getLetterGrade());
        QString gbg = grade=="A"?"#EEEDFE":grade=="B"?"#E6F1FB":grade=="C"?"#FAEEDA":"#FCEBEB";
        QString gfg = grade=="A"?"#3C3489":grade=="B"?"#185FA5":grade=="C"?"#854F0B":"#A32D2D";
        rankTable->setCellWidget(row, 4, makeBadge(grade, gbg, gfg));
        cell(5, QString::number(g.getGPA(), 'f', 1));

        rank++;
    }
}

void MainWindow::refreshLogsPage()
{
    logView->clear();
    std::ifstream file("log.txt");
    if (!file.is_open()) { logView->setPlainText("No logs found."); return; }
    std::string line, all;
    while (std::getline(file, line)) all += line + "\n";
    file.close();
    logView->setPlainText(QString::fromStdString(all));
    logView->moveCursor(QTextCursor::End);
}

void MainWindow::onNavChanged(int row)
{
    stack->setCurrentIndex(row);
    if (row == 1) refreshReportPage();
    if (row == 5) refreshLogsPage();
}

void MainWindow::onSearch(const QString &text)
{
    refreshStudentsTable(text);
}

void MainWindow::onAddStudent()
{
    StudentDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    Student s = dlg.getStudent();

    for (auto &ex : students)
        if (ex.getId() == s.getId()) {
            QMessageBox::warning(this, "Duplicate ID",
                                 "A student with this ID already exists.");
            return;
        }

    manager.addStudent(s);
    loadStudents();
    refreshAll();
}

void MainWindow::onEditStudent()  {}
void MainWindow::onDeleteStudent() {}

void MainWindow::onEditStudentById(int sid)
{
    for (auto &s : students) {
        if (s.getId() == sid) {
            StudentDialog dlg(this, &s);
            if (dlg.exec() != QDialog::Accepted) return;
            manager.updateStudentDirect(dlg.getStudent());
            loadStudents();
            refreshAll();
            return;
        }
    }
}

void MainWindow::onDeleteStudentById(int sid)
{
    if (QMessageBox::question(this, "Confirm Delete",
                              QString("Delete student #%1?").arg(sid),
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        return;

    manager.deleteStudent(sid);
    loadStudents();
    refreshAll();
}
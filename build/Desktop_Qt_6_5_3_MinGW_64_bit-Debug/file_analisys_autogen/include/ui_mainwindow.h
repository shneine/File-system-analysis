/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *Recursive;
    QAction *SaveToFile;
    QWidget *centralwidget;
    QPushButton *BrowsePath;
    QLineEdit *LinePath;
    QPushButton *buttonNewFiles;
    QPushButton *buttonFileCounter;
    QPushButton *buttonDirCountet;
    QPushButton *buttonBigFiles;
    QPushButton *buttonExtensionSort;
    QPushButton *buttonDuplicates;
    QTextEdit *textEditOutput;
    QMenuBar *menubar;
    QMenu *menu;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(803, 619);
        MainWindow->setStyleSheet(QString::fromUtf8(""));
        Recursive = new QAction(MainWindow);
        Recursive->setObjectName("Recursive");
        Recursive->setCheckable(true);
        SaveToFile = new QAction(MainWindow);
        SaveToFile->setObjectName("SaveToFile");
        SaveToFile->setCheckable(true);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        BrowsePath = new QPushButton(centralwidget);
        BrowsePath->setObjectName("BrowsePath");
        BrowsePath->setGeometry(QRect(550, 50, 90, 29));
        LinePath = new QLineEdit(centralwidget);
        LinePath->setObjectName("LinePath");
        LinePath->setGeometry(QRect(20, 50, 521, 28));
        buttonNewFiles = new QPushButton(centralwidget);
        buttonNewFiles->setObjectName("buttonNewFiles");
        buttonNewFiles->setGeometry(QRect(550, 300, 141, 29));
        buttonFileCounter = new QPushButton(centralwidget);
        buttonFileCounter->setObjectName("buttonFileCounter");
        buttonFileCounter->setGeometry(QRect(550, 140, 141, 29));
        buttonDirCountet = new QPushButton(centralwidget);
        buttonDirCountet->setObjectName("buttonDirCountet");
        buttonDirCountet->setGeometry(QRect(550, 180, 141, 29));
        buttonBigFiles = new QPushButton(centralwidget);
        buttonBigFiles->setObjectName("buttonBigFiles");
        buttonBigFiles->setGeometry(QRect(550, 220, 151, 29));
        buttonExtensionSort = new QPushButton(centralwidget);
        buttonExtensionSort->setObjectName("buttonExtensionSort");
        buttonExtensionSort->setGeometry(QRect(550, 260, 231, 29));
        buttonDuplicates = new QPushButton(centralwidget);
        buttonDuplicates->setObjectName("buttonDuplicates");
        buttonDuplicates->setGeometry(QRect(550, 340, 141, 29));
        textEditOutput = new QTextEdit(centralwidget);
        textEditOutput->setObjectName("textEditOutput");
        textEditOutput->setGeometry(QRect(20, 100, 521, 471));
        textEditOutput->setReadOnly(true);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 803, 26));
        menu = new QMenu(menubar);
        menu->setObjectName("menu");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menu->menuAction());
        menu->addAction(Recursive);
        menu->addAction(SaveToFile);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        Recursive->setText(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\272\321\203\321\200\321\201\320\270\320\262\320\275\320\276", nullptr));
        SaveToFile->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214 \320\262 \321\204\320\260\320\271\320\273", nullptr));
        BrowsePath->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\267\320\276\321\200", nullptr));
        buttonNewFiles->setText(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\271\320\273\321\213 \320\275\320\276\320\262\320\265\320\265 \320\264\320\260\321\202\321\213", nullptr));
        buttonFileCounter->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\264\321\201\321\207\320\270\321\202\320\260\321\202\321\214 \321\204\320\260\320\271\320\273\321\213", nullptr));
        buttonDirCountet->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\264\321\201\321\207\320\270\321\202\320\260\321\202\321\214 \320\277\320\260\320\277\320\272\320\270", nullptr));
        buttonBigFiles->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\270\320\261\320\276\320\273\321\214\321\210\320\270\320\265 \321\204\320\260\320\271\320\273\321\213", nullptr));
        buttonExtensionSort->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\200\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214 \320\277\320\276 \321\200\320\260\321\201\321\210\320\270\321\200\320\265\320\275\320\270\321\217\320\274", nullptr));
        buttonDuplicates->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\264\321\203\320\261\320\273\320\270\320\272\320\260\321\202\320\276\320\262", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

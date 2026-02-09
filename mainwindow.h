#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "analyzer.h"
#include "OutputWriter.h"

#include <string>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_LinePath_textChanged(const QString &text);

    void on_Recursive_toggled(bool checked);

    void on_BrowsePath_clicked();

    void on_SaveToFile_toggled(bool checked);

    void on_buttonFileCounter_clicked();

    void on_buttonDirCountet_clicked();

    void on_buttonBigFiles_clicked();

    void on_buttonExtensionSort_clicked();

    void on_buttonNewFiles_clicked();

    void on_buttonDuplicates_clicked();



private:
    Ui::MainWindow *ui;
    Analyzer analyzer;
    std::unique_ptr<OutputWriter> writer;
    QString qpath;
    bool recursive;

    std::string outputFilePath;
    void setupWriters();
};
#endif // MAINWINDOW_H

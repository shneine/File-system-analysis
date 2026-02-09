#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "analyzer.h"
#include "TxtWriter.h"
#include "compositewriter.h"
#include "qtwriter.h"
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QDate>

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    recursive = ui->Recursive->isChecked();

    setupWriters();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_LinePath_textChanged(const QString &text)
{
    qpath = text; //если текст в поле изменен - он обновляется
}

void MainWindow::on_Recursive_toggled(bool checked)
{
    recursive = checked;
}

void MainWindow::on_BrowsePath_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку", "C:/");

    if (!dir.isEmpty())
    {
        ui->LinePath->setText(dir);
        qpath = dir;
    }
    recursive = ui->Recursive->isChecked();
}

void MainWindow::on_buttonFileCounter_clicked()
{
    fs::path path = qpath.toStdWString();

    size_t files = analyzer.fileCounter(path, recursive);

    writer->writeHeader("Подсчет файлов");
    writer->writeLine("Файлов: " + std::to_string(files));
}

void MainWindow::on_buttonDirCountet_clicked()
{
    fs::path path = qpath.toStdWString();

    size_t dirs = analyzer.dirCounter(path, recursive);

    writer->writeHeader("Подсчет папок");
    writer->writeLine("Папок: " + std::to_string(dirs));
}

void MainWindow::on_buttonBigFiles_clicked()
{
    bool ok = false;
    size_t threshold = QInputDialog::getInt(
        this,
        "Порог",
        "Введите пороговое значение (байт):",
        0,
        0,
        INT_MAX,
        1,
        &ok
        );
    if(!ok) return;

    fs::path path = qpath.toStdWString();
    auto files = analyzer.getFilesBiggerThan(path, threshold);
    writer->writeBigFiles(files);
}

void MainWindow::on_buttonExtensionSort_clicked()
{
    fs::path path = qpath.toStdString();
    map<string, Analyzer::ExtensionInfo> extensions = analyzer.sortByExtension(path);
    writer->writeExtensions(extensions);
}

void MainWindow::on_buttonNewFiles_clicked()
{
    bool ok =false;
    QString stringDate = QInputDialog::getText(
        this,
        "Дата",
        "Введите дату (дд.мм.гггг)",
        QLineEdit::Normal,
        QDate::currentDate().toString("dd.MM.yyyy"),
        &ok
        );
    if(!ok) return;
    QDate date = QDate::fromString(stringDate, "dd.MM.yyyy");
    if(!date.isValid())
    {
        QMessageBox::warning(this, "Ошибка", "Неверный формат даты. Пример: 13.12.2025");
        return;
    }
    QDateTime dt(date, QTime(0, 0));
    std::time_t time = dt.toSecsSinceEpoch();
    auto targetDate = std::chrono::system_clock::from_time_t(time);

    fs::path path = qpath.toStdWString();
    auto files = analyzer.getFilesNewerThan(path, targetDate);

    writer->writeNewestFiles(files);
}

void MainWindow::on_buttonDuplicates_clicked()
{
    fs::path path = qpath.toStdWString();
    Analyzer::Duplicates duplicates = analyzer.checkDuplicatedFiles(path, recursive);
    writer->writeDuplicates(duplicates);
}


void MainWindow::on_SaveToFile_toggled(bool checked)
{
    if (checked)
    {
        QFileDialog dialog(this);
        dialog.setWindowTitle("Сохранить как...");
        dialog.setFileMode(QFileDialog::AnyFile);
        dialog.setNameFilter("Text file (*.txt);;All files (*.*)");
        dialog.setAcceptMode(QFileDialog::AcceptSave);
        dialog.selectFile("report.txt");

        dialog.setOption(QFileDialog::DontConfirmOverwrite, true);

        if(dialog.exec() == QFileDialog::Accepted)
        {
            QString fileName = dialog.selectedFiles().first();

            if(fileName.isEmpty())
            {
                ui->SaveToFile->setChecked(false);
                return;
            }
            outputFilePath = fileName.toStdString();
        }
        else
        {
            ui->SaveToFile->setChecked(false);
            return;
        }
    }
    else
    {
        outputFilePath.clear();
    }

    setupWriters();

}
void MainWindow::setupWriters()
{
    auto composite = std::make_unique<CompositeWriter>();

    composite->addWriter(std::make_unique<QtWriter>(ui->textEditOutput));//вывод в окно в форме

    if (ui->SaveToFile->isChecked() && !outputFilePath.empty())//вывод в файл
    {
        composite->addWriter(
            std::make_unique<TxtWriter>(outputFilePath),
            [this]() { return ui->SaveToFile->isChecked(); } );
    }

    //перемещение готового компоновщика в переменную класса
    writer = std::move(composite);

    writer->open();
}


#include "qtwriter.h"
#include <QDateTime>

using namespace std;

QtWriter::QtWriter(QTextEdit* edit): textEdit(edit) {}

void QtWriter::open()
{
    if(textEdit) textEdit->clear();
    isOpen = true;
}
void QtWriter::close()
{
    isOpen = false;
}
void QtWriter::writeLine(const string& line)
{
    if(textEdit) textEdit->append(QString::fromStdString(line));
}
void QtWriter::writeHeader(const string& title)
{
    if (!textEdit) return;
    textEdit->append("--------------------");
    textEdit->append(QString::fromStdString(title));
}

void QtWriter::writeDuplicates(const Analyzer::Duplicates& data)
{
    if (!isOpen || !textEdit) return;

    writeHeader("Дубликаты по имени");

    int count = 0;
    for (const auto& [name, info] : data.byName)
    {
        if(info.fileCount > 1)
        {
            count++;
            textEdit->append(QString("[%1] Имя: %2").arg(count).arg(QString::fromStdString(name)));
            textEdit->append(QString("     Найдено файлов: %1").arg(info.fileCount));

            for(size_t i = 0; i<info.files.size(); i++)
            {
                textEdit->append(QString("    %1. %2 (%3 байт)").arg(i+1).arg(QString::fromStdWString(info.files[i])).arg(info.fileSize[i]));
            }
        }
    }
    if(count == 0) textEdit->append("Дубликатов по имени не найдено");

    writeHeader("Дубликаты по размеру");
    count =0;
    for(const auto& [size, info] : data.bySize)
    {
        if(info.fileCount > 1)
        {
            count++;
            textEdit->append(QString("[%1] Размер: %2 байт").arg(count).arg(size));
            textEdit->append(QString("   Найдено файлов: %1").arg(info.fileCount));

            for(const auto& file : info.files)
            {
                textEdit->append(QString("   - %1").arg(QString::fromStdWString(file)));
            }
        }
    }
    if (count == 0) textEdit->append("Дубликатов по размеру не найдено");
}

void QtWriter::writeExtensions(const map<string, Analyzer::ExtensionInfo>& extensions)
{
    if (!isOpen || !textEdit) return;

    writeHeader("Файлы по расширениям");
    if(extensions.empty())
    {
        textEdit->append("Файлов не найдено");
        return;
    }

    int count = 0;
    for(const auto&[ext, info] : extensions)
    {
        count++;
        string displayExt = ext.empty() ? "[без расширения]" : ext;

        textEdit->append(QString("[%1] Расширение: %2").arg(count).arg(QString::fromStdString(displayExt)));
        textEdit->append(QString("   Количество файлов: %1").arg(info.fileCount));
        textEdit->append(QString("Общий размер: %1 байт").arg(info.totalSize));
    }
}
void QtWriter::writeNewestFiles(const vector<pair<fs::path, chrono::system_clock::time_point>>& files)
{
    if (!textEdit) return;
    writeHeader("Новые файлы");

    if (files.empty()) {
        textEdit->append("Файлов новее указанной даты не найдено.");
        return;
    }

    textEdit->append(QString("Найдено файлов: %1").arg(files.size()));

    for (const auto& [path, time] : files)
    {
        time_t tt = chrono::system_clock::to_time_t(time);
        QDateTime qdt = QDateTime::fromSecsSinceEpoch(tt);

        textEdit->append(QString("- %1 (%2)")
                             .arg(QString::fromStdWString(path.wstring()))
                             .arg(qdt.toString("dd.MM.yyyy hh:mm:ss")));
    }
}

void QtWriter::writeBigFiles(const vector<pair<size_t, fs::path>>& files)
{
    if (!textEdit) return;
    writeHeader("Большие файлы");

    if (files.empty()) {
        textEdit->append("Файлов больше заданного размера не найдено.");
        return;
    }

    textEdit->append(QString("Найдено файлов: %1").arg(files.size()));

    for (const auto& [size, path] : files)
    {
        textEdit->append(QString("- %1 (Размер: %2 байт)")
                             .arg(QString::fromStdWString(path.wstring()))
                             .arg(size));
    }
}


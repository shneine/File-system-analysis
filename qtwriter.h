#ifndef QTWRITER_H
#define QTWRITER_H

#include "OutputWriter.h"
#include <QTextEdit>
#include <QString>

class QtWriter : public OutputWriter
{
private:
    QTextEdit* textEdit;
public:
    QtWriter(QTextEdit* edit);

    void open() override;
    void close() override;

    void writeLine(const std::string& line) override;
     void writeHeader(const std::string& title) override;

    void writeDuplicates(const Analyzer::Duplicates& data) override;

    void writeNewestFiles(const std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>>& files) override;
    void writeBigFiles(const std::vector<std::pair<size_t, fs::path>>& files) override;

    void writeExtensions(const std::map<std::string, Analyzer::ExtensionInfo>& extensions) override;
};

#endif // QTWRITER_H

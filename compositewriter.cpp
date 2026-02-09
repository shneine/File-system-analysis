#include "compositewriter.h"

void CompositeWriter::addWriter(std::unique_ptr<OutputWriter> writer, std::function<bool()> predicate)
{
    if (!predicate) {
        predicate = []() { return true; };
    }
    writers.push_back({std::move(writer), predicate});
}

void CompositeWriter::open()
{
    for (auto& entry : writers) {
        entry.writer->open();
    }
    isOpen = true;
}

void CompositeWriter::close()
{
    for (auto& entry : writers) {
        entry.writer->close();
    }
    isOpen = false;
}


void CompositeWriter::writeHeader(const std::string& title)
{
    for (auto& entry : writers)
    {
        if (entry.shouldWrite()) entry.writer->writeHeader(title);
    }
}

void CompositeWriter::writeLine(const std::string& text)
{
    for (auto& entry : writers)
    {
        if (entry.shouldWrite()) entry.writer->writeLine(text);
    }
}

void CompositeWriter::writeDuplicates(const Analyzer::Duplicates& data)
{
    for (auto& entry : writers)
    {
        if (entry.shouldWrite()) entry.writer->writeDuplicates(data);
    }
}


void CompositeWriter::writeNewestFiles(const std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>>& files)
{
    for (auto& entry : writers)
    {
        if (entry.shouldWrite()) entry.writer->writeNewestFiles(files);
    }
}

void CompositeWriter::writeBigFiles(const std::vector<std::pair<size_t, fs::path>>& files)
{
    for (auto& entry : writers)
    {
        if (entry.shouldWrite()) entry.writer->writeBigFiles(files);
    }
}

void CompositeWriter::writeExtensions(const std::map<std::string, Analyzer::ExtensionInfo>& extensions)
{
    for (auto& entry : writers)
    {
        if (entry.shouldWrite()) entry.writer->writeExtensions(extensions);
    }
}

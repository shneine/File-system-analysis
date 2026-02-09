#pragma once
#include "OutputWriter.h"
#include <vector>
#include <memory>
#include <functional>

class CompositeWriter : public OutputWriter
{
public:
    void addWriter(std::unique_ptr<OutputWriter> writer, std::function<bool()> predicate = nullptr);

    void open() override;
    void close() override;
    void writeHeader(const std::string& title) override;
    void writeLine(const std::string& text) override;
    void writeDuplicates(const Analyzer::Duplicates& data) override;
    void writeNewestFiles(const std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>>& files) override;
    void writeBigFiles(const std::vector<std::pair<size_t, fs::path>>& files) override;
    void writeExtensions(const std::map<std::string, Analyzer::ExtensionInfo>& extensions) override;

private:
    struct WriterEntry {
        std::unique_ptr<OutputWriter> writer;
        std::function<bool()> shouldWrite;
    };
    std::vector<WriterEntry> writers;
};

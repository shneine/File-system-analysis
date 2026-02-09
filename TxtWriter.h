#pragma once
#include <fstream>
#include "OutputWriter.h"

class TxtWriter : public OutputWriter
{
public:
    explicit TxtWriter(const fs::path& filePath);
    ~TxtWriter();

    void open() override;
    void close() override;
    void writeHeader(const std::string& title) override;
    void writeLine(const std::string& text) override;
    void writeDuplicates(const Analyzer::Duplicates& data) override;
    void writeNewestFiles(const std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>>& files) override;
    void writeBigFiles(const std::vector<std::pair<size_t, fs::path>>& files) override;
    void writeExtensions(const std::map<std::string, Analyzer::ExtensionInfo>& extensions) override;

private:
    fs::path path;
    std::ofstream txtFile;
};


#pragma once
#include <string>
#include "analyzer.h"

class OutputWriter
{
public:
	virtual ~OutputWriter() = default;

	virtual void open() = 0;
	virtual void close() = 0;
	virtual void writeHeader(const std::string& title) = 0;
	virtual void writeLine(const std::string& text) = 0;
	virtual void writeDuplicates(const Analyzer::Duplicates& data) = 0;
    virtual void writeNewestFiles(const std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>>& files) = 0;
    virtual void writeBigFiles(const std::vector<std::pair<size_t, fs::path>>& files) = 0;
	virtual void writeExtensions(const std::map<std::string, Analyzer::ExtensionInfo>& extensions) = 0;
protected:
	bool isOpen = false;
};


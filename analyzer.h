#pragma once
#include <filesystem>
#include <chrono>
#include <utility>
#include <map>
#include <string>
namespace fs = std::filesystem;
class Analyzer
{
public:
	struct FileInfo
	{
        std::vector<fs::path> files;
        std::vector<size_t> fileSize;
		size_t fileCount = 0;
	};

	struct Duplicates
	{
        std::map<size_t, FileInfo> bySize;
        std::map<std::string, FileInfo> byName;
	};
	struct ExtensionInfo
	{
        std::vector<fs::path> files;
		size_t totalSize = 0;
		size_t fileCount = 0;
	};
	
	size_t fileCounter(const fs::path& path, bool recursive);
	size_t dirCounter(const fs::path& path, bool recursive);
	size_t dirSize(const fs::path& path, bool recursive);
    std::vector<std::pair<size_t, fs::path>> getFilesBiggerThan(const fs::path& path, size_t threshold);
    std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>>
        getFilesNewerThan(const fs::path& path, std::chrono::system_clock::time_point targetDate);

    std::map<std::string, ExtensionInfo> sortByExtension(const fs::path& path);
	Duplicates checkDuplicatedFiles(fs::path& path, bool recursive);
	
};


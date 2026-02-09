#include "analyzer.h"
#include <filesystem>
#include <chrono>
#include <map>
#include <vector>
using namespace std;
namespace fs = filesystem;

//файлы
size_t Analyzer::fileCounter(const fs::path& path, bool recursive)
{
    error_code ec;

    if (!fs::exists(path, ec) || ec)
    {
        return 0;
    }

    size_t cnt = 0;

    if (recursive)
    {
        for (fs::recursive_directory_iterator it(path, ec), end; it != end; it.increment(ec))
        {
            if (ec)
            {
                ec.clear();
                continue;
            }
            if (it->is_regular_file(ec)) cnt++;
        }
    }
    else
    {
        for (fs::directory_iterator it(path, ec), end; it != end; it.increment(ec))
        {
            if (ec)
            {
                ec.clear();
                continue;
            }

            if (it->is_regular_file(ec)) cnt++;
        }
    }

    return cnt;
}

//папки
size_t Analyzer::dirCounter(const fs::path& path, bool recursive)
{
    error_code ec;

    if (!fs::exists(path, ec) || ec) return 0;

	size_t cnt = 0;

    if (recursive)
    {
        for (fs::recursive_directory_iterator it(path, ec), end;
            it != end; it.increment(ec))
        {
            if (ec)
            {
                ec.clear();
                continue;
            }

            if (it->is_directory(ec)) cnt++;
        }
    }
	else
	{
        for (fs::directory_iterator it(path, ec), end; it!=end; it.increment(ec))
		{
            if (it->is_directory()) cnt++;
		}
	}
	return cnt;
}

//размер
size_t Analyzer::dirSize(const fs::path& path, bool recursive)
{
    error_code ec;

	size_t size = 0;
    if (recursive)
    {
        for (fs::recursive_directory_iterator it(path, ec), end; it != end; it.increment(ec))
        {
            if (ec)
            {
                ec.clear();
                continue;
            }
            if(it->is_regular_file(ec))
            {
                size += it->file_size(ec);
                if(ec) ec.clear();
            }

        }
    }
    else
        for (fs::directory_iterator it(path), end; it != end; it.increment(ec))
        {
            if(ec)
            {
                ec.clear();
                continue;
            }
            if(it->is_regular_file(ec))
            {
                size += it->file_size();
                if(ec) ec.clear();
            }
        }
	return size;
}

//большие файлы
std::vector<std::pair<size_t, fs::path>>
    Analyzer::getFilesBiggerThan(const fs::path& path, size_t threshold)
{
    vector<pair<size_t, fs::path>> result;
    error_code ec;
    if(!fs::exists(path, ec) || !fs::is_directory(path, ec)) return result;

    for(fs::recursive_directory_iterator it(path, ec), end; it != end; it.increment(ec))
    {
        if(ec)
        {
            ec.clear();
            continue;
        }
        if(it->is_regular_file(ec))
        {
            size_t size = it->file_size(ec);
            if(!ec && size > threshold)
            {
                result.push_back({size, it->path()});
            }
        }
    }
    return result;
}

//новые файлы
std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>>
Analyzer::getFilesNewerThan(const fs::path& path, std::chrono::system_clock::time_point targetDate)
{
    std::vector<std::pair<fs::path, std::chrono::system_clock::time_point>> result;
    error_code ec;

    if(!fs::exists(path, ec) || ec) return result;

    for(fs::recursive_directory_iterator it(path, ec), end; it!=end; it.increment(ec))
    {
        if(ec)
        {
            ec.clear();
            continue;
        }
        if(it->is_regular_file(ec))
        {
            auto file_time = fs::last_write_time(*it, ec);

            auto sys_time = chrono::time_point_cast<chrono::system_clock::duration>
                (file_time - fs::file_time_type::clock::now() + chrono::system_clock::now());
            if(sys_time > targetDate)
            {
                result.push_back({it->path(), sys_time});
            }
        }
    }

    return result;
}

//расширения
map<string, Analyzer::ExtensionInfo> Analyzer::sortByExtension(const fs::path& path)
{
    error_code ec;
    string currentExtension; 

    if (!exists(path, ec) || ec) return {};

    map<string, Analyzer::ExtensionInfo> extensions;

    for (fs::recursive_directory_iterator it(path, ec), end; it != end; it.increment(ec))
    {
        if (ec)
        {
            ec.clear();
            continue;
        }
        if(it->is_regular_file(ec)&& !ec)
        {
            size_t fileSize = it->file_size();
            currentExtension = it->path().extension().string();
            if (currentExtension.empty()) currentExtension = "";
            
            extensions[currentExtension].files.push_back(it->path());
            extensions[currentExtension].totalSize += fileSize;
            extensions[currentExtension].fileCount++;

        }
    }
    return extensions;
}

//дубликаты
Analyzer::Duplicates Analyzer::checkDuplicatedFiles(fs::path& path, bool recursive)
{
    Analyzer::Duplicates result;
    error_code ec;

    if (!fs::exists(path, ec) || ec)
    {
        return result;
    }

    if (recursive)
    {
        for (fs::recursive_directory_iterator it(path, ec), end; it != end; it.increment(ec))
        {

            if (ec) { ec.clear(); continue; }

            if (it->is_regular_file())
            {
                string name = it->path().filename().string();
                size_t size = it->file_size(ec);

                if (!ec)
                {
                    result.byName[name].files.push_back(it->path());
                    result.byName[name].fileCount++;
                    result.byName[name].fileSize.push_back(size);

                    result.bySize[size].files.push_back(it->path());
                    result.bySize[size].fileCount++;
                }
            }
        }
    }
    else
    {
        for (fs::directory_iterator it(path, ec), end; it != end; it.increment(ec))
        {
            if (ec) { ec.clear(); continue; }

            if (it->is_regular_file())
            {
                string name = it->path().filename().string();
                size_t size = it->file_size(ec);

                if (!ec)
                {
                    result.byName[name].files.push_back(it->path());
                    result.byName[name].fileCount++;
                    result.byName[name].fileSize.push_back(size);

                    result.bySize[size].files.push_back(it->path());
                    result.bySize[size].fileCount++;
                }
            }
        }
    }
    
    return result;
}


#include "TxtWriter.h"

using namespace std;

#include <iostream>

void TxtWriter::open()
{
   if(isOpen)
    {
        txtFile.close();
    }

    txtFile.open(path, ios::out | ios::app);
    isOpen = txtFile.is_open();

}
void TxtWriter::close()
{
	if (txtFile.is_open())
	{
		txtFile.flush();
		txtFile.close();
	}
	isOpen = false;
}

TxtWriter::TxtWriter(const fs::path& filePath) : path(filePath)
{
}
TxtWriter::~TxtWriter()
{
    close();
}
void TxtWriter::writeHeader(const std::string& title)
{
	if (!isOpen) return;
    if (txtFile.is_open())
    {
        txtFile << "--------------------"<<endl;
        txtFile << title << ": " << endl;
    }
}
void TxtWriter::writeLine(const std::string& text)
{
	if (!isOpen) return;
	if (txtFile.is_open()) txtFile << text << endl;

}
void TxtWriter::writeDuplicates(const Analyzer::Duplicates& data)
{
	if (!isOpen) return;
	writeHeader("Дубликаты по имени");
	int count = 0;
	for (const auto& [name, info] : data.byName)
	{
		if (info.fileCount > 1)
		{
			count++;
			txtFile << "\n[" << count << "] Имя: " << name << endl;
			txtFile << "    Найдено файлов: " << info.fileCount << endl;

			for (size_t i = 0; i < info.files.size(); i++)
			{
				txtFile << "    " << (i + 1) << ". " << info.files[i]
					<< " (" << info.fileSize[i] << " байт)" << endl;
			}
		}
	}
	if (count == 0)
		txtFile << "Дубликатов по имени не найдено." << endl;

	writeHeader("Дубликаты по размеру");
	count = 0;
	for (const auto& [size, info] : data.bySize)
	{
		if (info.fileCount > 1)
		{
			count++;
			txtFile << "\n[" << count << "] Размер: " << size << " байт" << endl;
			txtFile << "    Найдено файлов: " << info.fileCount << endl;

			for (const auto& file : info.files)
			{
                txtFile << "    - " << file.string() << endl;
			}
		}
	}
	if (count == 0)
        txtFile << "Дубликатов по размеру не найдено." << endl;
}
void TxtWriter::writeNewestFiles(const std::vector<std::pair<fs::path, chrono::system_clock::time_point>>& files)
{
    if (!isOpen) return;
    writeHeader("Новые файлы");

    if (files.empty()) {
        txtFile << "Файлов новее указанной даты не найдено." << std::endl;
        return;
    }

    txtFile << "Найдено файлов: "<< files.size() << std::endl;

    for (const auto& [path, time] : files)
    {
        std::time_t tt = std::chrono::system_clock::to_time_t(time);
        std::tm tm = {};
        localtime_s(&tm, &tt);

        txtFile << "- " << path.string()<< " ("
                << std::put_time(&tm, "%d.%m.%Y %H:%M:%S") << ")" << std::endl;
    }
}

void TxtWriter::writeBigFiles(const std::vector<std::pair<size_t, fs::path>>& files)
{
    if (!isOpen) return;
    writeHeader("Большие файлы");

    if (files.empty()) {
        txtFile << "Файлов больше заданного размера не найдено." << std::endl;
        return;
    }

    txtFile << "Найдено файлов: "<< files.size() << std::endl;

    for (const auto& [size, path] : files)
    {
        txtFile << "- " << path.string()
        << " (Размер: "<< size
        << " байт)" << std::endl;
    }
}
void TxtWriter::writeExtensions(const std::map<std::string, Analyzer::ExtensionInfo>& extensions)
{
	if (!isOpen) return;
    writeHeader("Файлы по расширениям");

	if (extensions.empty())
	{
		txtFile << "Файлов не найдено." << endl;
		return;
	}

	int count = 0;
	for (const auto& [ext, info] : extensions)
	{
		count++;
		string displayExt = ext.empty() ? "[без расширения]" : ext;

		txtFile << "\n[" << count << "] Расширение: " << displayExt << endl;
		txtFile << "    Количество файлов: " << info.fileCount << endl;
		txtFile << "    Общий размер: " << info.totalSize << " байт" << endl;

		if (!info.files.empty())
		{
			txtFile << "    Файлы:" << endl;
            for (size_t i = 0; i < info.files.size(); i++)
			{
				txtFile << "      - " << info.files[i].filename() << endl;
			}
        }
	}
}


#pragma once

#include <fstream>
#include <span>
#include <string>
#include <unordered_map>

using CsvData = std::unordered_map<std::string_view, std::string>;

class CsvWriter
{

  public:
    CsvWriter(std::string filename, std::span<const char* const> fields)
        : fields(fields), filename(filename), stream(filename, std::ios::trunc)
    {
        writeHeader();
    }

    ~CsvWriter() { stream.close(); }

    void writeData(CsvData data)
    {
        for (size_t i = 0; i < std::size(fields); ++i)
        {
            stream << data[fields[i]];
            if (i == std::size(fields) - 1)
            {
                stream << '\n';
            }
            else
            {
                stream << '\t';
            }
        }
    }

    explicit operator bool() const noexcept { return static_cast<bool>(stream); }

  private:
    void writeHeader()
    {
        size_t numFields = std::size(fields);
        for (size_t i = 0; i < numFields; ++i)
        {
            stream << fields[i];
            if (i == numFields - 1)
            {
                stream << '\n';
            }
            else
            {
                stream << '\t';
            }
        }
        stream.flush();
    }

    std::span<const char* const> fields;
    std::string filename;
    std::ofstream stream;
};
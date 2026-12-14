#include "CSVParser.h"
#include <fstream>
#include <sstream>

std::vector<std::string> CSVParser::SplitLine(const std::string& line) const
{
    std::vector<std::string> cells;
    std::stringstream stream(line);
    std::string cell;
    while (std::getline(stream, cell, ','))
        cells.push_back(cell);
    return cells;
}

bool CSVParser::Load(const std::filesystem::path& filePath)
{
    _labels.clear();
    _rows.clear();
    std::ifstream file(filePath);
    if (!file.is_open())
        return false;
    std::string line;
    if (!std::getline(file, line))
        return false;
    // 엑셀 "csv utf-8" 저장 시 파일 맨 앞에 붙는 BOM(EF BB BF) 제거
    if (line.starts_with("\xEF\xBB\xBF"))
        line.erase(0, 3);
    _labels = SplitLine(line);
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        _rows.push_back(SplitLine(line));
    }
    return true;
}

const std::vector<std::string>& CSVParser::GetLabels() const
{
    return _labels;
}

const std::vector<std::vector<std::string>>& CSVParser::GetRows() const
{
    return _rows;
}

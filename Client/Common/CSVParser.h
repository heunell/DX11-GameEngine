#pragma once
#include "../Core/GameInfo.h"
#include <filesystem>

class CSVParser
{
public:
	CSVParser()  = default;
	~CSVParser() = default;
	CSVParser(const CSVParser&)              = delete;
	CSVParser(CSVParser&&)		             = delete;
	CSVParser& operator = (const CSVParser&) = delete;
	CSVParser& operator = (CSVParser&&)		 = delete;

private:
	std::vector<std::string>			  _labels; // 1행 (머리글)
	std::vector<std::vector<std::string>> _rows;   // 2행부터 칸 전체

private:
	std::vector<std::string> SplitLine(const std::string& line) const;

public:
	bool Load(const std::filesystem::path& filePath);
	const std::vector<std::string>& GetLabels() const;
	const std::vector<std::vector<std::string>>& GetRows() const;
};


#pragma once
#include "GameInfo.h"

struct LogEntry
{
	eLogLevel Level;
	std::string Message;
};

class Log
{
public:
	Log() = delete;

private:
	static std::vector<LogEntry>  _entries;
	static void Add(eLogLevel level, const std::string& message);

public:
	static void Info(const std::string& message);
	static void Warning(const std::string& message);
	static void Error(const std::string& message);
	static void Fatal(const std::string& message);
	static void Clear();
	static const std::vector<LogEntry>& GetEntries();
};


#include "Log.h"

std::vector<LogEntry> Log::_entries;

void Log::Add(eLogLevel level, const std::string& message)
{
    static const char* prefix[] = { "[Info] ", "[Warning] ", "[Error] ", "[Fatal] " };
    _entries.push_back({ level, message });
    OutputDebugStringA(prefix[(int)level]);
    OutputDebugStringA(message.c_str());
    OutputDebugStringA("\n");
}

void Log::Info(const std::string& message)
{
    Add(eLogLevel::Info, message);
}

void Log::Warning(const std::string& message)
{
    Add(eLogLevel::Warning, message);
}

void Log::Error(const std::string& message)
{
    Add(eLogLevel::Error, message);
}

void Log::Fatal(const std::string& message)
{
    Add(eLogLevel::Fatal, message);
}

void Log::Clear()
{
    _entries.clear();
}

const std::vector<LogEntry>& Log::GetEntries()
{
    return _entries;
}

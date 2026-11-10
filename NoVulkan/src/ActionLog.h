#pragma once
#include <string>
#include <vector>

enum ActionCodes
{
	AC_NA = -1, AC_Erase = 0, AC_Add = 1, AC_Clear = 2, AC_Fill = 3, 
	AC_Conn = 4, AC_Attach = 5, AC_Unattach = 6
};

class ActionLog
{
public:
	ActionLog() {}
	~ActionLog() {}
	
	// Get the entire log vector
	std::vector<std::vector<int>> GetLogs() { return codifiedLogs; }
	// Get log from logs vector
	std::vector<int> GetLog(int i) { return codifiedLogs[i]; }
	// Push a new codified log
	void PushLog(std::vector<int> newLog);

	// Parses and adds a new log
	std::string ParseLog(int logID);

	// Clear log
	void ClearLog() { while (!codifiedLogs.empty()) codifiedLogs.pop_back(); }

private:
	
	std::string ParseErase(std::vector<int> codifiedLog);
	std::string ParseAdd(std::vector<int> codifiedLog);
	std::string ParseClear(std::vector<int> codifiedLog);
	std::string ParseFill(std::vector<int> codifiedLog);
	std::string ParseConnection(std::vector<int> codifiedLog);
	std::string ParseAttach(std::vector<int> codifiedLog);
	std::string ParseUnattach(std::vector<int> codifiedLog);

	std::vector<std::vector<int>> codifiedLogs;
};
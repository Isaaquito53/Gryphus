#include "ActionLog.h"

#include <iostream>

std::string ActionLog::ParseLog(int logID) {
	ActionCodes ac = ActionCodes(codifiedLogs[logID][0]);
	std::string log;
	switch (ac)
	{
	case AC_Erase:	log = ParseErase(codifiedLogs[logID]);
		break;
	case AC_Add:	log = ParseAdd(codifiedLogs[logID]);
		break;
	case AC_Clear:	log = ParseClear(codifiedLogs[logID]);
		break;
	case AC_Fill:	log = ParseFill(codifiedLogs[logID]);
		break;
	default:
		break;
	}
	return log;
}

std::string ActionLog::ParseErase(std::vector<int> codifiedLog) {
	std::string ac = "Erase";
	std::string id = std::to_string(codifiedLog[1]);

	std::string newLog = ac + " " + id;
	return newLog;
}

std::string ActionLog::ParseAdd(std::vector<int> codifiedLog) {
	std::string ac = "Add";
	std::string id = std::to_string(codifiedLog[1]);

	std::string newLog = ac + " " + id;
	return newLog;
}

std::string ActionLog::ParseClear(std::vector<int> codifiedLog) {
	std::string ac = "Cleared";
	std::string newLog = ac;
	return newLog;
}

std::string ActionLog::ParseFill(std::vector<int> codifiedLog) {
	std::string ac = "Filled";
	std::string newLog = ac;
	return newLog;
}

void ActionLog::PushLog(std::vector<int> newLog) {
	codifiedLogs.push_back(newLog);
}

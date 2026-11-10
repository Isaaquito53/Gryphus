#include "ActionLog.h"

#include <iostream>

std::string ActionLog::ParseLog(int logID) {
	ActionCodes ac = ActionCodes(codifiedLogs[logID][0]);
	std::string log;
	switch (ac)
	{
	case AC_Erase:		log = ParseErase(codifiedLogs[logID]);
		break;
	case AC_Add:		log = ParseAdd(codifiedLogs[logID]);
		break;
	case AC_Clear:		log = ParseClear(codifiedLogs[logID]);
		break;
	case AC_Fill:		log = ParseFill(codifiedLogs[logID]);
		break;
	case AC_Conn:		log = ParseConnection(codifiedLogs[logID]);
		break;
	case AC_Attach:		log = ParseAttach(codifiedLogs[logID]);
		break;
	case AC_Unattach:	log = ParseUnattach(codifiedLogs[logID]);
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

std::string ActionLog::ParseConnection(std::vector<int> codifiedLog) {
	std::string ac = "Connected";
	std::string c1; std::string c2;
	if (codifiedLog[2] != -1) c1 = std::to_string(codifiedLog[2]); else c1 = "nothing";
	if (codifiedLog[3] != -1) c2 = std::to_string(codifiedLog[3]); else c2 = "nothing";
	std::string l = std::to_string(codifiedLog[1]);
	if (c1 != "nothing" || c2 != "nothing")
		return ac + " cube " + c1 + " to cube " + c2 + " through line " + l;

}

std::string ActionLog::ParseAttach(std::vector<int> codifiedLog) {
	std::string ac = "Attached";
	std::string c = std::to_string(codifiedLog[1]);
	std::string l = std::to_string(codifiedLog[2]);
	return ac + " line " + l + " to cube " + c;
}

std::string ActionLog::ParseUnattach(std::vector<int> codifiedLog) {
	std::string ac = "Unattached";
	std::string c = std::to_string(codifiedLog[1]);
	std::string l = std::to_string(codifiedLog[2]);
	return ac + " line " + l + " from cube " + c;
}

void ActionLog::PushLog(std::vector<int> newLog) {
	codifiedLogs.push_back(newLog);
}

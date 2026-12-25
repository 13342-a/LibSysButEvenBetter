#include "IOManager.hpp"

#include <iostream>
#include <string>
#include <string_view>
#include <sstream>

using namespace Util;

bool IOManager::readLine(std::string& line) {
	return static_cast<bool>(std::getline(*in, line));
}

void IOManager::writeLine(std::string_view line) {
	*out << line;
}

void IOManager::setIn(std::istream& newin) {
	in = &newin;
}

void IOManager::setOut(std::ostream& newout) {
	out = &newout;
}
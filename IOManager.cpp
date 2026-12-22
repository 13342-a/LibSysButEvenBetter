#include "IOManager.hpp"

#include <iostream>

using namespace Util;

bool IOManager::readLine(std::string& line) {
	return static_cast<bool>(std::getline(*in, line));
}
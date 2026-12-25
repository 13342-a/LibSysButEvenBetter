#pragma once

#include <string>

namespace Books
{
	struct Copy {
		std::string copyid;
		std::string location;
		std::string origin;
		std::string time;
		std::string editionid;
	};
}
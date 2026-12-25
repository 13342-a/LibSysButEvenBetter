#pragma once

#include <string>

namespace Books
{
	struct Edition {
		std::string editionid;
		std::string isbn;
		std::string publisher;
		std::string bookid;
	};
}
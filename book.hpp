#pragma once

#include <string>
#include <array>

namespace Books
{
	struct Book {
		std::string id;
		std::string title;
		std::string author;
		std::string avail;
	};

	std::array<std::string, 4> btoarr(const Book& book);
}
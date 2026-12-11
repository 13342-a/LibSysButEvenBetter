#pragma once

#include <string>
#include <array>
#include <span>

namespace Books
{
	struct Book {
		std::string id;
		std::string title;
		std::string author;
		std::string avail;
	};

	static std::array<std::string, 4> btoarr(const Book& book);
	static Book vatob(std::span<const std::string> in);
}
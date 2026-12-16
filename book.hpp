#pragma once

#include <string>
#include <vector>

namespace Books
{
	struct Book {
		std::string id;
		std::string title;
		std::string author;
		std::string avail;
	};

	static std::vector<std::string> btov(const Book& book) {
		return { book.id, book.title, book.author, book.avail };
	}
	static Book vtob(const std::vector<std::string>& in) {
		return Book { in[0], in[1], in[2], in[3] };
	}
}
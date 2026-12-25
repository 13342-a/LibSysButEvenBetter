#pragma once

#include <string>
#include <vector>
#include <stdexcept>

namespace Books
{
	struct Book {
		std::string bookid;
		std::string title;
		std::string author;
		std::string avail;
	};

	static std::vector<std::string> btov(const Book& book) {
		return { book.bookid, book.title, book.author, book.avail };
	}
	static Book vtob(const std::vector<std::string>& in) {
		if (in.size() < 4) throw std::invalid_argument("4 elements expected");
		return Book { in[0], in[1], in[2], in[3] };
	}
}
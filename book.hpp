#pragma once

#include <string>
#include <vector>

namespace Books
{
	struct Book {
		std::string bookid;
		std::string title;
		std::string author;
		std::string avail;
		std::string editionid;
	};

	static std::vector<std::string> btov(const Book& book) {
		return { book.bookid, book.title, book.author, book.avail, book.editionid };
	}
	static Book vtob(const std::vector<std::string>& in) {
		return Book { in[0], in[1], in[2], in[3], in[4] };
	}
}
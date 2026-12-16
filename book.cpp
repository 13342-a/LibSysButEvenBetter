#include "book.hpp"

#include <vector>
#include <string>

static std::vector<std::string> Books::btov(const Book& book) {
	return {book.id, book.title, book.author, book.avail};
}

static Books::Book Books::vtob(const std::vector<std::string>& in) {
	Books::Book retval{ in[0], in[1], in[2], in[3] };
	return retval;
}
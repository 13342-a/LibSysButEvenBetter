#include "book.hpp"

#include <array>
#include <string>
#include <span>

using namespace Books;

std::array<std::string, 4> btoarr(const Book& book) {
	return std::array<std::string, 4>{book.id, book.title, book.author, book.avail};
}

Book vatob(std::span<const std::string, 4> in) {
	Book retval;
	retval.id = in[0];
	retval.title = in[1];
	retval.author = in[2];
	retval.avail = in[3];
	return retval;
}
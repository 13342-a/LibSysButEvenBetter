#include "book.hpp"

#include <array>
#include <string>

using namespace Books;

std::array<std::string, 4> btoarr(const Book& book) {
	return std::array<std::string, 4>{book.id, book.title, book.author, book.avail};
}
#include "bookManager.hpp"

#include "SQLiteManager.hpp"
#include "book.hpp"

#include <string>
#include <vector>
#include <optional>
#include <stdexcept>
#include <span>

using namespace Books;
using Entry = std::vector<std::string>;
using QueryRes = std::vector<Entry>;

BookManager::BookManager() : connector("booklib.db") {
	std::string createtbl =
		"CREATE TABLE IF NOT EXISTS BOOKS ("
		"id CHAR(13) PRIMARY KEY,"
		"title CHAR(256) NOT NULL,"
		"author CHAR(256) NOT NULL,"
		"avail CHAR(1) NOT NULL"
		");";
	auto qres = connector.query(createtbl);
	if (!qres.has_value()) {
		throw std::runtime_error("Error: Table exisistence cannot be determined: " + getErr());
	}
}

bool BookManager::addBook(const Book& newbook) const {
	std::string addbk = 
		"INSERT INTO BOOKS (id, title, author, avail) VALUES ('" + 
		newbook.id + "', '" + newbook.title + "', '" + newbook.author + "', '" + newbook.avail + "');";
	auto qres = connector.query(addbk);
	return qres.has_value();
}

bool BookManager::addBook(std::span<const Book> newbooks) const {
	std::string addbk = "INSERT INTO BOOKS (id, title, author, avail) VALUES ";
	for (int i = 0; i < newbooks.size(); ++i) {
		addbk += "('" + newbooks[i].id + "', '" + newbooks[i].title + "', '" + 
			newbooks[i].author + "', '" + newbooks[i].avail + "')" +
			(i < newbooks.size() -1 ? ", " : ";");
	}
	auto qres = connector.query(addbk);
	return qres.has_value();
}

bool BookManager::updateBook(const Book& oldbook, const Book& newval) const {
	return false;
}

bool BookManager::delBook(const Book& oldbook) const {
	return false;
}

std::vector<Book> BookManager::findBook(const Book& criterion) const {
	Book dummy;
	return { dummy };
}
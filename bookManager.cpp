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
		"bookid CHAR(13) PRIMARY KEY,"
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
		"INSERT INTO BOOKS (bookid, title, author, avail) VALUES ('" + 
		newbook.bookid + "', '" + newbook.title + "', '" + newbook.author + "', '" + newbook.avail + "');";
	auto qres = connector.query(addbk);
	return qres.has_value();
}

bool BookManager::addBook(std::span<const Book> newbooks) const {
	std::string addbk = "INSERT INTO BOOKS (bookid, title, author, avail) VALUES ";
	for (int i = 0; i < newbooks.size(); ++i) {
		addbk += "('" + newbooks[i].bookid + "', '" + newbooks[i].title + "', '" + 
			newbooks[i].author + "', '" + newbooks[i].avail + "')" +
			(i < newbooks.size() -1 ? ", " : ";");
	}
	auto qres = connector.query(addbk);
	return qres.has_value();
}

bool BookManager::updateBook(const Book& criterion, const Book& newval) const {
	std::string updatebk = "UPDATE BOOKS SET ";
	bool chain = false;
	if (newval.bookid != "") {
		updatebk += "bookid = '" + newval.bookid + "'";
		chain = true;
	}
	if (newval.title != "") {
		updatebk += std::string(chain ? ", " : "") + "title = '" + newval.title + "'";
		chain = true;
	}
	if (newval.author != "") {
		updatebk += std::string(chain ? ", " : "") + "author = '" + newval.author + "'";
		chain = true;
	}
	if (newval.avail != "") {
		updatebk += std::string(chain ? ", " : "") + "avail = '" + newval.avail + "'";
	}
	chain = false;

	updatebk += " WHERE ";
	if (criterion.bookid != "") {
		updatebk += "bookid = '" + criterion.bookid + "' ";
		chain = true;
	}
	if (criterion.title != "") {
		updatebk += (chain ? searchconj : std::string("")) + "title = '" + criterion.title + "' ";
		chain = true;
	}
	if (criterion.author != "") {
		updatebk += (chain ? searchconj : std::string("")) + "author = '" + criterion.author + "' ";
		chain = true;
	}
	if (criterion.avail != "") {
		updatebk += (chain ? searchconj : std::string("")) + "avail = '" + criterion.avail + "' ";
	}
	updatebk += ";";

	auto qres = connector.query(updatebk);
	return qres.has_value();
}

bool BookManager::delBook(const Book& criterion) const {
	std::string delbk = "DELETE FROM BOOKS WHERE ";
	bool chain = false;
	if (criterion.bookid != "") {
		delbk += "bookid = '" + criterion.bookid + "' ";
		chain = true;
	}
	if (criterion.title != "") {
		delbk += (chain ? searchconj : std::string("")) + "title = '" + criterion.title + "' ";
		chain = true;
	}
	if (criterion.author != "") {
		delbk += (chain ? searchconj : std::string("")) + "author = '" + criterion.author + "' ";
		chain = true;
	}
	if (criterion.avail != "") {
		delbk += (chain ? searchconj : std::string("")) + "avail = '" + criterion.avail + "' ";
	}
	delbk += ";";

	auto qres = connector.query(delbk);
	return qres.has_value();
}

std::optional<std::vector<Book>> BookManager::findId(const std::string& id) const {
	std::string findbk =
		"SELECT FROM BOOKS WHERE id = '" + id + "';";
	auto qres = connector.query(findbk);
	if (!qres.has_value()) return std::nullopt;
	std::vector<Book> retval;
	const auto& vval = qres.value();
	for (auto i : vval) {
		retval.push_back(vtob(i));
	}
	return retval;
}

std::optional<std::vector<Book>> BookManager::findTitle(const std::string& title) const {
	std::string findbk =
		"SELECT FROM BOOKS WHERE title LIKE '" + title + "';";
	auto qres = connector.query(findbk);
	if (!qres.has_value()) return std::nullopt;
	std::vector<Book> retval;
	const auto& vval = qres.value();
	for (const auto& i : vval) {
		retval.push_back(vtob(i));
	}
	return retval;
}

std::optional<std::vector<Book>> BookManager::findAuthor(const std::string& author) const {
	std::string findbk =
		"SELECT FROM BOOKS WHERE author LIKE '" + author + "';";
	auto qres = connector.query(findbk);
	if (!qres.has_value()) return std::nullopt;
	std::vector<Book> retval;
	const auto& vval = qres.value();
	for (const auto& i : vval) {
		retval.push_back(vtob(i));
	}
	return retval;
}

std::optional<std::vector<Book>> BookManager::findAvail(const std::string& avail) const {
	std::string findbk =
		"SELECT FROM BOOKS WHERE avail = '" + avail + "';";
	auto qres = connector.query(findbk);
	if (!qres.has_value()) return std::nullopt;
	std::vector<Book> retval;
	const auto& vval = qres.value();
	for (const auto& i : vval) {
		retval.push_back(vtob(i));
	}
	return retval;
}

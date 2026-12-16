#pragma once

#include "SQLiteManager.hpp"
#include "book.hpp"

#include <string>
#include <span>
#include <optional>

namespace Books
{
	class BookManager
	{
		Util::SQLiteManager connector;
	public:
		BookManager();
		~BookManager() = default;

		inline void connect() { connector.connect(); }
		inline void disconnect() { connector.disconnect(); }
		inline std::string getErr() const { return connector.getErr(); }
		inline std::string getName() const { return connector.getName(); }

		bool addBook(const Book& newbook) const;
		bool addBook(std::span<const Book> newbooks) const;

		bool updateBook(const Book& oldbook, const Book& newval) const;
		
		bool delBook(const Book& oldbook) const;

		//improvise the below into 1 very long SQL statement 16/12
		std::optional<std::vector<Book>> findId(const std::string& id) const;
		std::optional<std::vector<Book>> findTitle(const std::string& title) const;
		std::optional<std::vector<Book>> findAuthor(const std::string& author) const;
		std::optional<std::vector<Book>> findAvail(const std::string& avail) const;
	};
}
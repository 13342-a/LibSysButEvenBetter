#pragma once

#include "SQLiteManager.hpp"
#include "book.hpp"

#include <string>
#include <span>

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

		std::vector<Book> findBook(const Book& criterion) const;
	};
}
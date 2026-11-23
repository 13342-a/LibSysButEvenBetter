#include "SQLiteManager.hpp"
#include "book.hpp"

#include <string>
#include <vector>

namespace Books
{
	class BookManager
	{
		Util::SQLiteManager connector;
	public:
		BookManager();
		~BookManager();

		inline void connect() { connector.connect(); }
		inline void disconnect() { connector.disconnect(); }
		inline std::string getErr() const { connector.getErr(); }
		inline std::string getName() const { connector.getName(); }

		bool addBook(const Book& newbook);
		bool addBook(const std::vector<Book>& newbooks);

		bool updateBook(const Book& oldbook, const Book& newval);
		
		bool delBook(const Book& oldbook);

		std::vector<Book> findBook(const Book& criterion);
	};
}
#include "SQLiteManager.hpp"

#include "sqlite3.h"

#include <string>
#include <vector>
#include <optional>
#include <stdexcept>

using namespace Util;

SQLiteManager::SQLiteManager(const std::string& name) : name(name), db(nullptr) {
	connect();
}

SQLiteManager::~SQLiteManager() {
	disconnect();
}

void SQLiteManager::connect() {
	if (db) return;

	if (sqlite3_open_v2(name.c_str(), &db, generalFlag, nullptr) != SQLITE_OK) {
		disconnect();
		throw std::runtime_error("Error: Database " + name + " cannot be opened.");
	}
}

void SQLiteManager::disconnect() {
	if (!db) return;

	sqlite3_close_v2(db);
	db = nullptr;
}

std::string SQLiteManager::getErr() const {
	if (!db) {
		throw std::runtime_error("Error: Database is not connected.");
	}
	std::string errMsg = sqlite3_errmsg(db);
	return errMsg;
}

std::string SQLiteManager::getName() const {
	return name;
}

using Entry = std::vector<std::string>;
using QueryRes = std::vector<Entry>;
//result of query, nullopt if fail
std::optional<QueryRes> SQLiteManager::query(const std::string& query) const {
	if (!db) throw std::runtime_error("Error: Database not opened.");

	sqlite3_stmt* stmt = nullptr;
	//prepare SQL for query.
	if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
		sqlite3_finalize(stmt);
		return std::nullopt;
	}

	QueryRes res;
	int colCount = sqlite3_column_count(stmt);
	while (sqlite3_step(stmt) == SQLITE_ROW) {
		Entry entry;
		entry.reserve(colCount);

		for (int i = 0; i < colCount; ++i) {
			const unsigned char* temp = sqlite3_column_text(stmt, i);
			if (temp) {
				int bytes = sqlite3_column_bytes(stmt, i);
				entry.emplace_back(reinterpret_cast<const char*>(temp), bytes);
			}
			else {
				entry.emplace_back();
			}
		}

		res.push_back(std::move(entry));
	}

	sqlite3_finalize(stmt);
	return res;
}
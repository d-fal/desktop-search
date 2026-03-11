

#include <cstdlib>
#include <iostream>
#include "search_db.h"

SearchDB::SearchDB(std::filesystem::path path): db_path(path)
{
    // Get database path from home directory
    const char *home = std::getenv("HOME");
    db_path = std::filesystem::path(home) / ".local" / "share" / "desktop-search" / "search.db";
        // Open SQLite database

    int rc = sqlite3_open(db_path.c_str(), &db);
    if (rc != SQLITE_OK)
    {
        std::cerr<<"Error: Cannot open database\n" + std::string(sqlite3_errmsg(db));
        sqlite3_close(db);
        return;
    }
}

int SearchDB::open() {
    int rc = sqlite3_open(db_path.c_str(), &db);
    if (rc != SQLITE_OK)
    {
        std::cerr<<"Error: Cannot open database\n" + std::string(sqlite3_errmsg(db));
        sqlite3_close(db);
        return rc;
    }
    return rc;
}

SearchDB::~SearchDB() {
    std::cout<<"close db\n";
    sqlite3_close(db);
}

int SearchDB::search(std::string query, std::string &cmd, int &kind)
{
    
   // Search query using LIKE for pattern matching
    std::string search_sql =
        "SELECT keyword,command,kind FROM keywords "
        "WHERE keyword LIKE ? OR command LIKE ? OR hint LIKE ?";

    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, search_sql.c_str(), -1, &stmt, nullptr);

    if (rc != SQLITE_OK)
    {
        std::cerr<<"Error preparing query: " + std::string(sqlite3_errmsg(db));
        sqlite3_close(db);
        return SQLITE_ERROR;
    }
    // Bind search parameter (with wildcards for LIKE)
    std::string search_pattern = "%" + query + "%";
    sqlite3_bind_text(stmt, 1, search_pattern.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, search_pattern.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, search_pattern.c_str(), -1, SQLITE_TRANSIENT);

    int count = 0;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        count++;
        
        if (sqlite3_column_text(stmt, 1))
        {
            cmd = std::string(reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1)));
        }
        if (sqlite3_column_int(stmt, 2))
        {
            kind = (sqlite3_column_int(stmt, 2));
        }
        
        break;
    }

    sqlite3_finalize(stmt);
  
    // Display results
    if (count == 0)
    {
        return SQLITE_NOTFOUND;
    }
    else
    {
        return SQLITE_OK;
    }
}

std::vector<SearchResult> SearchDB::search_all(const std::string& query, int limit)
{
    std::vector<SearchResult> results;
    std::string search_sql =
        "SELECT keyword, command,hint, kind FROM keywords "
        "WHERE keyword LIKE ? OR command LIKE ? OR hint LIKE ? LIMIT ?";

    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, search_sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return results;

    std::string pattern = "%" + query + "%";
    sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, pattern.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, pattern.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, limit);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        SearchResult r;
        if (auto *t = sqlite3_column_text(stmt, 0)) r.keyword = reinterpret_cast<const char*>(t);
        if (auto *t = sqlite3_column_text(stmt, 1)) r.command = reinterpret_cast<const char*>(t);
        if (auto *t = sqlite3_column_text(stmt, 2)) r.details = reinterpret_cast<const char*>(t);
        r.kind = sqlite3_column_int(stmt, 3);
        results.push_back(r);
    }
    sqlite3_finalize(stmt);
    return results;
}

void SearchDB::createDB()
{

    std::filesystem::create_directories(db_path.parent_path());

    // Create table if it doesn't exist (example schema for secrets/passwords)
    const char *create_table_sql =
        "CREATE TABLE IF NOT EXISTS keywords ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "keyword TEXT NOT NULL,"
        "kind INTEGER(2),"
        "command TEXT NOT NULL,"
        "hint TEXT,"
        "created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
        ");";

    char *err_msg = nullptr;
    int rc = sqlite3_exec(db, create_table_sql, nullptr, nullptr, &err_msg);

    if (rc != SQLITE_OK)
    {
        std::cerr<<"Error creating table: " + std::string(err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        return;
    }
}
#ifndef __H__SEARCH_DB__
#define __H__SEARCH_DB__

#include <filesystem>
#include <string>
#include <vector>
#include <sqlite3.h>

struct SearchResult {
    std::string keyword;
    std::string command;
    std::string details;
    int kind;
};

class SearchDB
{
private:
    std::filesystem::path db_path;
    sqlite3 *db;

    int open();
public:
    SearchDB(std::filesystem::path);
    ~SearchDB();

    void close();
    int search(std::string, std::string &, int &kind);
    std::vector<SearchResult> search_all(const std::string& query, int limit = 10);
    void createDB();
};


#endif
#pragma once
#include "Repository.h"
#include "sqlite3.h"
#include <string>

class SQLiteRepository : public Repository
{
private:
    sqlite3* db;
    std::string filename;
    void createTable();
public:
    SQLiteRepository(std::string filename);
    ~SQLiteRepository();
    void add(Dog d) override;
    void remove(int index) override;
    void update(int index, Dog newDog) override;
    std::vector<Dog> getAll() const override;
    int findByPhoto(std::string photo) const override;
};
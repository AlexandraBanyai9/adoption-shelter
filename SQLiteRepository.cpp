#include "SQLiteRepository.h"
#include <stdexcept>
using namespace std;

SQLiteRepository::SQLiteRepository(string filename) : filename(filename), db(nullptr)
{
    sqlite3_open(filename.c_str(), &db);
    createTable();
}

SQLiteRepository::~SQLiteRepository()
{
    sqlite3_close(db);
}

void SQLiteRepository::createTable()
{
    const char* sql =
        "CREATE TABLE IF NOT EXISTS dogs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "breed TEXT, name TEXT, age INTEGER, photograph TEXT);";
    sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
}

void SQLiteRepository::add(Dog d)
{
    string sql = "INSERT INTO dogs (breed, name, age, photograph) VALUES ('" +
        d.getBreed() + "', '" + d.getName() + "', " +
        to_string(d.getAge()) + ", '" + d.getPhotograph() + "');";
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void SQLiteRepository::remove(int index)
{
    vector<Dog> all = getAll();
    if (index < 0 || index >= all.size()) return;
    string photo = all[index].getPhotograph();
    string sql = "DELETE FROM dogs WHERE photograph = '" + photo + "';";
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void SQLiteRepository::update(int index, Dog newDog)
{
    vector<Dog> all = getAll();
    if (index < 0 || index >= all.size()) return;
    string oldPhoto = all[index].getPhotograph();
    string sql = "UPDATE dogs SET breed='" + newDog.getBreed() +
        "', name='" + newDog.getName() +
        "', age=" + to_string(newDog.getAge()) +
        ", photograph='" + newDog.getPhotograph() +
        "' WHERE photograph='" + oldPhoto + "';";
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

vector<Dog> SQLiteRepository::getAll() const
{
    vector<Dog> result;
    const char* sql = "SELECT breed, name, age, photograph FROM dogs;";
    sqlite3_exec(db, sql, [](void* data, int argc, char** argv, char**) -> int {
        vector<Dog>* v = static_cast<vector<Dog>*>(data);
        string breed = argv[0] ? argv[0] : "";
        string name = argv[1] ? argv[1] : "";
        int age = argv[2] ? stoi(argv[2]) : 0;
        string photo = argv[3] ? argv[3] : "";
        v->push_back(Dog(breed, name, age, photo));
        return 0;
        }, &result, nullptr);
    return result;
}

int SQLiteRepository::findByPhoto(string photo) const
{
    vector<Dog> all = getAll();
    for (int i = 0; i < all.size(); i++)
        if (all[i].getPhotograph() == photo)
            return i;
    return -1;
}
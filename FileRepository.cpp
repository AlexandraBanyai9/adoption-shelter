#include "FileRepository.h"
#include <fstream>
#include <algorithm>
using namespace std;

FileRepository::FileRepository(string filename)
{
    this->filename = filename;
    ifstream fin(filename);
    Dog d;
    while (fin >> d)
        data.push_back(d);
}

void FileRepository::saveToFile()
{
    ofstream fout(filename);
    for (const auto& d : data)
        fout << d;
}

void FileRepository::add(Dog d)
{
    data.push_back(d);
    saveToFile();
}

void FileRepository::remove(int index)
{
    data.erase(data.begin() + index);
    saveToFile();
}

void FileRepository::update(int index, Dog newDog)
{
    data[index] = newDog;
    saveToFile();
}

vector<Dog> FileRepository::getAll() const
{
    return data;
}

int FileRepository::findByPhoto(string photo) const
{
    auto it = find_if(data.begin(), data.end(), [&](const Dog& d)
        { return d.getPhotograph() == photo; });
    if (it == data.end())
        return -1;
    return int(it - data.begin());
}
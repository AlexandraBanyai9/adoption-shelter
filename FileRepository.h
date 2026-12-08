#pragma once
#include "Repository.h"

class FileRepository : public Repository
{
private:
    std::vector<Dog> data;
    std::string filename;
    void saveToFile();
public:
    FileRepository(std::string filename);
    void add(Dog d) override;
    void remove(int index) override;
    void update(int index, Dog newDog) override;
    std::vector<Dog> getAll() const override;
    int findByPhoto(std::string photo) const override;
};

#include "Tests.h"
#include "Service.h"
#include "Repository.h"
#include "Dog.h"
#include <cassert>
#include <stdexcept>
#include <vector>
using namespace std;
/*
// ==================== Dog Tests ====================
void testDogSetters()
{
    Dog d;
    d.setBreed("Labrador");
    d.setName("Rex");
    d.setAge(3);
    d.setPhotograph("http://test.com/rex");
    assert(d.getBreed() == "Labrador");
    assert(d.getName() == "Rex");
    assert(d.getAge() == 3);
    assert(d.getPhotograph() == "http://test.com/rex");
}

// ==================== Repository Tests ====================
void testRepositoryAdd()
{
    remove("test_dogs.txt");
    Repository repo("test_dogs.txt");
    repo.add(Dog("Labrador", "Rex", 3, "http://test.com/rex"));
    assert(repo.getAll().size() == 1);
}

void testRepositoryRemove()
{
    remove("test_dogs.txt");
    Repository repo("test_dogs.txt");
    repo.add(Dog("Labrador", "Rex", 3, "http://test.com/rex"));
    repo.remove(0);
    assert(repo.getAll().size() == 0);
}

void testRepositoryUpdate()
{
    remove("test_dogs.txt");
    Repository repo("test_dogs.txt");
    repo.add(Dog("Labrador", "Rex", 3, "http://test.com/rex"));
    repo.update(0, Dog("Poodle", "Bella", 2, "http://test.com/bella"));
    assert(repo.getAll()[0].getBreed() == "Poodle");
    assert(repo.getAll()[0].getName() == "Bella");
}

void testRepositoryFindByPhoto()
{
    remove("test_dogs.txt");
    Repository repo("test_dogs.txt");
    repo.add(Dog("Labrador", "Rex", 3, "http://test.com/rex"));
    assert(repo.findByPhoto("http://test.com/rex") == 0);
    assert(repo.findByPhoto("http://test.com/notexist") == -1);
}

void testRepository()
{
    testRepositoryAdd();
    testRepositoryRemove();
    testRepositoryUpdate();
    testRepositoryFindByPhoto();
}

// ==================== Service Tests ====================
void testServiceAddValid()
{
    remove("dogs.txt");
    Service srv;
    srv.add("Doberman", "Hades", 4, "http://test.com/hades");
    vector<Dog> all = srv.getAll();
    assert(all.size() == 11);
    assert(all[10].getName() == "Hades");
    assert(all[10].getBreed() == "Doberman");
}

void testServiceAddDuplicate()
{
    remove("dogs.txt");
    Service srv;
    try
    {
        srv.add("Labrador", "Rex", 3, "https://placedog.net/400/300?id=1");
        assert(false);
    }
    catch (invalid_argument&) { assert(true); }
}

void testServiceAddInvalid()
{
    remove("dogs.txt");
    Service srv;
    try { srv.add("", "Rex", 3, "http://test.com/t1"); assert(false); }
    catch (invalid_argument&) { assert(true); }
    try { srv.add("Labrador", "", 3, "http://test.com/t2"); assert(false); }
    catch (invalid_argument&) { assert(true); }
    try { srv.add("Labrador", "Rex", -1, "http://test.com/t3"); assert(false); }
    catch (invalid_argument&) { assert(true); }
    try { srv.add("Labrador", "Rex", 3, ""); assert(false); }
    catch (invalid_argument&) { assert(true); }
}

void testServiceRemoveValid()
{
    remove("dogs.txt");
    Service srv;
    srv.remove("https://placedog.net/400/300?id=1");
    vector<Dog> all = srv.getAll();
    assert(all.size() == 9);
    assert(all[0].getPhotograph() != "https://placedog.net/400/300?id=1");
}

void testServiceRemoveNotFound()
{
    remove("dogs.txt");
    Service srv;
    try
    {
        srv.remove("http://test.com/notexist");
        assert(false);
    }
    catch (invalid_argument&) { assert(true); }
}

void testServiceUpdateValid()
{
    remove("dogs.txt");
    Service srv;
    srv.update("https://placedog.net/400/300?id=1", "Doberman", "Hades", 4, "http://test.com/hades");
    vector<Dog> all = srv.getAll();
    assert(all[0].getBreed() == "Doberman");
    assert(all[0].getName() == "Hades");
    assert(all[0].getAge() == 4);
}

void testServiceUpdateNotFound()
{
    remove("dogs.txt");
    Service srv;
    try
    {
        srv.update("http://test.com/notexist", "Doberman", "Hades", 4, "http://test.com/hades");
        assert(false);
    }
    catch (invalid_argument&) { assert(true); }
}

void testServiceGetByName()
{
    remove("dogs.txt");
    Service srv;
    vector<Dog> result = srv.getByName("Rex");
    assert(result.size() == 2);
    vector<Dog> all = srv.getByName("");
    assert(all.size() == 10);
    vector<Dog> none = srv.getByName("Zzzzz");
    assert(none.size() == 0);
}

void testServiceAdoptValid()
{
    remove("dogs.txt");
    Service srv;
    srv.adopt("https://placedog.net/400/300?id=1");
    vector<Dog> list = srv.getAdoptionList();
    assert(list.size() == 1);
    assert(list[0].getPhotograph() == "https://placedog.net/400/300?id=1");
}

void testServiceAdoptDuplicate()
{
    remove("dogs.txt");
    Service srv;
    srv.adopt("https://placedog.net/400/300?id=1");
    try
    {
        srv.adopt("https://placedog.net/400/300?id=1");
        assert(false);
    }
    catch (invalid_argument&) { assert(true); }
}

void testServiceAdoptNotFound()
{
    remove("dogs.txt");
    Service srv;
    try
    {
        srv.adopt("http://test.com/notexist");
        assert(false);
    }
    catch (invalid_argument&) { assert(true); }
}

void testServiceGetAdoptionListEmpty()
{
    remove("dogs.txt");
    Service srv;
    vector<Dog> list = srv.getAdoptionList();
    assert(list.size() == 0);
}

void testServiceGetAdoptionListMultiple()
{
    remove("dogs.txt");
    Service srv;
    srv.adopt("https://placedog.net/400/300?id=1");
    srv.adopt("https://placedog.net/400/300?id=2");
    vector<Dog> list = srv.getAdoptionList();
    assert(list.size() == 2);
    assert(list[1].getPhotograph() == "https://placedog.net/400/300?id=2");
}

void testServiceGetByBreedAndAgeValid()
{
    remove("dogs.txt");
    Service srv;
    vector<Dog> result = srv.getByBreedAndAge("Labrador", 4);
    assert(result.size() == 1);
    assert(result[0].getName() == "Rex");
}

void testServiceGetByBreedAndAgeEmptyBreed()
{
    remove("dogs.txt");
    Service srv;
    vector<Dog> result = srv.getByBreedAndAge("", 3);
    assert(result.size() == 4);
}

void testServiceGetByBreedAndAgeNoResults()
{
    remove("dogs.txt");
    Service srv;
    vector<Dog> result = srv.getByBreedAndAge("Labrador", 1);
    assert(result.size() == 0);
}

void testServiceGetByBreedAndAgeNegativeAge()
{
    remove("dogs.txt");
    Service srv;
    try
    {
        srv.getByBreedAndAge("Labrador", -1);
        assert(false);
    }
    catch (invalid_argument&) { assert(true); }
}

void testService()
{
    testServiceAddValid();
    testServiceAddDuplicate();
    testServiceAddInvalid();
    testServiceRemoveValid();
    testServiceRemoveNotFound();
    testServiceUpdateValid();
    testServiceUpdateNotFound();
    testServiceGetByName();
    testServiceAdoptValid();
    testServiceAdoptDuplicate();
    testServiceAdoptNotFound();
    testServiceGetAdoptionListEmpty();
    testServiceGetAdoptionListMultiple();
    testServiceGetByBreedAndAgeValid();
    testServiceGetByBreedAndAgeEmptyBreed();
    testServiceGetByBreedAndAgeNoResults();
    testServiceGetByBreedAndAgeNegativeAge();
}*/
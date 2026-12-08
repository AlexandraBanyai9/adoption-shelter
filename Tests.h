#pragma once

void testDogSetters();

// Repository tests
void testRepositoryAdd();
void testRepositoryRemove();
void testRepositoryUpdate();
void testRepositoryFindByPhoto();
void testRepository();
// Service tests
void testServiceAddValid();
void testServiceAddDuplicate();
void testServiceAddInvalid();
void testServiceRemoveValid();
void testServiceRemoveNotFound();
void testServiceUpdateValid();
void testServiceUpdateNotFound();
void testServiceGetByName();
void testServiceAdoptValid();
void testServiceAdoptDuplicate();
void testServiceAdoptNotFound();
void testServiceGetAdoptionListEmpty();
void testServiceGetAdoptionListMultiple();
void testServiceGetByBreedAndAgeValid();
void testServiceGetByBreedAndAgeEmptyBreed();
void testServiceGetByBreedAndAgeNoResults();
void testServiceGetByBreedAndAgeNegativeAge();
void testService();
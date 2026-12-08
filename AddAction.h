#pragma once
#include "Action.h"
#include "Repository.h"

class AddAction : public Action
{
private:
	Repository* repo;
	Dog addedDog;

public:
	AddAction(Repository* repo, Dog d) : repo(repo) , addedDog(d) {}

	void executeUndo() override
	{
		//undo forb add => remove
		int idx = repo->findByPhoto(addedDog.getPhotograph());
		repo->remove(idx);
	}

	void executeRedo() override
	{
		//redo for add = add
		repo->add(addedDog);
	}
};

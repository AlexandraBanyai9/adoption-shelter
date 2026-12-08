#pragma once
#include "Action.h"
#include "Repository.h"

class RemoveAction : public Action
{
private:
	Repository* repo;
	Dog removedDog;
	int removedIndex;

public:
	RemoveAction(Repository* repo, Dog d, int idx) : repo(repo), removedDog(d), removedIndex(idx) {}

	void executeUndo() override
	{
		//undo for remove => add
		repo->add(removedDog);
	}

	void executeRedo() override
	{
		//redo for remove => remove
		int idx = repo->findByPhoto(removedDog.getPhotograph());
		repo->remove(idx);
	}
};

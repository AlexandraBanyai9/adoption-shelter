#pragma once
#include "Action.h"
#include "Repository.h"

class UpdateAction : public Action
{
private:
	Repository* repo;
	Dog oldDog;
	Dog newDog;

public:
	UpdateAction(Repository* repo, Dog d1, Dog d2) : repo(repo), oldDog(d1), newDog(d2) {}

	void executeUndo() override
	{
		//undo for update => oldDog
		int idx = repo->findByPhoto(newDog.getPhotograph());
		repo->update(idx, oldDog);
	}

	void executeRedo() override
	{
		//redo for update => newDog
		int idx = repo->findByPhoto(oldDog.getPhotograph());
		repo->update(idx, newDog);
	}
};

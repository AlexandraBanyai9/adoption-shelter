#pragma once
#include <QAbstractTableModel>
#include <vector>
#include <Dog.h>

class DogTableModel : public QAbstractTableModel
{
	Q_OBJECT

private:
	std::vector<Dog> dogs;

public:
	DogTableModel(std::vector<Dog> dogs, QObject* parent = nullptr) : QAbstractTableModel(parent), dogs(dogs) {}

	int rowCount(const QModelIndex& parent = QModelIndex()) const override
	{
		return (int)dogs.size();
	}

	int columnCount(const QModelIndex& parent = QModelIndex()) const override
	{
		return 4;
	}

	QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override
	{
		if (role != Qt::DisplayRole)
			return QVariant();

		Dog d = dogs[index.row()];
		switch (index.column())
		{
		case 0: return QString::fromStdString(d.getBreed());
		case 1: return QString::fromStdString(d.getName());
		case 2: return d.getAge();
		case 3: return QString::fromStdString(d.getPhotograph());
		}

		return QVariant();
	}

	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override
	{
		if (role == Qt::DisplayRole && orientation == Qt::Horizontal)
		{
			switch (section)
			{
			case 0: return "Breed";
			case 1: return "Name";
			case 2: return "Age";
			case 3: return "Photograph";
			default: break;
			}
		}
		return QVariant();
	}

	void setDogs(std::vector<Dog> newDogs)
	{
		beginResetModel();
		dogs = newDogs;
		endResetModel();
	}
};
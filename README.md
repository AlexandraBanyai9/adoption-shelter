# Animal Adoption Shelter Desktop Application

A desktop application built in **C++** with the **Qt framework** for managing an animal shelter inventory and user adoption lists, developed as an academic project for the Object-Oriented Programming (OOP) course.

## Overview
The application follows a **layered architecture** (`Domain`, `Repository`, `Service`, `UI`) and provides two distinct operational modes—**Administrator Mode** and **User Mode**—backed by persistent file storage and automated unit tests.

## Key Features
* **Administrator Mode (CRUD):** Add, remove, and update shelter animal records with input validation and persistent file synchronization.
* **User Mode & Adoption List:** Browse animals one by one, filter by criteria, and manage a personal adoption list.
* **Multi-Level Undo / Redo:** Implemented using inheritance and polymorphism (`Action` command hierarchy), accessible via dedicated GUI buttons and keyboard shortcuts (`Ctrl+Z` / `Ctrl+Y`).
* **Qt Model/View & Observer Pattern:** Displays the adoption list in a dedicated window using `QTableView` backed by a custom `QAbstractTableModel`, keeping UI views synchronized in real time.

## Technologies & Concepts
* **Language:** C++ (STL, smart pointers / memory management, exceptions)
* **GUI Framework:** Qt (Qt Widgets, Layouts, `QTableView`, `QAbstractTableModel`)
* **Design & Practices:** Layered Architecture, Polymorphism, Observer Pattern, Command Pattern (Undo/Redo), Unit Testing

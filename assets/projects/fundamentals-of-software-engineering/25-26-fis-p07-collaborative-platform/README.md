# Collaborative Platform

Group project for Fundamentals of Software Engineering, Bachelor's Degree in Computer Engineering, Universidad de La Laguna, 2025–2026.

A C++ console application for project management, built by a team of six with an agile process: sign-up and login with SHA-256 password hashes, projects, documents, messages, reminders and notification preferences.

## Contents

- `docs/agile-development-report.pdf`: the project report.
- `docs/user-stories.pdf`: user stories with acceptance criteria.
- `docs/kanban-board-1-early.png`, `docs/kanban-board-2-later.png`: the Kanban board at two points of the project.
- `src/`: the application.
- `tests/`: unit tests with CppUnit.
- `data/`: sample JSON data.

## Build

```sh
sudo apt install libcppunit-dev   # needed for the tests
mkdir build && cd build
cmake ..
make
./runTests   # run the tests
./system     # run the application
```

# Task Management System

A simple command-line task manager written in C. It stores tasks in a singly linked list and orders them by priority.

## Features

- Add tasks with a unique ID, description, priority (1-5), and status.
- Delete tasks by ID.
- Update a task's status.
- Display tasks grouped by status: `Pending`, `In Progress`, and `Completed`.
- Search for tasks by priority.

## Build and run

With GCC:

```sh
gcc projet_part1_task.c -o task-management-system
```

Run `./task-management-system` on Linux/macOS, or `.\task-management-system.exe` on Windows.

## Data storage

Tasks are kept in memory while the program is running. They are not saved after the program exits.

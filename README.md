# OSProject — Unix-like Course Registration Shell in C

## Overview
OSProject is an Operating Systems project written in C that implements a Unix-like shell system for academic course registration.  
The system supports separate student and lecturer roles, login flows, course approval, schedule creation, course freezing, and file-based permission handling.

The project demonstrates low-level systems programming concepts including process management, file operations, role-based command execution, and shell-style user interaction.

## Key Features
- Student and lecturer shell interfaces
- Role-based login and command access
- Course registration and approval workflow
- Schedule creation and retrieval
- Course freezing and student deletion logic
- File-based data storage and permission control
- Modular C implementation with separated command handlers

## Technologies
- C
- POSIX / system-level programming concepts
- File I/O
- Process management
- Visual Studio / C project structure

## System Architecture

```text
User
 |
 v
Login Flow
 |
 +--> Student Shell ----> Course Registration / Schedule View
 |
 +--> Lecturer Shell ---> Approve / Freeze / Delete / Set Courses
 |
 +--> Locked Shell -----> Unauthorized / Restricted Access
 |
 v
File-Based Storage

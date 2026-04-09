# Windows Process Memory Management (Educational)

This project is a technical demonstration of Windows process memory manipulation
and DLL injection techniques for educational purposes.

Core Features
-------------
- Process identification via PID (OpenProcess)
- Remote memory allocation (VirtualAllocEx)
- Remote data writing (WriteProcessMemory)
- Thread execution in foreign processes (CreateRemoteThread)

Project Structure
-----------------
injector64.cpp   - DLL injector (loader)
hook64.cpp       - Injected DLL (payload)
README.md        - This file

How to Build
------------
make

How to Use
----------
1. Launch a target application (e.g., Notepad or Explorer)
2. Find the Process ID (PID) using Task Manager
3. Run injector64.exe
4. Enter the PID when prompted

Important Note
--------------
- For educational and research purposes only
- Do not use on third-party or protected software
- Use only on your own test processes

Learning Focus
--------------
- Windows process memory management
- Remote thread execution
- DLL injection fundamentals
- Understanding process protection mechanisms (e.g., in game engines)

# Library Management

A Windows console application for maintaining a small library catalogue. It
supports administrator sign-in, adding/editing/deleting books, searching, and
viewing saved records.

## Build and run

1. Install MinGW GCC and add its `bin` folder to `PATH`.
2. Open this folder in Command Prompt or PowerShell.
3. Run `build.bat`.
4. Run `.\Library_Management_Built.exe` from this folder.

On the first launch, create an administrator password. The app creates
`password.dat` and `Record.dat` in its working folder, so keep these files
backed up and writable. Do not run multiple copies against the same data files.

The password is stored as plain text; this version is intended for local/demo
use, not deployment with sensitive accounts or data. Book data uses a binary
format. Back up any existing `Record.dat` before replacing the old executable;
records written by older builds may not be compatible with the corrected
record layout.

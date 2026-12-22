# jedit
c text editor project

Current Status: Working with this design for as long as possible, however, the project desperately needs a bit of a rework

Current Task: COMMAND HISTORY BUFFER AND INPUT PARSING

Next steps:
Signal handler to ensure terminal doesnt get stuck in raw mode
Actually implement command replacement from buffer



Rework needs:
Handle multiple files?
Load files into buffers?
Rework "file ops" to work with buffers, just read the initial file and then write when an actual write command is called?



Old TO-DO LIST:
 - Make array sizes make sense (dynamic allocation and such)
 - Store commands as some sort of map and iterate over it where ideal.
 - Implement command history and arrow key navigation.
 - Allow files to be listed and selected in program if file is not specified (ls and sel commands)
 - Multi file operations?
 - Find and repalce
 - Termios based interactive edit mode.
 - Config file ~/.jedit/config
 - Clipboard
 - Undo

Eventual goal?
Seperate input parsing and command history library?

[![Elite 1337 rank](https://www.elite-1337.app/api/card/269997.svg?t=RjMELWrQimI8NzY3QcJKIrTps_5FSQiIDXVEZs7pW8o&crt=1)](https://www.elite-1337.app)

_This project has been created as part of the 42 curriculum by ajamlily._

# get_next_line

## Description
Get Next Line is a C project whose goal is to implement a function capable of reading a file descriptor one line at a time. Repeated calls to the function allow the user to read an entire file or the standard input without loading the whole content into memory at once.

The function uses a static variable to preserve unread data between calls and reads data in chunks whose size is defined by BUFFER_SIZE. Each returned line is dynamically allocated and includes the newline character (\n) when present. The project focuses on file descriptors, buffer management, static variables, dynamic memory allocation, and memory-leak prevention.

Develop and test a multiple instance circular queue implemented using a circular singly linked list to store and restore data of type int according to the requirements bellow:

1) The module shall have a create function to create an instance
* Size of a queue is passed to this function and it shall be greater than 2
* The nodes shall be created and linked in this function
2) The module shall have a function to write data into a queue
* If the queue is full then the oldest data shall be overwritten
* No node shall be created or deleted
3) The module shall have a function to read data from a queue
* No node shall be created or deleted
4) The module shall have a function to make a queue empty
* No node shall be created or deleted
5) The module shall have a function to get size of a queue
6) The module shall have a function to return number of data elements stored in a queue
7) The module shall have a function to check if a queue is full or not
8) The module shall have a function to resize a queue
* No queue shall be created 
* The new size shall also be greater than 2
* In the case you need to delete node(s) which hold data element(s), nodes holding the oldest data element(s) shall be deleted.
9) The module shall have a destroy function to release the allocated memory for an instance
10) The dynamic memory shall be managed properly
11) The module shall be tested using assertion

Run:
gcc queue.c test_queue.c -o test_queue
./test_queue

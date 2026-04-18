

A data structures project implementing various data structures and indexing techniques for a customer service system.

## Project Structure

- **customer_service.cpp** - Main implementation with doubly linked lists, AVL trees, hash tables, and group indexing

## Data Structures Implemented

- **Doubly Linked List** - Main data storage with iterator support
- **AVL Tree** - Binary search tree for efficient user ID indexing
- **Hash Table (Integer Keys)** - Double hashing collision resolution
- **Hash Table (String Keys)** - Chaining-based collision resolution
- **GroupHASH** - Hash table for grouping users by attributes (Country/Type)
- **grpAVL** - AVL tree for group-based indexing with generic templates
- **MinHeap** - Priority queue implementation

## User Class

Stores customer information with attributes:
- UserID (int)
- UserName (string)
- Email (string)
- Country (string)
- Type (string)


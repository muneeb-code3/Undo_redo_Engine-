1. What it works: Task management with infinite undo/redo functionality.
2. What it uses: The Command Pattern, `std::stack`, and C++17 `std::unique_ptr`.
3. How it works: Commands are encapsulated into unique pointers and shifted between LIFO stacks upon execution.

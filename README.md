# Longest Line in a Binary Image (C)

## Task

- Implement a module that represents a queue, built as a static library.
- Write a program that loads an image from a file as a matrix of zeros and ones.
- Implement a module that finds the longest line in the image and returns its
  length in pixels.
- Take into account that the maximum function call depth on the target embedded
  processor is 4.

## Solution

### Queue module

The queue module (`queue.c`) contains the queue structure and the functions
for managing it. It is generic: the programmer can create a queue of elements
of any type. When initializing a queue, you pass an array of elements, the
size of a single element and the total number of elements.

The caller passes an existing array for two reasons:

- it avoids dynamic memory allocation, which is undesirable on an embedded
  processor;
- the queue does not reserve a fixed maximum number of elements up front, so
  no memory is wasted when there are fewer elements than the maximum.

The queue keeps an extra variable with the current number of elements, so
every slot in the queue can be used. This favours execution speed over memory
usage, since the structure has one additional variable.

### Loading the image

The image is loaded from a binary file created by the `create_picture.c`
module. The image contains only the values 0 and 1, so it is stored using the
smallest type available on the target architecture, `uint_least8_t`.

`main.c` and `create_picture.c` include the `config.h` header, which defines
the image height, width and file name. Based on these values, the preprocessor
selects the type used for image coordinates and for the line length. This
saves memory when the image is small.

### Finding the longest line

The longest line is found with a BFS (breadth-first search) algorithm. BFS
needs to remember which pixels have already been visited, so a separate
`visited` matrix is used. The alternative was to overwrite values in the input
image, but a separate matrix keeps the input image unchanged.

The longest line is defined as the largest connected component of ones in the
image. The `find_longest_line()` function returns its length. To keep track of the
visited ones, a `Pixel` structure holds the coordinates of a single pixel.

The maximum function call depth is 4:

```
main() -> find_longest_line() -> push_queue() / pop_queue() -> memcpy()
```

## MISRA rules

- **Rule 5.7** – *No identifier name should be reused.* This rule is not
  followed for the loop variables `i` and `j`. The rule is only advisory, and
  declaring the variables inside the `for` loops keeps the code cleaner.
- **Rule 20.9** – *The input/output library `<stdio.h>` shall not be used in
  production code.* This rule is not followed, because the results have to be
  printed to the screen to check them. Writing them to a file instead would
  use additional memory. The key functions (the queue functions and the
  longest-line search) contain no `printf` or `scanf` calls.

## Testing

### File errors

1. Opening a file that does not exist: the program prints `Couldn't open file.`
   and exits immediately.
2. A file containing a 5×5 matrix was created, then the `#define` values were
   changed to 6×6. Running `main.c` printed `File %s is too short.` and the
   program exited.

### Queue module

A test script was written to check the queue module:

1. The module works with different element types (`int`, `char`, …).
2. When the queue is full, `push_queue()` returns `FALSE` and the new element
   is not added.
3. When the queue is empty, `pop_queue()` returns `FALSE`.
4. Head and tail move correctly and never go out of bounds.

### Images

The program returned correct results for:

1. both diagonals;
2. a matrix of only zeros;
3. a matrix of only ones;
4. a matrix with several lines of the same length;
5. lines shaped like the letters U and L;
6. various random images generated with `rand()`.

## Building and running

1. In the `config.h` header, set the image size (`HEIGHT`, `WIDTH`) and the
   image file name.
2. From the `napredni-C-projekat` directory, first build and run the
   `create_picture.c` module:

   ```
   gcc src/create_picture.c -I include -o pic
   ./pic
   ```

3. Then build and run the main program:

   ```
   gcc src/main.c src/longest_line.c -L lib -lqueue -I include -o program
   ./program
   ```

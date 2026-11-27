*This project has been created as part of the 42 curriculum by zahmamed and mohadj-a.*

# Push_swap_project

## 1. Description

**Push_swap** is a project that consists of creating a program capable of sorting a sequence of integers using two stacks, Stack A and Stack B, and a limited set of operations.

The program receives its input through command-line arguments (`argc` and `argv`), validates the input, converts the valid values into integers, and organizes them into a data structure.

The main objective is to sort all the integers in ascending order while using as few operations as possible.

The program prints the sorting instructions to the standard output.

For this project, we divided the work into several main parts:

- Input validation and parsing.
- Data structure design.
- Stack operations.
- Sorting strategies.
- Benchmark and performance analysis.

Each part has its own responsibility.

---

## 2. Input Validation and Parsing

*Parsing and input validation developed by zahmamed.*

Before sorting anything, we must first understand what the program receives.

The input comes from two parameters:

- `argc`: the number of command-line arguments.
- `argv`: an array of strings containing these arguments.

Mathematically:

**argc = 1 + number of additional command-line arguments**

The argument indexes are:

`0 ≤ i < argc`

And:

`argv[0] = program name`

`argv[argc] = NULL`

### 2.1. First condition: number of arguments

The first step is to check how many arguments the program receives.

The minimum value is:

**min(argc) = 1**

This means the program was executed without any additional argument.

Example:

`./push_swap`

In this situation, the program must terminate silently.

Otherwise, it continues with input validation.

### 2.2. Strategy and benchmark flags

Our implementation supports several optional flags.

**Strategy flags:**

- `--simple`
- `--medium`
- `--complex`
- `--adaptive`

**Benchmark flag:**

- `--bench`

To avoid ambiguous configurations, we defined two constraints:

**Number of strategy flags ≤ 1**

**Number of benchmark flags ≤ 1**

Therefore:

`strategy_flags > 1 => Error`

`benchmark_flags > 1 => Error`

Examples:

| Input                                  | Result|
|----------------------------------------|-------|
| `--simple 3 2 1`                       | Valid |
| `--medium --bench 3 2 1`               | Valid |
| `3 --adaptive 2 1`                     | Valid |
| `--simple --complex 3 2 1`             | Error |
| `--bench --bench 3 2 1`                | Error |

We created two functions to handle these constraints.

**ft_count_flags()**

Counts the strategy flags received in `argv`.

**ft_count_bench()**

Counts the occurrences of `--bench`.

The general decision is:

```text
                   START
                     |
                     v
                Check argc
                     |
              +------+------+
              |             |
           argc == 1     argc >= 2
              |             |
              v             v
          Return 0      Count flags
          (silent)           |
                       +-----+-----+
                       |           |
                     VALID       INVALID
                       |           |
                       v           v
                    PARSING     Error (fd 2)
```

This first validation helps us reject invalid flag combinations before processing the integers.

### 2.3. Parsing algorithm

Once the general input conditions are valid, we process each argument.

The main idea is simple:

**Validate → Convert → Check duplicates → Allocate → Insert**

For example:

`argv[i] = "+42"`

Our parsing algorithm follows this process:

```text
                     argv[i]
                        |
                        v
                ft_special_check()
                        |
                  Valid integer
                     string?
                        |
                +-------+-------+
                |               |
               YES              NO
                |               |
                v               v
          ft_check_atoi()     ERROR
                |
          Convert to int
          Check INT_MIN
          Check INT_MAX
                |
           +----+----+
           |         |
          VALID    INVALID
           |         |
           v         v
       ft_check_dup ERROR
           |
     Already exists?
           |
      +----+----+
      |         |
     NO        YES
      |         |
      v         v
 ft_create_node ERROR
      |
      v
 ft_create_stack
      |
      v
   STACK A
```

### 2.4. Why this validation order?

Each step protects the next one.

**Step 1 — String validation**

The argument must represent a valid integer.

Examples:

- `"42"` → Valid
- `"+42"` → Valid
- `"-42"` → Valid
- `"42abc"` → Invalid
- `"+"` → Invalid

**Step 2 — Integer conversion**

A valid numeric string must be converted into an integer.

We must respect the range of a signed 32-bit integer:

`INT_MIN = -2147483648`

`INT_MAX = 2147483647`

Any value outside this range is rejected.

**Step 3 — Duplicate detection**

Before creating a node, we verify that the value does not already exist in Stack A.

For example:

`./push_swap 10 20 30 20`

The value `20` appears twice.

Result: `Error`

**Step 4 — Node creation**

If the value is valid and unique, we allocate a new node.

**Step 5 — Stack construction**

Finally, we insert the new node into Stack A.

The main principle is:

**Never insert invalid data into the stack.**

If an error occurs, the program must release the allocated memory and terminate correctly.

---

## 3. Data Structure Design

*Data structure design by zahmamed.*

Before implementing the sorting algorithms, I focused on two important questions:

1. What type of operations will the project perform on the data?
2. Which data structure is best suited to these operations?

The project is based on stack manipulation using operations such as:

`sa`, `sb`, `pa`, `pb`, `ra`, `rb`, `rra`, `rrb`, etc.

For this reason, I decided to represent the stacks using **singly linked lists**.

### 3.1. Why a linked list?

A linked list allows us to organize elements as nodes connected through pointers.

Each node contains:

- `content`: the integer value.
- `rang`: a rank used for sorting.
- `next`: a pointer to the next node.

The representation of a node is:

```text
         +----------------+
         |    content     |
         +----------------+
         |      rang      |
         +----------------+
         |     *next      |------+
         +----------------+      |
                                 v
                              NEXT NODE
```

Each node points to the next element.

The last node points to `NULL`.

### 3.2. Stack A representation

After parsing the input:

`./push_swap 30 10 20`

Our initial Stack A looks like this:

```text
STACK A

 head_a
   |
   v
+----+      +----+      +----+
| 30 | ---> | 10 | ---> | 20 | ---> NULL
+----+      +----+      +----+

STACK B

 head_b ---> NULL
```

This representation makes it possible to manipulate nodes through their links.

### 3.3. Why not simply use an array?

Arrays provide direct access to elements by their indexes.

For example:

`array[99]`

This operation allows us to access the 100th element directly.

However, Push_swap is not mainly about accessing arbitrary elements.

It is about moving, swapping, pushing and rotating elements between two stacks.

A linked list allows us to implement several of these operations by changing pointers instead of shifting all values inside an array.

For example, the `ra` operation moves the first node to the bottom of Stack A.

```text
BEFORE ra:

head_a
   |
   v
  30 ---> 10 ---> 20 ---> NULL


AFTER ra:

head_a
   |
   v
  10 ---> 20 ---> 30 ---> NULL
```

The `rra` operation performs the opposite rotation: it moves the last node to the top.

One important detail is that not every operation takes constant time in a singly linked list. Without a tail pointer, some rotations require traversing the list.

Even with this limitation, a linked list is a useful representation for implementing and understanding the stack operations required by Push_swap.

---

## 4. Global Program State

I also wanted to keep the information required by the program in one central structure.

While studying C, I learned how structures can group related data, including the internal state managed by mechanisms such as `va_list`.

This encouraged me to use a dedicated structure to keep track of the Push_swap state.

Our structure is called **t_push**.

It contains four main fields:

| Field | Purpose | Initial value |
|---|---|---|
| `head_a` | Pointer to Stack A | `NULL` |
| `head_b` | Pointer to Stack B | `NULL` |
| `strg` | Selected sorting strategy | `0` |
| `bench` | Benchmark option | `0` |

Initial representation:

```text
+--------------------------------------------------+
|                      DATA                        |
+------------+------------+------------+-----------+
|  Stack A   |  Stack B   |    strg    |   bench   |
+------------+------------+------------+-----------+
|    NULL    |    NULL    |     0      |     0     |
+------------+------------+------------+-----------+
```

### 4.1. Why use one central structure?

The goal is to simplify the communication between different parts of the program.

Instead of passing several independent variables to each function, we can pass a pointer to `t_push`.

This allows the functions to access or update:

- The current state of Stack A.
- The current state of Stack B.
- The selected sorting strategy.
- The benchmark configuration.

The structure does not replace the linked lists. It stores the pointers to them and the additional information required by the program.

This design also helps us separate responsibilities between parsing, sorting and benchmarking.

---

## 5. Stack Operations

Once the input has been validated and Stack A has been created, the next objective is to sort the integers.

Push_swap provides a limited set of instructions.

| Operation | Description |
|---|---|
| `sa` | Swap the first two elements of Stack A |
| `sb` | Swap the first two elements of Stack B |
| `ss` | Perform `sa` and `sb` together |
| `pa` | Push the top element of B onto A |
| `pb` | Push the top element of A onto B |
| `ra` | Rotate Stack A upward |
| `rb` | Rotate Stack B upward |
| `rr` | Rotate both stacks upward |
| `rra` | Reverse rotate Stack A |
| `rrb` | Reverse rotate Stack B |
| `rrr` | Reverse rotate both stacks |

The objective is to combine these instructions efficiently to obtain a sorted Stack A.

**Important:** The program prints the instructions used to sort the values, one instruction per line.

The number of operations is important because the project evaluates the efficiency of the sorting strategy.

---

## 6. Our Programming Approach

Our development approach is based on a principle:

**Divide and Conquer.**

Instead of creating one large function that manages everything, we divide the program into smaller functions.

Each function has a clear responsibility.

```text
                  PUSH_SWAP
                      |
         +------------+-------------+
         |            |             |
         v            v             v
       PARSING      STACKS       SORTING
         |            |             |
         v            v             v
      Validate      Create       Select
      Convert       Insert       Strategy
      Duplicates    Swap         Execute
      Errors        Push         Operations
                    Rotate
                                   |
                                   v
                               BENCHMARK
```

This separation makes the project easier to:

- Understand.
- Test.
- Debug.
- Maintain.
- Improve.

It also makes teamwork easier because different parts of the project can be developed and reviewed independently.

Our goal is not only to produce a working program, but also to understand every decision behind its implementation.

---

## 7. Sorting Strategies and Benchmark

*Complex sorting, adaptive selection, and benchmark reporting developed by mohadj-a. The sorting strategies were integrated and tested collaboratively.*

After parsing, Stack A contains the input integers and Stack B is empty. The sorting part produces a sequence of valid Push_swap instructions, with the smallest value at the top of Stack A at the end. We implemented four selectable strategies and a special optimization for small stacks.

### 7.1. Sorting strategy overview

| Flag | Algorithm | Complexity class in Push_swap operations |
|---|---|---|
| `--simple` | Minimum extraction / Selection Sort | O(n²) |
| `--medium` | Rank-based Bucket Sort | Target: O(n√n) |
| `--complex` | Binary LSD Radix Sort | O(n log n) |
| `--adaptive` | Selection based on initial disorder | Depends on the disorder regime |

The number of **Push_swap operations generated** is the primary complexity measure required by the subject. This differs from the time spent by C functions scanning the linked lists.

### 7.2. Simple strategy — minimum extraction

Our simple strategy repeatedly extracts the smallest element from Stack A:

1. Traverse Stack A to locate its minimum value.
2. Measure the position of that element and the current stack size.
3. Rotate with `ra` or reverse-rotate with `rra`, choosing the shorter direction.
4. Move the minimum to Stack B with `pb`.
5. Repeat until Stack A is empty, then move every element back with `pa`.

The values are extracted in increasing order, so pushing them onto B and then returning them to A produces an ascending Stack A. Repeated minimum searches and rotations give this approach a quadratic upper bound in generated operations: **O(n²)**.

### 7.3. Medium strategy — rank-based buckets

The medium strategy groups elements by rank rather than their original integer values. Rank `0` belongs to the smallest integer and rank `n - 1` to the largest. This also makes negative and positive values easy to handle uniformly.

The algorithm:

1. Assigns a rank to each node by counting how many input values are smaller.
2. Chooses a bucket size close to `√n`.
3. Traverses Stack A and moves elements from the current rank bucket to B using `pb`; otherwise, it rotates A using `ra`.
4. Once all buckets are transferred, reconstructs Stack A by locating the highest remaining rank in B.
5. Uses `rb` or `rrb` to bring that element to the top of B with fewer rotations, then executes `pa`.

This bucket-based design targets the **O(n√n)** operation class. Its actual operation count also depends on the rotations needed while rebuilding A, so this stage is important to analyze and benchmark.

### 7.4. Complex strategy — binary LSD Radix Sort

The complex strategy uses **Least Significant Digit (LSD) binary Radix Sort**. It operates on ranks rather than directly on signed integers, which avoids difficulties with negative values and large gaps between numbers.

For each bit, beginning with the least significant one:

1. Examine the current bit of the rank at the top of A.
2. If that bit is `0`, execute `pb` to move the element to B.
3. If that bit is `1`, execute `ra` to keep it in A while preserving the processing order.
4. Process every element belonging to the current pass.
5. Move every element from B back to A with `pa`.

The same procedure continues for the required number of bits. With `n` ranked elements, there are **O(log n)** bit passes and **O(n)** generated operations per pass, resulting in **O(n log n)** Push_swap operations.

Ranking itself involves C comparisons, but those comparisons do not generate Push_swap instructions. This distinction matters when explaining the project's operation-based complexity model.

### 7.5. Adaptive strategy — choosing from the initial disorder

Adaptive sorting is the default when no strategy flag is given. Before performing any sorting operation, we calculate how disordered the initial Stack A is.

An **inversion** is a pair of elements in which the earlier value is larger than the later one. We compare each element with all elements following it and count these inversions.

For `n` distinct elements, the number of possible pairs is:

`total_pairs = n × (n - 1) / 2`

Our disorder metric is:

`disorder = inversions / total_pairs`

A sorted stack has disorder `0`, a reverse-sorted stack has disorder `1`, and other inputs fall between those values. When the stack has fewer than two elements, the disorder is defined as `0` to avoid division by zero.

We use the thresholds required by the subject:

| Initial disorder | Internal algorithm | Target operation complexity |
|---|---|---|
| Below 20% | Simple / Selection Sort | O(n²) |
| 20% to below 50% | Medium / Bucket Sort | O(n√n) |
| 50% or higher | Complex / Binary Radix Sort | O(n log n) |

The low-disorder branch uses a simple baseline method. The medium branch uses rank buckets to group values, while the high-disorder branch uses binary Radix passes for more predictable scaling on larger inputs.

**Complexity rationale:** the adaptive selector delegates to one of the three implementations, so its generated-operation complexity follows the chosen regime. The additional disorder measurement scans pairs in C without emitting Push_swap operations. The nodes representing both stacks require **O(n)** storage; sorting reuses these nodes with a small amount of auxiliary state.

### 7.6. Optimization for small stacks

When the input has at most five elements, we use a dedicated small-stack sorting routine:

- **2 elements:** swap with `sa` when necessary.
- **3 elements:** inspect the ordering of the three values and choose a short combination of swaps or rotations.
- **4 or 5 elements:** move the smallest one or two values to B, sort the remaining three, and restore the extracted values with `pa`.

The program also checks whether the input is already sorted. If it is, no sorting operations are printed. For small inputs, this optimization can replace the general sorting procedure even when a strategy flag was selected; the flag still identifies the requested strategy family.

### 7.7. Benchmark mode (`--bench`)

The optional `--bench` flag reports statistics **after sorting**. Sorting instructions go to **standard output (`stdout`)**, while benchmark information goes to **standard error (`stderr`)**, so the operation stream remains compatible with the checker.

The benchmark includes:

- Initial disorder as a percentage with two decimal places.
- Selected strategy and its theoretical operation-complexity class.
- Total number of instructions generated.
- Individual counts for all 11 operations: `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`.

For example, the input `5 3 1 4 2` in adaptive mode produced eight operations in our test. The intended benchmark presentation is:

```text
[bench] disorder: 70.00%
[bench] strategy: Adaptive / O(n log n)
[bench] total_ops: 8
[bench] sa: 0  sb: 0  ss: 0  pa: 2  pb: 2
[bench] ra: 4  rb: 0  rr: 0  rra: 0  rrb: 0  rrr: 0
```

The `Adaptive` label describes the selected mode, while its displayed complexity class reflects the internal strategy selected from the disorder threshold. With five or fewer elements, the dedicated small-stack routine may perform the actual operations.

### 7.8. Sorting and performance validation

We tested the sorting algorithms with the provided `checker_linux` and measured their generated operation counts. The numbers below come from individual random inputs, not worst-case guarantees.

| Strategy | 100 elements (sample) | 500 elements (sample) |
|---|---:|---:|
| Simple | 1,515 | 31,341 |
| Medium | 789 | 7,971 |
| Complex | 1,084 | 6,784 |
| Adaptive | 789 | 6,784 |

All four strategies returned `OK` on these sample inputs. We also ran **608 exhaustive small-stack checks** across permutations of 2–5 elements and four flags, followed by **10 additional random 500-element checker tests** for the medium strategy; all returned `OK`.

Valgrind detected **0 memory errors and 0 bytes still allocated at exit** in the tested scenarios, including a 500-element complex-sort run and an invalid-input cleanup case. These results support our validation but do not replace further edge-case and worst-case testing.

---

## 8. What We Learned

Push_swap is more than a sorting project.

It is an opportunity to practice:

- C programming and memory management.
- Input validation and error handling.
- Linked lists and pointer manipulation.
- Stack-based algorithms.
- Algorithmic complexity and optimization.
- Modular programming and teamwork.

One of the most important lessons from this project is that **choosing an appropriate data representation and separating responsibilities can make an algorithm easier to develop, understand and improve.**

Our objective is not simply to make Push_swap work, but to understand how and why it works.

---

## 9. Instructions

### 9.1. Compilation

To compile the project, open a terminal in the project directory and run:

`make`

This command compiles the source files, builds the `ft_printf` library, and generates the `push_swap` executable.

Other available commands:

| Command | Description |
|---|---|
| `make` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove object files, generated libraries and the executable |
| `make re` | Rebuild the entire project |

### 9.2. Execution

The program receives a list of integers as arguments.

Example:

`./push_swap 4 2 3 1`

The program prints the operations required to sort the integers.

### 9.3. Available Options

Our implementation supports four sorting strategies and an optional benchmark mode.

| Flag        | Description                             |
|-------------------------------------------------------|
| `--simple`  | Use the simple sorting strategy         |
| `--medium`  | Use the medium sorting strategy         |
| `--complex` | Use the complex sorting strategy        |
| `--adaptive`| Automatically select a sorting strategy |
| `--bench`   | Enable benchmark information            |

Examples:

`./push_swap --simple 4 2 3 1`

`./push_swap --medium 4 2 3 1`

`./push_swap --complex 4 2 3 1`

`./push_swap --adaptive --bench 4 2 3 1`

Only one strategy flag and one benchmark flag are allowed.

### 9.4. Error Handling

The program must handle invalid inputs correctly.

Examples of invalid inputs:

- Non-numeric arguments.
- Duplicate integers.
- Integers outside the allowed range.
- Multiple strategy flags.
- Repeated benchmark flags.
- Invalid or unsupported arguments.

In case of invalid input, the program prints `Error` to standard error (`fd = 2`) and exits.

If no arguments are provided, the program exits silently.

---

## 10. Testing and Validation

Testing is an important part of our development process.

We focus on the following cases.

**Input validation**

- No arguments.
- One integer.
- Already sorted integers.
- Negative and positive integers.
- Duplicate values.
- Invalid characters.
- Integer overflow and underflow.
- Invalid combinations of flags.

**Sorting validation**

- Verify that the final Stack A is sorted.
- Verify that Stack B is empty.
- Verify that only authorized operations are printed.
- Verify that operations are executed correctly.
- Compare the number of operations used by different strategies.

**Memory management**

- Verify that allocated memory is properly released.
- Check for memory leaks.
- Check for invalid memory access.
- Check allocation failure handling.

**Performance**

Our objective is to minimize the number of sorting operations while preserving correctness.

We compare the different strategies to understand their advantages and limitations.

---

## 11. Resources

Several resources helped us understand the theoretical and practical concepts involved in Push_swap.

### 11.1. Official Documentation

**42 Push_swap Subject**

The official project subject is our main reference for understanding the requirements, authorized operations, input validation rules and performance constraints.

**GNU Make Manual**

https://www.gnu.org/software/make/manual/make.html

Used to understand Makefiles, compilation rules, dependencies, static libraries and linking.

**Linux Manual Pages**

https://man7.org/linux/man-pages/

Useful for understanding C functions, system calls and memory management.

**C Reference**

https://en.cppreference.com/w/c

Used as a reference for C language concepts and standard library behavior.

### 11.2. Algorithms — Abdul Bari

**Abdul Bari — Algorithms Lectures (YouTube)**

https://www.youtube.com/@abdul_bari

Abdul Bari's algorithm lectures were an important learning resource for understanding algorithmic reasoning and complexity.

The main concepts studied include:

- Difference between an algorithm and a program.
- Time complexity and space complexity.
- Best-case, worst-case and average-case analysis.
- Upper and lower bounds.
- Comparison of algorithms based on input size.
- Understanding how algorithm performance changes when the number of elements increases.

These concepts helped us think about an important question in Push_swap:

**How can we reduce the number of operations required to sort a given input?**

The goal was not simply to select a sorting strategy, but to understand why one strategy may be more efficient than another depending on the input.

### 11.3. Main Technical Concepts

The main concepts explored during the project include:

- Singly linked lists.
- Pointers and dynamic memory allocation.
- Stack data structures.
- Sorting algorithms.
- Time and space complexity.
- Algorithmic optimization.
- Static libraries.
- Compilation and linking.
- Modular programming and separation of responsibilities.

### 11.4. Use of Artificial Intelligence

ChatGPT was used as a learning and support tool during the project.

Its main purposes were:

- Understanding technical concepts.
- Discussing algorithms and data structures.
- Reviewing reasoning and identifying possible edge cases.
- Understanding Makefile compilation and linking.
- Practicing technical questions similar to peer evaluations at 42.
- Improving the English writing and organization of this README.

The implementation, technical decisions, testing and final validation remain the responsibility of the project contributors.

---

## 12. Team Contributions

This project was developed collaboratively by:

### zahmamed

- Input parsing and validation.
- Strategy and benchmark flag validation.
- Duplicate detection and integer conversion checks.
- Linked-list data structure design.
- Integration of the `ft_printf` library.
- Technical documentation and README organization.

### mohadj-a

- Binary LSD Radix Sort (`--complex`), including rank-based bit processing.
- Adaptive selection using the initial inversion-based disorder metric.
- Dedicated sorting optimizations for stacks of 2–5 elements.
- Benchmark reporting, operation counters, and sorting validation.

### Collaborative Work

- Integration of the different project components.
- Testing and debugging.
- Reviewing the sorting results.
- Performance analysis.
- Final project validation.

---
# for testing:

#include "push_swap.h"

int	main(int argc, char **argv)

{

	return (push_swap(argc, argv));

}

## 13. Final Objective

The main objective of Push_swap is not only to sort integers, but also to understand how to design an efficient solution using limited operations.

Through this project, we aim to improve our understanding of algorithms, data structures, memory management, and collaborative software development.

Our development philosophy is simple:

**Understand the problem → Divide responsibilities → Implement → Test → Optimize.**

The final goal is to build a reliable, efficient and well-structured program while understanding every important technical decision behind it.
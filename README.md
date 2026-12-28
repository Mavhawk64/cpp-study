# cpp-study

Deliberate practice in low-level, modern C++ (C++17/20), working toward
high-assurance scientific and aerospace software.

Every line of C++ here is written by hand. AI is used only as a tutor: it sets
problems, asks questions, and reviews finished work. The exceptions are
two small AI-written helpers: `run.sh`, which compiles and runs a file or
directory, and `index.html`, which displays these Markdown files.
The rules it follows are in [AGENTS.md](AGENTS.md). All material is public and
unclassified, and all data is synthetic.

## How a session works

1. Ask for the next challenge, or open the current one in [exercises/](exercises/README.md).
2. Do the paper work first: the math puzzle and the predictions.
3. Write the tests from the specification, then the implementation.
4. Build with strict warnings, and run under sanitizers.
5. Write short notes: what you predicted, what happened, and why.
6. Ask for a review. Fix the findings yourself.

Useful requests: `next challenge`, `hint`, `stronger hint`, `review 001`,
`explain <concept>`, `quiz me`, `mock interview`.

## Reading these files in a browser

From the repository root, run `python3 -m http.server -b 127.0.0.1 8000`, then
open <http://127.0.0.1:8000>. New exercises are listed automatically.

## Roadmap

Stages overlap, and the order can change based on what reviews turn up.

| Stage | Focus | Ready to move on when you can... |
|---|---|---|
| 1. Foundations | Compilation and linking, integer behavior, object representation, undefined behavior | Explain each step from source to executable, and spot common UB by reading |
| 2. Memory and lifetime | Pointers, references, storage duration, alignment, RAII, copy and move | Write a resource-owning type that is correct when exceptions are thrown |
| 3. Data structures | Dynamic arrays, ring buffers, hash tables, arenas, iterators, templates | Build a container with stated invariants, guarantees, and complexity |
| 4. Numerical methods | Floating point, error analysis, summation, root finding, linear algebra, ODEs | Predict an error bound and show that measurements agree with it |
| 5. Concurrency | Threads, mutexes, condition variables, atomics, the memory model | Argue that code is race-free using happens-before |
| 6. Performance | Measurement, caches, data layout, vectorization, reading assembly | Back every optimization with a hypothesis and a measurement |
| 7. High assurance | Bounded resources, error handling, requirements traceability, coverage, coding standards | Defend a component in a review, from requirements to test evidence |

Debugging and testing run through every stage.

## Working without AI

The goal is to be effective where AI tools are prohibited, so practice that way:

- Keep inline AI off. `.vscode/settings.json` does this for VS Code.
- Attempt each exercise with only a compiler, a debugger, and reference
  documentation before asking for a hint.
- Record the hints you used. Fewer over time is the best sign of progress.
- Regularly redo an old exercise from a blank file, with no notes.

## References

- [cppreference](https://en.cppreference.com/): language and library reference
- [C++ working draft](https://eel.is/c++draft/): the standard's wording. It
  tracks the latest draft, so check details against C++17/20.
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Compiler Explorer](https://godbolt.org/): compare generated assembly
- David Goldberg, "What Every Computer Scientist Should Know About
  Floating-Point Arithmetic" (1991)

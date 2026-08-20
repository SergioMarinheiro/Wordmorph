# Word Morph

Finds the least-cost path between two words in a dictionary, written in **C**. Each step
substitutes one or more characters, every intermediate word must exist in the dictionary,
and the cost of a step is the **square of the number of characters substituted**. Built for
Algoritmos e Estruturas de Dados (Algorithms and Data Structures) at Instituto Superior
Tecnico, 2016/2017.

## The problem

Given `carro` and `pista`, one valid path substitutes a single character at a time:

```
carro -> corro -> corto -> porto -> porta -> posta -> pista
```

Six single mutations, so the cost is 6 (1 squared each).

Allowing two characters per mutation gives a shorter path with **more** cost:
`carro -> corto -> porta -> pista` is three double mutations, so 12 (2 squared each).
Substituting all five characters at once costs 25. Squaring the number of substitutions is
what makes many small steps cheaper than a few large ones, and is what turns this into a
shortest-path problem rather than a word puzzle.

Each problem also carries a limit on how many characters a single mutation may substitute.

## Usage

```bash
make
./wordmorph <name>.dic <name>.pal
```

| File | Contents |
| ---- | -------- |
| `.dic` | The dictionary. Unaccented, unhyphenated Latin characters. Not necessarily sorted, and not necessarily one word per line. |
| `.pal` | One problem per line: start word, end word, and the maximum characters a single mutation may substitute. |
| `.path` | Written by the program, named after the `.pal` file. |

Output gives the start word followed by the total cost, then each word of the path. When no
path exists the cost is `-1` and only the two words are printed:

```
carro 6              absolutamente -1
corro                transpirantes
corto
porto
porta
posta
pista
```

Invalid arguments, wrong extensions or missing files cause a silent exit with no output file.

## How it works

**One graph per problem size, not one graph for the whole dictionary.** Words only ever
transform into words of the same length, so the dictionary is split into a table per word
length, and only the lengths that actually appear in the `.pal` file are built.

**Edges are filtered as they are created.** `GetWeight` compares two words character by
character and abandons the comparison as soon as the count exceeds the problem's limit,
returning a sentinel instead of a weight. An edge is only inserted when its cost is within
that limit, which keeps the graph sparse.

**Adjacency lists, not an adjacency matrix.** Because of that filtering most word pairs are
never connected, so a matrix would allocate mostly empty space.

**Dijkstra with a heap.** The search uses a binary heap as the priority queue rather than
scanning for the minimum vertex on every iteration.

Both limits in the assessment were hard: each test had to finish in under **60 seconds** and
stay under **100 MB** peak memory, which is why the graph is filtered during construction
rather than built and then pruned.

## Layout

| Module | Responsibility |
| ------ | -------------- |
| `main.c` | Argument count check, entry point |
| `start.c` | Reads both input files, drives the solve, writes the output |
| `tables.c` | Word tables grouped by length |
| `graph.c` | Graph construction, edge weights, adjacency lists |
| `dijkstra.c` | Binary heap and shortest-path search |
| `LinkedList.c` | Generic linked list used by the graph |
| `utils.c` | File handling, extension checks, problem parsing |
| `defs.h` | Shared constants |

Built with `gcc -O3 -Wall -ansi`. `make clean` removes the objects and the binary.

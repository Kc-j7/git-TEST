# Document Search and Information Retrieval System in C

COMP1028 Group Coursework (Autumn 2026) · Group **Damn G Code**
Ding Yueyang (Leader, 20902207) · Ge Chunrong (20907730) · Chen Yixuan (20900786)

A console search engine written in standard C (C99, standard library only). It loads a document
collection, builds an inverted index, ranks documents for a keyword query by term frequency,
and saves results to `report.txt`.

## 1. Prepare the dataset

The program reads the list of documents from `manifest.txt` (one relative path per line).
The committed `manifest.txt` lists all 737 BBCSport documents in the form
`data/bbcsport/<category>/<nnn>.txt`, so place the dataset like this:

```
<project folder>/
├── manifest.txt
└── data/
    └── bbcsport/
        ├── athletics/ 001.txt ...
        ├── cricket/ ...
        ├── football/ ...
        ├── rugby/ ...
        └── tennis/ ...
```

To use another dataset, regenerate the manifest (macOS / Linux):

```
find data/bbcsport -name "[0-9]*.txt" | sort > manifest.txt
```

## 2. Build

Interactive program (menu):

```
gcc -Wall -std=c99 menu.c query.c report.c ir_adapter.c bridge.c loader.c search.c inverted_index.c -o search_system.exe
```

Benchmark program (linear scan vs inverted index on BBCSport):

```
gcc -Wall -std=c99 main.c loader.c search.c inverted_index.c -o bench.exe
```

On macOS / Linux, use `-o search.out` and `-o bench.out` instead.

## 3. Run

Run the program from the project folder, so that `manifest.txt` and `data/` are found:

```
search_system.exe (Windows)
./search.out      (macOS / Linux)
```

Menu options:

| Option | Function |
| --- | --- |
| 1 | Load Collection (reads every file listed in manifest.txt) |
| 2 | Build Index |
| 3 | Show Statistics |
| 4 | Search (multi-word query; top 10 results shown) |
| 5 | View Document |
| 6 | Save Results / Report (writes report.txt) |
| 7 | Exit |

Typical use: 1 → 2 → 4 → 6 → 7.

## 4. Source files

| File | Purpose | Main author |
| --- | --- | --- |
| `loader.h`, `loader.c` | Read manifest and document files into memory | Ge Chunrong |
| `search.h`, `search.c` | Linear and indexed search, TF scoring, insertion sort | Ge Chunrong |
| `bridge.h`, `bridge.c`, `ir_adapter.c` | Connect the menu (ir.h) to loader / search / index | Ge Chunrong |
| `main.c` | Benchmark driver | Ge Chunrong |
| `inverted_index.h`, `inverted_index.c` | Inverted index (word → document IDs and frequencies) | Ding Yueyang (lookup functions added by Ge Chunrong) |
| `tokenizer.h`, `tokenizer.c`, `test.c` | Tokenizer module and its standalone unit test | Ding Yueyang |
| `ir.h`, `menu.c`, `query.c`, `report.c` | Shared UI interface, menu, query processing, report export | Chen Yixuan |

Note: the interactive program normalises documents and queries with one rule (letters and digits,
converted to lowercase). `tokenizer.c` is built and tested separately with `test.c`.

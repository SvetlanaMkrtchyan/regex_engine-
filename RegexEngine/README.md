# Regex Engine

## 1. Project goal

This project is an educational **Regex Engine** written in C++20.

The project includes a console program that lets the user type a regular expression at runtime and then:

1. Validates the expression
2. Tokenizes it (Lexer)
3. Parses it (recursive descent Parser)
4. Builds an Abstract Syntax Tree (AST)
5. Analyzes the tree
6. Prints the structure
7. Shows a clear error if the expression is invalid

The regex is **never hardcoded**. The user enters it while the program is running.

On top of that, it matches text against the pattern and provides a Qt GUI with a small SQLite history database.

## 2. What a regex is

A **regular expression** (regex) is a compact pattern that describes a set of strings.

Examples:

- `a` matches the character `a`
- `abc` means `a` then `b` then `c` (concatenation)
- `a|b` means `a` or `b` (alternation)
- `a*` means zero or more `a` characters
- `[0-9]` means one digit

This engine implements a small, understandable subset. It does **not** use `std::regex` and it does not try to copy Python, JavaScript, or PCRE.

## 3. Supported regex syntax

| Feature | Example | Meaning |
| --- | --- | --- |
| Literal | `a`, `hello` | Exact characters |
| Concatenation | `abc` | One thing after another |
| Alternation | `a\|b` | One alternative or the other |
| Grouping | `(ab\|cd)` | Treat a part as one unit |
| Kleene star | `a*` | Zero or more |
| Plus | `a+` | One or more |
| Question mark | `a?` | Optional (zero or one) |
| Character class | `[abc]` | One of the listed characters |
| Character range | `[a-z]`, `[0-9]` | One character in the range |
| Negated class | `[^abc]` | One character that is not listed |
| Wildcard | `.` | Any single character |
| Escapes | `\*`, `\+`, `\?`, `\|`, `\(`, `\)`, `\[`, `\]`, `\.`, `\\` | Treat a special character as a literal |

Not supported: anchors (`^` / `$` outside a class), backreferences, `{n,m}` counts, lazy quantifiers, and Unicode classes.

## 4. Project architecture

```
User Input (console or Qt)
    ↓
Lexer        (string → tokens)
    ↓
Parser       (tokens → AST)
    ↓
AST          (tree of nodes)
    ↓
RegexAnalyzer + RegexMatcher
    ↓
Console / GUI output
    ↓
SQLite history (GUI)
```

## 5. Lexer

**Files:** `include/Lexer.h`, `src/Lexer.cpp`, `include/Token.h`, `src/Token.cpp`

The Lexer reads the regex string from left to right and produces tokens.

Example input: `a(b|c)*`

Tokens:

```
Literal(a)
LeftParen
Literal(b)
Alternation
Literal(c)
RightParen
Star
End
```

Escapes are handled in the Lexer. `\*` becomes `Literal(*)`, not a Star token.

## 6. Parser

**Files:** `include/Parser.h`, `src/Parser.cpp`

The Parser uses **recursive descent**. Each grammar rule is one function.

```
expression     := alternation
alternation    := concatenation ('|' concatenation)*
concatenation  := repetition+
repetition     := atom ('*' | '+' | '?')?
atom           := literal | group | characterClass | wildcard
group          := '(' expression ')'
characterClass := '[' '^'? classItems ']'
```

Only one repetition operator is allowed after an atom. `a**` is an error.

## 7. AST

**Files:** `include/AST.h`, `src/AST.cpp`

Node types:

- `LiteralNode` — one character
- `WildcardNode` — `.`
- `ConcatenationNode` — several parts in a row
- `AlternationNode` — several alternatives
- `RepetitionNode` — `*`, `+`, or `?`
- `GroupNode` — `(...)`
- `CharacterClassNode` — `[...]` or `[^...]`

Example for `a(b|c)*`:

```
Concatenation
├── Literal: a
└── Repetition: *
    └── Group
        └── Alternation
            ├── Literal: b
            └── Literal: c
```

`Group` is shown because parentheses are a real part of the pattern. The analyzer uses `GroupNode` to compute nesting depth.

## 8. Composite Pattern

**Where:** `AST.h` / `AST.cpp`

- **Component:** `ASTNode`
- **Composites:** `ConcatenationNode`, `AlternationNode`, `RepetitionNode`, `GroupNode`
- **Leaves:** `LiteralNode`, `WildcardNode`, `CharacterClassNode`

Every node implements `label()` and `children()`. Printing and analysis walk the tree through this common interface. A concatenation or alternation can contain any mix of child nodes. That is exactly what the Composite pattern is for.

The pattern is useful here because a regex is naturally a tree: “this part, then that part”, “this or that”, “repeat this”.

## 9. Factory Pattern

**Where:** `include/ASTFactory.h`, `src/ASTFactory.cpp`

`ASTFactory` is a **simple factory**. The Parser does not construct node classes directly. It asks the factory:

- `createLiteral`
- `createConcatenation`
- `createAlternation`
- `createRepetition`
- `createGroup`
- `createCharacterClass`
- `createWildcard`

This keeps node creation in one place. If matching or automata need extra data on nodes, creation can change inside the factory without rewriting the Parser.

There is only one factory class. There is no abstract factory hierarchy.

## 10. Regex Analyzer

**Files:** `include/RegexAnalyzer.h`, `src/RegexAnalyzer.cpp`

The analyzer visits every AST node and reports:

- whether the pattern contains alternation, grouping, repetition, a character class, or a wildcard
- how many literals it contains
- maximum grouping depth (how deeply parentheses are nested)
- a printed AST

## 11. Error handling

Invalid patterns throw `RegexException` with a specific message. The console program catches it, prints the error, and asks for another regex. It does not crash.

Examples:

| Input | Error |
| --- | --- |
| `a\|` | Alternation operator `\|` must have an expression after it. |
| `(a\|b` | Missing closing `)`. |
| `[abc` | Missing closing `]`. |
| `a**` | Multiple repetition operators are not allowed. |
| `()` | Empty group `()` is not allowed. |
| `*` | Repetition operator must follow an expression. |

## 12. How to build

Requirements: a C++20 compiler and CMake 3.16+.

From the project root:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=C:/Qt/6.11.2/mingw_64
cmake --build build
```

On Windows with Visual Studio you can also open the generated solution in `build/`.

## 13. How to run

After a successful build:

```bash
# Console application
./build/regex_engine_app

# Tests
./build/regex_engine_tests

# Qt GUI
./build/regex_engine_gui
```

On Windows, after building the GUI, deploy Qt DLLs and the SQLite plugin (once):

```bash
windeployqt --sql build/regex_engine_gui.exe
```

The history file is created next to the GUI executable: `regex_history.db`.

Visual Studio Debug build example:

```text
build\Debug\regex_engine_app.exe
build\Debug\regex_engine_tests.exe
```

You can also run tests with:

```bash
ctest --test-dir build --output-on-failure
```

If tree characters (`├──`, `└──`) look wrong in the Windows console, switch the console to UTF-8 (`chcp 65001`).

## 14. Example input / output

```text
========================================
          REGEX ENGINE
========================================

Enter a regular expression:
> a(b|c)*

----------------------------------------
RESULT
----------------------------------------

Tokens:
  Literal(a)
  LeftParen
  Literal(b)
  Alternation
  Literal(c)
  RightParen
  Star
  End

Status: VALID

Regex: a(b|c)*

Analysis:

Contains alternation: YES
Contains grouping: YES
Contains repetition: YES
Contains character class: NO
Contains wildcard: NO

Number of literals: 3

Maximum nesting depth: 1

AST:
Concatenation
├── Literal: a
└── Repetition: *
    └── Group
        └── Alternation
            ├── Literal: b
            └── Literal: c
----------------------------------------

Analyze another Regex? (y/n):
>
```

Invalid example:

```text
Enter a regular expression:
> a|

Status: INVALID

Error: Alternation operator '|' must have an expression after it.
```

Other useful test inputs:

- Valid: `abc`, `a|b`, `[a-z]`, `[0-9]+`, `[^abc]`, `.`, `a\.b`, `(ab|cd)*`
- Invalid: `(`, `)`, `|a`, `a**`, `[abc`, `[a-`, `()`, `a(b|c`

## 15. Matching, GUI, database

Matching, the GUI and the database all reuse the same Lexer, Parser, AST, Factory, and Analyzer.

### Matching

`RegexMatcher` walks the AST and checks whether a text fully matches the pattern.

Examples:

- `a(b|c)*` matches `a`, `ab`, `ac`, `abbc`
- `a(b|c)*` does not match `ad`
- `[0-9]+` matches `123`
- `a*` matches the empty string

The matcher does **not** use `std::regex`. It tries every possible way a node can consume characters (simple backtracking). That is enough for this educational subset and is easy to explain.

### Qt GUI

`regex_engine_gui` is a small Qt Widgets window:

- Regex field
- Text field
- **Analyze** — validate, show tokens / AST / analysis
- **Match** — same, plus YES/NO
- History table from SQLite

### Database

The GUI saves each Analyze/Match attempt in a SQLite file next to the program:

`regex_history.db`

One table:

```sql
CREATE TABLE history (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  regex TEXT NOT NULL,
  test_text TEXT,
  is_valid INTEGER NOT NULL,
  matched INTEGER NOT NULL,
  error TEXT,
  created_at TEXT NOT NULL
);
```

`matched` is `-1` if matching was not tried, `0` if no, `1` if yes.

You can load a row back into the fields, delete one row, or clear the table.

Class: `HistoryDatabase` (`include/HistoryDatabase.h`). It uses Qt SQL (`QSQLITE`).

## Design patterns used (summary)

| Pattern | Why | Where |
| --- | --- | --- |
| Composite | A regex is a tree of parts that can contain other parts | `ASTNode` and its subclasses |
| Simple Factory | Create AST nodes in one place | `ASTFactory`, used by `Parser` |

No extra patterns were added just to increase the count.

## Project structure

```text
reg_course/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── Token.h
│   ├── Lexer.h
│   ├── AST.h
│   ├── ASTFactory.h
│   ├── Parser.h
│   ├── RegexAnalyzer.h
│   ├── RegexException.h
│   ├── RegexMatcher.h
│   ├── RegexEngine.h
│   ├── HistoryDatabase.h
│   └── MainWindow.h
├── src/
│   ├── Token.cpp
│   ├── Lexer.cpp
│   ├── AST.cpp
│   ├── ASTFactory.cpp
│   ├── Parser.cpp
│   ├── RegexAnalyzer.cpp
│   ├── RegexMatcher.cpp
│   ├── RegexEngine.cpp
│   ├── main.cpp
│   └── gui/
│       ├── main_qt.cpp
│       ├── MainWindow.cpp
│       └── HistoryDatabase.cpp
└── tests/
    └── test_regex_engine.cpp
```

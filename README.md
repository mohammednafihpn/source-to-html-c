# C Source-to-HTML Syntax Highlighter (`s2html`)

A modular, zero-dependency lexical analyzer and Deterministic Finite State Machine (FSM) parser written in C that converts standard C source code into browser-ready, syntax-highlighted HTML5 documents.

---

## Project Overview

`s2html` reads C source streams character-by-character without loading entire files into memory or relying on external regular-expression libraries. Using an explicit state-event driven parser, it classifies lexical tokens—including 34 reserved C keywords, preprocessor directives, single-line and multi-line comments, string literals, and numeric constants—and emits HTML5 markup styled via an external CSS stylesheet.

---

## Key Features & Edge-Case Validations
* **State-Event Driven Lexer:** Processes arbitrary-length C files in $O(n)$ single-pass time with minimal memory footprint.
* **Single-Character Lookahead & Stream Pushback:** Uses `fgetc()` paired with `ungetc()` to accurately distinguish division operators (`/`) from comment headers (`//`, `/*`) and preserve token boundary delimiters (` `, `\n`, `;`, `(`).
* **Escaped Delimiter Handling:** Tracks escape sequences (`\"`) inside string literals so embedded quotes do not prematurely terminate string states.
* **HTML Entity Sanitization:** Automatically translates reserved markup characters (`<` $\rightarrow$ `&lt;`, `>` $\rightarrow$ `&gt;`, `&` $\rightarrow$ `&amp;`) inside `<pre>` blocks to prevent broken DOM rendering on relational and bitwise expressions.
* **Defensive Stream & Pointer Validation:** Validates CLI argument counts, `fopen()` stream handles, and `NULL` buffer pointers prior to state execution.

---

## Core Data Structures & Algorithms Used
* **Deterministic Finite State Machine (FSM):** Modeled via strongly typed `State_t` (`STATE_IDLE`, `STATE_KEYWORD`, `STATE_PREPROCESSOR`, `STATE_STRING`, `STATE_SINGLE_LINE_COMMENT`, `STATE_MULTI_LINE_COMMENT`, `STATE_NUMERIC_CONSTANT`, `STATE_ASCII_CHAR`) and `Event_t` enumerations.
* **Character-Stream Lookahead & Pushback (`ungetc`):** Implements 1-character lookahead on stdio streams to resolve multi-character operators and token boundaries cleanly without backtracking buffers.
* **Static Keyword Lookup Table:** Uses a `static const char *` lookup table of 34 standard ANSI/C99 reserved keywords with bounded `strcmp()` matching to separate reserved keywords from user-defined identifiers.

---

## File Architecture

```text
source-to-html-c/
├── main.c             # CLI argument validation, file I/O lifecycle, and main event loop
├── s2html_event.h    # State_t and Event_t definitions and lexer interface prototypes
├── s2html_event.c    # Character-by-character FSM tokenizer and keyword lookup engine
├── s2html_conv.h     # HTML boilerplate, entity escaping, and span formatter prototypes
├── s2html_conv.c     # HTML5 document generator, entity sanitizer, and CSS class mapper
├── styles.css         # Dark-theme CSS color palette for syntax token classes
├── test.c             # Sample C source file covering keywords, macros, strings, and comments
├── output.html        # Generated syntax-highlighted HTML output sample
└── README.md          # Project documentation and build instructions
```

---

## Build & Run Instructions

### Compile with GCC
```bash
gcc -Wall -Wextra main.c s2html_event.c s2html_conv.c -o s2html
```

### Execute
```bash
./s2html <source_file.c> <output_file.html>
```

---

## Sample Terminal Session

```text
$ gcc -Wall -Wextra main.c s2html_event.c s2html_conv.c -o s2html
$ ./s2html
Usage: ./s2html <source_file.c> <output_file.html>
$ ./s2html test.c output.html
Conversion completed successfully!!
```

Open `output.html` in any web browser (with `styles.css` in the same directory) to inspect the rendered dark-theme syntax highlighting.

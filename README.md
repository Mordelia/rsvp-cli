# RSVP CLI

A command-line speed reading tool using the Rapid Serial Visual Presentation (RSVP) technique, built in C++ with ncurses for a simple terminal user interface.

## Features

- **Speed Reading**: Displays one word at a time at a configurable speed (words per minute).
- **Keyboard Controls**:
  - `Space`: Pause/Resume reading
  - `q`: Quit the application
  - `+`/`-`: Increase/Decrease reading speed
  - `←`/`→`: Move to previous/next word
- **UTF-8 Support**: Uses `ncursesw` for wide character and Unicode support.
- **Progress Tracking**: Shows your position and progress through the document.

## Installation

### Prerequisites

- C++17 compatible compiler
- [CMake](https://cmake.org/) (version 3.10 or higher)
- `ncursesw` development libraries

### Build Instructions

```sh
git clone https://github.com/Mordelia/rsvp-cli.git
cd rsvp-cli
cmake .
make
```

## Usage

```sh
./rsvp <path-to-text-file>
```

## Example

```sh
./rsvp sample.txt
```

## License

MIT License

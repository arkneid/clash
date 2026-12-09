# 🐚 Clash — C Language Shell

> A lightweight, plugin-based command-line shell written in C. Extend it with your own plugins — no recompilation needed.

---

## Table of Contents

- [About](#about)
- [Features](#features)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [Plugin System](#plugin-system)
- [Roadmap](#roadmap)
- [Contributing](#contributing)
- [Author](#author)
- [License](#license)

---

## About

**Clash** is a minimal, hackable Unix shell built from the ground up in C. It gives you a clean foundation for understanding how shells work under the hood, while offering a plugin architecture that lets you bolt on custom behavior without touching the core binary.

Whether you're learning systems programming, building a tailored shell environment, or just curious about how `bash` ticks — Clash is a great starting point.

---

## Features

- ✅ Execute any program on your `$PATH` (via `fork` + `execvp`)
- ✅ Built-ins: `cd`, `export`, `version`, `exit`
- ✅ `cd` with no argument goes to `$HOME`; `cd -` goes back to the previous directory
- ✅ Plugins loaded at runtime from shared libraries (`.so`) — no recompilation needed
- ✅ Errors reported via `perror` for failed commands and missing paths
- ✅ Clean, readable C codebase — ideal for learning

---

## Getting Started

### Prerequisites

- GCC
- `make`
- Linux (or WSL). Other Unix-like systems may build, but `make install` relies on GNU `sed -i`.

### Build

```bash
# Clone the repository
git clone https://github.com/arkneid/clash.git
cd clash

# Build using make
make

# Or compile manually (-ldl is needed on Linux for the plugin loader)
gcc -Wall -Wextra -Werror src/*.c -o clash -ldl
```

### Install

```bash
sudo make install
```

This needs root, and it:

1. Copies the `clash` binary to `/usr/local/bin/clash`
2. Adds `/usr/local/bin/clash` to `/etc/shells` (so it can be used with `chsh`)
3. Compiles every file in `plugins/` into a `.so` (via `install_plugins.sh`)
4. Copies the plugins to `/opt/clash/plugins`

Other targets:

| Command | What it does |
|---|---|
| `make` / `make build` | Build the `clash` binary |
| `sudo make install` | Install the binary and plugins (see above) |
| `sudo make uninstall` | Remove the binary, its `/etc/shells` entry, and `/opt/clash` |
| `make clean` | Remove object files, the binary, and compiled plugins |

### Run

```bash
clash        # after make install
./clash      # straight from the build directory
```

> ⚠️ Clash loads plugins from `/opt/clash/plugins` before every prompt. If that directory doesn't exist (e.g. you haven't run `make install`), it prints `opendir: No such file or directory` and `No files found.` each time. The shell still works.

You'll be greeted with the Clash prompt:

```
clash -->
```

---

## Usage

Clash runs standard commands and a few built-ins:

```bash
# Navigate directories
clash --> cd /home/user/projects

# Go back to the previous directory
clash --> cd -

# Return to home directory
clash --> cd

# Set an environment variable
clash --> export EDITOR=vim

# List files / run any installed program
clash --> ls -la
clash --> python3 script.py

# Print the shell version
clash --> version

# Leave the shell
clash --> exit
```

### Built-in commands

| Command | Description |
|---|---|
| `cd` | Go to `$HOME` |
| `cd <path>` | Go to `<path>`; updates `PWD` and `OLDPWD` |
| `cd -` | Go to `$OLDPWD` (the previous directory) |
| `export NAME=value` | Set an environment variable (exactly one argument) |
| `version` | Print `C Language Shell v1.0` |
| `exit` | Exit the shell |

Anything else is run as a program with `execvp`, so it is looked up on `$PATH`.

### Limitations

- Input is split on spaces only: there is no quoting (`"..."`, `'...'`), escaping, or variable expansion (`$VAR`).
- Input lines are limited to 1024 words.
- `export` expects a single `NAME=value` argument; values with spaces aren't supported.

---

## Plugin System

You can extend Clash without recompiling the core binary. A plugin is a shared library (`.so`) that exports one function:

```c
void ignite_plugin();
```

### How plugins run

Before printing **each prompt**, Clash:

1. Lists every file in `/opt/clash/plugins`
2. Loads each one with `dlopen`
3. Looks up `ignite_plugin` with `dlsym` and calls it
4. Unloads it with `dlclose`

Plugins don't keep state between prompts. If a plugin fails to load or doesn't export `ignite_plugin`, Clash prints the error and skips the rest of the plugins for that prompt.

### Writing a plugin

Create a `.c` file in `plugins/`, for example `plugins/greet.c`:

```c
#include <stdio.h>

void ignite_plugin()
{
    printf("Welcome back!\n");
}
```

Then reinstall:

```bash
sudo make install
```

To build one plugin by hand:

```bash
gcc -fPIC -shared plugins/greet.c -o plugins/greet.so
sudo cp plugins/greet.so /opt/clash/plugins/
```

Example plugins in this repo:

| File | Behavior |
|---|---|
| `plugins/hello.c` | Prints `Hello World!!!!` (no trailing newline, so it lands right before the prompt) |
| `plugins/mine.c` | Prints `Mine!!!!` |

> ⚠️ Plugins run as native code inside the shell process. Only install plugins you trust.

---

## Roadmap

Planned features for future releases:

- [ ] **Pipes** — `cmd1 | cmd2`
- [ ] **Logical operators** — `&&`, `;`
- [ ] **I/O Redirection** — `>`, `<`, `>>`
- [ ] **Background processes** — `&`
- [ ] **Command history** — up/down arrow navigation
- [ ] **PS1 variable** — customizable prompt
- [x] **Plugin API documentation**
- [ ] **Plugin hooks** — let plugins register commands, not just run before the prompt
- [ ] **Quoting & variable expansion** — `"..."`, `'...'`, `$VAR`
- [ ] **Tab completion**

---

## Contributing

Contributions are welcome! To get started:

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/my-feature`
3. Commit your changes: `git commit -m 'Add my feature'`
4. Push to the branch: `git push origin feature/my-feature`
5. Open a Pull Request

Please keep code style consistent with the existing codebase and write clear commit messages.

---

## Author

**Arkneid**
- GitHub: [@arkneid](https://github.com/arkneid)

---

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

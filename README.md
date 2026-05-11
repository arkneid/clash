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

- ✅ Execute standard terminal commands
- ✅ Built-in `cd` (with no-argument home directory fallback)
- ✅ Plugin-based architecture for custom extensions
- ✅ Descriptive error messages for unknown commands or missing paths
- ✅ Clean, readable C codebase — ideal for learning

---

## Getting Started

### Prerequisites

- GCC (or any C99-compatible compiler)
- `make`
- A Unix-like environment (Linux, macOS, WSL)

### Build

```bash
# Clone the repository
git clone https://github.com/arkneid/clash.git
cd clash

# Build using make
make

# Or compile manually
gcc -Wall -Wextra -Werror src/* -o clash
```

### Run

```bash
./clash
```

You'll be greeted with the Clash prompt:

```
clash -->
```

---

## Usage

Clash supports standard shell commands and a few built-ins:

```bash
# Navigate directories
clash --> cd /home/user/projects

# List files
clash --> ls -la

# Return to home directory
clash --> cd

# Run any installed program
clash --> python3 script.py
```

**Behavior notes:**

| Scenario | Result |
|---|---|
| `cd` with no argument | Navigates to `$HOME` |
| Unknown command | Attempts to execute as a program |
| Non-existent path or command | Prints a descriptive error |

---

## Plugin System

Clash is designed to be extended without recompiling the core binary. You can add custom plugins to introduce new built-in commands, modify shell behavior, or integrate external tools.

> 📌 Plugin documentation and API coming soon.

---

## Roadmap

Planned features for future releases:

- [ ] **Pipes** — `cmd1 | cmd2`
- [ ] **Logical operators** — `&&`, `;`
- [ ] **I/O Redirection** — `>`, `<`, `>>`
- [ ] **Background processes** — `&`
- [ ] **Command history** — up/down arrow navigation
- [ ] **PS1 variable** — customizable prompt
- [ ] **Plugin API documentation**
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

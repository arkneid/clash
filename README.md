# 🐚 Clash - C Language Shell

**Clash** is a simple command-line shell written in C. It lets you:

- Run basic terminal commands
- Change directories with `cd`
- Explore how a shell works under the hood


## 🚀 How to Use

### 1. Compile the shell

```bash
gcc -Wall -Wextra -Werror src/* -o clash
```

### 2. Run it

```bash
./clash
```

You’ll see a prompt like:

```bash
clash -->
```

Now you can type commands!


## 📂 Examples

```bash
clash --> cd /home/user

clash --> ls
Documents  Downloads  file.txt

clash --> cd ..
/home
```

## 📌 Notes

* 🏠 `cd` with **no argument** takes you to your **home directory**
* ❓ If you type an **unknown command**, it will try to run it as a program
* 📛 If a **folder or command doesn’t exist**, an error is shown


## 🛠 To Improve

Planned future features:

* [ ] Support for **pipes** (`|`)
* [ ] Support for **(`&&`, `;`)
* [ ] Support for **redirection** (`>`, `<`)
* [ ] Support for **background processes** (`&`)
* [ ] Command **history**
* [ ] Implementation of the **PS1** variable


## 👤 Author

**Made by:** Arkneid
**GitHub:** TBD


## 📄 License

This project is open-source under the **MIT License**.

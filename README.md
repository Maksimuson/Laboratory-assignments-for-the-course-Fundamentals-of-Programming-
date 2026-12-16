<div align="center">

<img src="assets/banner-red-building.svg" alt="Fundamentals of Programming - Laboratory assignments in C++" width="100%">

<br>

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)
![Labs](https://img.shields.io/badge/Labs-11-2ea44f?style=for-the-badge)
![Tasks](https://img.shields.io/badge/Tasks-20-blue?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Completed-2ea44f?style=for-the-badge)

</div>

---

## 📖 About

This repository contains my solutions to the laboratory assignments of the course **Fundamentals of Programming** (group IPZ-13). Every lab folder includes the C++ source code and, where available, a `README.md` file with the task description.

> ✅ **Completed.** All 11 laboratory assignments of the course are done; no further labs are planned.

## 📑 Table of contents

- [Labs](#-labs)
- [Repository structure](#-repository-structure)
- [How to build and run](#-how-to-build-and-run)
- [Notes](#-notes)
- [Author](#-author)

## 🧪 Labs

| Lab | Topic | Tasks | Status |
| :-: | ----- | :---: | :----: |
| [**LAB. 01**](LAB.%2001) | Basics: expression evaluation, triangle area | 2 | ✅ |
| [**LAB. 02**](LAB.%2002) | Branching: piecewise function, point in a square | 2 | ✅ |
| [**LAB. 03**](LAB.%2003) | Loops: sum of a double series | 1 | ✅ |
| [**LAB. 04**](LAB.%2004) | Loops: Taylor series, continued fraction | 2 | ✅ |
| [**LAB. 05**](LAB.%2005) | Recursion: Pascal's triangle, binary sequences | 2 | ✅ |
| [**LAB. 06**](LAB.%2006) | One-dimensional arrays: series, even-odd sort, polynomial division | 3 | ✅ |
| [**LAB. 07**](LAB.%2007) | Two-dimensional arrays: matrix operations, matrix algebra | 2 | ✅ |
| [**LAB. 08**](LAB.%2008) | Pointers: sparse matrix in CRS format | 1 | ✅ |
| [**LAB. 09**](LAB.%2009) | Strings: `string.h` operations, text processing | 2 | ✅ |
| [**LAB. 10**](LAB.%2010) | Structures: array of structures and queries | 1 | ✅ |
| [**LAB. 11**](LAB.%2011) | Files: text and binary files | 2 | ✅ |

## 🗂 Repository structure

```text
.
├── LAB. 01/
│   ├── Exercise 1.cpp
│   └── Exercise 2.cpp
├── LAB. 02/
├── ...
├── LAB. 11/
│   ├── README.md
│   ├── Task 1.cpp
│   └── Task 2.cpp
├── .gitignore
└── README.md
```

## ⚙️ How to build and run

The programs are written in C++ and developed in **Visual Studio**; any modern C++ compiler works for the portable labs. For example, with `g++`:

```bash
g++ "LAB. 03/Exercise 1.cpp" -o exercise1
./exercise1
```

> 🪟 Labs 4–11 include `<windows.h>` (console code page for Ukrainian output), so build them on Windows with Visual Studio (MSVC) or MinGW.

## 📝 Notes

- Only `.cpp` source files (and task descriptions in `.md`) are stored here. Project files and build output are excluded via `.gitignore`.
- Console output of labs 1–3 is in English; labs 4–11 print in Ukrainian.

## 👤 Author

**Maksym Shmakov** — student of group IPZ-13, Taras Shevchenko National University of Kyiv.

<div align="center">

<sub>Made with ☕ and C++ · <a href="https://knu.ua/en/">knu.ua</a></sub>

</div>
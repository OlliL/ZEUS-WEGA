# adventure: what ZEUS changed against 4.1cBSD (usr/src/games/adventure; System III has no such program)

- `long seekadr` in `struct text`; the files behind the s.out header and segment table (`save.c`), code and data split (E711).
- A suspended game (`savegame.c`, new) is `advsaver`, padded to 1024 bytes, a header (`advheader`), the data and the messages; the game reads the data back itself (`main.c`).
- The messages of the owner of the program name zilog (`glorkz`, `bug()`).

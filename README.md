# Horrible Weather App

![C](https://img.shields.io/badge/language-C-blue)

A horrible C program which somehow works.

It asks for a city name and prints the weather using [wttr.in](https://wttr.in).

## Features

* Written in cursed C syntax
* Uses `libcurl`
* Fetches weather from wttr.in
* Probably should not exist

## Files

* `horrible.c` — the main source code
* `compile.sh` — compile script
* `shell.nix` — Nix shell with dependencies

## Build

### Using the compile script

```bash
chmod +x compile.sh
./compile.sh
```

### Manual build

```bash
gcc horrible.c -o horrible -lcurl
```

## Run

```bash
./horrible
```

Example:

```text
City: Berlin
```

## NixOS

Enter the development shell:

```bash
nix-shell
```

Then compile the program.

## Requirements

* GCC
* libcurl
* Nix (optional)

## License

Do whatever you want with it.

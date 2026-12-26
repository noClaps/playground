# psc

A command line tool to check the strength of a password.

**DISCLAIMER**: This is simply a research project, and not a secure password strength checker. If you'd like to really check whether your password is secure, use a proper tool for it.

## Build instructions

```sh
git clone https://github.com/noClaps/playground.git && cd c/psc/
make release
install ./psc ~/.local/bin/ # or somewhere else on your PATH
```

## Usage

```
Usage: psc <password>

A command line tool to check the strength of a password.

Arguments:
  <password>    The password to check the strength of.

Options:
  -h, --help    Show help information.
```

You can use the tool simply by running:

```sh
psc password123 # Replace "password123" with your password
```

You can view the help by using `-h` or `--help`:

```sh
psc -h
psc --help
```

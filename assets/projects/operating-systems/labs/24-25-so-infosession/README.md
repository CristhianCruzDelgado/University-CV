# Lab: infosession

Operating Systems, Universidad de La Laguna, 2024–2025.

A Bash script that shows information about the sessions and processes of the system in a table, with filters by user, directory and terminal, and sorting options. Each file is one version of the script, so the folder shows how it evolved.

## Layout

- `infosession-v1.sh`: first version, with the `-h`, `-z`, `-u`, `-d` and `-t` options.
- `infosession-v2.sh`: adds `-e`, which shows processes instead of sessions.
- `infosession-v3.sh`: same options as version 2, with reworked filters.
- `infosession-v5.sh`: final version, which adds sorting by memory (`-sm`), by number of process groups (`-sg`) and in reverse order (`-r`).

## Run

Requires Bash on Linux, with `ps`, `awk` and `lsof`.

```shell
./infosession-v5.sh -h            # help
./infosession-v5.sh               # sessions of the current user
./infosession-v5.sh -e -u root    # processes of the user root
./infosession-v5.sh -t -sm -r     # sessions with a terminal, by memory, reversed
```

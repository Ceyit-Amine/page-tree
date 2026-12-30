# 23 · Page tree

Persist rows in a paged B plus tree. **Passed.** [Demo and acceptance output](EVIDENCE.md)

[Implementation](tree.c) · [Acceptance source](tree.c) · [Portfolio](https://ceyit-amine.github.io/Portfolio/#portfolio)

## Architecture

~~~mermaid
flowchart LR
    N0["Insert"] --> N1["Root index"] --> N2["Leaf pages"] --> N3["Disk"]
~~~

## Installation and usage

Use Docker Desktop in Linux container mode or a local Linux Docker engine. Review the Dockerfile and dependency sources before building. Containers are disposable. No host mounts or published ports are required. Run commands from this folder. 

### Windows PowerShell and Linux / WSL

~~~powershell
# Prepare once
docker build -t ep25-23 .

# Demo
docker run --rm --network none --memory 1g --cpus 2 ep25-23

# Acceptance
docker run --rm --network none --memory 1g --cpus 2 ep25-23
~~~

The demo has embedded checks and exits with an error on a mismatch. Each invocation uses a fresh container.

## Lab exercise

Follow the tenth insert. Compare the promoted separator with the first key in the right leaf. The harness then reopens the file and queries every key.

**Acceptance goal** — force splits and verify sorted lookup after reopen. The execution record contains the commands, terminal output and exit codes.

## What I learned

A full leaf plus one row splits into two groups of five. The root stores lower bounds, so a lookup visits only one leaf.

## Security and limitations

The C17 program creates a fresh file exclusively. Use its own data only. The two-level B+ tree uses native byte order, a bounded root and no crash journal.

## Attribution

[cstack/db_tutorial](https://github.com/cstack/db_tutorial#readme) is the learning reference. This is an independent exercise with original source and fixtures. Upstream content remains under its own terms.

## Verified Docker commands

Run in this directory using Linux containers. Runtime networking is disabled. The image tag is specific to this test run. Build it before using the homepage command.

~~~sh
docker build -t ep25-check-23:local .
docker run --rm --network none --memory 1g --cpus 2 ep25-check-23:local
docker run --rm --network none --memory 1g --cpus 2 ep25-check-23:local
~~~

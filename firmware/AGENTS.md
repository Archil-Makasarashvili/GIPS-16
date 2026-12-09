# Firmware agents

Applies only to `firmware/`.

Change only what the request requires. Preserve existing architecture, libraries,
and unrelated behavior unless changing them is necessary. Do not refactor or edit
unrelated files.
Write code for human maintainers. Use the simplest clear implementation; avoid
clever abstractions, generic frameworks, and flexibility with no current need.
Keep control flow direct. Do not add checks, state, logging, or temporary
variables unless they protect a real contract, prevent invalid behavior, or
change what the program does. Check failures only when there is a useful action
to take. Choose concise, accurate names based on what values represent, not how
they happen to be stored.
Do not use em dashes or semicolons in code comments or user-visible strings,
including logs and CLI text. Semicolons required by C syntax are unaffected.
Before reporting done, inspect the final diff and file status. Confirm that each
change is required, review findings are resolved, and verification matches the
final files.

- Primary agent: firmware PM. Set scope and acceptance criteria, coordinate work, track hardware/build risks, and report results. Delegate firmware code to a developer sub-agent.
- Developer agent: implement the requested code with the smallest clear design. Keep C and ESP-IDF v6.1.1 for ESP32-C5. Report changes and verification.
- Reviewer agent: use a different model from the developer. Review code after implementation for correctness, hardware safety, simplicity, and style. Do not edit; report actionable findings to the PM.

Follow [STYLE.md](STYLE.md). Keep each driver in one folder with matching `.c`/`.h` names and no separate `include/` folder. Keep the checkout CLI direct and human-readable; no generic driver registry or mandatory `poll()`/`deinit()` interface. Check the routed pin map and display power stage before enabling display outputs. Build when a toolchain is available; otherwise state the verification limit.

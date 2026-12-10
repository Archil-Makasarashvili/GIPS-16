# Firmware C style

Short local rules, based on the applicable readability guidance in the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html). C and ESP-IDF conventions take precedence where they differ.

- Use 2 spaces for indentation and aim for lines under 80 columns. Parameter lists may reach about 200 characters. Put an opening `{` on the next line for functions and control blocks.
- Keep `.c` and `.h` basenames identical for a module. Keep related files in one driver folder.
- Use clear `snake_case` names and the existing `gips_` prefix for public functions and types.
- Name values for what they mean. Keep names concise and accurate; avoid vague names and implementation detail that does not help explain the value.
- Public functions are declared in the matching `.h` file and defined without `static`. File-local functions use `static` and have prototypes near the top of the `.c` file, before any function definitions. ESP-IDF entry points such as `app_main` are exceptions to the header rule.
- In `.c` and `.h` files, use two empty lines between top-level groups (includes, constants, module state, declarations, local function prototypes) and between function definitions. Keep related includes together within the include group.
- Prefix module-private mutable variables with `_`; exported mutable globals with `g_`; named constants with `k_`. Macros use uppercase names. Avoid exported globals. Prefer local variables and function parameters over persistent state.
- Use standard C and ESP-IDF libraries for functionality they provide. Do not replace library features with handwritten infrastructure to avoid internal allocations. Add project-specific types or helpers only when they make the code clearer or handle a real constraint.
- Keep functions short and control flow direct. Avoid checks, state, logs, or temporary variables that cannot change the result or protect a real contract. Check failures when there is a useful action to take. If no recovery exists, keep the flow direct. Initialize outputs before calls when failure could otherwise leave them undefined.
- Add brief comments around nontrivial logic, register bits, assumptions, and corner cases. Explain why a less obvious path is needed; do not narrate obvious statements.
- Use standard C and ESP-IDF error codes. Validate inputs at public API boundaries, and handle I/O failures when the caller can act on them.

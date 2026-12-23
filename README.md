# Ghoti.io DNS

**This library does not do anything useful yet.** It builds and installs, but it
cannot read or write a DNS message.

It is meant to become the part that turns DNS questions and answers into bytes
and back, without touching the network. It is written in C17, works from C++,
and is part of the [Ghoti.io suite](https://github.com/Ghoti-io/suite).

## What's planned

- Writing questions and reading answers.
- The common record types: addresses (A and AAAA), mail servers (MX), text (TXT),
  and service records (SVCB and HTTPS).
- Limits, so that a hostile answer is refused.

Sending the questions will be the job of
[DNS Client](https://github.com/Ghoti-io/dns-client), which is not written yet
either. To look up a host's addresses today, use `resolver.h` in
[CUtil](https://github.com/Ghoti-io/cutil).

The [design](documentation/design.md) has the details, and what is left out.

## What's there today

Only the parts every Ghoti.io library shares. The library has not had its first
release, so even these can still change.

- The version: `gdns_version_string()` and `gdns_version_number()` in
  [`dns.h`](include/ghoti.io/dns/dns.h).
- Result codes and their text: `gdns_result_string()` in
  [`core.h`](include/ghoti.io/dns/core.h).
- A way to plug in your own memory allocator, in
  [`allocator.h`](include/ghoti.io/dns/allocator.h).

This program prints the version:

```c
#include <ghoti.io/dns/dns.h>
#include <stdio.h>

int main(void) {
  printf("%s\n", gdns_version_string());
  return 0;
}
```

```
0.0.0
```

To build it, follow the [suite's instructions](https://github.com/Ghoti-io/suite)
to install the libraries, then run:

```bash
cc -o version version.c $(pkg-config --cflags --libs ghoti.io-dns-0)
```

## Working on DNS

For now it needs only [CUtil](https://github.com/Ghoti-io/cutil), which the
suite installs for you. The tests need
[GoogleTest](https://github.com/google/googletest). From the directory that
holds `suite/` and `libs/`, after a local install:

```bash
export PKG_CONFIG_PATH="$PWD/.local/share/pkgconfig"
make -C libs/dns test PREFIX="$PWD/.local"
```

`make help` lists everything else.

## License

LGPL-3.0-only. See [COPYING.LESSER](COPYING.LESSER) for the license, and
[COPYING](COPYING) for the GPL text it is written as additional permissions
on top of.

Contributions are not being accepted at this time; see
[CONTRIBUTING.md](CONTRIBUTING.md) for what is useful instead.

# Ghoti.io DNS

A DNS message codec (`GDNS`): DNS queries and responses as bytes in and bytes
out, with no I/O. It never opens a socket, reads a clock or starts a thread, so
it can be tested and fuzzed without a network. The stub resolver that sends its
queries is [dns-client](https://github.com/Ghoti-io/dns-client). It is part of
the [Ghoti.io suite](https://github.com/Ghoti-io/suite).

## Status

**Scaffold only.** Nothing under *Scope* is implemented yet. The library
builds, installs, reports its version, and carries the suite's result
vocabulary and allocator, and its gates and test harnesses are in place for the
code to come. No interface is stable until the suite's first release.

## Scope

What the library is for, as planned:

- **Messages.** Encoding a query and decoding a response in the DNS message
  format (RFC 1035): the header and the question, answer, authority and
  additional sections, with compressed names read strictly.
- **Records.** The types its callers need: addresses (A and AAAA), mail
  exchangers (MX), text records (TXT, which carry SPF, DKIM and DMARC policies
  and ACME DNS-01 challenges), and the service-binding records (SVCB and HTTPS,
  RFC 9460) a connection can use. Other types are added when a caller needs
  one.
- **Limits.** A limits structure caps every quantity a message can make
  unbounded - its size, its record counts, the length of a name - so that a
  hostile answer is refused rather than truncated.

A recursive resolver, DNSSEC validation, and DNS over TLS or over HTTPS are
left out until a caller needs them. Sending a query and waiting for its answer
is `dns-client`'s.

## Where it sits

The Ghoti.io network libraries are built in four layers:

1. **Operating-system primitives** in
   [cutil](https://github.com/Ghoti-io/cutil): sockets, the event loop, and the
   system resolver.
2. **Codecs**, one library per protocol family, with no I/O: bytes in and bytes
   out, testable and fuzzable without a network.
   [http](https://github.com/Ghoti-io/http),
   [tls](https://github.com/Ghoti-io/tls) and `dns` are codecs.
3. **The connection layer**, [net](https://github.com/Ghoti-io/net): dialing,
   listening, byte streams, deadlines, memory accounting and TLS wrapping. It
   holds nothing specific to one protocol.
4. **Runtimes**, one per protocol and role, each a codec joined to `net`:
   [http-server](https://github.com/Ghoti-io/http-server),
   [http-client](https://github.com/Ghoti-io/http-client) and `dns-client`.

A codec takes the bare protocol name, its runtimes take `<protocol>-server` and
`<protocol>-client`, and the connection layer has the one neutral name.

This library is layer 2, a codec. It depends on `cutil` alone.

## Dependencies

It depends on `cutil` alone, for the allocator, and that is the whole of its
planned dependencies: a codec does no I/O. pkg-config is the only way the
library finds another; a dependency it cannot find is a hard error naming the
fix.

## Example

```c
#include <ghoti.io/dns/dns.h>

#include <stdio.h>

int main(void) {
  printf("Ghoti.io DNS %s (0x%06x)\n", gdns_version_string(),
      gdns_version_number());
  return 0;
}
```

`examples/version.c` is this program; `make examples` builds it.

## The API so far

- `core.h`: `GDNS_Result`, the result vocabulary every Ghoti.io library shares,
  and `gdns_result_string`; the version of the linked library
  (`gdns_version_string`, `gdns_version_number`) beside the `GDNS_VERSION_*`
  macros of the headers.
- `allocator.h`: `GDNS_Allocator`, which is cutil's `GCU_Allocator`, and
  `gdns_allocator_default`.
- `dns.h` includes everything.

The design, and the conventions the code to come will follow, are in
[documentation/design.md](documentation/design.md).

## Building

```bash
export PKG_CONFIG_PATH="<prefix>/share/pkgconfig"
make test PREFIX=<prefix>
```

`<prefix>` holds the dependencies, installed by the suite's `install.sh` or by
each library's `make install PREFIX=<prefix>`. Pass `PREFIX` on every make: it
is also what gives the built programs their run path. Once installed, a program
links with `pkg-config --cflags --libs ghoti.io-dns-0`.

`make test` runs the unit tests and the gates: every exported symbol carries
the version namespace (`check-symbols`), strict-aliasing warnings are armed
(`check-aliasing`), every compile rule records its flags (`check-stamps`), the
library includes and links nothing but its declared dependencies
(`check-edges`), the examples build, and the ASan+UBSan test programs build
(`check-sanitizer-build`). `make test-asan` and `make test-valgrind` run the
tests under the sanitizers and Valgrind, and `make fuzz` runs the fuzz harness
(it needs clang). `make help` lists every target.

## License

LGPL-3.0-only. `COPYING` holds the GPL-3.0 and `COPYING.LESSER` the LGPL-3.0
that is written as additional permissions on top of it. Contributions are not
being accepted at this time; `CONTRIBUTING.md` says why. `SECURITY.md` says how
to report a vulnerability.

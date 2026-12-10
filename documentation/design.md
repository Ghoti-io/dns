# DNS: design

**Status:** design. The library is a scaffold: apart from *What exists*, this
document describes what is planned, and none of it is implemented yet.

## Purpose

A DNS message codec (`GDNS`): DNS queries and responses as bytes in and bytes
out, with no I/O. It never opens a socket, reads a clock or starts a thread, so
it can be tested and fuzzed without a network. The stub resolver that sends its
queries is [dns-client](https://github.com/Ghoti-io/dns-client).

## Layering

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

The layering fixes what may depend on what. A codec never depends on `net` or
on a runtime, so it stays testable without a network. `net` never depends on a
runtime, so a resolver such as `dns-client`, which needs `net`'s sockets, plugs
into `net`'s resolver interface instead of being called by it. A runtime
depends on its codec and on `net`, and never on another protocol's runtime
except where its design says why.

## Scope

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

## Outside this library

A recursive resolver, DNSSEC validation, and DNS over TLS or over HTTPS are
left out until a caller needs them. Sending a query and waiting for its answer
is `dns-client`'s.

## Dependencies

It depends on `cutil` alone, for the allocator, and that is the whole of its
planned dependencies: a codec does no I/O. `make check-edges` enforces the
declared list: an `#include` of another Ghoti.io library, or a `NEEDED` entry
for one, that is not declared fails the build.

## What exists

- The result vocabulary, `GDNS_Result`, with `gdns_result_string`. It is the
  one every Ghoti.io library shares, in the same order; nothing returns a
  result yet, and a code this library comes to need is added before
  `GDNS_RESULT_COUNT`.
- The version: `GDNS_VERSION_MAJOR`, `_MINOR`, `_PATCH`, `_STRING` and
  `_NUMBER` for the headers, and `gdns_version_string` and
  `gdns_version_number` for the linked library. The version and the symbol
  namespace token are generated from the Makefile, so the token in every
  exported symbol is the one that names the shared library, the pkg-config file
  and the install directory.
- `GDNS_Allocator`, cutil's `GCU_Allocator` under this library's name, and
  `gdns_allocator_default`.
- Unit tests of all of the above; a fuzz harness, `tests/fuzz/fuzz_core.cpp`,
  that drives the same entry points until the first function that reads input
  brings a harness for its format; and the gates `make test` runs.

## Conventions the code will follow

- **Results.** A function that can fail returns `GDNS_Result`; zero is success.
  Output parameters come last and are written only on success, and on failure
  nothing is left allocated for the caller to free.
- **Allocation.** Everything allocated for a caller goes through the allocator
  the caller gave, NULL meaning `gdns_allocator_default()`, and is freed by the
  matching `_free` or `_destroy`. Nothing calls `malloc` directly.
- **Limits.** Every quantity a peer or an input can make unbounded gets a cap
  in a `GDNS_Limits` structure with a `gdns_limits_default()` initializer,
  added with the first code that meets such a quantity. Exceeding a cap is
  `GDNS_ERR_LIMIT`, never a silent truncation.
- **Threads.** An object is used from one thread at a time unless its header
  says otherwise.
- **Names.** Every public type, function and macro starts with `GDNS_` or
  `gdns_`, and every exported symbol is renamed into the version namespace in
  `namespace.h`.

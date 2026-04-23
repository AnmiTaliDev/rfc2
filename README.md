# rfc2

C implementation of [RFC 2](https://www.rfc-editor.org/rfc/rfc2) — *Host Software* (Duvall, 1969).

RFC 2 defines the original ARPANET host-to-host message format and the role of
Interface Message Processors (IMPs) as packet-switching nodes. This library
simulates that model: hosts attach to IMPs, IMPs connect to each other, and
messages are routed hop-by-hop using the RFC 2 leader format.

## Message format

Each message begins with a 5-byte leader as described in RFC 2:

| Byte | Field       |
|------|-------------|
| 0    | dst\_imp    |
| 1    | dst\_host   |
| 2    | link        |
| 3    | msg\_type   |
| 4    | spare       |

Followed by up to 1023 bytes of payload.

## Build

Requires a C11 compiler and [Meson](https://mesonbuild.com/) ≥ 0.63.

```sh
meson setup build
meson compile -C build
meson test -C build
```

The demo binary is `build/rfc2-demo`.

## License

GPL-3.0-or-later — see [LICENSE](LICENSE).

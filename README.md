# mdnsfw

[![CI](https://github.com/savoiringfaire/mdnsfw/actions/workflows/ci.yml/badge.svg)](https://github.com/savoiringfaire/mdnsfw/actions/workflows/ci.yml)

A simple mDNS forwarder with peer-to-peer architecture.

## Overview

mdnsfw forwards mDNS (multicast DNS) packets between network segments in a peer-to-peer fashion. This is useful when you have networks that are isolated from each other but want to share mDNS service discovery between them.

## Building

### Prerequisites

- autoconf
- automake
- gcc or compatible C compiler
- make

### Build Instructions

```bash
./autogen.sh
./configure
make
```

## Installation

```bash
sudo make install
```

## Usage

```bash
mdnsfw [OPTIONS] LOCAL_IP PEER_IP
```

### Arguments

- `LOCAL_IP` - IP address of the local interface to listen on
- `PEER_IP` - IP address or hostname of the peer to forward to

### Options

- `-v, --verbose` - Produce verbose output
- `-q, --quiet, -s, --silent` - Don't produce any output
- `-p, --peerport PORT` - Listening port of remote peer (default: 8723)
- `-l, --listenport PORT` - Local port to listen on (default: 8723)

### Example

Forward mDNS between 192.168.1.1 and 192.168.2.1:

```bash
mdnsfw 192.168.1.1 192.168.2.1
```

With custom ports:

```bash
mdnsfw -p 9000 -l 9000 192.168.1.1 192.168.2.1
```

## Testing

Run the test suite:

```bash
make check
```

Run distribution checks:

```bash
make distcheck
```

## Development

See [CONTRIBUTING.md](CONTRIBUTING.md) for development guidelines.

## Releases

Releases are automatically created when a version tag is pushed:

```bash
git tag -a v0.2.0 -m "Release version 0.2.0"
git push origin v0.2.0
```

This will trigger the release workflow which builds the project, runs tests, and creates a GitHub release with the distribution tarball.

## License

See LICENSE file for details.

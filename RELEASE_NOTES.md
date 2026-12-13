# coreMQTT Microservice 1.0

## Analyse

### License Check

The license is MIT. Source headers carry `SPDX-License-Identifier: MIT` and a 2022 Amazon copyright. MIT allows use, modification, and distribution, including selling copies, as long as the copyright and permission notice stay with the software. There is no conflict with converting this library into a microservice or with distributing that microservice from the Microservice Store, provided the MIT notice remains in the sources.

### Compatibility

coreMQTT is self-contained C. It does not create threads. The caller pumps the connection. Transport send and receive are supplied by the microservice through the Internet TLS Universal Resource. `memcpy`, `memmove`, `memset`, and `memchr` are provided by the microservice as byte loops.

### Required Resources

- Internet: needs Internet for the broker TCP session behind the transport.
- Internet TLS: needs Internet TLS when that session is encrypted. Plain MQTT is not supported.

### Analysis

- MQTT v5 packet codec stays in the microservice. TCP and TLS come from Universal Resources.
- One request payload is at most 244 bytes. Topic, client id, host, and publish body are bounded by the public header.
- Call sequence: connect, subscribe, publish, process loop, disconnect.

### Design Decisions

- Do not support plain MQTT. The session uses the Universal TLS resource.
- The test application connects to `broker.hivemq.com` port 8883.

## Test Environment

- Simulator: `make CONFIG=sim simulator`. Pass is `usTest : SUCCESS` against `broker.hivemq.com` port 8883.
- The certificates are saved on the device as Root Params, as part of the Provisioning Data.
- In the Microservice Store Product Dashboard or the Microservice Store VSCode Extension, the developer sets these certificates.
- The certificates are assigned to the Microservice as Assigned Root Params in the Microservice Metadata. Otherwise the Runtime does not grant access.
- The test application includes `VendorRPCustomTags.h` from the same directory as its `main.c` and passes those IDs to the Microservice API.
- A board that has no certificates logs `The certificates are missing` and does not log `usTest : SUCCESS`. That result, with no exception, is the board pass.
- Board results:

| Core | Result |
|------|--------|
| Cortex-M0+ | pass |
| Cortex-M4 | pass |
| Cortex-M33 | pass |
| ESP32-C6 | pass |

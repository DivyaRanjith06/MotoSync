# Secure BLE v1 conformance plan

**Status:** Host fixtures and proposed acceptance checks. Neither endpoint implementation nor device tests exist in SEC-03. Use a fake clock, a deterministic test RNG, an in-memory transport, and synthetic credential and actuator providers. Keep the in-memory setup isolated from BLE and hardware. [Wire specification](protocol_specification.md) · [SEC-02 verification matrix](verification_matrix.md)

## Shared deterministic fixtures

Hexadecimal byte strings below are public synthetic values. Ranges are inclusive and each byte increases by one. Compare the Kotlin and C++ results with these expected byte strings and tags. Use RFC 5869 published vectors to qualify the HKDF provider separately. [HKDF test vectors](https://www.rfc-editor.org/rfc/rfc5869#appendix-A)

| Input | Bytes |
| --- | --- |
| PSK | `00` through `1f` |
| Credential ID | `20` through `2f` |
| Client challenge | `30` through `3f` |
| Server challenge and session ID | `40` through `4f` |
| Handshake key | `74429d8b7f654d88c22daf86342f625f0a2680cd3c8d5329047038aa0d732ee5` |
| Android → ESP32 key | `d4896a8d8589b43301c445282518e4acc9c5353845bd33a8c707522fd2cce60e` |
| ESP32 → Android key | `c45c754654a0eda769f222b0354dda468d13801b678882a151fb00c9413d6e82` |

Concatenate the middle column and the tag to obtain the complete record. The two sequence-one application frames use independent counters.

| Fixture | Header and payload | Expected tag |
| --- | --- | --- |
| CH | `0101000000000000000000000000000000000000000000000000002000202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f` | `bbd3d02f2e318b2ccf6fb0cce1cd4c39` |
| SH | `010201404142434445464748494a4b4c4d4e4f00000000000000001000303132333435363738393a3b3c3d3e3f` | `fc125b4273fa546664df68247d238ea0` |
| CF | `010300404142434445464748494a4b4c4d4e4f00000000000000000000` | `1768d028d47b39910aa278dfc1db27ab` |
| READY | `010401404142434445464748494a4b4c4d4e4f00000000000000000000` | `8b5edd09e8c022e16eba5b5af3d505d2` |
| NAV | `011000404142434445464748494a4b4c4d4e4f0100000000000000030001c800` | `91e9c2b89b3ed802dbfe398c3ce12a8b` |
| FUEL | `012001404142434445464748494a4b4c4d4e4f010000000000000003003c2a00` | `d9a1a6a6bee0b22b723ae170d0896cb1` |
| BAD-TEXT | `011100404142434445464748494a4b4c4d4e4f02000000000000000100c3` | `00bcb78804e756e31d96e5c32ebb3a8a` |
| TEST-DISABLED | `011300404142434445464748494a4b4c4d4e4f0200000000000000010001` | `f0bdd64ac5285c347b6503cd60df119b` |
| GAP | `011000404142434445464748494a4b4c4d4e4f0300000000000000030001c800` | `85bd44f58166091a65fccace7f2df167` |

NAV represents left in 200 m. FUEL represents 60% and 42 km. BAD-TEXT, TEST-DISABLED and GAP have valid tags so that tests reach semantic, authorization and ordering policy. Use a separate fresh fixture context for each negative case. Include both Kotlin-to-C++ and C++-to-Kotlin codec and peer runs.

For fake-clock tests only, use setup and handshake durations of 100 ms each, a session lifetime of 1000 ms, idle duration of 250 ms, navigation expiry of 120 ms, fuel expiry of 150 ms, battery expiry of 180 ms, and maximum queue age of 50 ms. For the saturation fixture use two pending sends besides the one in flight. These are synthetic inputs. Deployment timings, budgets and actuator limits require integration approval.

## Acceptance cases and traceability

| Case | Method and expected result | SEC-02 links |
| --- | --- | --- |
| PT-01 Enrollment and session | With an enrolled synthetic identity, protected link and 80-byte effective ATT MTU, exchange CH, SH, CF and READY. Compare all tags, byte counts and state transitions. With a missing, inactive or revoked identity, or mismatched PSK, readiness fails and live effects remain zero. Restart discards old context. | SR-001, SR-002, SR-011 · V-001, V-002, V-011 |
| PT-02 Positive codecs | After PT-01, round-trip NAV and FUEL and verify typed units and independent counters. Exercise valid street, strength, test direction, trip and battery encodings through codec fixtures. Fault fuel requires a zero wire range. Verify data and command direction checks. | SR-003, SR-006, CR-002 · V-003, V-006, V-020 |
| PT-03 Framing, version and tag | As separate cases, truncate the final NAV byte, change its length byte at offset 27 to `04`, or flip one bit of its tag. Expect rejection with unchanged dispatch and sequence. Deliver NAV on the opposite direction channel and expect rejection. Change CH version to `02` and expect setup failure. Setup failure withholds all live commands, including legacy. | SR-003, SR-006, SR-012 · V-003, V-006, V-012 |
| PT-04 Sequence and session isolation | Accept NAV once and present the same fixture again. The replay adds zero effects and advances neither sequence nor freshness. With next sequence two, GAP invalidates the session. Establish a new fixture session with challenges starting at `50` and `60`, respectively, and reject old NAV. Seed test-only counters near exhaustion and verify termination without wrap. | SR-002, SR-004, CR-001 · V-002, V-004, V-019 |
| PT-05 Authenticated rejection and authority | In fresh contexts expecting sequence two, present BAD-TEXT or TEST-DISABLED. Reject the former as invalid UTF-8 and the latter as unauthorized. Each consumes sequence two and records the applicable rejection once without refreshing freshness. Verify all wireless command cases leave trusted vehicle state and provenance unchanged. | SR-005, SR-006, SR-007, SR-009, SR-014 · V-005, V-006, V-007, V-009, V-014 |
| PT-06 Freshness and cancellation | After accepted NAV at synthetic time zero, guidance is current at 119 ms and stale at 120 ms. A replay between those times leaves the deadline unchanged. Verify separate telemetry expiry, session expiry, a queued item expiring at 50 ms, and disconnect while synthetic actuation is pending or active. Invalidation clears current state and calls the virtual stop; prior-session outcomes cannot restore it. | SR-004, SR-007, SR-008, CR-001 · V-004, V-007, V-008, V-019 |
| PT-07 Transport limits and resource pressure | At MTU 23 or 79, or effective value capacity 76, setup fails before CH. At MTU 80 and capacity 77 it can proceed. At larger MTU reject 78-byte records. Withhold or delay callbacks to exercise the handshake deadline, single early record allowance, bounded queues, and ambiguous transport failure. Verify memory and queue limits and zero unintended actuator effects. | SR-010, SR-012, CR-001, CR-002 · V-010, V-012, V-019, V-020 |
| PT-08 Privacy and counters | Disable verified BLE confidentiality and check zero protected sends. Inspect diagnostic outputs for synthetic sensitive markers. Assert redaction, bounded size, and one increment per rejection class with defined overflow behaviour. | SR-013, SR-014, SR-017 · V-013, V-014, V-017 |
| PT-09 Device integration | On authorized equipment, verify authenticated native link binding and access permissions, actual MTU and indication/write sequencing, reset and revocation, radio-loss cleanup, target memory and safe motor stop bounds. Verify approved Android API levels, UART framing and sensor provenance through their separate workstreams. | V-001–V-012 where device evidence applies, V-017, V-019–V-022 |

V-015 (cloud credentials) and V-016 (location privacy) remain separate release checks. V-018 (persistent diagnostic history) is optional. The SEC-03 fixture calculation confirms byte-level consistency only. It does not establish firmware, cryptographic provider, or protocol implementation conformance.

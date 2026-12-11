# MotoSync threat model

The scope is the Android app, the BLE peer interface, the two-controller vehicle path, and MotoSync data in storage, diagnostics, builds, and cloud requests. The Android flows come from SEC-01. The vehicle flows reflect the supplied hardware description and are provisional until firmware review. [Audit evidence](audit_summary.md)

## Data flow and trust boundaries

```mermaid
flowchart LR
    R["Rider and phone OS"]
    B["Nearby BLE peers and radio"]
    C["Google Maps Platform"]
    K["Build inputs and artifact publication"]
    X["Backup, device transfer and diagnostic recipients"]
    G["GPS and vehicle sensors"]
    O["Arduino_GFX display and haptic output"]

    subgraph PHONE["Android app and app-private storage"]
        N["Navigation and existing UI"]
        L["ClusterLink, protocol and BLE adapter"]
        P["Location history and diagnostics"]
        Q["Maps and web-service credentials"]
        N -->|"Navigation, street, trip and haptic intent"| L
        L -->|"Fuel, battery and link state"| N
        N -->|"Ride records"| P
        L -->|"Payload diagnostics today"| P
    end

    subgraph VEHICLE["ESP32 and ESP32-S3 vehicle environment"]
        U["Sensor input and UART boundary"]
        E["Cluster-side BLE peer, assignment unverified"]
        V["Vehicle and navigation state, firmware unseen"]
        E -->|"Navigation and haptic path, details unverified"| V
        V -.->|"Fuel and battery source mapping unverified"| E
    end

    R -->|"Location fixes and rider actions · B1"| N
    L <-->|"BLE command and telemetry traffic · B2"| B
    B <-->|"Advertised service and GATT · B2"| E
    G -->|"Measurements · B3"| U
    U -->|"Controller-to-controller vehicle measurements over UART · B4"| V
    V -.->|"Display and actuation dispatch · B5"| O
    N <-->|"Search and route data over HTTPS · B6"| C
    Q -->|"API credentials · B6"| C
    K -->|"Build-time credential inputs · B7"| Q
    P -->|"Backup, transfer or diagnostic copies · B8"| X
```

| Boundary | Trust decision |
| --- | --- |
| B1 Rider and phone OS → app | Permission and enrollment intent are separate from location measurement authenticity. |
| B2 BLE radio ↔ both endpoints | Discovery identifies a candidate. Enrollment and session verification establish identity and authority. |
| B3 Physical sensors and GNSS → vehicle | Preserve measurement provenance, including simulated GPS fallback. An authenticated message does not establish physical accuracy. |
| B4 UART between controllers | Treat parsing, framing, fault states, and controller trust as separate questions. |
| B5 Vehicle state → display and motors | Gate command dispatch and bound side effects in the receiver. |
| B6 App ↔ cloud | Protect requests and API access. Minimize location disclosure to what the feature needs. |
| B7 Build inputs → app and published artifacts | Build-time injection can put credentials in distributed packages. |
| B8 App storage → external copies | Location history, diagnostic content, and temporary files cross a separate privacy boundary. |

Supplied vehicle architecture uses the Arduino framework on ESP32 and ESP32-S3, with Arduino_GFX output. UART is reported as 115200 baud, 8N1, nominal 500 ms updates, using the supplied `DATA` record. The NEO-6M speed source has a simulated fallback. Reported inputs also include MPU6050, BH1750, a fuel potentiometer, and a digital sound sensor. BLE termination, UART producer/consumer assignment, framing details, and validation remain integration questions. The update interval is context for testing. Expiry limits require separate approval.

## Assets

| Asset | Security properties |
| --- | --- |
| Navigation, street and trip data | Origin authenticity, integrity, freshness, and confidentiality for sensitive location content |
| Haptic command and strength | Command authorization, freshness, bounded effects, and safe cancellation |
| Vehicle telemetry and provenance | Integrity, source separation, and explicit unavailable, stale, invalid or fault state |
| Pairing and provisioning credentials | Confidentiality, per-peer binding, controlled enrollment, and revocation |
| Session state | Binding to enrolled peer and protocol version, anti-replay state, and teardown on loss |
| Location history and copies | Access control, retention, deletion, and backup/transfer scope |
| Cloud API credentials | Restricted scope and origin, controlled distribution and rotation |
| Security event counters and diagnostics | Accurate classification, bounded storage, and privacy-preserving output |

## Actors, capabilities and assumptions

| Actor or condition | Capability used in this assessment |
| --- | --- |
| Nearby untrusted BLE peer | Can advertise or communicate within radio range and consume connection or queue resources. No assumed access to protected credentials. |
| Previously enrolled or compromised phone | Can use capabilities the receiver grants to that identity. The design must bound allowed side effects and support revocation. |
| Public artifact reader | Can inspect a distributed build without owning a phone or an ESP32. Cloud use still depends on credential state and restrictions. |
| Person with access to a backup, transfer or diagnostic copy | Can inspect information included in that copy, subject to device and account controls. |
| Person with physical access | May reach wiring, debug interfaces, or storage. Actual protections are unknown. |
| Environmental disturbance | GNSS error, sensor faults and radio interference can produce security-relevant unavailability without a malicious actor. |

The prototype supplements the OEM instrument cluster. Short-range radio, matching identifiers, and OS permissions alone supply no assurance of peer identity. Enrollment trust, key storage, link protection, clock behaviour across resets, and the firmware split remain open. Use synthetic fixtures and authorized lab equipment for later verification. [Residual risks](residual_risks.md)

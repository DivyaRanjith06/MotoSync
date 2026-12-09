# Open integration decisions

All items below are open. The workstreams listed are discussion participants. The team still needs to confirm final integration ownership. Record each confirmed decision and update the affected contracts and tests before firmware integration. Keep any mock parameters labelled as simulation-only. [Requirements](requirements.md)

| Decision | Confirm before integration | Workstreams |
| --- | --- | --- |
| Firmware versions | ESP-IDF and firmware LVGL versions, including the public APIs shared with the dashboard | Hardware, cluster software |
| Speed source | Final source, units, update cadence, and validity criteria | Hardware, cluster software |
| Display and touch | Exact display configuration, firmware framebuffer format, pixel byte order, and hardware pin assignments | Hardware, cluster software |
| UART | Protocol, message format, and update frequency between controllers | Hardware, cluster software |
| BLE navigation contract | Message schema, UUIDs, versioning, cadence, and availability of ETA and remaining trip distance | Android, hardware, cluster software |
| Authentication and pairing | Trust and authentication contract, authorized pairing events, and responsibility for end-to-end security integration | Android, hardware, cluster software |
| Sensor calibration and faults | Calibration inputs, valid ranges, and fault bands, including fuel and battery sensing | Hardware, cluster software |
| Range estimation | Fuel tank capacity, consumption model, and availability and validity criteria for a range estimate | Hardware, cluster software |
| Battery warnings | Warning and recovery thresholds that define hysteresis | Hardware, cluster software |
| Signal freshness | Per-signal timeouts and recovery criteria, including navigation after disconnect or interrupted updates | Android, hardware, cluster software |
| Brightness mapping | Ambient-light mapping parameters and hardware brightness limits | Hardware, cluster software |
| Haptic feedback | Trigger distances, timing, strength, and duplicate-suppression criteria | Android, hardware, cluster software |
| Test framework | Host test runner, automation setup, and evidence format | Cluster software |
| Firmware integration | Integration owner, workstream handoffs, and responsibility for hardware acceptance | Hardware, Android, cluster software |

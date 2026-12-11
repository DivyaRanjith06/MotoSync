# MotoSync repository instructions

## Scope and permissions

- Work exclusively on F1 packet and command validation, F2 freshness and fail-safe handling, F3 Android sensitive-data protection, and F4 restricted BLE device access. Implement only the explicitly assigned task and stop when complete.
- Preserve existing application and firmware functionality, the Android UI, Arduino_GFX dashboard, and navigation and routing algorithms.
- Preserve BLE UUIDs, BLE payload formats, UART formats, and the existing communication architecture. Keep discontinued custom authentication, key derivation and application-layer replay work outside the active build.
- Prefer terminal commands and direct file operations. Get explicit approval before using graphical computer control or installing or updating software.
- Leave system settings, persistent environment variables, unrelated files and applications, and the migration backup untouched. Preserve the verified archive of retired work.
- Get explicit approval before committing, pushing, force-pushing, resetting or deleting files.

## Design and verification

- Keep security policy in independent modules behind minimal integration hooks. Modify team source only when enforcement requires it, and document the reason for each change.
- Check current native BLE link security and owner-approved bond enrollment before protected operations. Keep enrollment and revocation on a trusted owner path and fail closed when the stack or persistent registry cannot supply reliable evidence.
- Implement assigned security changes directly. Avoid intermediate teammate dependencies by using synthetic fixtures and host tests. Reserve actual hardware verification for final integration.
- Use caller-supplied monotonic time for freshness. Update accepted readings and timestamps only after validation. Keep wireless commands outside the write authority for vehicle measurements.
- Confirm existing hardware and protocol contracts before enabling live enforcement. Label synthetic values and keep unresolved limits explicit. Keep dependencies and implementation scope minimal.
- Run Git status before and after implementation tasks. Write and run relevant automated tests for portable logic. Report changed files, actual results, warnings, blockers, assumptions and unverified behaviour.
- Keep committed material public-safe. Store credentials, personal information, private discussions, machine-specific paths and unredacted diagnostics privately. Describe evidence without claiming automotive cybersecurity compliance.

## Commit conventions

- Use Conventional Commits. Use `type(scope): meaningful description` when a scope clarifies the change and `type: meaningful description` for repo-wide changes.
- Describe the actual engineering change. Add a body for substantial changes and keep unrelated changes in separate commits.
- Get explicit approval for each commit or push.

[Project context](PROJECT_CONTEXT.md) · [Security requirements](docs/security/security_requirements.md) · [Verification matrix](docs/security/verification_matrix.md)

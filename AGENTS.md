# MotoSync repository instructions

## Scope and permissions

- Work within the MotoSync repository, implement only the explicitly assigned task, and stop when it is complete.
- Prefer terminal commands and direct file operations. Get explicit approval before using graphical computer control or installing or updating software.
- Leave system settings, persistent environment variables, unrelated files and applications, and the migration backup untouched.
- Leave upstream files in `simulator/lvgl/` and its pinned revision untouched.
- Get explicit approval before committing, pushing, force-pushing, resetting, or deleting files.

## Design and integration

- Keep calculations, validation, and decisions independent of LVGL, SDL, ESP32 headers, and GPIO operations. Keep platform-specific code behind interfaces.
- Use public LVGL APIs for UI work. Route hardware actuation through the hardware layer.
- Use caller-supplied monotonic time for freshness logic and tests. Keep trusted vehicle readings isolated from wireless navigation input and represent stale or invalid values explicitly.
- Use confirmed hardware and communication contracts. Label mock values as simulation-only and record unresolved parameters in the open decisions document.

## Commit conventions

- Use Conventional Commits. Format scoped titles as `type(scope): meaningful description` and use `type: meaningful description` when a scope adds no clarity.
- Describe the functionality or engineering change in the title. Include a body for substantial changes.
- Keep unrelated changes in separate commits.
- Get explicit approval for each commit or push.

## Verification and reporting

- Run Git status before and after each implementation task.
- Write automated tests for portable logic and run the relevant checks within the task's scope. Report actual results, warnings, blockers, assumptions, and unverified behaviour.
- Report all created, modified, or deleted files.
- Keep committed material public-safe. Store credentials, provisioning secrets, personal contact information, private team discussions, proprietary material, machine-specific paths, and unredacted logs privately. Describe prototype evidence without claiming automotive functional safety or cybersecurity compliance.

[Project context](PROJECT_CONTEXT.md) · [Requirements](docs/requirements/requirements.md) · [Open decisions](docs/requirements/open_decisions.md)

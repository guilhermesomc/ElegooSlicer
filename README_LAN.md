# Local Slicer LAN — Windows test fork

Based on ELEGOO Slicer v1.5.3.5, upstream commit
`3f1042e9e44c4ad10a721d7c9432c8fe15205202`.
This is an independent modified build, with its own name, install directory and settings directory.
It retains the original AGPL-3.0 license and third-party notices.

## Intended behavior

Keep model import, slicing, G-code export, printer/filament/process presets,
calibration, local printer discovery, LAN transfers, printer control, CANVAS
and LAN camera transport. Print settings and G-code generation have not been
deliberately changed by this patch.

Remove telemetry collection and reporting, Sentry crash submission, ELEGOO
accounts, cloud agents, cloud printer services, marketplace/home web content,
online profile synchronization and automatic update services. The network SDK
is built with cloud features disabled and without Agora cloud libraries.

Native HTTP and embedded Windows printer pages accept numeric private IPv4
addresses and loopback only. Public destinations, DNS hostnames and HTTP
redirects are blocked. Add a printer by its numeric LAN address if needed.
The home screen is native. The embedded LAN printer interface is pinned by
archive hash; cloud RTC is disabled while local WebSocket/HTTP transports remain.

## Installation and first test

Run `LocalSlicerLAN-1.5.3.5-Windows-x64-Setup.exe`. The installer needs administrator
rights to install application-specific Windows Firewall rules blocking public
addresses. It does not change the default firewall policy. The installation
stops if it cannot create those rules.

The default installation is `C:\Program Files\LocalSlicerLAN`. It uses a separate
`LocalSlicerLAN` settings folder and does not migrate ELEGOO account tokens.
Install a current Microsoft WebView2 Runtime separately if printer pages report
that the runtime is missing or too old. The application does not download one.

Choose your printer, filament and process presets. Compare a saved project's
preview and estimates with your existing slicer before printing. Connect your
printer in LAN mode and test status, camera, CANVAS and file transfer. This
fork changes the PC application only; it does not change printer firmware or
the printer's own network traffic.

Uninstall through Windows Installed Apps. Only this installation's firewall rules
and listed installed files are removed. User settings and other files are retained.

## Build and verification

The `Build LAN Windows` GitHub Actions workflow builds the dependencies from source,
checks that Sentry/Agora libraries are absent, compiles the slicer, tests the
native URL policy and real WebView2 request interception, packages an NSIS
installer and checks command-line startup. Build failures prevent publication
of the installer artifact. Physical printing, camera and CANVAS operation still need a compatible printer.
Whole-application packet-capture validation is still pending.

Source and workflow:
https://github.com/guilhermesomc/ElegooSlicer/tree/codex/lan-only-1.5.3.5

Upstream:
https://github.com/elegooofficial/ElegooSlicer

This is a test fork, not an ELEGOO-supported release. Component tests do not
establish that every third-party runtime is silent. Review complete application
traffic when validating a release, including Microsoft WebView2 subprocesses.

## Verified Windows test build — 2026-12-03

Download the installer ZIP while signed into GitHub:
https://github.com/guilhermesomc/ElegooSlicer/actions/runs/47201310599/artifacts/15772359295

Extract the ZIP and run `LocalSlicerLAN-1.5.3.5-Windows-x64-Setup.exe`.
This is an unsigned test build. The artifact is retained until 2027-01-02;
keep a downloaded copy if needed later.

Installer SHA-256:
`7061f5e69e0ef82f27f3e1c8991751d9fd029189fbfd6e47b39ffd3acccab49d`

Validation completed in run 47201310599:
- Windows x64 Release application compiled and linked; excluded cloud libraries absent.
- Native destination tests and real WebView2 request-interception test passed.
- Application command-line startup returned zero.
- Silent installation created both application-specific firewall rules.
- The installed application sliced a 20 mm cube using CC2 0.4 mm / standard 0.20 mm / PLA profiles, producing 208,007 bytes of G-code and 4,001 extrusion moves.
- Uninstallation removed the application and its firewall rules while retaining a user-created file.

The normal Windows build workflow now uses Ninja and deploys the same required
runtime DLLs as Visual Studio. The installer and slicing checks are included in
that workflow. The application source used for the executable is unchanged by
the deployment correction.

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
of the installer artifact. Full printing and whole-application packet-capture
validation require a finished build and a compatible physical printer.

Source and workflow:
https://github.com/guilhermesomc/ElegooSlicer/tree/codex/lan-only-1.5.3.5

Upstream:
https://github.com/ELEGOO-3D/ElegooSlicer

This is a test fork, not an ELEGOO-supported release. Component tests do not
establish that every third-party runtime is silent. Review complete application
traffic when validating a release, including Microsoft WebView2 subprocesses.

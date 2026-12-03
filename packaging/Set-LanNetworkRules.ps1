param([Parameter(Mandatory=$true)][string]$InstallDirectory, [switch]$Remove)
$ErrorActionPreference = 'Stop'
$directory = [IO.Path]::GetFullPath($InstallDirectory).TrimEnd('\')
$program = Join-Path $directory 'local-slicer-lan.exe'
$groupName = 'LocalSlicerLAN'
$existing = @(Get-NetFirewallRule -Group $groupName -ErrorAction SilentlyContinue)
foreach ($rule in $existing) {
    $application = $rule | Get-NetFirewallApplicationFilter
    if ($application.Program -eq $program) { $rule | Remove-NetFirewallRule }
}
if ($Remove) { exit 0 }
if (-not (Test-Path -LiteralPath $program -PathType Leaf)) { throw 'Local Slicer LAN executable missing' }
$ranges = Get-Content -Raw -LiteralPath (Join-Path $directory 'public-address-ranges.json') | ConvertFrom-Json
foreach ($version in @('ipv4','ipv6')) {
    New-NetFirewallRule -DisplayName "Local Slicer LAN - block public $version" -Group $groupName `
        -Direction Outbound -Action Block -Enabled True -Profile Any -Program $program `
        -RemoteAddress @($ranges.$version) | Out-Null
}

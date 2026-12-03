Unicode true
!include MUI2.nsh
!include FileFunc.nsh
Name "Local Slicer LAN 1.5.3.5"
OutFile "..\build-lan\LocalSlicerLAN-1.5.3.5-Windows-x64-Setup.exe"
InstallDir "$PROGRAMFILES64\LocalSlicerLAN"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
!define MUI_ABORTWARNING
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "..\LICENSE.txt"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
Function .onVerifyInstDir
  ${GetFileName} "$INSTDIR" $0
  StrCmp $0 "LocalSlicerLAN" valid
  Abort
  valid:
FunctionEnd
Section "Local Slicer LAN"
  SetShellVarContext all
  SetRegView 64
  SetOutPath "$INSTDIR"
  File /r "..\build-lan\stage\*"
  nsExec::ExecToLog '"$SYSDIR\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "$INSTDIR\Set-LanNetworkRules.ps1" -InstallDirectory "$INSTDIR"'
  Pop $0
  StrCmp $0 "0" configured
  MessageBox MB_ICONSTOP "The local-network restriction could not be installed. Installation stopped." /SD IDOK
  SetErrorLevel 1
  Abort
  configured:
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateDirectory "$SMPROGRAMS\Local Slicer LAN"
  CreateShortCut "$SMPROGRAMS\Local Slicer LAN\Local Slicer LAN.lnk" "$INSTDIR\local-slicer-lan.exe"
  CreateShortCut "$DESKTOP\Local Slicer LAN.lnk" "$INSTDIR\local-slicer-lan.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\LocalSlicerLAN" "DisplayName" "Local Slicer LAN 1.5.3.5"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\LocalSlicerLAN" "UninstallString" '$\"$INSTDIR\Uninstall.exe$\"'
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\LocalSlicerLAN" "DisplayVersion" "1.5.3.5"
SectionEnd
Section "Uninstall"
  SetShellVarContext all
  SetRegView 64
  ${GetFileName} "$INSTDIR" $0
  StrCmp $0 "LocalSlicerLAN" valid
  Abort
  valid:
  nsExec::ExecToLog '"$SYSDIR\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "$INSTDIR\Set-LanNetworkRules.ps1" -InstallDirectory "$INSTDIR" -Remove'
  Pop $0
  !include "stage-uninstall.nsh"
  Delete "$INSTDIR\Uninstall.exe"
  RMDir "$INSTDIR"
  Delete "$DESKTOP\Local Slicer LAN.lnk"
  Delete "$SMPROGRAMS\Local Slicer LAN\Local Slicer LAN.lnk"
  RMDir "$SMPROGRAMS\Local Slicer LAN"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\LocalSlicerLAN"
SectionEnd

Unicode true
!define MUI_ICON "..\packaging\icon.ico"
!define MUI_UNICON "..\packaging\icon.ico"
!include "MUI2.nsh"
!include "x64.nsh"
Name "Groove Pilot 6.0.1"
OutFile "GroovePilot-6.0.1-win64.exe"
InstallDir "$PROGRAMFILES64\Groove Pilot"
RequestExecutionLevel admin
SetCompressor /SOLID zlib
!define KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\GroovePilot"
!define VST "$COMMONFILES64\VST3\Groove Pilot.vst3"
!define MUI_WELCOMEPAGE_TITLE "$(StartTitle)"
!define MUI_WELCOMEPAGE_TEXT "$(StartText)"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_TITLE "$(DoneTitle)"
!define MUI_FINISHPAGE_TEXT "$(DoneText)"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Russian"
!include "..\packaging\SetupText.nsh"
Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_OK "$(Need64)"
    Abort
  ${EndIf}
FunctionEnd
Section "$(CoreTitle)" Core
  SectionIn RO
  SetShellVarContext all
  SetRegView 64
  SetOutPath "$INSTDIR"
  File "..\Windows\*.gpb"
  File "..\Windows\bank.bin"
  File "..\Windows\*.txt"
  File "..\Windows\*.md"
  File "..\Windows\CREDITS"
  File "..\Windows\*GPL-*"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  WriteRegStr HKLM "${KEY}" "DisplayName" "Groove Pilot"
  WriteRegStr HKLM "${KEY}" "DisplayVersion" "6.0.1"
  WriteRegStr HKLM "${KEY}" "UninstallString" '$\"$INSTDIR\Uninstall.exe$\"'
  CreateDirectory "$SMPROGRAMS\Groove Pilot"
  CreateShortcut "$SMPROGRAMS\Groove Pilot\Readme.lnk" "$INSTDIR\README.txt"
SectionEnd
Section "VST3 x64"
  SetOutPath "${VST}\Contents\x86_64-win"
  File "..\Windows\Groove Pilot.vst3\Contents\x86_64-win\Groove Pilot.vst3"
  WriteRegDWORD HKLM "${KEY}" "VstInstalled" 1
SectionEnd
Section "$(AppTitle)"
  SetShellVarContext all
  SetOutPath "$INSTDIR"
  File "..\Windows\Groove Pilot.exe"
  WriteRegDWORD HKLM "${KEY}" "AppInstalled" 1
  CreateShortcut "$SMPROGRAMS\Groove Pilot\Groove Pilot.lnk" "$INSTDIR\Groove Pilot.exe"
SectionEnd
Section "Uninstall"
  SetRegView 64
  SetShellVarContext all
  ReadRegDWORD $0 HKLM "${KEY}" "VstInstalled"
  ${If} $0 == 1
  Delete "${VST}\Contents\x86_64-win\Groove Pilot.vst3"
  RMDir "${VST}\Contents\x86_64-win"
  RMDir "${VST}\Contents"
  RMDir "${VST}"
  ${EndIf}
  Delete "$SMPROGRAMS\Groove Pilot\Groove Pilot.lnk"
  Delete "$SMPROGRAMS\Groove Pilot\Readme.lnk"
  RMDir "$SMPROGRAMS\Groove Pilot"
  ReadRegDWORD $1 HKLM "${KEY}" "AppInstalled"
  ${If} $1 == 1
  Delete "$INSTDIR\Groove Pilot.exe"
  ${EndIf}
  Delete "$INSTDIR\Live.gpb"
  Delete "$INSTDIR\Sessions.gpb"
  Delete "$INSTDIR\Tama.gpb"
  Delete "$INSTDIR\bank.bin"
  Delete "$INSTDIR\NOTICE.txt"
  Delete "$INSTDIR\README.txt"
  Delete "$INSTDIR\Colombo.txt"
  Delete "$INSTDIR\SDK-LICENSE.txt"
  Delete "$INSTDIR\JUCE-LICENSE.md"
  Delete "$INSTDIR\CREDITS"
  Delete "$INSTDIR\AGPL-3.0"
  Delete "$INSTDIR\GPL-2"
  Delete "$INSTDIR\GPL-3"
  Delete "$INSTDIR\Uninstall.exe"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "${KEY}"
SectionEnd

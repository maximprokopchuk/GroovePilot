Unicode true
!define MUI_ICON "..\packaging\icon.ico"
!define MUI_UNICON "..\packaging\icon.ico"
!include "MUI2.nsh"
!include "x64.nsh"
Name "Groove Pilot 4.0 Beta"
OutFile "GroovePilot-4.0-beta-win64.exe"
InstallDir "$PROGRAMFILES64\Groove Pilot"
RequestExecutionLevel admin
SetCompressor /SOLID zlib
!define KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\GroovePilot"
!define VST "$COMMONFILES64\VST3\Groove Pilot.vst3"
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "Russian"
Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_OK "Требуется Windows x64"
    Abort
  ${EndIf}
FunctionEnd
Section "Groove Pilot — банки и документация" Core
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
  WriteRegStr HKLM "${KEY}" "DisplayVersion" "4.0.0-beta"
  WriteRegStr HKLM "${KEY}" "UninstallString" '$\"$INSTDIR\Uninstall.exe$\"'
  CreateDirectory "$SMPROGRAMS\Groove Pilot"
  CreateShortcut "$SMPROGRAMS\Groove Pilot\Readme.lnk" "$INSTDIR\README.txt"
SectionEnd
Section "VST3 x64"
  SetOutPath "${VST}\Contents\x86_64-win"
  File "..\Windows\Groove Pilot.vst3\Contents\x86_64-win\Groove Pilot.vst3"
  WriteRegDWORD HKLM "${KEY}" "VstInstalled" 1
SectionEnd
Section "Отдельное приложение"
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

; Jagged Alliance 2: Arulco Revisited — Native 64-Bit Port Windows NSIS Installer
; Built on Linux via makensis (NSIS 3.x) by scripts/build-windows.sh

!ifndef JA2N_VERSION
  !define JA2N_VERSION "1.6.4"
!endif
!ifndef JA2N_STAGE
  !if /FileExists "build\release-stage-win64\LICENSE"
    !define JA2N_STAGE "build\release-stage-win64"
  !else
    !define JA2N_STAGE "..\..\build\release-stage-win64"
  !endif
!endif
!ifndef JA2N_OUT_EXE
  !if /FileExists "build\release-stage-win64\LICENSE"
    !define JA2N_OUT_EXE "dist\ja2-native-port-${JA2N_VERSION}-win64-setup.exe"
  !else
    !define JA2N_OUT_EXE "..\..\dist\ja2-native-port-${JA2N_VERSION}-win64-setup.exe"
  !endif
!endif

!include "MUI2.nsh"

Name "Jagged Alliance 2: Arulco Revisited (${JA2N_VERSION})"
OutFile "${JA2N_OUT_EXE}"
InstallDir "$LOCALAPPDATA\JA2-Native-Port"
InstallDirRegKey HKCU "Software\JA2-Native-Port" "InstallDir"
RequestExecutionLevel user
SetCompressor /SOLID lzma

!define MUI_ABORTWARNING
!define MUI_FINISHPAGE_RUN "$INSTDIR\bin\ja2-setup-gui.exe"
!define MUI_FINISHPAGE_RUN_TEXT "Launch Jagged Alliance 2 Setup Wizard now"
!define MUI_FINISHPAGE_SHOWREADME "$INSTDIR\README.md"
!define MUI_FINISHPAGE_SHOWREADME_TEXT "View README (GOG setup & controls)"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "${JA2N_STAGE}\LICENSE"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "English"

Section "Native 64-Bit Engine & Setup Wizard" SecMain
  SectionIn RO
  SetOutPath "$INSTDIR"

  File "${JA2N_STAGE}\README.md"
  File "${JA2N_STAGE}\CREDITS.md"
  File "${JA2N_STAGE}\CHANGELOG.md"
  File "${JA2N_STAGE}\LICENSE"
  File "${JA2N_STAGE}\LICENSES.md"
  File "${JA2N_STAGE}\LEGAL.md"
  File "${JA2N_STAGE}\VERSION"
  File "${JA2N_STAGE}\SETUP-WINDOWS.txt"

  ; Include all language variants of both classic and Tactical AI Plus engines.
  SetOutPath "$INSTDIR\bin"
  File /r "${JA2N_STAGE}\bin\*.*"

  ; Include installer\plus_ai for the Setup Wizard's Data-PlusAI overlay.
  SetOutPath "$INSTDIR\installer"
  File /r "${JA2N_STAGE}\installer\*.*"

!ifdef JA2N_HUD_ATLAS
  SetOutPath "$INSTDIR\mods"
  File "/oname=${JA2N_HUD_ATLAS_NAME}" "${JA2N_HUD_ATLAS}"
!endif
!ifdef JA2N_LEGION2_LANGUAGES
  SetOutPath "$INSTDIR\mods"
  File "/oname=${JA2N_LEGION2_LANGUAGES_NAME}" "${JA2N_LEGION2_LANGUAGES}"
!endif

  SetOutPath "$INSTDIR\tools"
  File /r "${JA2N_STAGE}\tools\*.*"

  SetOutPath "$INSTDIR\manifests"
  File /r "${JA2N_STAGE}\manifests\*.*"

  SetOutPath "$INSTDIR\docs"
  File /r "${JA2N_STAGE}\docs\*.*"

  SetOutPath "$INSTDIR\src"
  File /r "${JA2N_STAGE}\src\*.*"

  SetOutPath "$INSTDIR\Shaders"
  File /r "${JA2N_STAGE}\Shaders\*.*"

  ; Start Menu & Desktop shortcuts
  CreateDirectory "$SMPROGRAMS\Jagged Alliance 2 Native Port"
  SetOutPath "$INSTDIR"
  CreateShortCut "$SMPROGRAMS\Jagged Alliance 2 Native Port\Setup Wizard (Install GOG Files).lnk" "$INSTDIR\bin\ja2-setup-gui.exe" "" "$INSTDIR\bin\ja2-setup-gui.exe" 0
  CreateShortCut "$SMPROGRAMS\Jagged Alliance 2 Native Port\Uninstall.lnk" "$INSTDIR\Uninstall.exe"
  CreateShortCut "$DESKTOP\Jagged Alliance 2 Setup Wizard.lnk" "$INSTDIR\bin\ja2-setup-gui.exe" "" "$INSTDIR\bin\ja2-setup-gui.exe" 0

  WriteRegStr HKCU "Software\JA2-Native-Port" "InstallDir" "$INSTDIR"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\JA2-Native-Port" "DisplayName" "Jagged Alliance 2: Arulco Revisited Native Port (${JA2N_VERSION})"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\JA2-Native-Port" "UninstallString" '"$INSTDIR\Uninstall.exe"'
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\JA2-Native-Port" "DisplayVersion" "${JA2N_VERSION}"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\JA2-Native-Port" "Publisher" "Good Old Games Dev"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
SectionEnd

Section "Uninstall"
!ifdef JA2N_HUD_ATLAS
  Delete "$INSTDIR\mods\${JA2N_HUD_ATLAS_NAME}"
!endif
!ifdef JA2N_LEGION2_LANGUAGES
  Delete "$INSTDIR\mods\${JA2N_LEGION2_LANGUAGES_NAME}"
!endif
!ifdef JA2N_HUD_ATLAS | JA2N_LEGION2_LANGUAGES
  RMDir "$INSTDIR\mods"
!endif
  Delete "$DESKTOP\Jagged Alliance 2 Setup Wizard.lnk"
  Delete "$DESKTOP\Jagged Alliance 2 Native Port.lnk"
  RMDir /r "$SMPROGRAMS\Jagged Alliance 2 Native Port"
  RMDir /r "$INSTDIR\bin"
  RMDir /r "$INSTDIR\installer"
  !include "${JA2N_STAGE}\tools-uninstall.nsh"
  RMDir /r "$INSTDIR\manifests"
  RMDir /r "$INSTDIR\docs"
  RMDir /r "$INSTDIR\src"
  RMDir /r "$INSTDIR\Shaders"
  Delete "$INSTDIR\README.md"
  Delete "$INSTDIR\CREDITS.md"
  Delete "$INSTDIR\CHANGELOG.md"
  Delete "$INSTDIR\LICENSE"
  Delete "$INSTDIR\LICENSES.md"
  Delete "$INSTDIR\LEGAL.md"
  Delete "$INSTDIR\VERSION"
  Delete "$INSTDIR\SETUP-WINDOWS.txt"
  Delete "$INSTDIR\Play.bat"
  Delete "$INSTDIR\Play Jagged Alliance 2.bat"
  Delete "$INSTDIR\JA2 Campaigns.bat"
  Delete "$INSTDIR\JA2 Launcher.bat"
  Delete "$INSTDIR\.ja2n-install.json"
  Delete "$INSTDIR\Uninstall.exe"
  ; Note: keep $INSTDIR\game (contains user game data & Profiles\SavedGames) unless empty
  RMDir "$INSTDIR"
  DeleteRegKey HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\JA2-Native-Port"
  DeleteRegKey HKCU "Software\JA2-Native-Port"
SectionEnd

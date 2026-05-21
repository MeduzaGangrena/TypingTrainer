#define MyAppName "KostikTrainer"
#define MyAppVersion "1.0.0"
#define MyAppExeName "TypingTrainerNormal.exe"
#define MyAppPublisher "kolo"

#define BuildDir "typing_trainer_normal\build\Release"

#define VCRedistDir "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Redist\MSVC\14.44.35112\x64\Microsoft.VC143.CRT"

[Setup]
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
OutputDir=installer_output
OutputBaseFilename=KostikTrainer_Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern

[Languages]
Name: "russian"; MessagesFile: "compiler:Languages\Russian.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Создать ярлык на рабочем столе"; GroupDescription: "Дополнительно:"; Flags: unchecked

[Files]
; Основной экзешник
Source: "{#BuildDir}\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion

; Данные приложения
Source: "typing_trainer_normal\build\custom_texts.txt";     DestDir: "{app}"; Flags: ignoreversion
Source: "typing_trainer_normal\build\typing_trainer_data.json"; DestDir: "{app}"; Flags: ignoreversion

; MSVC Runtime DLL (C++ redistribution)
Source: "{#VCRedistDir}\msvcp140.dll";      DestDir: "{app}"; Flags: ignoreversion
Source: "{#VCRedistDir}\vcruntime140.dll";  DestDir: "{app}"; Flags: ignoreversion
Source: "{#VCRedistDir}\vcruntime140_1.dll"; DestDir: "{app}"; Flags: ignoreversion

; Universal CRT (Windows 10 SDK)
Source: "C:\Windows\System32\ucrtbase.dll"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist

[Icons]
Name: "{group}\{#MyAppName}";       Filename: "{app}\{#MyAppExeName}"
Name: "{group}\Удалить программу";  Filename: "{uninstallexe}"
Name: "{commondesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "Запустить {#MyAppName}"; Flags: nowait postinstall skipifsilent
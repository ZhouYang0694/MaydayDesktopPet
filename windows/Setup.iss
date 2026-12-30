#define AppTitle "五月之约"
#define Version "2.0.0"

[Setup]
AppId=MaydayDesktopPet
AppName={#AppTitle}
AppVersion={#Version}
AppVerName={#AppTitle} 2.0
AppPublisher=ZhouYang0694
AppPublisherURL=https://github.com/ZhouYang0694/MaydayDesktopPet
AppSupportURL=https://github.com/ZhouYang0694/MaydayDesktopPet/issues
AppUpdatesURL=https://github.com/ZhouYang0694/MaydayDesktopPet/releases
AppMutex=Local\Mayday.Desktop.1
VersionInfoVersion={#Version}.0
VersionInfoDescription={#AppTitle} 安装程序
DefaultDirName={localappdata}\Programs\MaydayDesktopPet
DefaultGroupName={#AppTitle}
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0.17763
SetupIconFile=..\artwork\icon\Mayday.ico
UninstallDisplayIcon={app}\Mayday.exe
OutputDir=..\dist
OutputBaseFilename=MaydayDesktopPet-{#Version}-Windows-x64-Setup
Compression=lzma2/normal
SolidCompression=yes
WizardStyle=modern
DisableWelcomePage=yes
DisableReadyPage=yes
ShowLanguageDialog=no

[Messages]
SetupAppTitle=安装五月之约
SetupWindowTitle=安装 %1
ButtonBack=返回(&B)
ButtonNext=下一步(&N)
ButtonInstall=安装(&I)
ButtonCancel=取消
ButtonFinish=完成(&F)
ButtonBrowse=浏览(&B)...
SelectDirLabel3=安装程序将把 [name] 安装到下列文件夹。
WizardSelectDir=安装位置
SelectDirDesc=选择一个文件夹来安装 [name]。
SelectDirBrowseLabel=要使用其他文件夹，请点击「浏览」。
DiskSpaceGBLabel=至少需要 [gb] GB 可用空间。
DiskSpaceMBLabel=至少需要 [mb] MB 可用空间。
WizardInstalling=正在安装
InstallingLabel=正在安装 [name]，请稍候。
FinishedHeadingLabel=[name] 已安装
FinishedLabelNoIcons=请点击「完成」退出安装程序。
FinishedLabel=可以从开始菜单打开 [name]。点击托盘里的粉球，可以添加或更换桌宠。
SetupAppRunningError=请先从系统托盘退出 %1，然后再试。
UninstallAppRunningError=请先从系统托盘退出 %1，然后再试。

[Files]
Source: "..\build\Mayday.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\media\*.pet"; DestDir: "{app}\media"; Flags: ignoreversion
Source: "..\build\media\cards\*.jpg"; DestDir: "{app}\media\cards"; Flags: ignoreversion
Source: "..\build\media\thumbs\*.png"; DestDir: "{app}\media\thumbs"; Flags: ignoreversion
Source: "..\LICENSE"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\ARTWORK.md"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{userprograms}\{#AppTitle}"; Filename: "{app}\Mayday.exe"; WorkingDir: "{app}"

[Run]
Filename: "{app}\Mayday.exe"; Description: "启动五月之约"; Flags: nowait postinstall skipifsilent

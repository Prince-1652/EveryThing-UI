[Rainmeter]
Update=1000
AccurateText=1
DynamicWindowSize=1
DefaultAlwaysOnTop=1
OnRefreshAction=[!Move 0 (#SCREENAREAHEIGHT#-60)][!UpdateMeasure MeasureOverrideTheme][!UpdateMeasure MeasureOverrideIcon][!UpdateMeasure MeasureDuotoneTheme][!UpdateMeter *][!Redraw]

[Variables]
@IncludeGlobal=#@#Variables.inc
BarH=52
CenterX=(#SCREENAREAWIDTH#/2-295)
RightX=(#SCREENAREAWIDTH#-250)
IconPath=#@#Images\Taskbar\#TaskbarIconStyle#\

; --- MEASURES ---
[MeasureOverrideTheme]
Measure=String
String=#TaskbarTheme#
UpdateDivider=-1
IfMatch=^DARK$
IfMatchAction=[!SetVariable WidgetColor 1A1D1C][!SetVariable HoverColor 2A2E2D][!SetVariable FontColor FFFFFF][!SetVariable IsDark 1]
IfMatch2=^LIGHT$
IfMatchAction2=[!SetVariable WidgetColor F0F0F0][!SetVariable HoverColor E2E2E2][!SetVariable FontColor 000000][!SetVariable IsDark 0]

[MeasureDuotoneTheme]
Measure=String
String=#TaskbarIconStyle#:#IsDark#
DynamicVariables=1
UpdateDivider=-1
IfMatch=^duotone:1$
IfMatchAction=[!SetVariable IconPath "#@#Images\Taskbar\duotone-dark\"]
IfNotMatchAction=[!SetVariable IconPath "#@#Images\Taskbar\#TaskbarIconStyle#\"]

[MeasureOverrideIcon]
Measure=String
String=#TaskbarIconColor#
UpdateDivider=-1
IfMatch=^[0-9A-Fa-f]{6}$
IfMatchAction=[!SetVariable FontColor #TaskbarIconColor#]

[MeasureTime]
Measure=Time
Format=%H:%M

[MeasureVolume]
Measure=Plugin
Plugin=Win7AudioPlugin
UpdateDivider=1
IfCondition=MeasureVolume = -1
IfTrueAction=[!SetOption MeterIconVolume ImageName "#IconPath#speaker-x.png"][!UpdateMeter MeterIconVolume][!Redraw]
IfFalseAction=[!SetOption MeterIconVolume ImageName "#IconPath#speaker-high.png"][!UpdateMeter MeterIconVolume][!Redraw]

[MeasureACLine]
Measure=Plugin
Plugin=PowerPlugin
PowerState=ACLine
IfCondition=MeasureACLine = 1
IfTrueAction=[!SetOption MeterIconBattery ImageName "#IconPath#battery-charging.png"][!UpdateMeter MeterIconBattery][!Redraw]
IfFalseAction=[!SetOption MeterIconBattery ImageName "#IconPath#battery-high.png"][!UpdateMeter MeterIconBattery][!Redraw]

; Running process indicators
[MeasureProcTerminal]
Measure=Plugin
Plugin=Process
ProcessName=WindowsTerminal.exe
UpdateDivider=2
IfCondition=MeasureProcTerminal > 0
IfTrueAction=[!ShowMeter MeterDotTerminal]
IfFalseAction=[!HideMeter MeterDotTerminal]

[MeasureProcWhatsApp]
Measure=Plugin
Plugin=Process
ProcessName=WhatsApp.exe
UpdateDivider=2
IfCondition=MeasureProcWhatsApp > 0
IfTrueAction=[!ShowMeter MeterDotWhatsApp]
IfFalseAction=[!HideMeter MeterDotWhatsApp]

[MeasureProcSettings]
Measure=Plugin
Plugin=Process
ProcessName=SystemSettings.exe
UpdateDivider=2
IfCondition=MeasureProcSettings > 0
IfTrueAction=[!ShowMeter MeterDotSettings]
IfFalseAction=[!HideMeter MeterDotSettings]

; --- FULL-WIDTH TRANSPARENT CANVAS ---
[MeterCanvas]
Meter=Shape
Shape=Rectangle 0,0,#SCREENAREAWIDTH#,#BarH# | StrokeWidth 0 | FillColor 0,0,0,0
DynamicVariables=1

; ==========================================
; LEFT ZONE: EveryThing-UI Settings & Quick Settings (Win+A)
; ==========================================
[MeterBgSettingsUI]
Meter=Shape
Shape=Rectangle 16,0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle 16,0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle 16,0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=[!ActivateConfig "EveryThing-UI\Settings" "Accent.ini"]

[MeterIconSettingsUI]
Meter=Image
ImageName=#IconPath#squares-four.png
ImageTint=#FontColor#
X=29
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

[MeterBgQuick]
Meter=Shape
Shape=Rectangle 78,0,52,52,16 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle 78,0,52,52,16 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle 78,0,52,52,16 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "quicksettings"]

[MeterIconQuick]
Meter=Image
ImageName=#IconPath#sliders-horizontal.png
ImageTint=#FontColor#
X=91
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

; ==========================================
; CENTER ZONE: Start, Search, 6 Pinned Apps
; ==========================================
[MeterBgStart]
Meter=Shape
Shape=Rectangle #CenterX#,0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle #CenterX#,0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle #CenterX#,0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "start"]

[MeterIconStart]
Meter=Image
ImageName=#IconPath#windows-logo.png
ImageTint=#FontColor#
X=(#CenterX#+13)
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

[MeterBgSearch]
Meter=Shape
Shape=Rectangle (#CenterX#+62),0,156,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+62),0,156,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+62),0,156,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "search"]

[MeterIconSearch]
Meter=Image
ImageName=#IconPath#magnifying-glass.png
ImageTint=#FontColor#
X=(#CenterX#+90)
Y=15
W=22
H=22
DynamicVariables=1
AntiAlias=1

[MeterTextSearch]
Meter=String
FontFace=#FontFace#
FontSize=12
FontColor=#FontColor#
X=(#CenterX#+154)
Y=27
StringAlign=CenterCenter
DynamicVariables=1
AntiAlias=1
Text=Search

; 1. File Explorer
[MeterBgExplorer]
Meter=Shape
Shape=Rectangle (#CenterX#+228),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+228),0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+228),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["explorer.exe"]

[MeterIconExplorer]
Meter=Image
ImageName=#IconPath#folder.png
ImageTint=#FontColor#
X=(#CenterX#+241)
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

; 2. Browser
[MeterBgBrowser]
Meter=Shape
Shape=Rectangle (#CenterX#+290),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+290),0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+290),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "browser"]

[MeterIconBrowser]
Meter=Image
ImageName=#IconPath#globe.png
ImageTint=#FontColor#
X=(#CenterX#+303)
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

; 3. YouTube (Installed App or Browser)
[MeterBgYouTube]
Meter=Shape
Shape=Rectangle (#CenterX#+352),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+352),0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+352),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "youtube"]

[MeterIconYouTube]
Meter=Image
ImageName=#IconPath#youtube-logo.png
ImageTint=#FontColor#
X=(#CenterX#+365)
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

; 4. Terminal
[MeterBgTerminal]
Meter=Shape
Shape=Rectangle (#CenterX#+414),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+414),0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+414),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "terminal"]

[MeterIconTerminal]
Meter=Image
ImageName=#IconPath#terminal-window.png
ImageTint=#FontColor#
X=(#CenterX#+427)
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

[MeterDotTerminal]
Meter=Shape
Shape=Ellipse (#CenterX#+440),46,2.5 | StrokeWidth 0 | FillColor #FillColor#
DynamicVariables=1
AntiAlias=1
Hidden=1

; 5. WhatsApp (Installed App or Browser)
[MeterBgWhatsApp]
Meter=Shape
Shape=Rectangle (#CenterX#+476),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+476),0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+476),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "whatsapp"]

[MeterIconWhatsApp]
Meter=Image
ImageName=#IconPath#whatsapp-logo.png
ImageTint=#FontColor#
X=(#CenterX#+489)
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

[MeterDotWhatsApp]
Meter=Shape
Shape=Ellipse (#CenterX#+502),46,2.5 | StrokeWidth 0 | FillColor #FillColor#
DynamicVariables=1
AntiAlias=1
Hidden=1

; 6. Settings
[MeterBgSettings]
Meter=Shape
Shape=Rectangle (#CenterX#+538),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+538),0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle (#CenterX#+538),0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["ms-settings:"]

[MeterIconSettings]
Meter=Image
ImageName=#IconPath#gear.png
ImageTint=#FontColor#
X=(#CenterX#+551)
Y=13
W=26
H=26
DynamicVariables=1
AntiAlias=1

[MeterDotSettings]
Meter=Shape
Shape=Ellipse (#CenterX#+564),46,2.5 | StrokeWidth 0 | FillColor #FillColor#
DynamicVariables=1
AntiAlias=1
Hidden=1

; ==========================================
; RIGHT ZONE: System Tray Chevron & Status Pill
; ==========================================
[MeterBgTray]
Meter=Shape
Shape=Rectangle #RightX#,0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1
MouseOverAction=[!SetOption #CURRENTSECTION# Shape "Rectangle #RightX#,0,52,52,26 | StrokeWidth 0 | FillColor #HoverColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# Shape "Rectangle #RightX#,0,52,52,26 | StrokeWidth 0 | FillColor #WidgetColor#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "tray"]

[MeterIconTray]
Meter=Image
ImageName=#IconPath#caret-up.png
ImageTint=#FontColor#
X=(#RightX#+14)
Y=14
W=24
H=24
DynamicVariables=1
AntiAlias=1

[MeterBgStatus]
Meter=Shape
Shape=Rectangle (#RightX#+62),0,172,52,26 | StrokeWidth 0 | FillColor #WidgetColor#
DynamicVariables=1
AntiAlias=1

[MeterIconVolume]
Meter=Image
ImageName=#IconPath#speaker-high.png
ImageTint=#FontColor#
X=(#RightX#+78)
Y=15
W=22
H=22
DynamicVariables=1
AntiAlias=1
LeftMouseUpAction=[!CommandMeasure MeasureVolume "ToggleMute"]
RightMouseUpAction=["ms-settings:sound"]
MouseScrollUpAction=[!CommandMeasure MeasureVolume "ChangeVolume +5"]
MouseScrollDownAction=[!CommandMeasure MeasureVolume "ChangeVolume -5"]

[MeterIconBattery]
Meter=Image
ImageName=#IconPath#battery-high.png
ImageTint=#FontColor#
X=(#RightX#+112)
Y=15
W=22
H=22
DynamicVariables=1
AntiAlias=1
LeftMouseUpAction=["ms-settings:powersleep"]

[MeterTime]
Meter=String
MeasureName=MeasureTime
FontFace=#FontFace#
FontSize=13
FontColor=#FontColor#
X=(#RightX#+186)
Y=27
StringAlign=CenterCenter
DynamicVariables=1
AntiAlias=1
LeftMouseUpAction=["wscript.exe" "#CURRENTPATH#RunSilent.vbs" "notifications"]

Dim args, sh, action, scriptDir
Set args = WScript.Arguments
If args.Count = 0 Then WScript.Quit 1

action = LCase(args(0))
Set sh = CreateObject("WScript.Shell")
scriptDir = Left(WScript.ScriptFullName, InStrRev(WScript.ScriptFullName, "\"))

Select Case action
    Case "start", "search", "quicksettings", "taskview", "tray", "notifications"
        sh.Run "powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File """ & scriptDir & "WinKey.ps1"" -Action " & action, 0, False
    Case "youtube", "whatsapp", "terminal", "browser"
        sh.Run "powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File """ & scriptDir & "LaunchSmart.ps1"" -App " & action, 0, False
End Select

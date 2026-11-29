param(
    [Parameter(Mandatory = $true)]
    [ValidateSet("start", "search", "quicksettings", "taskview", "tray", "notifications")]
    [string]$Action
)

Add-Type @"
using System;
using System.Runtime.InteropServices;
public class KeySim {
    [DllImport("user32.dll")]
    public static extern void keybd_event(byte bVk, byte bScan, uint dwFlags, UIntPtr dwExtraInfo);
    public const uint KEYEVENTF_KEYUP = 0x0002;
    public static void Combo(byte mod, byte key) {
        keybd_event(mod, 0, 0, UIntPtr.Zero);
        keybd_event(key, 0, 0, UIntPtr.Zero);
        keybd_event(key, 0, KEYEVENTF_KEYUP, UIntPtr.Zero);
        keybd_event(mod, 0, KEYEVENTF_KEYUP, UIntPtr.Zero);
    }
    public static void Tap(byte key) {
        keybd_event(key, 0, 0, UIntPtr.Zero);
        keybd_event(key, 0, KEYEVENTF_KEYUP, UIntPtr.Zero);
    }
}
"@

$VK_LWIN = 0x5B
$VK_CTRL = 0x11
$VK_ESC  = 0x1B
$VK_TAB  = 0x09
$VK_RETURN = 0x0D
$VK_A = 0x41
$VK_B = 0x42
$VK_N = 0x4E
$VK_S = 0x53

switch ($Action) {
    "start"         { [KeySim]::Combo($VK_CTRL, $VK_ESC) }
    "search"        { [KeySim]::Combo($VK_LWIN, $VK_S) }
    "quicksettings" { [KeySim]::Combo($VK_LWIN, $VK_A) }
    "taskview"      { [KeySim]::Combo($VK_LWIN, $VK_TAB) }
    "notifications" { [KeySim]::Combo($VK_LWIN, $VK_N) }
    "tray" {
        [KeySim]::Combo($VK_LWIN, $VK_B)
        Start-Sleep -Milliseconds 80
        [KeySim]::Tap($VK_RETURN)
    }
}

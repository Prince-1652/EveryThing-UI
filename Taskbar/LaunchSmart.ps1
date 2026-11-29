param(
    [Parameter(Mandatory = $true)]
    [ValidateSet("youtube", "whatsapp", "terminal", "browser")]
    [string]$App
)

function Launch-StartAppOrUrl {
    param(
        [string]$Pattern,
        [string]$FallbackUrl
    )
    $match = Get-StartApps | Where-Object { $_.Name -like $Pattern } | Select-Object -First 1
    if ($match -and $match.AppID) {
        Start-Process "explorer.exe" -ArgumentList "shell:AppsFolder\$($match.AppID)"
    } else {
        Start-Process $FallbackUrl
    }
}

switch ($App) {
    "youtube"  { Launch-StartAppOrUrl -Pattern "*YouTube*" -FallbackUrl "https://www.youtube.com" }
    "whatsapp" { Launch-StartAppOrUrl -Pattern "*WhatsApp*" -FallbackUrl "https://web.whatsapp.com" }
    "browser"  { Start-Process "https://www.google.com" }
    "terminal" {
        if (Get-Command "wt.exe" -ErrorAction SilentlyContinue) {
            Start-Process "wt.exe"
        } else {
            Start-Process "cmd.exe"
        }
    }
}

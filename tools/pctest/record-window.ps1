param(
  [Parameter(Mandatory = $true)][string]$Copy,   # the test copy whose game to film (run-suite.ps1 -Copy ... -Window shown)
  [Parameter(Mandatory = $true)][string]$Out,    # folder for the frames: <UTC epoch ms>.jpg
  [double]$Fps = 15,
  [int]$Seconds = 60,                            # stops after this long, counted from the first frame
  [int]$WaitSeconds = 180,                       # how long to wait for the game's window
  [switch]$LeftEye                               # keep only the left half of the picture
)
# Films a test game on the hidden desktop (docs/pctest.md, "Focus"): nothing appears on his screen. Start it beside
# run-suite.ps1. Read only: it never touches the game.
$ErrorActionPreference = "Stop"
New-Item -ItemType Directory -Force $Out | Out-Null
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Imaging;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
namespace HsvrPc {
public static class Recorder {
  [StructLayout(LayoutKind.Sequential)] struct RECT { public int l, t, r, b; }
  delegate bool EnumProc(IntPtr h, IntPtr l);
  [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)] static extern IntPtr OpenDesktopW(string n, uint f, bool i, uint a);
  [DllImport("user32.dll", SetLastError = true)] static extern bool SetThreadDesktop(IntPtr d);
  [DllImport("user32.dll")] static extern bool EnumDesktopWindows(IntPtr d, EnumProc f, IntPtr l);
  [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32.dll")] static extern bool IsWindow(IntPtr h);
  [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll")] static extern bool GetClientRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] static extern bool PrintWindow(IntPtr h, IntPtr dc, uint f);
  [DllImport("user32.dll")] static extern bool SetProcessDPIAware();
  [DllImport("kernel32.dll")] static extern IntPtr OpenProcess(uint a, bool i, uint pid);
  [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32.dll", CharSet = CharSet.Unicode)] static extern bool QueryFullProcessImageNameW(IntPtr h, uint f, StringBuilder s, ref int n);
  static string Exe(uint pid) {
    IntPtr h = OpenProcess(0x1000, false, pid); if (h == IntPtr.Zero) return "";
    var s = new StringBuilder(1024); int n = 1024; bool ok = QueryFullProcessImageNameW(h, 0, s, ref n); CloseHandle(h); return ok ? s.ToString() : "";
  }
  static IntPtr Find(IntPtr desk, string folder) {
    IntPtr found = IntPtr.Zero;
    EnumDesktopWindows(desk, (h, l) => {
      uint p; GetWindowThreadProcessId(h, out p); RECT r;
      if (IsWindowVisible(h) && GetClientRect(h, out r) && r.r > 300 && Exe(p).StartsWith(folder, StringComparison.OrdinalIgnoreCase)) { found = h; return false; }
      return true;
    }, IntPtr.Zero);
    return found;
  }
  static bool Black(Bitmap b) {
    for (int y = 1; y < 16; y++) for (int x = 1; x < 16; x++) { var c = b.GetPixel(b.Width * x / 16, b.Height * y / 16); if (c.R + c.G + c.B > 24) return false; }
    return true;
  }
  public static string Run(string desktop, string folder, string dir, double fps, int secs, int wait, bool left) {
    string result = ""; Exception err = null;
    var t = new Thread(() => { try { result = Loop(desktop, folder, dir, fps, secs, wait, left); } catch (Exception e) { err = e; } });
    t.Start(); t.Join();
    if (err != null) throw err;
    return result;
  }
  static string Loop(string desktop, string folder, string dir, double fps, int secs, int wait, bool left) {
    SetProcessDPIAware();
    var sw = Stopwatch.StartNew(); IntPtr desk = IntPtr.Zero, win = IntPtr.Zero;
    int n = 0, black = 0, failed = 0; double first = -1, last = 0;
    var epoch = new DateTime(1970, 1, 1, 0, 0, 0, DateTimeKind.Utc);
    while (first < 0 ? sw.Elapsed.TotalSeconds < wait : sw.Elapsed.TotalSeconds < first + secs) {
      if (desk == IntPtr.Zero) {
        desk = OpenDesktopW(desktop, 0, false, 0x10000000);
        if (desk == IntPtr.Zero) { Thread.Sleep(500); continue; }
        if (!SetThreadDesktop(desk)) throw new System.ComponentModel.Win32Exception(Marshal.GetLastWin32Error(), "SetThreadDesktop");
      }
      if (win == IntPtr.Zero || !IsWindow(win)) { win = Find(desk, folder); if (win == IntPtr.Zero) { Thread.Sleep(500); continue; } }
      double t0 = sw.Elapsed.TotalSeconds; RECT r;
      if (!GetClientRect(win, out r) || r.r < 2 || r.b < 2) { Thread.Sleep(200); continue; }
      using (var bmp = new Bitmap(r.r, r.b, PixelFormat.Format32bppRgb)) {
        bool ok; long ms = (long)(DateTime.UtcNow - epoch).TotalMilliseconds;
        using (var g = Graphics.FromImage(bmp)) { IntPtr dc = g.GetHdc(); ok = PrintWindow(win, dc, 3); g.ReleaseHdc(dc); }
        if (!ok) { failed++; Thread.Sleep(200); continue; }
        if (first < 0) first = t0;
        last = t0; n++; if (Black(bmp)) black++;
        string f = Path.Combine(dir, ms + ".jpg");
        if (left) using (var half = bmp.Clone(new Rectangle(0, 0, r.r / 2, r.b), bmp.PixelFormat)) half.Save(f, ImageFormat.Jpeg);
        else bmp.Save(f, ImageFormat.Jpeg);
      }
      double rest = 1.0 / fps - (sw.Elapsed.TotalSeconds - t0); if (rest > 0) Thread.Sleep((int)(rest * 1000));
    }
    return string.Format("frames {0} ({1} black, {2} failed) over {3:0.0} s", n, black, failed, last - Math.Max(first, 0));
  }
}
}
'@
$dir = (Get-Item (Join-Path $Copy "game")).FullName.TrimEnd("\") + "\"
$full = (Get-Item $Out).FullName
$r = [HsvrPc.Recorder]::Run("HsvrTest", $dir, $full, $Fps, $Seconds, $WaitSeconds, [bool]$LeftEye)
Write-Host $r
if ($r -like "frames 0 *") { exit 1 }

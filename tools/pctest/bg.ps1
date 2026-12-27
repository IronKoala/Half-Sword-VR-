# Starting test programs without taking the screen or the keyboard from whatever Matthew is doing (docs/pctest.md,
# "Focus"). Dot-sourced by run-suite.ps1 and run-parallel.ps1.
#
# Why Start-Process -WindowStyle Minimized did not do it (Matthew 2026-12-09: the test game kept coming to the front
# while he watched a video or played another game):
# - Minimized is SW_SHOWMINIMIZED, which ACTIVATES the window: a minimized program that has the keyboard. run-parallel
#   started every chunk's powershell that way, so each chunk took the keyboard from his game.
# - HalfswordUE5.exe is Unreal's bootstrap: it starts HalfswordUE5\Binaries\Win64\HalfSwordUE5-Win64-Shipping.exe with
#   a STARTUPINFO of its own (resource 201 = that path, 202 = "HalfswordUE5" as the first argument), so a show mode
#   given to the bootstrap never reached the game: its window opened normally, activated.
# Here a program is started with CreateProcess and SW_SHOWMINNOACTIVE / SW_HIDE (never activated), the game directly,
# not through the bootstrap. The focus watch measures what still happens.
if (-not ("HsvrPc.Bg" -as [type])) {
  Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
namespace HsvrPc {
public static class Bg {
  [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
  struct STARTUPINFO {
    public int cb; public string lpReserved, lpDesktop, lpTitle;
    public int dwX, dwY, dwXSize, dwYSize, dwXCountChars, dwYCountChars, dwFillAttribute, dwFlags;
    public short wShowWindow, cbReserved2; public IntPtr lpReserved2, hStdInput, hStdOutput, hStdError;
  }
  [StructLayout(LayoutKind.Sequential)] struct PROCESS_INFORMATION { public IntPtr hProcess, hThread; public int dwProcessId, dwThreadId; }
  [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
  static extern bool CreateProcessW(string app, StringBuilder cmd, IntPtr pa, IntPtr ta, bool inherit, uint flags, IntPtr env, string dir,
                                    ref STARTUPINFO si, out PROCESS_INFORMATION pi);
  [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
  delegate bool EnumProc(IntPtr h, IntPtr l);
  [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc f, IntPtr l);
  [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
  [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll")] static extern bool IsIconic(IntPtr h);
  [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetClassNameW(IntPtr h, StringBuilder s, int n);

  public const short SW_HIDE = 0, SW_SHOWNOACTIVATE = 4, SW_SHOWMINNOACTIVE = 7;
  const uint CREATE_NO_WINDOW = 0x08000000, STARTF_USESHOWWINDOW = 1;

  // A desktop of its own, never the one on his monitor: windows there render, but cannot be seen or take the keyboard.
  // It lives as long as this process or a program on it does. Shared by every runner; record-window.ps1 films from it.
  public const string HiddenDesktop = "HsvrTest";
  [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
  static extern IntPtr CreateDesktopW(string name, IntPtr dev, IntPtr mode, uint flags, uint access, IntPtr sa);
  static IntPtr hidden;
  static string HiddenDesktopPath() {
    if (hidden == IntPtr.Zero) hidden = CreateDesktopW(HiddenDesktop, IntPtr.Zero, IntPtr.Zero, 0, 0x10000000 /* GENERIC_ALL */, IntPtr.Zero);
    if (hidden == IntPtr.Zero) throw new System.ComponentModel.Win32Exception(Marshal.GetLastWin32Error(), "CreateDesktop " + HiddenDesktop);
    return "WinSta0\\" + HiddenDesktop;
  }

  // Starts a program that is never activated. noWindow: a console program gets no console window at all.
  public static int Start(string app, string cmdLine, string dir, short show, bool noWindow, bool hiddenDesktop = false) {
    var si = new STARTUPINFO(); si.cb = Marshal.SizeOf(si); si.dwFlags = (int)STARTF_USESHOWWINDOW; si.wShowWindow = show;
    if (hiddenDesktop) si.lpDesktop = HiddenDesktopPath();
    PROCESS_INFORMATION pi;
    if (!CreateProcessW(app, new StringBuilder(cmdLine), IntPtr.Zero, IntPtr.Zero, false, noWindow ? CREATE_NO_WINDOW : 0, IntPtr.Zero, dir, ref si, out pi))
      throw new System.ComponentModel.Win32Exception(Marshal.GetLastWin32Error(), "CreateProcess " + app);
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return pi.dwProcessId;
  }

  // Focus watch: how long a watched process had the foreground (the keyboard) or a window on screen (visible, not
  // minimized), and what it took the foreground from. Polled every 50 ms on a thread of its own.
  static readonly object gate = new object();
  static readonly HashSet<uint> watched = new HashSet<uint>();
  static Thread thread;
  static int frontMs, shownMs, steals;
  static string firstSteal = "", firstShown = "";
  static uint lastFrontPid;
  public static void Watch(int pid) {
    lock (gate) {
      watched.Add((uint)pid);
      if (thread == null) { thread = new Thread(Loop); thread.IsBackground = true; thread.Start(); }
    }
  }
  static string Name(uint pid) { try { return Process.GetProcessById((int)pid).ProcessName; } catch { return "pid " + pid; } }
  static void Loop() {
    int tick = 0;
    while (true) {
      Thread.Sleep(50);
      tick++;
      uint fpid = 0;
      IntPtr f = GetForegroundWindow();
      if (f != IntPtr.Zero) GetWindowThreadProcessId(f, out fpid);
      lock (gate) {
        if (fpid != 0 && watched.Contains(fpid)) {
          frontMs += 50;
          if (lastFrontPid != fpid) {
            steals++;
            if (firstSteal == "") firstSteal = DateTime.UtcNow.ToString("HH:mm:ss.fff") + "Z from " + (lastFrontPid != 0 ? Name(lastFrontPid) : "nothing");
          }
        }
        lastFrontPid = fpid;
        if (tick % 10 != 0 || watched.Count == 0) continue;
      }
      bool shownNow = false;
      EnumWindows((h, l) => {
        uint p; GetWindowThreadProcessId(h, out p);
        bool mine; lock (gate) mine = watched.Contains(p);
        if (mine && IsWindowVisible(h) && !IsIconic(h)) {
          var c = new StringBuilder(64); GetClassNameW(h, c, 64);
          shownNow = true;
          lock (gate) if (firstShown == "") firstShown = DateTime.UtcNow.ToString("HH:mm:ss.fff") + "Z " + c;
        }
        return true;
      }, IntPtr.Zero);
      if (shownNow) lock (gate) shownMs += 500;
    }
  }
  // One line for the run log; the counts and the watched processes start again.
  public static string Report() {
    lock (gate) {
      string r = string.Format("focus: in front {0:0.0} s ({1} time(s){2}), on screen {3:0.0} s{4}", frontMs / 1000.0, steals,
                               firstSteal != "" ? ", first " + firstSteal : "", shownMs / 1000.0, firstShown != "" ? " (first " + firstShown + ")" : "");
      frontMs = shownMs = steals = 0; firstSteal = firstShown = "";
      watched.Clear();
      return r;
    }
  }
}
}
'@
}
